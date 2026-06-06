//----------------------------------------------------------------
//
//  ColumnWallDrawProc.cpp
// 
//  Author		: Lim seok woo
//  Date		: 1998.10.8
//  Description : 
//
//----------------------------------------------------------------

#include "stdafx.h"
#include <math.h>

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"
//#include "common.h"

#include "WallDrawDlg.h"
#include "WallDrawCFG.h"
#include "WallCommonHeader.h"
#include "ColumnWallDrawProc.h"

//extern char *Check_Layer(char *);
extern CWallDrawCFG* m_pWallDrawCFG;

extern void 
WallSettingDlgValue(Adesk::Int16& justify, JustifyStatus& justifyType, kWallData& dat);

void 
ColumnWallDrawProc(void)
{
	int i;
	double ang;	
	AcGePoint3d pt1, pt2;
	Adesk::Int16 pickCnt = 0;
	Adesk::Boolean bLoop = Adesk::kTrue;
	WallStatus wallType = kLineWall;
	rxCmdPrompt::Status stat;	
	WallOffsetPt off;
	BreakColumnInfo firstInfo, secondInfo;
	AcDbObjectId ExtFinId, ExtWalUpId, ExtWalDnId, IntWalUpId, IntWalDnId, IntFinId;
	AcDbObjectId objId1, objId2, objId3;
	AcGePoint3d finFirstIpt1, finFirstIpt2, finSecondIpt1, finSecondIpt2;
	AcGePoint3d walFirstIpt1, walFirstIpt2, walFirstIpt3, walFirstIpt4;
	AcGePoint3d walSecondIpt1, walSecondIpt2, walSecondIpt3, walSecondIpt4;

	rxCmdPromptPoint keyDef1(_T(""), _T(""));  
	keyDef1.setAllowNone(TRUE);
	keyDef1.setFlag(RSG_OTHER);
	
	rxCmdPromptPoint keyDef2(_T(""), _T(""));  
	keyDef2.setAllowNone(TRUE);
	keyDef2.setFlag(RSG_OTHER);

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

	// 벽체 좌표에 대한 리스트	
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

				switch(IsWallPicked(pt1)) {
				case kNoBreakWallSelect:
					ads_printf(_T("\n<*ERROR*> 절단하려고 하는 기둥선을 정확히 선택하세요."));	   					
					continue;
				case kBreakArcWallSelect:
					ads_printf(_T("\n<*ERROR*> 원기둥은 추후 지원 예정입니다."));  						
					continue;
				//case kBreakFinishSelect:
				//	ads_printf("\n<*ERROR*> 마감선이 아닌 기둥선을 선택하세요.");						
				//	continue;
				case kBreakWallSelect:
					pickCnt++;
					break;
				}													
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
			//keyDef2.setMessage(_T(">> Justify/<Next point>"));				
			keyDef2.setMessage(_T("대화상자(D)/정렬(J)/<다음점>"));	  			
			keyDef2.setBasePt(pt1);

			stat = keyDef2.getPoint();
			switch(stat) {
			case rxCmdPrompt::kOk:
				pt2 = keyDef2.value();
			
				switch(IsWallPicked(pt2)) {
				case kNoBreakWallSelect:
					ads_printf(_T("\n<*ERROR*> 절단하려고 하는 기둥선을 정확히 선택하세요."));	  
					continue;
				case kBreakArcWallSelect:
					ads_printf(_T("\n<*ERROR*> 원기둥은 추후 지원 예정입니다."));	  					
					continue;
				//case kBreakFinishSelect:
				//	ads_printf("\n<*ERROR*> 마감선이 아닌 기둥선을 선택하세요.");
				//	continue;
				}

				// 기둥선과 벽체선이 수직이나 수평인지를 체크한다.
				if (IsPerColumnWall(pt1, pt2) == Adesk::kFalse) {
					// 벽체의 옵셋 좌표를 얻어온다.
					LineWallOffset(pt1, pt2, dat, justify, off);

					// 벽체를 그려준다.
					WallDrawRoutine(dat, off,
						ExtFinId, ExtWalUpId, ExtWalDnId, IntWalUpId, IntWalDnId, IntFinId);
				}
				else {
					AcGePoint3dArray ptArr;

					// 교차되는 벽선의 교차점을 리턴한다.
					ColumnWallIntPoint(pt1, pt2, dat, ptArr);

					if ((ptArr.length() % 2) != 0) {
						ads_printf(_T("\n<*ERROR*> 절단하려고 하는 기둥선을 정확히 선택하세요."));  
						pickCnt = 0;
						continue;
					}

					// 벽선의 교차점을 정렬한다.
					SortPointArray(pt1, ptArr);
					
					for(i = 0;i < ptArr.length();i+=2) {
						// 벽체의 옵셋 좌표를 얻어온다.
						LineWallOffset(ptArr.at(i), ptArr.at(i+1), dat, justify, off);
				
						ang = rxGeo::angle(ptArr.at(i), ptArr.at(i+1));

						// 첫번째 기둥에 대한 정보를 얻어온다.
						rxGeo::polar(ptArr.at(i), ang + rxGeo::kPi, dat.kExtWalWidth / 3, pt1);
						rxGeo::polar(ptArr.at(i), ang, dat.kExtWalWidth / 3, pt2);
						GetBreakColumnInfo(pt1, pt2, firstInfo);
					
						// 두번째 기둥에 대한 정보를 얻어온다.
						rxGeo::polar(ptArr.at(i+1), ang, dat.kExtWalWidth / 3, pt1);
						rxGeo::polar(ptArr.at(i+1), ang + rxGeo::kPi, dat.kExtWalWidth / 3, pt2);
						GetBreakColumnInfo(pt1, pt2, secondInfo);
					
						if (IsPerColumnWall(ptArr.at(i), ptArr.at(i+1)) == Adesk::kFalse) {
							// 벽체선을 그려준다.
							WallDrawRoutine(dat, off,
								ExtFinId, ExtWalUpId, ExtWalDnId, IntWalUpId, IntWalDnId, IntFinId);
							continue;
						}
							
						// 벽체선을 그려준다.
						WallDrawRoutine(dat, off,
							ExtFinId, ExtWalUpId, ExtWalDnId, IntWalUpId, IntWalDnId, IntFinId);
										
						// 벽체선과 기둥을 정리한다.
						if (firstInfo.kWalPerExist && secondInfo.kWalPerExist) {
							// 1. 단일 벽체 처리
							if (dat.kExtWalExist && !dat.kIntWalExist) {
								// 벽체선들의 교차점을 계산한다.
								rxGeo::intersPt(ExtWalUpId, firstInfo.kWalId, walFirstIpt1);
								rxGeo::intersPt(ExtWalDnId, firstInfo.kWalId, walFirstIpt2);
								rxGeo::intersPt(ExtWalUpId, secondInfo.kWalId, walSecondIpt1);
								rxGeo::intersPt(ExtWalDnId, secondInfo.kWalId, walSecondIpt2);
								
								// 기준 벽체와 레이어가 같은 경우에만 절단한다.
								if (IsSameLayer(firstInfo.kWalId, ExtWalUpId)) 
									rxEntity::breakLine(firstInfo.kWalId, walFirstIpt1, walFirstIpt2, objId1, objId2);
								if (IsSameLayer(secondInfo.kWalId, ExtWalDnId))
									rxEntity::breakLine(secondInfo.kWalId, walSecondIpt1, walSecondIpt2, objId1, objId2);

								// 마감선들의 교차점을 계산한다.
								FinishIntCalc(firstInfo, dat, off, finFirstIpt1, finFirstIpt2);
								FinishIntCalc(secondInfo, dat, off, finSecondIpt1, finSecondIpt2);
							}
							// 2. 이중 벽체 처리
							else if(dat.kExtWalExist && dat.kIntWalExist) {
								// 벽체선들의 교차점을 계산한다.
								rxGeo::intersPt(ExtWalUpId, firstInfo.kWalId, walFirstIpt1);
								rxGeo::intersPt(ExtWalDnId, firstInfo.kWalId, walFirstIpt2);
								rxGeo::intersPt(IntWalUpId, firstInfo.kWalId, walFirstIpt3);
								rxGeo::intersPt(IntWalDnId, firstInfo.kWalId, walFirstIpt4);
								rxGeo::intersPt(ExtWalUpId, secondInfo.kWalId, walSecondIpt1);
								rxGeo::intersPt(ExtWalDnId, secondInfo.kWalId, walSecondIpt2);
								rxGeo::intersPt(IntWalUpId, secondInfo.kWalId, walSecondIpt3);
								rxGeo::intersPt(IntWalDnId, secondInfo.kWalId, walSecondIpt4);

								// 벽체선을 정리해 준다.
								rxEntity::modifyLine(ExtWalUpId, walFirstIpt1, walSecondIpt1);
								rxEntity::modifyLine(ExtWalDnId, walFirstIpt2, walSecondIpt2);
								rxEntity::modifyLine(IntWalUpId, walFirstIpt3, walSecondIpt3);
								rxEntity::modifyLine(IntWalDnId, walFirstIpt4, walSecondIpt4);
								
								// 기준 벽체와 레이어가 같은 경우에만 절단한다.
								if (IsSameLayer(firstInfo.kWalId, ExtWalUpId)) {
									rxEntity::breakLine(firstInfo.kWalId, 
										walFirstIpt1, walFirstIpt2, walFirstIpt3, walFirstIpt4, objId1, objId2, objId3);
									rxSymTbl::changeLayer(objId2, (LPCTSTR)dat.kMidWalLayer);
								}

								if (IsSameLayer(secondInfo.kWalId, ExtWalUpId)) {
									rxEntity::breakLine(secondInfo.kWalId, 
										walSecondIpt1, walSecondIpt2, walSecondIpt3, walSecondIpt4, objId1, objId2, objId3);
									rxSymTbl::changeLayer(objId2, (LPCTSTR)dat.kMidWalLayer);
								}

								/*if (IsSameLayer(firstInfo.kWalId, ExtWalUpId) && IsSameLayer(firstInfo.kWalId, IntWalUpId)) 
									rxEntity::breakLine(firstInfo.kWalId, 
										walFirstIpt1, walFirstIpt2, walFirstIpt3, walFirstIpt4, objId1, objId2, objId3);
								else if (IsSameLayer(firstInfo.kWalId, ExtWalUpId) && !IsSameLayer(firstInfo.kWalId, IntWalUpId))
									rxEntity::breakLine(firstInfo.kWalId, 
										walFirstIpt1, walFirstIpt2, objId1, objId2);
								else if (!IsSameLayer(firstInfo.kWalId, ExtWalUpId) && IsSameLayer(firstInfo.kWalId, IntWalUpId))
									rxEntity::breakLine(firstInfo.kWalId, 
										walFirstIpt3, walFirstIpt4, objId1, objId2);
								
								if (IsSameLayer(secondInfo.kWalId, ExtWalUpId) && IsSameLayer(secondInfo.kWalId, IntWalUpId))
									rxEntity::breakLine(secondInfo.kWalId, 
										walSecondIpt1, walSecondIpt2, walSecondIpt3, walSecondIpt4, objId1, objId2, objId3);
								else if (IsSameLayer(secondInfo.kWalId, ExtWalUpId) && !IsSameLayer(secondInfo.kWalId, IntWalUpId))
									rxEntity::breakLine(secondInfo.kWalId, 
										walSecondIpt1, walSecondIpt2, objId1, objId2);
								else if (!IsSameLayer(secondInfo.kWalId, ExtWalUpId) && IsSameLayer(secondInfo.kWalId, IntWalUpId))
									rxEntity::breakLine(secondInfo.kWalId, 
										walSecondIpt3, walSecondIpt4, objId1, objId2);*/

								// 마감선들의 교차점을 계산한다.
								FinishIntCalc(firstInfo, dat, off, finFirstIpt1, finFirstIpt2, Adesk::kTrue);
								FinishIntCalc(secondInfo, dat, off, finSecondIpt1, finSecondIpt2, Adesk::kTrue);									
							}

							// 마감선을 정리해 준다.
							if (dat.kExtFinExist)
								rxEntity::modifyLine(ExtFinId, finFirstIpt1, finSecondIpt1);
							if (dat.kIntFinExist)
								rxEntity::modifyLine(IntFinId, finFirstIpt2, finSecondIpt2);

							if (firstInfo.kFinPerExist)
								rxEntity::breakLine(firstInfo.kFinId, finFirstIpt1, finFirstIpt2, objId1, objId2);
							if (secondInfo.kFinPerExist)
								rxEntity::breakLine(secondInfo.kFinId, finSecondIpt1, finSecondIpt2, objId1, objId2);
						}
					} // for loop					
				}				
				pickCnt = 0;				
				break;
			case rxCmdPrompt::kNone:
			case rxCmdPrompt::kCancel:
				//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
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

Adesk::Boolean
IsPerColumnWall(const AcGePoint3d pt1, const AcGePoint3d pt2)
{
	rxSelSet ssGrp1, ssGrp2;
	rxSelSet::SelSetStatus stat;
	Adesk::Boolean ret = Adesk::kFalse;
	CString finlayer, collayer;
	//finlayer.Format("%s", Check_Layer("C12"));
	Check_Layer(_T("C12"), finlayer.GetBuffer(100));  
	//collayer.Format("%s", Check_Layer("C04"));
	Check_Layer(_T("C04"), collayer.GetBuffer(100));  
	
	stat = ssGrp1.pointSelect(pt1);
	if (stat == rxSelSet::kSelected) {
		rxSelSetIterator ssIter(ssGrp1);		
		AcDbEntity* pEnt;
		AcGeVector3d vec1, vec2;
		AcGePoint3d ipt;

		vec1 = pt2 - pt1;

		for(ssIter.atFirst();!ssIter.done();ssIter.next()) {
			pEnt = ssIter.openEntity();
			if(pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
				AcDbLine* pLine = (AcDbLine*)pEnt;

				if (collayer.CompareNoCase(pLine->layer()) == 0 || 
					finlayer.CompareNoCase(pLine->layer()) == 0) {
					vec2 = pLine->endPoint() - pLine->startPoint();
					if (vec1.isParallelTo(vec2) || vec1.isPerpendicularTo(vec2)) {						
						ret = Adesk::kTrue;
						pLine->close();
						continue;
					}
				}

				pLine->close();
			}
		}
		pEnt->close();
	}

	stat = ssGrp2.pointSelect(pt1);
	if (stat == rxSelSet::kSelected) {
		rxSelSetIterator ssIter(ssGrp2);		
		AcDbEntity* pEnt;
		AcGeVector3d vec1, vec2;
		AcGePoint3d ipt;

		vec1 = pt2 - pt1;

		for(ssIter.atFirst();!ssIter.done();ssIter.next()) {
			pEnt = ssIter.openEntity();
			if(pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
				AcDbLine* pLine = (AcDbLine*)pEnt;

				if (collayer.CompareNoCase(pLine->layer()) == 0 || 
					finlayer.CompareNoCase(pLine->layer()) == 0) {
					vec2 = pLine->endPoint() - pLine->startPoint();
					if (vec1.isParallelTo(vec2) || vec1.isPerpendicularTo(vec2)) {						
						ret = Adesk::kTrue;
						pLine->close();
						continue;
					}
				}

				pLine->close();
			}
		}
		pEnt->close();
	}

	return ret;
}

void
ColumnWallIntPoint(const AcGePoint3d pt1, const AcGePoint3d pt2, 
				   const kWallData dat, AcGePoint3dArray& ptArr)
{
	TCHAR collayer[256];  
	//sprintf(collayer, "%s", Check_Layer("C04"));
	Check_Layer(_T("C04"), collayer);  
	resbuf* filter = ads_buildlist(8, collayer, 100, _T("AcDbLine"), RTNONE);  
	rxSelSet ssGrp;
	rxSelSet::SelSetStatus stat;
	AcGePoint3d tpt1 = pt1, tpt2 = pt2;
	double ang;

	ang = rxGeo::angle(tpt1, tpt2);
	rxGeo::polar(tpt1, ang + rxGeo::kPi, dat.kExtWalWidth / 3, tpt1);
	rxGeo::polar(tpt2, ang, dat.kExtWalWidth / 3, tpt2);

	stat = ssGrp.crossingSelect(tpt1, tpt2, filter);
	if (stat == rxSelSet::kSelected) {
		rxSelSetIterator ssIter(ssGrp);
		AcDbEntity* pEnt;
		AcGePoint3d ipt;
		AcGeVector3d vec1, vec2;

		vec1 = tpt2 - tpt1;

		for(ssIter.atFirst();!ssIter.done();ssIter.next()) {
			pEnt = ssIter.openEntity();
			if(pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
				AcDbLine* pLine = (AcDbLine*)pEnt;

				if (_tcsicmp(pLine->layer(), collayer) == 0) {
					vec2 = pLine->endPoint() - pLine->startPoint();

					if (vec1.isPerpendicularTo(vec2)) {
						// 벽선과의 교차점을 저장한다.
						rxGeo::intersPt(tpt1, tpt2, pLine->startPoint(), pLine->endPoint(), ipt);
						ptArr.append(ipt);
					}
				}

				pLine->close();
			}
		}
		pEnt->close();
	}
	ads_relrb(filter);
}

void
SortPointArray(const AcGePoint3d bpt, AcGePoint3dArray& ptArr)
{
	double dist1, dist2;

	for(int i = 0;i < ptArr.length()-1;i++) {
		for(int j = ptArr.length()-1;j > i;j--) {
			dist1 = bpt.distanceTo(ptArr.at(j));
			dist2 = bpt.distanceTo(ptArr.at(j-1));

			if (dist2 > dist1)
				ptArr.swap(j, j-1);
		}
	}
}

void
GetBreakColumnInfo(const AcGePoint3d pt1, const AcGePoint3d pt2, BreakColumnInfo& info)
{
	rxSelSet ssGrp;
	rxSelSet::SelSetStatus stat;

	CString finlayer, collayer;
	//finlayer.Format("%s", Check_Layer("C12"));
	Check_Layer(_T("C12"), finlayer.GetBuffer(100)); // modified by lado    
	//collayer.Format("%s", Check_Layer("C04"));
	Check_Layer(_T("C04"), collayer.GetBuffer(100)); // modified by lado     
 
	stat = ssGrp.crossingSelect(pt1, pt2);
	if (stat == rxSelSet::kSelected) {
		rxSelSetIterator ssIter(ssGrp);
		AcDbEntity* pEnt;
		AcGeVector3d vec1, vec2;

		vec1 = pt2 - pt1;

		info.kFinPerExist = info.kWalPerExist = Adesk::kFalse;

		for(ssIter.atFirst();!ssIter.done();ssIter.next()) {
			pEnt = ssIter.openEntity();
			if (pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
				AcDbLine* pLine = (AcDbLine*)pEnt;
				
				vec2 = pLine->endPoint() - pLine->startPoint();
				
				if (finlayer.CompareNoCase(pLine->layer()) == 0) {
					if (vec1.isPerpendicularTo(vec2) == Adesk::kTrue) {
						info.kFinPerExist = Adesk::kTrue;
						info.kFinPt1 = pLine->startPoint();
						info.kFinPt2 = pLine->endPoint();
						ssIter.objId(info.kFinId);
					}
				}
				else if (collayer.CompareNoCase(pLine->layer()) == 0) {
					if (vec1.isPerpendicularTo(vec2) == Adesk::kTrue) {
						info.kWalPerExist = Adesk::kTrue;
						info.kWalPt1 = pLine->startPoint();
						info.kWalPt2 = pLine->endPoint();
						ssIter.objId(info.kWalId);
					}
				}
				pLine->close();
			}
		}
		pEnt->close();
	}
}

void
FinishIntCalc(const BreakColumnInfo info, const kWallData dat, const WallOffsetPt off,
			  AcGePoint3d& pt1, AcGePoint3d& pt2, const Adesk::Boolean flag)
{
	if (info.kFinPerExist) {
		if (!dat.kExtFinExist && !dat.kIntFinExist) {
			rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2, info.kFinPt1, info.kFinPt2, pt1);
			if (flag == Adesk::kFalse)
				rxGeo::intersPt(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, info.kFinPt1, info.kFinPt2, pt2);
			else if (flag == Adesk::kTrue)
				rxGeo::intersPt(off.m_IntWalDn.pt1, off.m_IntWalDn.pt2, info.kFinPt1, info.kFinPt2, pt2);
		}
		else if (dat.kExtFinExist && !dat.kIntFinExist) {
			rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2, info.kFinPt1, info.kFinPt2, pt1);
			if (flag == Adesk::kFalse)
				rxGeo::intersPt(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, info.kFinPt1, info.kFinPt2, pt2);
			else if (flag == Adesk::kTrue)
				rxGeo::intersPt(off.m_IntWalDn.pt1, off.m_IntWalDn.pt2, info.kFinPt1, info.kFinPt2, pt2);
		}
		else if (!dat.kExtFinExist && dat.kIntFinExist) {
			rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2, info.kFinPt1, info.kFinPt2, pt1);
			rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2, info.kFinPt1, info.kFinPt2, pt2);
		}
		else if (dat.kExtFinExist && dat.kIntFinExist) {
			rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2, info.kFinPt1, info.kFinPt2, pt1);
			rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2, info.kFinPt1, info.kFinPt2, pt2);
		}
	}
	else {
		if (!dat.kExtFinExist && !dat.kIntFinExist) {
			rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2, info.kWalPt1, info.kWalPt2, pt1);
			if (flag == Adesk::kFalse)
				rxGeo::intersPt(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, info.kWalPt1, info.kWalPt2, pt2);
			else if (flag == Adesk::kTrue)
				rxGeo::intersPt(off.m_IntWalDn.pt1, off.m_IntWalDn.pt2, info.kFinPt1, info.kFinPt2, pt2);
		}
		else if (dat.kExtFinExist && !dat.kIntFinExist) {
			rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2, info.kWalPt1, info.kWalPt2, pt1);
			if (flag == Adesk::kFalse)
				rxGeo::intersPt(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, info.kWalPt1, info.kWalPt2, pt2);
			else if (flag == Adesk::kTrue)
				rxGeo::intersPt(off.m_IntWalDn.pt1, off.m_IntWalDn.pt2, info.kFinPt1, info.kFinPt2, pt2);
		}
		else if (!dat.kExtFinExist && dat.kIntFinExist) {
			rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2, info.kWalPt1, info.kWalPt2, pt1);
			rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2, info.kWalPt1, info.kWalPt2, pt2);
		}
		else if (dat.kExtFinExist && dat.kIntFinExist) {
			rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2, info.kWalPt1, info.kWalPt2, pt1);
			rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2, info.kWalPt1, info.kWalPt2, pt2);
		}
	}
}

