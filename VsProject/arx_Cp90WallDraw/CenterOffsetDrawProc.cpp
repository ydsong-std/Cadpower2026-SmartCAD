//----------------------------------------------------------------
//
//  CenterOffsetDrawProc.cpp
// 
//  Author		: Lim seok woo
//  Date		: 1998.10.7
//  Description : 
//
//----------------------------------------------------------------

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"
//#include "common.h"

#include "WallDrawCFG.h"
#include "WallCommonHeader.h"
#include "CenterOffsetDrawProc.h"

//extern char *Check_Layer(char *);
extern CWallDrawCFG* m_pWallDrawCFG;

void 
CenterOffsetDrawProc(void)
{
	AcDbEntity* pEnt;
	AcDbObjectId objId;
	CObList* pPickList = new CObList;
	WallPickNode* pPick;	

	Adesk::Int16 justify;
	JustifyStatus justifyType;

	switch(m_pWallDrawCFG->getCenLocPos()) {
	// 벽체 중심
	case 0:
		justifyType = kJustifyWallCenter;		
		break;
	// 윗 벽체
	case 1:
		justifyType = kJustifyWallTop;
		break;
	// 아래 벽체
	case 2:
		justifyType = kJustifyWallBottom;
		break;
	// 위치 지정
	case 3:
		justifyType = kJustifyUserDefined;
		break;
	}
	justify = (Adesk::Int16)m_pWallDrawCFG->getCenLocValue();

	// 벽체 데이터를 지정한다.
	kWallData dat;

	// 외부 마감 설정
	dat.kExtFinWidth = (Adesk::Int16)m_pWallDrawCFG->getTopFin();
	dat.kExtFinWidth ? 
		dat.kExtFinExist = Adesk::kTrue: dat.kExtFinExist = Adesk::kFalse;

	// 외부 벽체 설정
	dat.kExtWalWidth = (Adesk::Int16)m_pWallDrawCFG->getOutThk();
	dat.kExtWalWidth ? 
		dat.kExtWalExist = Adesk::kTrue : dat.kExtWalExist = Adesk::kFalse;

	// 공간 벽체 설정
	dat.kMidWalWidth = (Adesk::Int16)m_pWallDrawCFG->getSpcThk();

	// 내부 벽체 설정
	dat.kIntWalWidth = (Adesk::Int16)m_pWallDrawCFG->getInThk();
	dat.kIntWalWidth ? 
		dat.kIntWalExist = Adesk::kTrue : dat.kIntWalExist = Adesk::kFalse;

	// 내부 마감 설정
	dat.kIntFinWidth = (Adesk::Int16)m_pWallDrawCFG->getBotFin();
	dat.kIntFinWidth ? 
		dat.kIntFinExist = Adesk::kTrue : dat.kIntFinExist = Adesk::kFalse;

	// 레이어/색상 설정
	dat.kExtFinLayer = m_pWallDrawCFG->getFinLayer();
	dat.kExtFinColor = m_pWallDrawCFG->getFinColor();
	dat.kExtWalLayer = m_pWallDrawCFG->getColLayer();
	dat.kExtWalColor = m_pWallDrawCFG->getColColor();
	dat.kMidWalLayer = m_pWallDrawCFG->getWalLayer();
	dat.kMidWalColor = m_pWallDrawCFG->getWalColor();
	dat.kIntWalLayer = m_pWallDrawCFG->getColLayer();
	dat.kIntWalColor = m_pWallDrawCFG->getColColor();
	dat.kIntFinLayer = m_pWallDrawCFG->getFinLayer();
	dat.kIntFinColor = m_pWallDrawCFG->getFinColor();

	// AutoBreak 설정
	dat.kAutoBreak = m_pWallDrawCFG->getAutoBreak();
	dat.kMessageOnOff = m_pWallDrawCFG->getMessageOnOff();
	
	JustifySetting(dat, justifyType, justify);

	AcDbObjectIdArray objIdArray;

	CString cenlayer;
	//cenlayer.Format("%s", Check_Layer("C01"));
	Check_Layer(_T("C01"), cenlayer.GetBuffer(100));  
	
	while(1) {
		//if (!rxUtils::selectEntity("\n>> Select Center Line : ", objId)) {
		if (!rxUtils::selectEntity(_T("\n중심선 선택: "), objId)) {   
			// 선택한 중심선에 대해 벽체를 그려준다.
			Adesk::Boolean bCreate = Adesk::kTrue;
			Adesk::Boolean bCap = Adesk::kFalse;
			AutoBreakType nAutoBreak = kNoAutoBreak;

			WallOffsetPt off;
			WallStatus stat;
			POSITION pos;

			pos = pPickList->GetHeadPosition();
			while(pos) {
				pPick = (WallPickNode*)pPickList->GetNext(pos);
				
				stat = pPick->getMode();
				if (stat == kLineWall) {
					LineWallOffset(pPick->getPt1(), pPick->getPt2(), 
						dat, pPick->getJustify(), off);
					LineWallRubberDraw(dat, off, pPickList, bCreate, bCap, nAutoBreak);
				}
				else if (stat == kArcWall) {
					ArcWallOffset(pPick->getPt1(), pPick->getPt2(), pPick->getPt3(),
						dat, pPick->getJustify(), off);
					ArcWallRubberDraw(dat, off, pPickList, bCreate, bCap, nAutoBreak);
				}
			}

			for(int i = 0;i < objIdArray.length();i++) {
				pEnt = rxUtils::openAcDbEntity(objIdArray[i]);
				pEnt->unhighlight();
				pEnt->close();
			}

			if (pPickList)
				delete pPickList;
			//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);

			return;
		}

		objIdArray.append(objId);

		pEnt = rxUtils::openAcDbEntity(objId);
		if (pEnt == NULL) {
			//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
			return;
		}

		pEnt->highlight();

		// 이미 선택한 중심선인지 체크한다.
		if (IsObjectExist(pPickList, pEnt, objId) == Adesk::kTrue) {
			ads_printf(_T("\n<*ERROR*> 이미 선택한 중심선입니다."));  
			pEnt->close();
			continue;
		}		

		if (pEnt->isKindOf(AcDbLine::desc())) {
			//
			// 직선 벽체의 좌표를 저장한다. (pickNode)
			//
			AcDbLine* pLine = (AcDbLine*)pEnt;
			
			if (cenlayer.CompareNoCase(pLine->layer()) == 0) {
				pPick = new WallPickNode;
				pPick->setMode(kLineWall);
				pPick->setPt1(pLine->startPoint());
				pPick->setPt2(pLine->endPoint());
				pPick->setJustify(justify);
			
				pPickList->AddTail(pPick);
			}
			else 
				ads_printf(_T("\n<*ERROR*> 중심선 레이어를 선택하세요."));  
			
			pLine->close();
		}
		else if (pEnt->isKindOf(AcDbCircle::desc()) || pEnt->isKindOf(AcDbArc::desc())) {
			//
			// 원호 벽체의 좌표를 저장한다. (pickNode)
			//
			double rad, sang, eang;
			AcGePoint3d cpt, spt, ept, mpt;
			AcDbArc* pArc = (AcDbArc*)pEnt;

			if (cenlayer.CompareNoCase(pArc->layer()) == 0) {
				rad = pArc->radius();
				cpt = pArc->center();
				sang = pArc->startAngle();
				eang = pArc->endAngle();

				rxGeo::polar(cpt, sang, rad, spt);
				rxGeo::polar(cpt, eang, rad, ept);
				rxGeo::getArcMidPt(objId, mpt);

				pPick = new WallPickNode;
				pPick->setMode(kArcWall);
				pPick->setPt1(spt);
				pPick->setPt2(mpt);
				pPick->setPt3(ept);
				pPick->setJustify(justify);
				
				pPickList->AddTail(pPick);
			}

			pArc->close();
		}

		pEnt->close();
	}
}

