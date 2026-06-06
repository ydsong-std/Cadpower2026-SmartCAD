//----------------------------------------------------------------
//
//  TwoPointDrawProc.cpp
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
//#include "common.h" // added by lado

#include "WallDrawDlg.h"
#include "WallDrawCFG.h"
#include "WallCommonHeader.h"
#include "TwoPointDrawProc.h"

//extern char *Check_Layer(char *); // blocked by lado
extern CWallDrawCFG* m_pWallDrawCFG;

extern void 
WallSettingDlgValue(Adesk::Int16& justify, JustifyStatus& justifyType, kWallData& dat);

void 
TwoPointDrawProc(void)
{
	AcGePoint3d pt1, pt2;
	Adesk::Int16 pickCnt = 0;
	Adesk::Boolean bLoop = Adesk::kTrue;
	WallStatus wallType = kLineWall;
	rxCmdPrompt::Status stat;

	AcGePoint3d pt3, pt4, ipt;
	AcGePoint3d firstSpt, firstEpt, secondSpt, secondEpt;
	
	rxCmdPromptPoint keyDef1(_T(""), _T("")); 
	keyDef1.setAllowNone(TRUE);
	keyDef1.setFlag(RSG_OTHER);
	
	rxCmdPromptCorner keyDef2(_T(""), _T(""), pt1); 
		
	// 벽체 좌표에 대한 리스트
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
	justify = (Adesk::Int16)(m_pWallDrawCFG->getCenLocValue());

	kWallData dat;

	// 외부 마감 설정
	dat.kExtFinWidth = (Adesk::Int16)(m_pWallDrawCFG->getTopFin());
	dat.kExtFinWidth ? 
		dat.kExtFinExist = Adesk::kTrue: dat.kExtFinExist = Adesk::kFalse;

	// 외부 벽체 설정
	dat.kExtWalWidth = (Adesk::Int16)(m_pWallDrawCFG->getOutThk());
	dat.kExtWalWidth ? 
		dat.kExtWalExist = Adesk::kTrue : dat.kExtWalExist = Adesk::kFalse;

	// 공간 벽체 설정
	dat.kMidWalWidth = (Adesk::Int16)(m_pWallDrawCFG->getSpcThk());

	// 내부 벽체 설정
	dat.kIntWalWidth = (Adesk::Int16)(m_pWallDrawCFG->getInThk());
	dat.kIntWalWidth ? 
		dat.kIntWalExist = Adesk::kTrue : dat.kIntWalExist = Adesk::kFalse;

	// 내부 마감 설정
	dat.kIntFinWidth = (Adesk::Int16)(m_pWallDrawCFG->getBotFin());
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

	firstBreak = Adesk::kFalse;
	secondBreak = Adesk::kFalse;
	
	//JustifySetting(dat, justifyType, justify);

	// OSMODE : END + INT
	setSysVar(_T("osmode"), 161); 

	while(bLoop) {
		switch(pickCnt) {
		case 0:
			keyDef1.setKeyWords(_T("D J")); 
			//keyDef1.setMessage(_T(">> Justify/<First point>"));			
			keyDef1.setMessage(_T("대화상자(D)/정렬(J)/<시작점>"));			

			stat = keyDef1.getPoint();
			switch(stat) {
			case rxCmdPrompt::kOk:
				pt1 = keyDef1.value();

				// Auto break process
				if (dat.kAutoBreak == Adesk::kTrue) {
					switch(IsWallPicked(pt1)) {
					case kNoBreakWallSelect:
						ads_printf(_T("\n<*ERROR*> 절단하려고 하는 벽체선을 정확히 선택하세요."));		 				
						continue;
					case kBreakArcWallSelect:
						ads_printf(_T("\n<*ERROR*> 원호 벽체는 추후 지원 예정입니다.")); 						
						continue;
					/*case kBreakFinishSelect:
						ads_printf("\n<*ERROR*> 마감선이 아닌 벽체선을 선택하세요.");						
						continue;*/
					case kBreakWallSelect:
						firstBreak = Adesk::kTrue;
						break;
					}					
				}
				pickCnt++;
				break;
			case rxCmdPrompt::kNone:
			case rxCmdPrompt::kCancel:
				//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);		
				return;
			case rxCmdPrompt::kKeyWord:
				if (keyDef1.isKeyWordPicked(_T("D"))) {
					CAcModuleResourceOverride thisResource;
					CWallDrawDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
					if (dlg.DoModal() == IDOK) {
						WallSettingDlgValue(justify, justifyType, dat);
					}
					continue;
				}
				else if (keyDef1.isKeyWordPicked(_T("J"))) {
					JustifyProc(dat, justifyType, justify);
					continue;
				}
				break;
			}
			break;
		case 1:
			keyDef2.setKeyWords(_T("D A J")); 
			//keyDef2.setMessage(_T(">> Justify/<Next corner>"));				
			keyDef2.setMessage(_T("대화상자(D)/정렬(J)/<다음점>"));				
			keyDef2.setBasePt(pt1);

			stat = keyDef2.getCorner();
			switch(stat) {
			case rxCmdPrompt::kOk:
				pt2 = keyDef2.value();

				pt3.x = pt1.x; pt3.y = pt2.y;
				pt4.x = pt2.x; pt4.y = pt1.y;

				// 첫번째 선택한 벽체의 시작점과 끝점을 얻어온다.
				GetWallEntityPoint(pt1, firstSpt, firstEpt);
				// 두번째 선택한 벽체의 시작점과 끝점을 얻어온다.
				GetWallEntityPoint(pt2, secondSpt, secondEpt);
						
				rxGeo::intersPt(firstSpt, firstEpt, secondSpt, secondEpt, ipt);

				// Auto break process
				if (dat.kAutoBreak == Adesk::kTrue) {
					switch(IsWallPicked(pt2)) {
					case kNoBreakWallSelect:
						ads_printf(_T("\n<*ERROR*> 절단하려고 하는 벽체선을 정확히 선택하세요."));	 					
						continue;
					case kBreakArcWallSelect:
						ads_printf(_T("\n<*ERROR*> 원호 벽체는 추후 지원 예정입니다.")); 						
						continue;
					/*case kBreakFinishSelect:
						ads_printf("\n<*ERROR*> 마감선이 아닌 벽체선을 선택하세요.");
						continue;*/
					case kBreakWallSelect:
						secondBreak = Adesk::kTrue;
						break;
					}

					if (firstBreak == Adesk::kTrue && secondBreak == Adesk::kTrue) {
						if (pt3 == ipt) {
							// 첫번째 벽체의 정보를 저장한다.
							pPick = new WallPickNode;
							pPick->setMode(kLineWall);
							pPick->setPt1(pt1);
							pPick->setPt2(pt4);
							pPick->setJustify(justify);
							pPickList->AddTail(pPick);

							// 두번째 벽체의 정보를 저장한다.
							pPick = new WallPickNode;
							pPick->setMode(kLineWall);
							pPick->setPt1(pt4);
							pPick->setPt2(pt2);
							pPick->setJustify(justify);
							pPickList->AddTail(pPick);
						}
						else if (pt4 == ipt) {
							// 첫번째 벽체의 정보를 저장한다.
							pPick = new WallPickNode;
							pPick->setMode(kLineWall);
							pPick->setPt1(pt2);
							pPick->setPt2(pt3);
							pPick->setJustify(justify);
							pPickList->AddTail(pPick);

							// 두번째 벽체의 정보를 저장한다.
							pPick = new WallPickNode;
							pPick->setMode(kLineWall);
							pPick->setPt1(pt3);
							pPick->setPt2(pt1);
							pPick->setJustify(justify);
							pPickList->AddTail(pPick);
						}

						// bCreate			= Adesk::kTrue
						// bCap				= Adesk::kFalse
						// bClose			= Adesk::kFalse
						// AutoBreakType	= kMoreAutoBreak
						TwoRubberWallDraw(dat, pPickList, Adesk::kTrue, Adesk::kFalse, Adesk::kFalse, kMoreAutoBreak);
					}
				}
				else {
					// 첫번째 벽체의 정보를 저장한다.
					pPick = new WallPickNode;
					pPick->setMode(kLineWall);
					pPick->setPt1(pt1);
					pPick->setPt2(pt3);
					pPick->setJustify(justify);
					pPickList->AddTail(pPick);

					// 두번째 벽체의 정보를 저장한다.
					pPick = new WallPickNode;
					pPick->setMode(kLineWall);
					pPick->setPt1(pt3);
					pPick->setPt2(pt2);
					pPick->setJustify(justify);
					pPickList->AddTail(pPick);

					// 세번째 벽체의 정보를 저장한다.
					pPick = new WallPickNode;
					pPick->setMode(kLineWall);
					pPick->setPt1(pt2);
					pPick->setPt2(pt4);
					pPick->setJustify(justify);
					pPickList->AddTail(pPick);
		
					// bCreate			= Adesk::kTrue
					// bCap				= Adesk::kFalse
					// bClose			= Adesk::kTrue
					// AutoBreakType	= kMoreAutoBreak
					MoreRubberWallDraw(dat, pPickList, Adesk::kTrue, Adesk::kFalse, Adesk::kTrue, kNoAutoBreak);
				}

				if (pPickList)
					delete pPickList;			
				//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);		
				return;
			case rxCmdPrompt::kNone:
			case rxCmdPrompt::kCancel:
				return;
			case rxCmdPrompt::kKeyWord:
				if (keyDef2.isKeyWordPicked(_T("D"))) {
					CAcModuleResourceOverride thisResource;
					CWallDrawDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
					if (dlg.DoModal() == IDOK) {
						WallSettingDlgValue(justify, justifyType, dat);
					}
					continue;
				}
				else if (keyDef2.isKeyWordPicked(_T("J"))) {
					JustifyProc(dat, justifyType, justify);
					continue;
				}
				break;
			}
			break;
		} // switch loop
	} // while loop
}

void
GetWallEntityPoint(const AcGePoint3d bpt, AcGePoint3d& spt, AcGePoint3d& ept)
{
	rxSelSet ssGrp;
	rxSelSet::SelSetStatus stat;
	CString cenlayer;

	//cenlayer.Format("%s", Check_Layer("C01"));
	Check_Layer(_T("C01"), cenlayer.GetBuffer(100)); // modified by lado   

	stat = ssGrp.crossingSelect(bpt, bpt);
	if (stat == rxSelSet::kSelected) {
		rxSelSetIterator ssIter(ssGrp);
		AcDbEntity* pEnt;

		for(ssIter.atFirst();!ssIter.done();ssIter.next()) {
			pEnt = ssIter.openEntity();
			if (pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
				AcDbLine* pLine = (AcDbLine*)pEnt;

				if (cenlayer.CompareNoCase(pLine->layer()) == 0) {
					pLine->close();
					continue;
				}

				spt = pLine->startPoint();
				ept= pLine->endPoint();
				
				pLine->close();
			}
		}		
		pEnt->close();
	}
}