void
WallDrawRoutine(const kWallData dat, const WallOffsetPt off,
				AcDbObjectId& ExtFinId, AcDbObjectId& ExtWalUpId, AcDbObjectId& ExtWalDnId,
				AcDbObjectId& IntWalUpId, AcDbObjectId& IntWalDnId, AcDbObjectId& IntFinId)
{
	if (dat.kExtFinExist) 
		rxEntity::createLine(ExtFinId, 
			off.m_ExtFin.pt1, off.m_ExtFin.pt2, dat.kExtFinLayer);

	if (dat.kExtWalExist) {
		rxEntity::createLine(ExtWalUpId, 
			off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2, dat.kExtWalLayer);
		if (!dat.kIntWalExist)
			rxEntity::createLine(ExtWalDnId, 
				off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, dat.kExtWalLayer);
		else
			rxEntity::createLine(ExtWalDnId, 
				off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, dat.kMidWalLayer);
	}

	if (dat.kIntWalExist) {
		rxEntity::createLine(IntWalUpId, 
			off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, dat.kMidWalLayer);
		rxEntity::createLine(IntWalDnId, 
			off.m_IntWalDn.pt1, off.m_IntWalDn.pt2, dat.kIntWalLayer);
	}

	if (dat.kIntFinExist) 
		rxEntity::createLine(IntFinId, 
			off.m_IntFin.pt1, off.m_IntFin.pt2, dat.kIntFinLayer);
}