Adesk::Boolean
IsObjectExist(const CObList* pPickList, const AcDbEntity* pEnt, const AcDbObjectId objId)
{
	WallPickNode* pPick;
	POSITION pos;
	WallStatus stat;

	pos = pPickList->GetHeadPosition();
	while(pos) {
		pPick = (WallPickNode*)pPickList->GetNext(pos);
		stat = pPick->getMode();
		if (stat == kLineWall) {
			AcDbLine* pLine = (AcDbLine*)pEnt;
			
			if (pLine->startPoint() == pPick->getPt1() && pLine->endPoint() == pPick->getPt2()) {
				pLine->close();
				return Adesk::kTrue;
			}

			pLine->close();
		}
		else if (stat == kArcWall) {
			AcDbArc* pArc = (AcDbArc*)pEnt;

			double rad, sang, eang;
			AcGePoint3d cpt, spt, ept, mpt;
			
			rad = pArc->radius();
			cpt = pArc->center();
			sang = pArc->startAngle();
			eang = pArc->endAngle();

			rxGeo::polar(cpt, sang, rad, spt);
			rxGeo::polar(cpt, eang, rad, ept);
			rxGeo::getArcMidPt(objId, mpt);
			
			if (spt == pPick->getPt1() && mpt == pPick->getPt2() && ept == pPick->getPt3()) {
				pArc->close();
				return Adesk::kTrue;
			}

			pArc->close();
		}
	}

	return Adesk::kFalse;
}