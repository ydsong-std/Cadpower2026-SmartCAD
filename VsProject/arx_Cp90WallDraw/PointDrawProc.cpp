//----------------------------------------------------------------
//
//  PointDrawProc.cpp
// 
//  Author		: Lim seok woo
//  Date		: 1998.9.21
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
#include "PointDrawProc.h"

//extern char *Check_Layer(char *); // blocked by lado
extern CWallDrawCFG* m_pWallDrawCFG;

void WallSettingDlgValue(Adesk::Int16& justify, JustifyStatus& justifyType, kWallData& dat);

void 
PointDrawProc(void)
{
	AcGePoint3d pt1, pt2, pt3;
	Adesk::Int16 pickCnt = 0;
	Adesk::Boolean bLoop = Adesk::kTrue;
	WallStatus wallType = kLineWall;
	rxCmdPrompt::Status stat;
	
	rxCmdPromptPoint keyDef(_T(""), _T("")); 
	rxCmdPromptPoint keyDef2(_T(""), _T("")); 
	keyDef.setAllowNone(TRUE);
	keyDef.setFlag(RSG_OTHER);
	
	// 벽체 좌표에 대한 리스트
	CObList* pPickList = new CObList;
	WallPickNode* pPick;
	POSITION pos;

	Adesk::Int16 justify;
	JustifyStatus justifyType;
	kWallData dat;
	
	WallSettingDlgValue(justify, justifyType, dat);

	firstBreak = Adesk::kFalse;
	secondBreak = Adesk::kFalse;

	// OSMODE : END + INT 
	setSysVar(_T("osmode"), 161); 

	while(bLoop) {
		switch(pickCnt) {
		case 0:
			keyDef.setKeyWords(_T("D J")); 
			//keyDef.setMessage(_T(">> Justify/<First point>"));
			keyDef.setMessage(_T("대화상자(D)/정렬(J)/<시작점>"));

			stat = keyDef.getPoint();
			switch(stat) {
			case rxCmdPrompt::kOk:
				pt1 = keyDef.value();
				pickCnt++;

				// Auto break process
				if (dat.kAutoBreak == Adesk::kTrue) {
					switch(IsWallPicked(pt1)) {
					case kNoBreakWallSelect:
						ads_printf(_T("\n<*ERROR*> 절단하려고 하는 벽체선을 정확히 선택하세요.")); 
						
						pickCnt--;
						continue;
					case kBreakArcWallSelect:
						ads_printf(_T("\n<*ERROR*> 원호 벽체는 추후 지원 예정입니다.")); 
						
						pickCnt--;
						continue;
					/*case kBreakFinishSelect:
						ads_printf("\n<*ERROR*> 마감선이 아닌 벽체선을 선택하세요.");
						
						pickCnt--;
						continue;*/
					case kBreakWallSelect:
						firstBreak = Adesk::kTrue;
						break;
					}					
				}
				break;
			case rxCmdPrompt::kNone:
			case rxCmdPrompt::kCancel:
				//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
				return;
			case rxCmdPrompt::kKeyWord:
				if (keyDef.isKeyWordPicked(_T("D"))) {
					CAcModuleResourceOverride thisResource;
					CWallDrawDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
					if (dlg.DoModal() == IDOK) {
						WallSettingDlgValue(justify, justifyType, dat);
						//JustifySetting(dat, justifyType, justify);
					}
					continue;
				}
				else if (keyDef.isKeyWordPicked(_T("J"))) {
					JustifyProc(dat, justifyType, justify);
					continue;
				}
				break;
			}
			break;
		case 1:
			keyDef.setKeyWords(_T("D A J")); 
			//keyDef.setMessage(_T(">> Arc/Justify/<Next point>"));				
			keyDef.setMessage(_T("대화상자(D)/호(A)/정렬(J)/<다음점>"));				
			keyDef.setBasePt(pt1);

			stat = keyDef.getPoint();
			switch(stat) {
			case rxCmdPrompt::kOk:
				pt2 = keyDef.value();
				pickCnt++;

				//
				// 직선 벽체의 좌표를 저장한다. (pickNode)
				//
				pPick = new WallPickNode;
				pPick->setMode(kLineWall);
				pPick->setPt1(pt1);
				pPick->setPt2(pt2);
				pPick->setJustify(justify);

				pPickList->AddTail(pPick);
				break;
			case rxCmdPrompt::kNone:
			case rxCmdPrompt::kCancel:
				if (pPickList)
					delete pPickList;
				//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
				return;
			case rxCmdPrompt::kKeyWord:
				if (keyDef.isKeyWordPicked(_T("D"))) {
					CAcModuleResourceOverride thisResource;
					CWallDrawDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
					if (dlg.DoModal() == IDOK) {
						WallSettingDlgValue(justify, justifyType, dat);
						//JustifySetting(dat, justifyType, justify);
					}
					continue;
				}
				else if (keyDef.isKeyWordPicked(_T("A"))) {
					// 원호 벽체의 두번째 점을 입력받는다.
					keyDef2.setKeyWords(_T(""));   
					//keyDef2.setMessage(_T(">> Second point"));
					keyDef2.setMessage(_T("두번째점"));  
					keyDef2.setBasePt(pt1);

					if (keyDef2.getPoint() != rxCmdPrompt::kOk) {
						if (pPickList)
							delete pPickList;
						//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
						return;
					}
					
					pt2 = keyDef2.value();

					// 원호 벽체의 세번째 점을 입력받는다.
					keyDef2.setKeyWords(_T(""));   
					//keyDef2.setMessage(_T(">> Third point"));
					keyDef2.setMessage(_T("세번째점"));  
					keyDef2.setBasePt(pt2);

					if (keyDef2.getPoint() != rxCmdPrompt::kOk) {
						if (pPickList)
							delete pPickList;
						//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
						return;
					}

					pt3 = keyDef2.value();

					//
					// 곡선 벽체의 좌표를 저장한다. (pickNode)
					//
					pPick = new WallPickNode;
					pPick->setMode(kArcWall);
					pPick->setPt1(pt1);
					pPick->setPt2(pt2);
					pPick->setPt3(pt3);
					pPick->setJustify(justify);

					pPickList->AddTail(pPick);

					pt2 = pt3;
					pickCnt++;					
				}
				else if (keyDef.isKeyWordPicked(_T("J"))) {  
					JustifyProc(dat, justifyType, justify);
					continue;
				}
				break;
			}
			break;
		case 2:
			// Auto break process
			if (dat.kAutoBreak == Adesk::kTrue) {
				switch(IsWallPicked(pt2)) {
				case kBreakArcWallSelect:
					ads_printf(_T("\n<*ERROR*> 원호 벽체는 추후 지원 예정입니다."));  
					
					RedrawWallRubberLine(ON);

					pPickList->RemoveTail();
					pickCnt--;
					continue;
				/*case kBreakFinishSelect:
					ads_printf("\n<*ERROR*> 마감선이 아닌 벽체선을 선택하세요.");

					RedrawWallRubberLine(ON);

					pPickList->RemoveTail();
					pickCnt--;
					continue;*/
				case kBreakWallSelect:
					/*if (IsWallExist(pPickList)) {
						ads_printf("\n<*ERROR*> 절단하려고 하는 벽체선을 정확히 선택하세요.");
						
						RedrawWallRubberLine(ON);

						pPickList->RemoveTail();
						pickCnt--;
						continue;
					}*/
					secondBreak = Adesk::kTrue;
					break;
				}
			}

			if (firstBreak == Adesk::kTrue && secondBreak == Adesk::kTrue) {
				// 벽체를 그려준다.
				RubberWallDraw(dat, pPickList, Adesk::kTrue, Adesk::kFalse, Adesk::kFalse,
					kOneAutoBreak);

				if (pPickList)
					delete pPickList;
				//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
				return;
			}

			keyDef.setKeyWords(_T("A J CA U"));  
			//keyDef.setMessage(_T(">> Arc/Justify/CAp/Undo/<Next point>"));
			keyDef.setMessage(_T("호(A)/정렬(J)/정리(CA)/취소(U)/<다음점>"));
			keyDef.setBasePt(pt2);

			stat = keyDef.getPoint();
			switch(stat) {
			case rxCmdPrompt::kOk:
				pt1 = pt2;
				pt2 = keyDef.value();
				pickCnt++;

				//
				// 직선 벽체의 좌표를 저장한다. (pickNode)
				//
				pPick = new WallPickNode;
				pPick->setMode(kLineWall);
				pPick->setPt1(pt1);
				pPick->setPt2(pt2);
				pPick->setJustify(justify);

				pPickList->AddTail(pPick);
				break;
			case rxCmdPrompt::kNone:
			case rxCmdPrompt::kCancel:
				// 벽체를 그려준다.
				RubberWallDraw(dat, pPickList, Adesk::kTrue, Adesk::kFalse, Adesk::kFalse);

				if (pPickList)
					delete pPickList;
				//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
				return;
			case rxCmdPrompt::kKeyWord:
				if (keyDef.isKeyWordPicked(_T("A"))) {
					// 원호 벽체의 첫번째 점을 입력받는다.
					pt1 = pt2;

					// 원호 벽체의 두번째 점을 입력받는다.
					keyDef2.setKeyWords(_T(""));  
					//keyDef2.setMessage(_T(">> Second point"));
					keyDef2.setMessage(_T("두번째점"));
					keyDef2.setBasePt(pt1);

					if (keyDef2.getPoint() != rxCmdPrompt::kOk) {
						if (pPickList)
							delete pPickList;
						//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
						return;
					}
					
					pt2 = keyDef2.value();

					// 원호 벽체의 세번째 점을 입력받는다.
					keyDef2.setKeyWords(_T(""));   
					//keyDef2.setMessage(_T(">> Third point"));
					keyDef2.setMessage(_T("세번째점"));
					keyDef2.setBasePt(pt2);

					if (keyDef2.getPoint() != rxCmdPrompt::kOk) {
						if (pPickList)
							delete pPickList;
						//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
						return;
					}

					pt3 = keyDef2.value();

					//
					// 곡선 벽체의 좌표를 저장한다. (pickNode)
					//
					pPick = new WallPickNode;
					pPick->setMode(kArcWall);
					pPick->setPt1(pt1);
					pPick->setPt2(pt2);
					pPick->setPt3(pt3);
					pPick->setJustify(justify);

					pPickList->AddTail(pPick);

					pt2 = pt3;
					pickCnt++;					
				}
				else if (keyDef.isKeyWordPicked(_T("J"))) {
					JustifyProc(dat, justifyType, justify);
					continue;
				}
				else if (keyDef.isKeyWordPicked(_T("CA"))) {
					RubberWallDraw(dat, pPickList, Adesk::kTrue, Adesk::kTrue, Adesk::kFalse);

					if (pPickList)
						delete pPickList;
					//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
					return;
				}
				else if (keyDef.isKeyWordPicked(_T("U"))) {
					pos = pPickList->FindIndex(pPickList->GetCount()-1);
					pPick = (WallPickNode*)pPickList->GetAt(pos);
					pt1 = pPick->getPt1();
					
					pPickList->RemoveTail();
					pickCnt--;
				}
				break;
			}
			break;
		default:
			// Auto break process
			if (dat.kAutoBreak == Adesk::kTrue) {
				switch(IsWallPicked(pt2)) {
				case kBreakArcWallSelect:
					ads_printf(_T("\n<*ERROR*> 원호 벽체는 추후 지원 예정입니다."));
					
					RedrawWallRubberLine(ON);

					pPickList->RemoveTail();
					pickCnt--;
					pt2 = pt1;

					// 벽체의 가상선을 그려준다.
					RubberWallDraw(dat, pPickList);
					continue;
				/*case kBreakFinishSelect:
					ads_printf("\n<*ERROR*>  마감선이 아닌 벽체선을 선택하세요.");

					RedrawWallRubberLine(ON);

					pPickList->RemoveTail();
					pickCnt--;
					pt2 = pt1;

					// 벽체의 가상선을 그려준다.
					RubberWallDraw(dat, pPickList);
					continue;*/
				case kBreakWallSelect:
					/*if (IsWallExist(pPickList)) {
						ads_printf("\n<*ERROR*> 절단하려고 하는 벽체선을 정확히 선택하세요.");
						
						RedrawWallRubberLine(ON);

						pPickList->RemoveTail();
						pickCnt--;
						pt2 = pt1;

						// 벽체의 가상선을 그려준다.
						RubberWallDraw(dat, pPickList);
						continue;
					}*/
					secondBreak = Adesk::kTrue;
					break;
				}				
			}

			if (firstBreak == Adesk::kTrue && secondBreak == Adesk::kTrue) {
				// 벽체를 그려준다.
				RubberWallDraw(dat, pPickList, Adesk::kTrue, Adesk::kFalse, Adesk::kFalse,
					kMoreAutoBreak);

				if (pPickList)
					delete pPickList;
				//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
				return;
			}

			keyDef.setKeyWords(_T("A J CA CL U"));  
			//keyDef.setMessage(_T(">> Arc/Justify/CAp/CLose/Undo/<Next point>"));
			keyDef.setMessage(_T("호(A)/정렬(J)/정리(CA)/닫기(CL)/취소(U)/<다음점>"));
			keyDef.setBasePt(pt2);

			stat = keyDef.getPoint();
			switch(stat) {
			case rxCmdPrompt::kOk:
				pt1 = pt2;
				pt2 = keyDef.value();
				pickCnt++;

				//
				// 직선 벽체의 좌표를 저장한다. (pickNode)
				//
				pPick = new WallPickNode;
				pPick->setMode(kLineWall);
				pPick->setPt1(pt1);
				pPick->setPt2(pt2);
				pPick->setJustify(justify);

				pPickList->AddTail(pPick);
				break;
			case rxCmdPrompt::kNone:
			case rxCmdPrompt::kCancel:
				// 벽체를 그려준다.
				RubberWallDraw(dat, pPickList, Adesk::kTrue, Adesk::kFalse, Adesk::kFalse);

				if (pPickList)
					delete pPickList;
				//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
				return;
			case rxCmdPrompt::kKeyWord:				
				if (keyDef.isKeyWordPicked(_T("A"))) {
					// 원호 벽체의 첫번째 점을 입력받는다.
					pt1 = pt2;

					// 원호 벽체의 두번째 점을 입력받는다.
					keyDef2.setKeyWords(_T(""));  
					keyDef2.setMessage(_T("두번째점"));
					keyDef2.setBasePt(pt1);

					if (keyDef2.getPoint() != rxCmdPrompt::kOk) {
						if (pPickList)
							delete pPickList;
						return;
					}
					
					pt2 = keyDef2.value();

					// 원호 벽체의 세번째 점을 입력받는다.
					keyDef2.setKeyWords(_T(""));  
					keyDef2.setMessage(_T("세번째점"));
					keyDef2.setBasePt(pt2);

					if (keyDef2.getPoint() != rxCmdPrompt::kOk) {
						if (pPickList)
							delete pPickList;
						//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
						return;
					}

					pt3 = keyDef2.value();

					//
					// 곡선 벽체의 좌표를 저장한다. (pickNode)
					//
					pPick = new WallPickNode;
					pPick->setMode(kArcWall);
					pPick->setPt1(pt1);
					pPick->setPt2(pt2);
					pPick->setPt3(pt3);
					pPick->setJustify(justify);

					pPickList->AddTail(pPick);

					pt2 = pt3;
					pickCnt++;					
				}
				else if (keyDef.isKeyWordPicked(_T("J"))) {
					JustifyProc(dat, justifyType, justify);
					continue;
				}
				else if (keyDef.isKeyWordPicked(_T("CA"))) {
					RubberWallDraw(dat, pPickList, Adesk::kTrue, Adesk::kTrue, Adesk::kFalse);

					if (pPickList)
						delete pPickList;
					//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
					return;
				}
				else if (keyDef.isKeyWordPicked(_T("CL"))) {
					RubberWallDraw(dat, pPickList, Adesk::kTrue, Adesk::kFalse, Adesk::kTrue);

					if (pPickList)
						delete pPickList;
					//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
					return;
				}
				else if (keyDef.isKeyWordPicked(_T("U"))) {
					pos = pPickList->FindIndex(pPickList->GetCount()-1);
					pPick = (WallPickNode*)pPickList->GetAt(pos);
					pt2 = pPick->getPt1();

					pPickList->RemoveTail();
					pickCnt--;
				}
				break;
			}
			break;
		}

		// 벽체의 가상선을 그려준다.
		RubberWallDraw(dat, pPickList);
	}

	if (pPickList)
		delete pPickList;
}

void
WallSettingDlgValue(Adesk::Int16& justify, JustifyStatus& justifyType, kWallData& dat)
{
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
}

void
JustifySetting(const kWallData dat, const JustifyStatus justifyType, Adesk::Int16& justify)
{
	switch(justifyType) {
	case kJustifyWallCenter:
		if (dat.kExtWalExist && !dat.kIntWalExist) 
			justify = (Adesk::Int16)(dat.kExtWalWidth / 2);
		else if (dat.kExtWalExist && dat.kIntWalExist) 
			justify = (Adesk::Int16)((dat.kExtWalWidth + dat.kMidWalWidth + dat.kIntWalWidth) / 2);
		break;
	case kJustifyWallTop:
		justify = 0;
		break;
	case kJustifyWallBottom:
		if (dat.kExtWalExist && !dat.kIntWalExist) 
			justify = dat.kExtWalWidth;
		else if (dat.kExtWalExist && dat.kIntWalExist)
			justify = (Adesk::Int16)(dat.kExtWalWidth + dat.kMidWalWidth + dat.kIntWalWidth);
		break;
	}
}

void
JustifyProc(const kWallData dat, JustifyStatus& justifyType, Adesk::Int16& justify)
{
	rxCmdPromptInt intDef(_T(">> Center/Bottom/User defined/<Top>"), _T("C B U T"), rxCmdPromptInt::kOther);    

	switch(justifyType) {
	case kJustifyWallCenter:
		intDef.setKeyWords(_T("T B U C"));  
		//intDef.setMessage(_T(">> Top/Bottom/User defined/<Center>"));
		intDef.setMessage(_T("윗벽체(T)/아래벽체(B)/사용자(U)/<중심>"));
		break;
	case kJustifyWallTop:
		intDef.setKeyWords(_T("C B U T"));  
		//intDef.setMessage(_T(">> Center/Bottom/User defined/<Top>"));
		intDef.setMessage(_T("중심(C)/아래벽체(B)/사용자(U)/<윗벽체>"));
		break;
	case kJustifyWallBottom:
		intDef.setKeyWords(_T("C T U B"));  
		//intDef.setMessage(_T(">> Center/Top/User defined/<Bottom>"));
		intDef.setMessage(_T("중심(C)/윗벽체(T)/사용자(U)/<아래벽체>"));
		break;
	case kJustifyUserDefined:
		intDef.setKeyWords(_T("C T B U")); 
		CString msg;
		//msg.Format(_T(">> Center/Top/Bottom/<User defined> <%d>"), justify);
		msg.Format(_T("중심(C)/윗벽체(T)/아래벽체(B)/<사용자> <%d>"), justify);
		intDef.setMessage(msg);
		break;
	}

	if (intDef.getInt() == rxCmdPrompt::kKeyWord) {
		if (intDef.isKeyWordPicked(_T("C"))) {
			justifyType = kJustifyWallCenter;		

			if (dat.kExtWalExist && !dat.kIntWalExist) 
				justify = (Adesk::Int16)(dat.kExtWalWidth / 2);
			else if (dat.kExtWalExist && dat.kIntWalExist) 
				justify = (Adesk::Int16)((dat.kExtWalWidth + dat.kMidWalWidth + dat.kIntWalWidth) / 2);

			m_pWallDrawCFG->setCenLocPos(0);
		}
		else if (intDef.isKeyWordPicked(_T("T"))) {
			justifyType = kJustifyWallTop;

			justify = 0;

			m_pWallDrawCFG->setCenLocPos(1);
		}
		else if (intDef.isKeyWordPicked(_T("B"))) {
			justifyType = kJustifyWallBottom;

			if (dat.kExtWalExist && !dat.kIntWalExist) 
				justify = (Adesk::Int16)dat.kExtWalWidth;
			else if (dat.kExtWalExist && dat.kIntWalExist)
				justify = (Adesk::Int16)(dat.kExtWalWidth + dat.kMidWalWidth + dat.kIntWalWidth);

			m_pWallDrawCFG->setCenLocPos(2);
		}
		else if (intDef.isKeyWordPicked(_T("U"))) {
			justifyType = kJustifyUserDefined;

			rxCmdPromptInt tmpDef(_T(""), _T(""), rxCmdPromptInt::kOther);  
			CString msg;
			//msg.Format(_T(">> Location <%d>"), justify);
			msg.Format(_T("위치 <%d>"), justify);
			tmpDef.setMessage(msg);

			if (tmpDef.getInt() == rxCmdPrompt::kOk) 
				justify = (Adesk::Int16)tmpDef.value();						

			m_pWallDrawCFG->setCenLocPos(3);			
		}
	}

	m_pWallDrawCFG->setCenLocValue(justify);
}

void
RubberWallDraw(const kWallData dat, const CObList* pPickList, 
			   const Adesk::Boolean bCreate, const Adesk::Boolean bCap, const Adesk::Boolean bClose,
			   const AutoBreakType nAutoBreak)
{
	int len = pPickList->GetCount();

	RedrawWallRubberLine(ON);

	if (len == 1) {
		OneRubberWallDraw(dat, pPickList, bCreate, bCap, nAutoBreak);	
	}
	else if (len > 1) {
		if (len == 2) {
			TwoRubberWallDraw(dat, pPickList, bCreate, bCap, bClose, nAutoBreak);
		}
		else {
			MoreRubberWallDraw(dat, pPickList, bCreate, bCap, bClose, nAutoBreak);
		}
	}
}

void
OneRubberWallDraw(const kWallData dat, const CObList* pPickList,
				  const Adesk::Boolean bCreate, const Adesk::Boolean bCap,
				  const AutoBreakType nAutoBreak)
{
	WallPickNode* pNode = (WallPickNode*)pPickList->GetHead();
	
	WallOffsetPt off;
	WallStatus stat = pNode->getMode();
	if (stat == kLineWall) {
		LineWallOffset(pNode->getPt1(), pNode->getPt2(), 
			dat, pNode->getJustify(), off);
		LineWallRubberDraw(dat, off, pPickList, bCreate, bCap, nAutoBreak);
	}
	else if (stat == kArcWall) {
		ArcWallOffset(pNode->getPt1(), pNode->getPt2(), pNode->getPt3(),
			dat, pNode->getJustify(), off);
		ArcWallRubberDraw(dat, off, pPickList, bCreate, bCap, nAutoBreak);
	}
}

void
TwoRubberWallDraw(const kWallData dat, const CObList* pPickList,
				  const Adesk::Boolean bCreate, const Adesk::Boolean bCap, const Adesk::Boolean bClose,
				  const AutoBreakType nAutoBreak)
{
	Acad::ErrorStatus es;
	WallPickNode *pNode1, *pNode2;
	POSITION pos;
	WallStatus stat1, stat2;
	WallOffsetPt off1, off2, newOff1, newOff2;
	WallIntersPt ipt;
	AcDbObjectId prevExtFinId, prevExtWalUpId, prevExtWalDnId;
	AcDbObjectId prevIntFinId, prevIntWalUpId, prevIntWalDnId;
	AcDbObjectId nextExtFinId, nextExtWalUpId, nextExtWalDnId;
	AcDbObjectId nextIntFinId, nextIntWalUpId, nextIntWalDnId;
	BreakWallInfo firstInfo, secondInfo;

	pos = pPickList->FindIndex(0);
	pNode1 = (WallPickNode*)pPickList->GetAt(pos);
	pos = pPickList->FindIndex(1);
	pNode2 = (WallPickNode*)pPickList->GetAt(pos);

	stat1 = pNode1->getMode();
	stat2 = pNode2->getMode();

	// 1. kLineWall && kLineWall
	if (stat1 == kLineWall && stat2 == kLineWall) {
		// 각 벽체의 옵셋 좌표를 계산한다.
		LineWallOffset(pNode1->getPt1(), pNode1->getPt2(),
			dat, pNode1->getJustify(), off1);
		LineWallOffset(pNode2->getPt1(), pNode2->getPt2(),
			dat, pNode2->getJustify(), off2);		

		// 옵셋 좌표에 대한 교차점을 계산한다.
		LineLineIntersect(dat, off1, off2, ipt);

		// Auto break routine
		if (dat.kAutoBreak == Adesk::kTrue && nAutoBreak == kMoreAutoBreak) {
			double ang;
			AcGePoint3d pt1, pt2;		
			
			// 첫번째 벽체의 정보를 얻어온다.
			ang = rxGeo::angle(pNode1->getPt1(), pNode1->getPt2());
			rxGeo::polar(pNode1->getPt1(), ang + rxGeo::kPi, dat.kExtWalWidth / 3, pt1);
			rxGeo::polar(pNode1->getPt1(), ang, dat.kExtWalWidth / 3, pt2);
			GetBreakWallInfo(pt1, pt2, firstInfo);

			// 두번째 벽체의 정보를 얻어온다.
			ang = rxGeo::angle(pNode2->getPt2(), pNode2->getPt1());
			rxGeo::polar(pNode2->getPt2(), ang + rxGeo::kPi, dat.kExtWalWidth / 3, pt1);
			rxGeo::polar(pNode2->getPt2(), ang, dat.kExtWalWidth / 3, pt2);
			GetBreakWallInfo(pt1, pt2, secondInfo);
		}

		if (dat.kExtFinExist) {
			if (bCreate == Adesk::kTrue) {
				rxEntity::createLine(prevExtFinId, off1.m_ExtFin.pt1, ipt.m_ExtFin, 
					dat.kExtFinLayer, dat.kExtFinColor);
				rxEntity::createLine(nextExtFinId, ipt.m_ExtFin, off2.m_ExtFin.pt2, 
					dat.kExtFinLayer, dat.kExtFinColor);

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_ExtFin.pt1 = off1.m_ExtFin.pt1;
				newOff1.m_ExtFin.pt2 = ipt.m_ExtFin;

				newOff2.m_ExtFin.pt1 = ipt.m_ExtFin;
				newOff2.m_ExtFin.pt2 = off2.m_ExtFin.pt2;
			}
			else if (bCreate == Adesk::kFalse) {
				rxUtils::grdrawLine(off1.m_ExtFin.pt1, ipt.m_ExtFin, FALSE);
				rxUtils::grdrawLine(ipt.m_ExtFin, off2.m_ExtFin.pt2, FALSE);
			}
		}

		if (dat.kExtWalExist) {
			if (bCreate == Adesk::kTrue) {
				rxEntity::createLine(prevExtWalUpId, off1.m_ExtWalUp.pt1, ipt.m_ExtWalUp, 
					dat.kExtWalLayer, dat.kExtWalColor);
				rxEntity::createLine(nextExtWalUpId, ipt.m_ExtWalUp, off2.m_ExtWalUp.pt2, 
					dat.kExtWalLayer, dat.kExtWalColor);

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_ExtWalUp.pt1 = off1.m_ExtWalUp.pt1;
				newOff1.m_ExtWalUp.pt2 = ipt.m_ExtWalUp;

				newOff2.m_ExtWalUp.pt1 = ipt.m_ExtWalUp;
				newOff2.m_ExtWalUp.pt2 = off2.m_ExtWalUp.pt2;

				// 1998.12.26 수정
				if (!dat.kIntWalExist) {
					rxEntity::createLine(prevExtWalDnId, off1.m_ExtWalDn.pt1, ipt.m_ExtWalDn, 
						dat.kExtWalLayer, dat.kExtWalColor);
					rxEntity::createLine(nextExtWalDnId, ipt.m_ExtWalDn, off2.m_ExtWalDn.pt2, 
						dat.kExtWalLayer, dat.kExtWalColor);
				}
				else {
					rxEntity::createLine(prevExtWalDnId, off1.m_ExtWalDn.pt1, ipt.m_ExtWalDn, 
						dat.kMidWalLayer, dat.kMidWalColor);
					rxEntity::createLine(nextExtWalDnId, ipt.m_ExtWalDn, off2.m_ExtWalDn.pt2, 
						dat.kMidWalLayer, dat.kMidWalColor);
				}

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_ExtWalDn.pt1 = off1.m_ExtWalDn.pt1;
				newOff1.m_ExtWalDn.pt2 = ipt.m_ExtWalDn;

				newOff2.m_ExtWalDn.pt1 = ipt.m_ExtWalDn;
				newOff2.m_ExtWalDn.pt2 = off2.m_ExtWalDn.pt2;
			}
			else if (bCreate == Adesk::kFalse) {
				rxUtils::grdrawLine(off1.m_ExtWalUp.pt1, ipt.m_ExtWalUp, FALSE);
				rxUtils::grdrawLine(ipt.m_ExtWalUp, off2.m_ExtWalUp.pt2, FALSE);
				rxUtils::grdrawLine(off1.m_ExtWalDn.pt1, ipt.m_ExtWalDn, FALSE);
				rxUtils::grdrawLine(ipt.m_ExtWalDn, off2.m_ExtWalDn.pt2, FALSE);
			}
		}
		
		if (dat.kIntWalExist) {
			if (bCreate == Adesk::kTrue) {
				// 1998.12.26 수정
				rxEntity::createLine(prevIntWalUpId, off1.m_IntWalUp.pt1, ipt.m_IntWalUp, 
					dat.kMidWalLayer, dat.kMidWalColor);
				rxEntity::createLine(nextIntWalUpId, ipt.m_IntWalUp, off2.m_IntWalUp.pt2, 
					dat.kMidWalLayer, dat.kMidWalColor);

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_IntWalUp.pt1 = off1.m_IntWalUp.pt1;
				newOff1.m_IntWalUp.pt2 = ipt.m_IntWalUp;

				newOff2.m_IntWalUp.pt1 = ipt.m_IntWalUp;
				newOff2.m_IntWalUp.pt2 = off2.m_IntWalUp.pt2;

				rxEntity::createLine(prevIntWalDnId, off1.m_IntWalDn.pt1, ipt.m_IntWalDn, 
					dat.kIntWalLayer, dat.kIntWalColor);
				rxEntity::createLine(nextIntWalDnId, ipt.m_IntWalDn, off2.m_IntWalDn.pt2, 
					dat.kIntWalLayer, dat.kIntWalColor);

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_IntWalDn.pt1 = off1.m_IntWalDn.pt1;
				newOff1.m_IntWalDn.pt2 = ipt.m_IntWalDn;

				newOff2.m_IntWalDn.pt1 = ipt.m_IntWalDn;
				newOff2.m_IntWalDn.pt2 = off2.m_IntWalDn.pt2;
			}
			else {
				rxUtils::grdrawLine(off1.m_IntWalUp.pt1, ipt.m_IntWalUp, FALSE);
				rxUtils::grdrawLine(ipt.m_IntWalUp, off2.m_IntWalUp.pt2, FALSE);
				rxUtils::grdrawLine(off1.m_IntWalDn.pt1, ipt.m_IntWalDn, FALSE);
				rxUtils::grdrawLine(ipt.m_IntWalDn, off2.m_IntWalDn.pt2, FALSE);
			}
		}
		
		if (dat.kIntFinExist) {
			if (bCreate == Adesk::kTrue) {
				rxEntity::createLine(prevIntFinId, off1.m_IntFin.pt1, ipt.m_IntFin, 
					dat.kIntFinLayer, dat.kIntFinColor);
				rxEntity::createLine(nextIntFinId, ipt.m_IntFin, off2.m_IntFin.pt2, 
					dat.kIntFinLayer, dat.kIntFinColor);

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_IntFin.pt1 = off1.m_IntFin.pt1;
				newOff1.m_IntFin.pt2 = ipt.m_IntFin;

				newOff2.m_IntFin.pt1 = ipt.m_IntFin;
				newOff2.m_IntFin.pt2 = off2.m_IntFin.pt2;
			}
			else if (bCreate == Adesk::kFalse) {
				rxUtils::grdrawLine(off1.m_IntFin.pt1, ipt.m_IntFin, FALSE);
				rxUtils::grdrawLine(ipt.m_IntFin, off2.m_IntFin.pt2, FALSE);
			}
		}

		// Cap process
		if (bCap == Adesk::kTrue) {	
			LineWallMoreCap(Adesk::kTrue, dat,
							prevExtFinId,
							prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
							prevIntFinId);
			LineWallMoreCap(Adesk::kFalse, dat,
							nextExtFinId,
							nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
							nextIntFinId);
		}

		// Close process
		if (bClose == Adesk::kTrue) 
			LineLineClose(dat, newOff1, newOff2,
						  pNode1, pNode2,
						  prevExtFinId,
						  prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
						  prevIntFinId,
						  nextExtFinId,
						  nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
						  nextIntFinId);

		// Auto break process
		if (dat.kAutoBreak && nAutoBreak == kMoreAutoBreak) {
			TCHAR option[2];  
			AcDbObjectId objId1, objId2, objId3;
			AcGePoint3d finFirstIpt1, finFirstIpt2, finSecondIpt1, finSecondIpt2;
			AcGePoint3d walFirstIpt1, walFirstIpt2, walFirstIpt3, walFirstIpt4;
			AcGePoint3d walSecondIpt1, walSecondIpt2, walSecondIpt3, walSecondIpt4;

			// 단일 벽체 처리
			if (dat.kExtWalExist && !dat.kIntWalExist) {
				// 벽체선들의 교차점을 계산한다.
				rxGeo::intersPt(prevExtWalUpId, firstInfo.kWalId, walFirstIpt1);
				rxGeo::intersPt(prevExtWalDnId, firstInfo.kWalId, walFirstIpt2);
				rxGeo::intersPt(nextExtWalUpId, secondInfo.kWalId, walSecondIpt1);
				rxGeo::intersPt(nextExtWalDnId, secondInfo.kWalId, walSecondIpt2);

				// 벽체선을 정리해 준다.
				es = rxEntity::modifyLine(prevExtWalUpId, walFirstIpt1, ipt.m_ExtWalUp);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
				es = rxEntity::modifyLine(prevExtWalDnId, walFirstIpt2, ipt.m_ExtWalDn);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
				es = rxEntity::modifyLine(nextExtWalUpId, walSecondIpt1, ipt.m_ExtWalUp);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
				es = rxEntity::modifyLine(nextExtWalDnId, walSecondIpt2, ipt.m_ExtWalDn);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}

				// 기준 벽체와 레이어가 같은 경우에만 절단한다.
				if (firstInfo.kWalExist == Adesk::kTrue) {
					if (IsSameLayer(firstInfo.kWalId, prevExtWalUpId)) {
						if (dat.kMessageOnOff == Adesk::kTrue) {
							_tcscpy(option, _T("Y"));  
							ads_getstring(0, _T("\n>> First Wall Break <Yes> ? [Y]es/[N]o : "), option);  
							if (_tcscmp(option, _T("")) == 0)   
								_tcscpy(option, _T("Y"));  

							if (_tcscmp(option, _T("Y")) == 0 || _tcscmp(option, _T("y")) == 0)  
								rxEntity::breakLine(firstInfo.kWalId, walFirstIpt1, walFirstIpt2, objId1, objId2);							
						}
						else {
							rxEntity::breakLine(firstInfo.kWalId, walFirstIpt1, walFirstIpt2, objId1, objId2);
						}
					}
				}

				if (secondInfo.kWalExist == Adesk::kTrue) {
					if (IsSameLayer(secondInfo.kWalId, nextExtWalUpId)) {
						if (dat.kMessageOnOff == Adesk::kTrue) {
							_tcscpy(option, _T("Y"));  
							ads_getstring(0, _T("\n>> Second Wall Break <Yes> ? [Y]es/[N]o : "), option);  
							if (_tcscmp(option, _T("")) == 0)   
								_tcscpy(option, _T("Y"));  

							if (_tcscmp(option, _T("Y")) == 0 || _tcscmp(option, _T("y")) == 0)  
								rxEntity::breakLine(secondInfo.kWalId, walSecondIpt1, walSecondIpt2, objId1, objId2);
						}
						else {
							rxEntity::breakLine(secondInfo.kWalId, walSecondIpt1, walSecondIpt2, objId1, objId2);
						}
					}
				}

				// 마감선들의 교차점을 계산한다.
				if (firstInfo.kFinExist) {
					if (!dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_ExtWalDn.pt1, off1.m_ExtWalDn.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
					}
					else if (dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtFin.pt1, off1.m_ExtFin.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_ExtWalDn.pt1, off1.m_ExtWalDn.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
					}
					else if (!dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_IntFin.pt1, off1.m_IntFin.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
					}
					else if (dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtFin.pt1, off1.m_ExtFin.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_IntFin.pt1, off1.m_IntFin.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
					}
				}
				else {
					if (!dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_ExtWalDn.pt1, off1.m_ExtWalDn.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
					}
					else if (dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtFin.pt1, off1.m_ExtFin.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_ExtWalDn.pt1, off1.m_ExtWalDn.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
					}
					else if (!dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_IntFin.pt1, off1.m_IntFin.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
					}
					else if (dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtFin.pt1, off1.m_ExtFin.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_IntFin.pt1, off1.m_IntFin.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
					}
				}

				if (secondInfo.kFinExist) {
					if (!dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_ExtWalDn.pt1, off2.m_ExtWalDn.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
					}
					else if (dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtFin.pt1, off2.m_ExtFin.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_ExtWalDn.pt1, off2.m_ExtWalDn.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
					}
					else if (!dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_IntFin.pt1, off2.m_IntFin.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
					}
					else if (dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtFin.pt1, off2.m_ExtFin.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_IntFin.pt1, off2.m_IntFin.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
					}
				}
				else {
					if (!dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_ExtWalDn.pt1, off2.m_ExtWalDn.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
					}
					else if (dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtFin.pt1, off2.m_ExtFin.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_ExtWalDn.pt1, off2.m_ExtWalDn.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
					}
					else if (!dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_IntFin.pt1, off2.m_IntFin.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
					}
					else if (dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtFin.pt1, off2.m_ExtFin.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_IntFin.pt1, off2.m_IntFin.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
					}
				}

				// 마감선을 정리해 준다.
				if (dat.kExtFinExist) {
					es = rxEntity::modifyLine(prevExtFinId, finFirstIpt1, ipt.m_ExtFin);
					if (es != Acad::eOk) {
						AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
						return;
					}
					es = rxEntity::modifyLine(nextExtFinId, finSecondIpt1, ipt.m_ExtFin);
					if (es != Acad::eOk) {
						AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
						return;
					}
				} 
				if (dat.kIntFinExist) {
					es = rxEntity::modifyLine(prevIntFinId, finFirstIpt2, ipt.m_IntFin);
					if (es != Acad::eOk) {
						AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
						return;
					}
					es = rxEntity::modifyLine(nextIntFinId, finSecondIpt2, ipt.m_IntFin);
					if (es != Acad::eOk) {
						AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
						return;
					}
				}
				
				if (firstInfo.kFinExist)
					rxEntity::breakLine(firstInfo.kFinId, finFirstIpt1, finFirstIpt2, objId1, objId2);
				if (secondInfo.kFinExist)
					rxEntity::breakLine(secondInfo.kFinId, finSecondIpt1, finSecondIpt2, objId1, objId2);
			}
			// 이중 벽체 처리
			else if (dat.kExtWalExist && dat.kIntWalExist) {
				// 벽체선들의 교차점을 계산한다.
				rxGeo::intersPt(prevExtWalUpId, firstInfo.kWalId, walFirstIpt1);
				rxGeo::intersPt(prevExtWalDnId, firstInfo.kWalId, walFirstIpt2);
				rxGeo::intersPt(prevIntWalUpId, firstInfo.kWalId, walFirstIpt3);
				rxGeo::intersPt(prevIntWalDnId, firstInfo.kWalId, walFirstIpt4);
				rxGeo::intersPt(nextExtWalUpId, secondInfo.kWalId, walSecondIpt1);
				rxGeo::intersPt(nextExtWalDnId, secondInfo.kWalId, walSecondIpt2);
				rxGeo::intersPt(nextIntWalUpId, secondInfo.kWalId, walSecondIpt3);
				rxGeo::intersPt(nextIntWalDnId, secondInfo.kWalId, walSecondIpt4);

				// 벽체선을 정리해 준다.
				es = rxEntity::modifyLine(prevExtWalUpId, walFirstIpt1, ipt.m_ExtWalUp);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
				es = rxEntity::modifyLine(prevExtWalDnId, walFirstIpt2, ipt.m_ExtWalDn);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
				es = rxEntity::modifyLine(prevIntWalUpId, walFirstIpt3, ipt.m_IntWalUp);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
				es = rxEntity::modifyLine(prevIntWalDnId, walFirstIpt4, ipt.m_IntWalDn);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
				es = rxEntity::modifyLine(nextExtWalUpId, walSecondIpt1, ipt.m_ExtWalUp);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
				es = rxEntity::modifyLine(nextExtWalDnId, walSecondIpt2, ipt.m_ExtWalDn);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
				es = rxEntity::modifyLine(nextIntWalUpId, walSecondIpt3, ipt.m_IntWalUp);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
				es = rxEntity::modifyLine(nextIntWalDnId, walSecondIpt4, ipt.m_IntWalDn);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}

				// 기준벽체와 레이어가 같은 경우에만 절단한다.
				if (firstInfo.kWalExist == Adesk::kTrue) {
					if (IsSameLayer(firstInfo.kWalId, prevExtWalUpId)) {
						if (dat.kMessageOnOff == Adesk::kTrue) {
							_tcscpy(option, _T("Y"));  
							ads_getstring(0, _T("\n>> First Wall Break <Yes> ? [Y]es/[N]o : "), option);  
							if (_tcscmp(option, _T("")) == 0)   
								_tcscpy(option, _T("Y"));  

							if (_tcscmp(option, _T("Y")) == 0 || _tcscmp(option, _T("y")) == 0) {  
								rxEntity::breakLine(firstInfo.kWalId, 
									walFirstIpt1, walFirstIpt2, walFirstIpt3, walFirstIpt4, objId1, objId2, objId3);
								rxSymTbl::changeLayer(objId2, (LPCTSTR)dat.kMidWalLayer);
							}
						}
						else {
							rxEntity::breakLine(firstInfo.kWalId, 
								walFirstIpt1, walFirstIpt2, walFirstIpt3, walFirstIpt4, objId1, objId2, objId3);
							rxSymTbl::changeLayer(objId2, (LPCTSTR)dat.kMidWalLayer);
						}
					}
				}

				if (secondInfo.kWalExist == Adesk::kTrue) {
					if (IsSameLayer(secondInfo.kWalId, nextExtWalUpId)) {
						if (dat.kMessageOnOff == Adesk::kTrue) {
							_tcscpy(option, _T("Y"));  
							ads_getstring(0, _T("\n>> Second Wall Break <Yes> ? [Y]es/[N]o : "), option);  
							if (_tcscmp(option, _T("")) == 0)   
								_tcscpy(option, _T("Y"));  

							if (_tcscmp(option, _T("Y")) == 0 || _tcscmp(option, _T("y")) == 0) {  
								rxEntity::breakLine(secondInfo.kWalId, 
									walSecondIpt1, walSecondIpt2, walSecondIpt3, walSecondIpt4, objId1, objId2, objId3);
								rxSymTbl::changeLayer(objId2, (LPCTSTR)dat.kMidWalLayer);
							}
						}
						else {
							rxEntity::breakLine(secondInfo.kWalId, 
								walSecondIpt1, walSecondIpt2, walSecondIpt3, walSecondIpt4, objId1, objId2, objId3);
							rxSymTbl::changeLayer(objId2, (LPCTSTR)dat.kMidWalLayer);
						}
					}
				}

				// 마감선들의 교차점을 계산한다.
				if (firstInfo.kFinExist) {
					if (!dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_IntWalDn.pt1, off1.m_IntWalDn.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
					}
					else if (dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtFin.pt1, off1.m_ExtFin.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_IntWalDn.pt1, off1.m_IntWalDn.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
					}
					else if (!dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_IntFin.pt1, off1.m_IntFin.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
					}
					else if (dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtFin.pt1, off1.m_ExtFin.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_IntFin.pt1, off1.m_IntFin.pt2,
							firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
					}
				}
				else {
					if (!dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_IntWalDn.pt1, off1.m_IntWalDn.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
					}
					else if (dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtFin.pt1, off1.m_ExtFin.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_IntWalDn.pt1, off1.m_IntWalDn.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
					}
					else if (!dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_IntFin.pt1, off1.m_IntFin.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
					}
					else if (dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off1.m_ExtFin.pt1, off1.m_ExtFin.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
						rxGeo::intersPt(off1.m_IntFin.pt1, off1.m_IntFin.pt2,
							firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
					}
				}

				if (secondInfo.kFinExist) {
					if (!dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_IntWalDn.pt1, off2.m_IntWalDn.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
					}
					else if (dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtFin.pt1, off2.m_ExtFin.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_IntWalDn.pt1, off2.m_IntWalDn.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
					}
					else if (!dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_IntFin.pt1, off2.m_IntFin.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
					}
					else if (dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtFin.pt1, off2.m_ExtFin.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_IntFin.pt1, off2.m_IntFin.pt2,
							secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
					}
				}
				else {
					if (!dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_IntWalDn.pt1, off2.m_IntWalDn.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
					}
					else if (dat.kExtFinExist && !dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtFin.pt1, off2.m_ExtFin.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_IntWalDn.pt1, off2.m_IntWalDn.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
					}
					else if (!dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_IntFin.pt1, off2.m_IntFin.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
					}
					else if (dat.kExtFinExist && dat.kIntFinExist) {
						rxGeo::intersPt(off2.m_ExtFin.pt1, off2.m_ExtFin.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
						rxGeo::intersPt(off2.m_IntFin.pt1, off2.m_IntFin.pt2,
							secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
					}
				}

				// 마감선을 정리해 준다.
				if (dat.kExtFinExist) {
					es = rxEntity::modifyLine(prevExtFinId, finFirstIpt1, ipt.m_ExtFin);
					if (es != Acad::eOk) {
						AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
						return;
					}
					es = rxEntity::modifyLine(nextExtFinId, finSecondIpt1, ipt.m_ExtFin);
					if (es != Acad::eOk) {
						AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
						return;
					}
				}
				if (dat.kIntFinExist) {
					es = rxEntity::modifyLine(prevIntFinId, finFirstIpt2, ipt.m_IntFin);
					if (es != Acad::eOk) {
						AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
						return;
					}
					es = rxEntity::modifyLine(nextIntFinId, finSecondIpt2, ipt.m_IntFin);
					if (es != Acad::eOk) {
						AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
						return;
					}
				}

				if (firstInfo.kFinExist)
					rxEntity::breakLine(firstInfo.kFinId, finFirstIpt1, finFirstIpt2, objId1, objId2);
				if (secondInfo.kFinExist)
					rxEntity::breakLine(secondInfo.kFinId, finSecondIpt1, finSecondIpt2, objId1, objId2);				
			}
		}
	}
	// 2. kLineWall && kArcWall
	else if (stat1 == kLineWall && stat2 == kArcWall) {
		// 각 벽체의 옵셋 좌표를 계산한다.
		LineWallOffset(pNode1->getPt1(), pNode1->getPt2(),
			dat, pNode1->getJustify(), off1);
		ArcWallOffset(pNode2->getPt1(), pNode2->getPt2(), pNode2->getPt3(),
			dat, pNode2->getJustify(), off2);

		// 옵셋 좌표에 대한 교차점을 계산한다.
		LineArcIntersect(dat, off1, off2, ipt);

		if (dat.kExtFinExist) {
			if (bCreate == Adesk::kTrue) {
				rxEntity::createLine(prevExtFinId, off1.m_ExtFin.pt1, ipt.m_ExtFin, 
					dat.kExtFinLayer, dat.kExtFinColor);
				rxEntity::createArc(nextExtFinId, ipt.m_ExtFin, off2.m_ExtFin.pt2, off2.m_ExtFin.pt3, 
					dat.kExtFinLayer, dat.kExtFinColor);
				
				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_ExtFin.pt1 = off1.m_ExtFin.pt1;
				newOff1.m_ExtFin.pt2 = ipt.m_ExtFin;

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff2.m_ExtFin.pt1 = ipt.m_ExtFin;
				newOff2.m_ExtFin.pt2 = off2.m_ExtFin.pt2;
				newOff2.m_ExtFin.pt3 = off2.m_ExtFin.pt3;
			}
			else {
				rxUtils::grdrawLine(off1.m_ExtFin.pt1, ipt.m_ExtFin, FALSE);
				rxUtils::grdrawArc(ipt.m_ExtFin, off2.m_ExtFin.pt2, off2.m_ExtFin.pt3, FALSE);
			}
		}

		if (dat.kExtWalExist) {
			if (bCreate == Adesk::kTrue) {
				rxEntity::createLine(prevExtWalUpId, off1.m_ExtWalUp.pt1, ipt.m_ExtWalUp, 
					dat.kExtWalLayer, dat.kExtWalColor);
				rxEntity::createArc(nextExtWalUpId, ipt.m_ExtWalUp, off2.m_ExtWalUp.pt2, off2.m_ExtWalUp.pt3, 
					dat.kExtWalLayer, dat.kExtWalColor);

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_ExtWalUp.pt1 = off1.m_ExtWalUp.pt1;
				newOff1.m_ExtWalUp.pt2 = ipt.m_ExtWalUp;

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff2.m_ExtWalUp.pt1 = ipt.m_ExtWalUp;
				newOff2.m_ExtWalUp.pt2 = off2.m_ExtWalUp.pt2;
				newOff2.m_ExtWalUp.pt3 = off2.m_ExtWalUp.pt3;

				// 1998.12.26 수정
				if (!dat.kIntWalExist) {
					rxEntity::createLine(prevExtWalDnId, off1.m_ExtWalDn.pt1, ipt.m_ExtWalDn, 
						dat.kExtWalLayer, dat.kExtWalColor);
					rxEntity::createArc(nextExtWalDnId, ipt.m_ExtWalDn, off2.m_ExtWalDn.pt2, off2.m_ExtWalDn.pt3, 
						dat.kExtWalLayer, dat.kExtWalColor);
				}
				else {
					rxEntity::createLine(prevExtWalDnId, off1.m_ExtWalDn.pt1, ipt.m_ExtWalDn, 
						dat.kMidWalLayer, dat.kMidWalColor);
					rxEntity::createArc(nextExtWalDnId, ipt.m_ExtWalDn, off2.m_ExtWalDn.pt2, off2.m_ExtWalDn.pt3, 
						dat.kMidWalLayer, dat.kMidWalColor);
				}

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_ExtWalDn.pt1 = off1.m_ExtWalDn.pt1;
				newOff1.m_ExtWalDn.pt2 = ipt.m_ExtWalDn;

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff2.m_ExtWalDn.pt1 = ipt.m_ExtWalDn;
				newOff2.m_ExtWalDn.pt2 = off2.m_ExtWalDn.pt2;
				newOff2.m_ExtWalDn.pt3 = off2.m_ExtWalDn.pt3;
			}
			else {
				rxUtils::grdrawLine(off1.m_ExtWalUp.pt1, ipt.m_ExtWalUp, FALSE);
				rxUtils::grdrawArc(ipt.m_ExtWalUp, off2.m_ExtWalUp.pt2, off2.m_ExtWalUp.pt3, FALSE);			
				rxUtils::grdrawLine(off1.m_ExtWalDn.pt1, ipt.m_ExtWalDn, FALSE);
				rxUtils::grdrawArc(ipt.m_ExtWalDn, off2.m_ExtWalDn.pt2, off2.m_ExtWalDn.pt3, FALSE);			
			}
		}

		if (dat.kIntWalExist) {
			if (bCreate == Adesk::kTrue) {
				// 1998.12.26 수정
				rxEntity::createLine(prevIntWalUpId, off1.m_IntWalUp.pt1, ipt.m_IntWalUp, 
					dat.kMidWalLayer, dat.kMidWalColor);
				rxEntity::createArc(nextIntWalUpId, ipt.m_IntWalUp, off2.m_IntWalUp.pt2, off2.m_IntWalUp.pt3, 
					dat.kMidWalLayer, dat.kMidWalColor);

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_IntWalUp.pt1 = off1.m_IntWalUp.pt1;
				newOff1.m_IntWalUp.pt2 = ipt.m_IntWalUp;

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff2.m_IntWalUp.pt1 = ipt.m_IntWalUp;
				newOff2.m_IntWalUp.pt2 = off2.m_IntWalUp.pt2;
				newOff2.m_IntWalUp.pt3 = off2.m_IntWalUp.pt3;

				rxEntity::createLine(prevIntWalDnId, off1.m_IntWalDn.pt1, ipt.m_IntWalDn, 
					dat.kIntWalLayer, dat.kIntWalColor);
				rxEntity::createArc(nextIntWalDnId, ipt.m_IntWalDn, off2.m_IntWalDn.pt2, off2.m_IntWalDn.pt3, 
					dat.kIntWalLayer, dat.kIntWalColor);

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_IntWalDn.pt1 = off1.m_IntWalDn.pt1;
				newOff1.m_IntWalDn.pt2 = ipt.m_IntWalDn;

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff2.m_IntWalDn.pt1 = ipt.m_IntWalDn;
				newOff2.m_IntWalDn.pt2 = off2.m_IntWalDn.pt2;
				newOff2.m_IntWalDn.pt3 = off2.m_IntWalDn.pt3;
			}
			else if (bCreate == Adesk::kFalse) {
				rxUtils::grdrawLine(off1.m_IntWalUp.pt1, ipt.m_IntWalUp, FALSE);
				rxUtils::grdrawArc(ipt.m_IntWalUp, off2.m_IntWalUp.pt2, off2.m_IntWalUp.pt3, FALSE);			
				rxUtils::grdrawLine(off1.m_IntWalDn.pt1, ipt.m_IntWalDn, FALSE);
				rxUtils::grdrawArc(ipt.m_IntWalDn, off2.m_IntWalDn.pt2, off2.m_IntWalDn.pt3, FALSE);
			}
		}

		if (dat.kIntFinExist) {
			if (bCreate == Adesk::kTrue) {
				rxEntity::createLine(prevIntFinId, off1.m_IntFin.pt1, ipt.m_IntFin, 
					dat.kIntFinLayer, dat.kIntFinColor);
				rxEntity::createArc(nextIntFinId, ipt.m_IntFin, off2.m_IntFin.pt2, off2.m_IntFin.pt3, 
					dat.kIntFinLayer, dat.kIntFinColor);

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_IntFin.pt1 = off1.m_IntFin.pt1;
				newOff1.m_IntFin.pt2 = ipt.m_IntFin;

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff2.m_IntFin.pt1 = ipt.m_IntFin;
				newOff2.m_IntFin.pt2 = off2.m_IntFin.pt2;
				newOff2.m_IntFin.pt3 = off2.m_IntFin.pt3;
			}
			else if (bCreate == Adesk::kFalse) {
				rxUtils::grdrawLine(off1.m_IntFin.pt1, ipt.m_IntFin, FALSE);
				rxUtils::grdrawArc(ipt.m_IntFin, off2.m_IntFin.pt2, off2.m_IntFin.pt3, FALSE);
			}
		}

		// Cap process
		if (bCap == Adesk::kTrue) {
			LineWallMoreCap(Adesk::kTrue, dat,
							prevExtFinId,
							prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
							prevIntFinId);
			ArcWallMoreCap(Adesk::kFalse, dat, newOff2,
						   nextExtFinId,
						   nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
						   nextIntFinId);
		}

		// Close process
		if (bClose == Adesk::kTrue)
			LineArcClose(dat, newOff1, newOff2,
						 pNode1, pNode2,
						 prevExtFinId,
						 prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
						 prevIntFinId,
						 nextExtFinId,
						 nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
						 nextIntFinId);			
	}
	// 3. kArcWall && kLineWall
	else if (stat1 == kArcWall && stat2 == kLineWall) {
		// 각 벽체의 옵셋 좌표를 계산한다.
		ArcWallOffset(pNode1->getPt1(), pNode1->getPt2(), pNode1->getPt3(),
			dat, pNode1->getJustify(), off1);
		LineWallOffset(pNode2->getPt1(), pNode2->getPt2(), 
			dat, pNode2->getJustify(), off2);

		// 옵셋 좌표에 대한 교차점을 계산한다.
		ArcLineIntersect(dat, off1, off2, ipt);

		if (dat.kExtFinExist) {
			if (bCreate == Adesk::kTrue) {
				rxEntity::createArc(prevExtFinId, off1.m_ExtFin.pt1, off1.m_ExtFin.pt2, ipt.m_ExtFin,
					dat.kExtFinLayer, dat.kExtFinColor);
				rxEntity::createLine(nextExtFinId, ipt.m_ExtFin, off2.m_ExtFin.pt2,
					dat.kExtFinLayer, dat.kExtFinColor);				

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_ExtFin.pt1 = off1.m_ExtFin.pt1;
				newOff1.m_ExtFin.pt2 = off1.m_ExtFin.pt2;
				newOff1.m_ExtFin.pt3 = ipt.m_ExtFin;

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff2.m_ExtFin.pt1 = ipt.m_ExtFin;
				newOff2.m_ExtFin.pt2 = off2.m_ExtFin.pt2;
			}
			else if (bCreate == Adesk::kFalse) {
				rxUtils::grdrawArc(off1.m_ExtFin.pt1, off1.m_ExtFin.pt2, ipt.m_ExtFin, FALSE);
				rxUtils::grdrawLine(ipt.m_ExtFin, off2.m_ExtFin.pt2, FALSE);
			}
		}
		
		if (dat.kExtWalExist) {
			if (bCreate == Adesk::kTrue) {
				rxEntity::createArc(prevExtWalUpId, off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2, ipt.m_ExtWalUp,
					dat.kExtWalLayer, dat.kExtWalColor);
				rxEntity::createLine(nextExtWalUpId, ipt.m_ExtWalUp, off2.m_ExtWalUp.pt2,
					dat.kExtWalLayer, dat.kExtWalColor);

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_ExtWalUp.pt1 = off1.m_ExtWalUp.pt1;
				newOff1.m_ExtWalUp.pt2 = off1.m_ExtWalUp.pt2;
				newOff1.m_ExtWalUp.pt3 = ipt.m_ExtWalUp;

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff2.m_ExtWalUp.pt1 = ipt.m_ExtWalUp;
				newOff2.m_ExtWalUp.pt2 = off2.m_ExtWalUp.pt2;

				// 1998.12.26 수정
				if (!dat.kIntWalExist) {
					rxEntity::createArc(prevExtWalDnId, off1.m_ExtWalDn.pt1, off1.m_ExtWalDn.pt2, ipt.m_ExtWalDn,
						dat.kExtWalLayer, dat.kExtWalColor);
					rxEntity::createLine(nextExtWalDnId, ipt.m_ExtWalDn, off2.m_ExtWalDn.pt2,
						dat.kExtWalLayer, dat.kExtWalColor);
				}
				else {
					rxEntity::createArc(prevExtWalDnId, off1.m_ExtWalDn.pt1, off1.m_ExtWalDn.pt2, ipt.m_ExtWalDn,
						dat.kMidWalLayer, dat.kMidWalColor);
					rxEntity::createLine(nextExtWalDnId, ipt.m_ExtWalDn, off2.m_ExtWalDn.pt2,
						dat.kMidWalLayer, dat.kMidWalColor);
				}

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_ExtWalDn.pt1 = off1.m_ExtWalDn.pt1;
				newOff1.m_ExtWalDn.pt2 = off1.m_ExtWalDn.pt2;
				newOff1.m_ExtWalDn.pt3 = ipt.m_ExtWalDn;

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff2.m_ExtWalDn.pt1 = ipt.m_ExtWalDn;
				newOff2.m_ExtWalDn.pt2 = off2.m_ExtWalDn.pt2;
			}
			else if (bCreate == Adesk::kFalse) {
				rxUtils::grdrawArc(off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2, ipt.m_ExtWalUp, FALSE);
				rxUtils::grdrawLine(ipt.m_ExtWalUp, off2.m_ExtWalUp.pt2, FALSE);			
				rxUtils::grdrawArc(off1.m_ExtWalDn.pt1, off1.m_ExtWalDn.pt2, ipt.m_ExtWalDn, FALSE);
				rxUtils::grdrawLine(ipt.m_ExtWalDn, off2.m_ExtWalDn.pt2, FALSE);			
			}
		}

		if (dat.kIntWalExist) {
			if (bCreate == Adesk::kTrue) {
				// 1998.12.26 수정
				rxEntity::createArc(prevIntWalUpId, off1.m_IntWalUp.pt1, off1.m_IntWalUp.pt2, ipt.m_IntWalUp,
					dat.kMidWalLayer, dat.kMidWalColor);
				rxEntity::createLine(nextIntWalUpId, ipt.m_IntWalUp, off2.m_IntWalUp.pt2,
					dat.kMidWalLayer, dat.kMidWalColor);

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_IntWalUp.pt1 = off1.m_IntWalUp.pt1;
				newOff1.m_IntWalUp.pt2 = off1.m_IntWalUp.pt2;
				newOff1.m_IntWalUp.pt3 = ipt.m_IntWalUp;

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff2.m_IntWalUp.pt1 = ipt.m_IntWalUp;
				newOff2.m_IntWalUp.pt2 = off2.m_IntWalUp.pt2;

				rxEntity::createArc(prevIntWalDnId, off1.m_IntWalDn.pt1, off1.m_IntWalDn.pt2, ipt.m_IntWalDn,
					dat.kIntWalLayer, dat.kIntWalColor);
				rxEntity::createLine(nextIntWalDnId, ipt.m_IntWalDn, off2.m_IntWalDn.pt2,
					dat.kIntWalLayer, dat.kIntWalColor);

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_IntWalDn.pt1 = off1.m_IntWalDn.pt1;
				newOff1.m_IntWalDn.pt2 = off1.m_IntWalDn.pt2;
				newOff1.m_IntWalDn.pt3 = ipt.m_IntWalDn;

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff2.m_IntWalDn.pt1 = ipt.m_IntWalDn;
				newOff2.m_IntWalDn.pt2 = off2.m_IntWalDn.pt2;
			}
			else if (bCreate == Adesk::kFalse) {
				rxUtils::grdrawArc(off1.m_IntWalUp.pt1, off1.m_IntWalUp.pt2, ipt.m_IntWalUp, FALSE);
				rxUtils::grdrawLine(ipt.m_IntWalUp, off2.m_IntWalUp.pt2, FALSE);			
				rxUtils::grdrawArc(off1.m_IntWalDn.pt1, off1.m_IntWalDn.pt2, ipt.m_IntWalDn, FALSE);
				rxUtils::grdrawLine(ipt.m_IntWalDn, off2.m_IntWalDn.pt2, FALSE);
			}
		}

		if (dat.kIntFinExist) {
			if (bCreate == Adesk::kTrue) {
				rxEntity::createArc(prevIntFinId, off1.m_IntFin.pt1, off1.m_IntFin.pt2, ipt.m_IntFin,
					dat.kIntFinLayer, dat.kIntFinColor);
				rxEntity::createLine(nextIntFinId, ipt.m_IntFin, off2.m_IntFin.pt2,
					dat.kIntFinLayer, dat.kIntFinColor);

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_IntFin.pt1 = off1.m_IntFin.pt1;
				newOff1.m_IntFin.pt2 = off1.m_IntFin.pt2;
				newOff1.m_IntFin.pt3 = ipt.m_IntFin;

				// 직선의 새로운 옵셋 좌표를 지정한다.
				newOff2.m_IntFin.pt1 = ipt.m_IntFin;
				newOff2.m_IntFin.pt2 = off2.m_IntFin.pt2;
			}
			else if (bCreate == Adesk::kFalse) {
				rxUtils::grdrawArc(off1.m_IntFin.pt1, off1.m_IntFin.pt2, ipt.m_IntFin, FALSE);
				rxUtils::grdrawLine(ipt.m_IntFin, off2.m_IntFin.pt2, FALSE);
			}
		}

		// Cap process
		if (bCap == Adesk::kTrue) {
			ArcWallMoreCap(Adesk::kTrue, dat, newOff1,
						   prevExtFinId,
						   prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
						   prevIntFinId);
			LineWallMoreCap(Adesk::kFalse, dat,
							nextExtFinId,
							nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
							nextIntFinId);
		}

		// Close process
		if (bClose == Adesk::kTrue) 		
			ArcLineClose(dat, newOff1, newOff2,
						 pNode1, pNode2,
						 prevExtFinId,
						 prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
						 prevIntFinId,
						 nextExtFinId,
						 nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
						 nextIntFinId);			
	}
	// 4. kArcWall && kArcWall
	else if (stat1 == kArcWall && stat2 == kArcWall) {
		// 각 벽체의 옵셋 좌표를 계산한다.
		ArcWallOffset(pNode1->getPt1(), pNode1->getPt2(), pNode1->getPt3(),
			dat, pNode1->getJustify(), off1);
		ArcWallOffset(pNode2->getPt1(), pNode2->getPt2(), pNode2->getPt3(),
			dat, pNode2->getJustify(), off2);

		// 옵셋 좌표에 대한 교차점을 계산한다.
		ArcArcInfo info;
		ArcArcIntersect(dat, off1, off2, ipt, info);

		AcGeCircArc3d arc1, arc2;
		AcGePoint3d ipt1, ipt2;

		if (dat.kExtFinExist) {
			if (bCreate == Adesk::kTrue) {
				rxEntity::createArc(prevExtFinId, off1.m_ExtFin.pt1, off1.m_ExtFin.pt2, ipt.m_ExtFin,
					dat.kExtFinLayer, dat.kExtFinColor);

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_ExtFin.pt1 = off1.m_ExtFin.pt1;
				newOff1.m_ExtFin.pt2 = off1.m_ExtFin.pt2;
				newOff1.m_ExtFin.pt3 = ipt.m_ExtFin;
			}
			else if (bCreate == Adesk::kFalse)
				rxUtils::grdrawArc(off1.m_ExtFin.pt1, off1.m_ExtFin.pt2, ipt.m_ExtFin, FALSE);

			arc1.set(off1.m_ExtFin.pt1, off1.m_ExtFin.pt2, off1.m_ExtFin.pt3);
			arc2.set(off2.m_ExtFin.pt1, off2.m_ExtFin.pt2, off2.m_ExtFin.pt3);
			if (rxGeo::intersPt(arc1, arc2, ipt1, ipt2) == rxGeo::kNoInters) {
				if (bCreate == Adesk::kTrue) {
					rxEntity::createArc(nextExtFinId, off2.m_ExtFin.pt1, off2.m_ExtFin.pt2, off2.m_ExtFin.pt3, 
						dat.kExtFinLayer, dat.kExtFinColor);

					// 원호의 새로운 옵셋 좌표를 지정한다.
					newOff2.m_ExtFin.pt1 = off2.m_ExtFin.pt1;
					newOff2.m_ExtFin.pt2 = off2.m_ExtFin.pt2;
					newOff2.m_ExtFin.pt3 = off2.m_ExtFin.pt3;
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(off2.m_ExtFin.pt1, off2.m_ExtFin.pt2, off2.m_ExtFin.pt3, FALSE);
			}
			else {
				if (bCreate == Adesk::kTrue) {
					rxEntity::createArc(nextExtFinId, ipt.m_ExtFin, off2.m_ExtFin.pt2, off2.m_ExtFin.pt3,
						dat.kExtFinLayer, dat.kExtFinColor);

					// 원호의 새로운 옵셋 좌표를 지정한다.
					newOff2.m_ExtFin.pt1 = ipt.m_ExtFin;
					newOff2.m_ExtFin.pt2 = off2.m_ExtFin.pt2;
					newOff2.m_ExtFin.pt3 = off2.m_ExtFin.pt3;
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(ipt.m_ExtFin, off2.m_ExtFin.pt2, off2.m_ExtFin.pt3, FALSE);
			}
		}

		if (dat.kExtWalExist) {
			if (bCreate == Adesk::kTrue) {
				rxEntity::createArc(prevExtWalUpId, off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2, ipt.m_ExtWalUp,
					dat.kExtWalLayer, dat.kExtWalColor);

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_ExtWalUp.pt1 = off1.m_ExtWalUp.pt1;
				newOff1.m_ExtWalUp.pt2 = off1.m_ExtWalUp.pt2;
				newOff1.m_ExtWalUp.pt3 = ipt.m_ExtWalUp;
			}
			else if (bCreate == Adesk::kFalse)
				rxUtils::grdrawArc(off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2, ipt.m_ExtWalUp, FALSE);

			arc1.set(off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2, off1.m_ExtWalUp.pt3);
			arc2.set(off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2, off2.m_ExtWalUp.pt3);
			if (rxGeo::intersPt(arc1, arc2, ipt1, ipt2) == rxGeo::kNoInters) {
				if (bCreate == Adesk::kTrue) {
					// 1998.12.26 수정
					if (!dat.kIntWalExist) 
						rxEntity::createArc(nextExtWalUpId, off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2, off2.m_ExtWalUp.pt3,
							dat.kExtWalLayer, dat.kExtWalColor);
					else
						rxEntity::createArc(nextExtWalUpId, off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2, off2.m_ExtWalUp.pt3,
							dat.kMidWalLayer, dat.kMidWalColor);

					// 원호의 새로운 옵셋 좌표를 지정한다.
					newOff2.m_ExtWalUp.pt1 = off2.m_ExtWalUp.pt1;
					newOff2.m_ExtWalUp.pt2 = off2.m_ExtWalUp.pt2;
					newOff2.m_ExtWalUp.pt3 = off2.m_ExtWalUp.pt3;
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2, off2.m_ExtWalUp.pt3, FALSE);
			}
			else {
				if (bCreate == Adesk::kTrue) {
					// 1998.12.26 수정
					if (!dat.kIntWalExist)
						rxEntity::createArc(nextExtWalUpId, ipt.m_ExtWalUp, off2.m_ExtWalUp.pt2, off2.m_ExtWalUp.pt3,
							dat.kExtWalLayer, dat.kExtWalColor);
					else 
						rxEntity::createArc(nextExtWalUpId, ipt.m_ExtWalUp, off2.m_ExtWalUp.pt2, off2.m_ExtWalUp.pt3,
							dat.kMidWalLayer, dat.kMidWalColor);

					// 원호의 새로운 옵셋 좌표를 지정한다.
					newOff2.m_ExtWalUp.pt1 = ipt.m_ExtWalUp;
					newOff2.m_ExtWalUp.pt2 = off2.m_ExtWalUp.pt2;
					newOff2.m_ExtWalUp.pt3 = off2.m_ExtWalUp.pt3;
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(ipt.m_ExtWalUp, off2.m_ExtWalUp.pt2, off2.m_ExtWalUp.pt3, FALSE);
			}

			if (bCreate == Adesk::kTrue) {
				rxEntity::createArc(prevExtWalDnId, off1.m_ExtWalDn.pt1, off1.m_ExtWalDn.pt2, ipt.m_ExtWalDn,
					dat.kExtWalLayer, dat.kExtWalColor);

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_ExtWalDn.pt1 = off1.m_ExtWalDn.pt1;
				newOff1.m_ExtWalDn.pt2 = off1.m_ExtWalDn.pt2;
				newOff1.m_ExtWalDn.pt3 = ipt.m_ExtWalDn;
			}
			else if (bCreate == Adesk::kFalse)
				rxUtils::grdrawArc(off1.m_ExtWalDn.pt1, off1.m_ExtWalDn.pt2, ipt.m_ExtWalDn, FALSE);

			arc1.set(off1.m_ExtWalDn.pt1, off1.m_ExtWalDn.pt2, off1.m_ExtWalDn.pt3);
			arc2.set(off2.m_ExtWalDn.pt1, off2.m_ExtWalDn.pt2, off2.m_ExtWalDn.pt3);
			if (rxGeo::intersPt(arc1, arc2, ipt1, ipt2) == rxGeo::kNoInters) {
				if (bCreate == Adesk::kTrue) {
					// 1998.12.26 수정
					if (!dat.kIntWalExist)
						rxEntity::createArc(nextExtWalDnId, off2.m_ExtWalDn.pt1, off2.m_ExtWalDn.pt2, off2.m_ExtWalDn.pt3, 
							dat.kExtWalLayer, dat.kExtWalColor);
					else
						rxEntity::createArc(nextExtWalDnId, off2.m_ExtWalDn.pt1, off2.m_ExtWalDn.pt2, off2.m_ExtWalDn.pt3, 
							dat.kMidWalLayer, dat.kMidWalColor);

					// 원호의 새로운 옵셋 좌표를 지정한다.
					newOff2.m_ExtWalDn.pt1 = off2.m_ExtWalDn.pt1;
					newOff2.m_ExtWalDn.pt2 = off2.m_ExtWalDn.pt2;
					newOff2.m_ExtWalDn.pt3 = off2.m_ExtWalDn.pt3;
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(off2.m_ExtWalDn.pt1, off2.m_ExtWalDn.pt2, off2.m_ExtWalDn.pt3, FALSE);
			}
			else {
				if (bCreate == Adesk::kTrue) {
					// 1998.12.26 수정
					if (!dat.kIntWalExist)
						rxEntity::createArc(nextExtWalDnId, ipt.m_ExtWalDn, off2.m_ExtWalDn.pt2, off2.m_ExtWalDn.pt3,
							dat.kExtWalLayer, dat.kExtWalColor);
					else
						rxEntity::createArc(nextExtWalDnId, ipt.m_ExtWalDn, off2.m_ExtWalDn.pt2, off2.m_ExtWalDn.pt3,
							dat.kMidWalLayer, dat.kMidWalColor);

					// 원호의 새로운 옵셋 좌표를 지정한다.
					newOff2.m_ExtWalDn.pt1 = ipt.m_ExtWalDn;
					newOff2.m_ExtWalDn.pt2 = off2.m_ExtWalDn.pt2;
					newOff2.m_ExtWalDn.pt3 = off2.m_ExtWalDn.pt3;
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(ipt.m_ExtWalDn, off2.m_ExtWalDn.pt2, off2.m_ExtWalDn.pt3, FALSE);
			}
		}

		if (dat.kIntWalExist) {
			if (bCreate == Adesk::kTrue) {
				// 1998.12.26 수정
				rxEntity::createArc(prevIntWalUpId, off1.m_IntWalUp.pt1, off1.m_IntWalUp.pt2, ipt.m_IntWalUp,
					dat.kMidWalLayer, dat.kMidWalColor);

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_IntWalUp.pt1 = off1.m_IntWalUp.pt1;
				newOff1.m_IntWalUp.pt2 = off1.m_IntWalUp.pt2;
				newOff1.m_IntWalUp.pt3 = ipt.m_IntWalUp;
			}
			else if (bCreate == Adesk::kFalse)
				rxUtils::grdrawArc(off1.m_IntWalUp.pt1, off1.m_IntWalUp.pt2, ipt.m_IntWalUp, FALSE);

			arc1.set(off1.m_IntWalUp.pt1, off1.m_IntWalUp.pt2, off1.m_IntWalUp.pt3);
			arc2.set(off2.m_IntWalUp.pt1, off2.m_IntWalUp.pt2, off2.m_IntWalUp.pt3);
			if (rxGeo::intersPt(arc1, arc2, ipt1, ipt2) == rxGeo::kNoInters) {
				if (bCreate == Adesk::kTrue) {
					rxEntity::createArc(nextIntWalUpId, off2.m_IntWalUp.pt1, off2.m_IntWalUp.pt2, off2.m_IntWalUp.pt3,
						dat.kIntWalLayer, dat.kIntWalColor);

					// 원호의 새로운 옵셋 좌표를 지정한다.
					newOff2.m_IntWalUp.pt1 = off2.m_IntWalUp.pt1;
					newOff2.m_IntWalUp.pt2 = off2.m_IntWalUp.pt2;
					newOff2.m_IntWalUp.pt3 = off2.m_IntWalUp.pt3;
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(off2.m_IntWalUp.pt1, off2.m_IntWalUp.pt2, off2.m_IntWalUp.pt3, FALSE);
			}
			else {
				if (bCreate == Adesk::kTrue) {
					rxEntity::createArc(nextIntWalUpId, ipt.m_IntWalUp, off2.m_IntWalUp.pt2, off2.m_IntWalUp.pt3,
						dat.kIntWalLayer, dat.kIntWalColor);

					// 원호의 새로운 옵셋 좌표를 지정한다.
					newOff2.m_IntWalUp.pt1 = ipt.m_IntWalUp;
					newOff2.m_IntWalUp.pt2 = off2.m_IntWalUp.pt2;
					newOff2.m_IntWalUp.pt3 = off2.m_IntWalUp.pt3;
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(ipt.m_IntWalUp, off2.m_IntWalUp.pt2, off2.m_IntWalUp.pt3, FALSE);
			}
			
			if (bCreate == Adesk::kTrue) {
				// 1998.12.26 수정
				rxEntity::createArc(prevIntWalDnId, off1.m_IntWalDn.pt1, off1.m_IntWalDn.pt2, ipt.m_IntWalDn,
					dat.kMidWalLayer, dat.kMidWalColor);

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_IntWalDn.pt1 = off1.m_IntWalDn.pt1;
				newOff1.m_IntWalDn.pt2 = off1.m_IntWalDn.pt2;
				newOff1.m_IntWalDn.pt3 = ipt.m_IntWalDn;
			}
			else if (bCreate == Adesk::kFalse)
				rxUtils::grdrawArc(off1.m_IntWalDn.pt1, off1.m_IntWalDn.pt2, ipt.m_IntWalDn, FALSE);

			arc1.set(off1.m_IntWalDn.pt1, off1.m_IntWalDn.pt2, off1.m_IntWalDn.pt3);
			arc2.set(off2.m_IntWalDn.pt1, off2.m_IntWalDn.pt2, off2.m_IntWalDn.pt3);
			if (rxGeo::intersPt(arc1, arc2, ipt1, ipt2) == rxGeo::kNoInters) {
				if (bCreate == Adesk::kTrue) {
					rxEntity::createArc(nextIntWalDnId, off2.m_IntWalDn.pt1, off2.m_IntWalDn.pt2, off2.m_IntWalDn.pt3,
						dat.kIntWalLayer, dat.kIntWalColor);

					// 원호의 새로운 옵셋 좌표를 지정한다.
					newOff2.m_IntWalDn.pt1 = off2.m_IntWalDn.pt1;
					newOff2.m_IntWalDn.pt2 = off2.m_IntWalDn.pt2;
					newOff2.m_IntWalDn.pt3 = off2.m_IntWalDn.pt3;
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(off2.m_IntWalDn.pt1, off2.m_IntWalDn.pt2, off2.m_IntWalDn.pt3, FALSE);
			}
			else {
				if (bCreate == Adesk::kTrue) {
					rxEntity::createArc(nextIntWalDnId, ipt.m_IntWalDn, off2.m_IntWalDn.pt2, off2.m_IntWalDn.pt3,
						dat.kIntWalLayer, dat.kIntWalColor);

					// 원호의 새로운 옵셋 좌표를 지정한다.
					newOff2.m_IntWalDn.pt1 = ipt.m_IntWalUp;
					newOff2.m_IntWalDn.pt2 = off2.m_IntWalUp.pt2;
					newOff2.m_IntWalDn.pt3 = off2.m_IntWalUp.pt3;
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(ipt.m_IntWalDn, off2.m_IntWalDn.pt2, off2.m_IntWalDn.pt3, FALSE);
			}
		}

		if (dat.kIntFinExist) {
			if (bCreate == Adesk::kTrue) {
				rxEntity::createArc(prevIntFinId, off1.m_IntFin.pt1, off1.m_IntFin.pt2, ipt.m_IntFin,
					dat.kIntFinLayer, dat.kIntFinColor);

				// 원호의 새로운 옵셋 좌표를 지정한다.
				newOff1.m_IntFin.pt1 = off1.m_IntFin.pt1;
				newOff1.m_IntFin.pt2 = off1.m_IntFin.pt2;
				newOff1.m_IntFin.pt3 = ipt.m_IntFin;
			}
			else if (bCreate == Adesk::kFalse)
				rxUtils::grdrawArc(off1.m_IntFin.pt1, off1.m_IntFin.pt2, ipt.m_IntFin, FALSE);

			arc1.set(off1.m_IntFin.pt1, off1.m_IntFin.pt2, off1.m_IntFin.pt3);
			arc2.set(off2.m_IntFin.pt1, off2.m_IntFin.pt2, off2.m_IntFin.pt3);
			if (rxGeo::intersPt(arc1, arc2, ipt1, ipt2) == rxGeo::kNoInters) {
				if (bCreate == Adesk::kTrue) {
					rxEntity::createArc(nextIntFinId, off2.m_IntFin.pt1, off2.m_IntFin.pt2, off2.m_IntFin.pt3,
						dat.kIntFinLayer, dat.kIntFinColor);

					// 원호의 새로운 옵셋 좌표를 지정한다.
					newOff2.m_IntFin.pt1 = off2.m_IntFin.pt1;
					newOff2.m_IntFin.pt2 = off2.m_IntFin.pt2;
					newOff2.m_IntFin.pt3 = off2.m_IntFin.pt3;
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(off2.m_IntFin.pt1, off2.m_IntFin.pt2, off2.m_IntFin.pt3, FALSE);
			}
			else {
				if (bCreate == Adesk::kTrue) {
					rxEntity::createArc(nextIntFinId, ipt.m_IntFin, off2.m_IntFin.pt2, off2.m_IntFin.pt3,
						dat.kIntFinLayer, dat.kIntFinColor);

					// 원호의 새로운 옵셋 좌표를 지정한다.
					newOff2.m_IntFin.pt1 = ipt.m_IntFin;
					newOff2.m_IntFin.pt2 = off2.m_IntFin.pt2;
					newOff2.m_IntFin.pt3 = off2.m_IntFin.pt3;
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(ipt.m_IntFin, off2.m_IntFin.pt2, off2.m_IntFin.pt3, FALSE);
			}
		}

		// Cap process
		if (bCap == Adesk::kTrue) {
			ArcWallMoreCap(Adesk::kTrue, dat, newOff1,
						   prevExtFinId,
						   prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
						   prevIntFinId);
			ArcWallMoreCap(Adesk::kFalse, dat, newOff2,
						   nextExtFinId,
						   nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
						   nextIntFinId);
		}

		// Close process
		if (bClose == Adesk::kTrue) 
			ArcArcClose(dat, newOff1, newOff2,
						 pNode1, pNode2,
						 prevExtFinId,
						 prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
						 prevIntFinId,
						 nextExtFinId,
						 nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
						 nextIntFinId);			
	}
}

void
MoreRubberWallDraw(const kWallData dat, const CObList* pPickList, 
				   const Adesk::Boolean bCreate, const Adesk::Boolean bCap, const Adesk::Boolean bClose,
				   const AutoBreakType nAutoBreak)
{
	int len = pPickList->GetCount();

	CObList* pExtFinList = new CObList;
	CObList* pExtWalUpList = new CObList;
	CObList* pExtWalDnList = new CObList;
	CObList* pIntWalUpList = new CObList;
	CObList* pIntWalDnList = new CObList;
	CObList* pIntFinList = new CObList;

	WallRubberNode* pNode;
	WallRubberNode* pExtFinNode;
	WallRubberNode* pExtWalUpNode;
	WallRubberNode* pExtWalDnNode;
	WallRubberNode* pIntWalUpNode;
	WallRubberNode* pIntWalDnNode;
	WallRubberNode* pIntFinNode;

	WallOffsetPt off1, off2, newOff1, newOff2;
	WallIntersPt ipt;	
	ArcArcInfo info;
	AcDbObjectId prevExtFinId, prevExtWalUpId, prevExtWalDnId;
	AcDbObjectId prevIntFinId, prevIntWalUpId, prevIntWalDnId;
	AcDbObjectId nextExtFinId, nextExtWalUpId, nextExtWalDnId;
	AcDbObjectId nextIntFinId, nextIntWalUpId, nextIntWalDnId;

	int count;
	WallPickNode *prevNode, *nextNode;
	POSITION pos;
	WallStatus stat, prevStat, nextStat;

	for(int i = 0;i < len-1;i++) {
		// 하나의 노드를 위한 메모리를 할당한다.
		pExtFinNode = new WallRubberNode;
		pExtWalUpNode = new WallRubberNode;
		pExtWalDnNode = new WallRubberNode;
		pIntWalUpNode = new WallRubberNode;
		pIntWalDnNode = new WallRubberNode;
		pIntFinNode = new WallRubberNode;

		pos = pPickList->FindIndex(i);
		prevNode = (WallPickNode*)pPickList->GetAt(pos);

		pos = pPickList->FindIndex(i+1);
		nextNode = (WallPickNode*)pPickList->GetAt(pos);

		// 벽체가 직선 벽체인지 곡선 벽체인지를 지정한다.
		if (dat.kExtFinExist)
			pExtFinNode->setMode(prevNode->getMode());		
		if (dat.kExtWalExist) {			
			pExtWalUpNode->setMode(prevNode->getMode());			
			pExtWalDnNode->setMode(prevNode->getMode());
		}
		if (dat.kIntWalExist) {			
			pIntWalUpNode->setMode(prevNode->getMode());			
			pIntWalDnNode->setMode(prevNode->getMode());
		}
		if (dat.kIntFinExist)
			pIntFinNode->setMode(prevNode->getMode());
		
		// 1. kLineWall && kLineWall
		if (prevNode->getMode() == kLineWall && nextNode->getMode() == kLineWall) {
			LineWallOffset(prevNode->getPt1(), prevNode->getPt2(), 
				dat, prevNode->getJustify(), off1);
			LineWallOffset(nextNode->getPt1(), nextNode->getPt2(),
				dat, nextNode->getJustify(), off2);

			// 교차점을 계산한다.
			LineLineIntersect(dat, off1, off2, ipt);

			if (i == 0) {
				if (dat.kExtFinExist) 
					pExtFinNode->setPt1(off1.m_ExtFin.pt1);
				if (dat.kExtWalExist) {
					pExtWalUpNode->setPt1(off1.m_ExtWalUp.pt1);
					pExtWalDnNode->setPt1(off1.m_ExtWalDn.pt1);
				}
				if (dat.kIntWalExist) {
					pIntWalUpNode->setPt1(off1.m_IntWalUp.pt1);
					pIntWalDnNode->setPt1(off1.m_IntWalDn.pt1);
				}
				if (dat.kIntFinExist)				
					pIntFinNode->setPt1(off1.m_IntFin.pt1);
			}
			else if (i > 0) {
				if (dat.kExtFinExist) {
					pos = pExtFinList->FindIndex(i-1);
					pNode = (WallRubberNode*)pExtFinList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall) 
						pExtFinNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) 
						pExtFinNode->setPt1(pNode->getPt3());
				}
				if (dat.kExtWalExist) {
					pos = pExtWalUpList->FindIndex(i-1);
					pNode = (WallRubberNode*)pExtWalUpList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pExtWalUpNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) 
						pExtWalUpNode->setPt1(pNode->getPt3());

					pos = pExtWalDnList->FindIndex(i-1);
					pNode = (WallRubberNode*)pExtWalDnList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pExtWalDnNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) 
						pExtWalDnNode->setPt1(pNode->getPt3());
				}
				if (dat.kIntWalExist) {
					pos = pIntWalUpList->FindIndex(i-1);
					pNode = (WallRubberNode*)pIntWalUpList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pIntWalUpNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) 
						pIntWalUpNode->setPt1(pNode->getPt3());

					pos = pIntWalDnList->FindIndex(i-1);
					pNode = (WallRubberNode*)pIntWalDnList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pIntWalDnNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) 
						pIntWalDnNode->setPt1(pNode->getPt3());
				}
				if (dat.kIntFinExist) {
					pos = pIntFinList->FindIndex(i-1);
					pNode = (WallRubberNode*)pIntFinList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pIntFinNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) 
						pIntFinNode->setPt1(pNode->getPt3());
				}
			}

			// 교차점을 저장한다.
			if (dat.kExtFinExist)
				pExtFinNode->setPt2(ipt.m_ExtFin);
			if (dat.kExtWalExist) {
				pExtWalUpNode->setPt2(ipt.m_ExtWalUp);
				pExtWalDnNode->setPt2(ipt.m_ExtWalDn);
			}
			if (dat.kIntWalExist) {
				pIntWalUpNode->setPt2(ipt.m_IntWalUp);
				pIntWalDnNode->setPt2(ipt.m_IntWalDn);
			}
			if (dat.kIntFinExist) 			
				pIntFinNode->setPt2(ipt.m_IntFin);

			// 노드를 추가한다.
			if (dat.kExtFinExist)
				pExtFinList->AddTail(pExtFinNode);
			if (dat.kExtWalExist) {
				pExtWalUpList->AddTail(pExtWalUpNode);
				pExtWalDnList->AddTail(pExtWalDnNode);
			}
			if (dat.kIntWalExist) {
				pIntWalUpList->AddTail(pIntWalUpNode);
				pIntWalDnList->AddTail(pIntWalDnNode);
			}
			if (dat.kIntFinExist) 
				pIntFinList->AddTail(pIntFinNode);
		}
		// 2. kLineWall && kArcWall
		else if (prevNode->getMode() == kLineWall && nextNode->getMode() == kArcWall) {
			LineWallOffset(prevNode->getPt1(), prevNode->getPt2(),
				dat, prevNode->getJustify(), off1);
			ArcWallOffset(nextNode->getPt1(), nextNode->getPt2(), nextNode->getPt3(),
				dat, nextNode->getJustify(), off2);

			// 교차점을 계산한다.
			LineArcIntersect(dat, off1, off2, ipt);

			if (i == 0) {
				if (dat.kExtFinExist)
					pExtFinNode->setPt1(off1.m_ExtFin.pt1);
				if (dat.kExtWalExist) {
					pExtWalUpNode->setPt1(off1.m_ExtWalUp.pt1);
					pExtWalDnNode->setPt1(off1.m_ExtWalDn.pt1);
				}
				if (dat.kIntWalExist) {
					pIntWalUpNode->setPt1(off1.m_IntWalUp.pt1);
					pIntWalDnNode->setPt1(off1.m_IntWalDn.pt1);
				}
				if (dat.kIntFinExist)
					pIntFinNode->setPt1(off1.m_IntFin.pt1);
			}
			else {
				if (dat.kExtFinExist) {
					pos = pExtFinList->FindIndex(i-1);
					pNode = (WallRubberNode*)pExtFinList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall) 
						pExtFinNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) 
						pExtFinNode->setPt1(pNode->getPt3());
				}
				if (dat.kExtWalExist) {
					pos = pExtWalUpList->FindIndex(i-1);
					pNode = (WallRubberNode*)pExtWalUpList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pExtWalUpNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) 
						pExtWalUpNode->setPt1(pNode->getPt3());

					pos = pExtWalDnList->FindIndex(i-1);
					pNode = (WallRubberNode*)pExtWalDnList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pExtWalDnNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) 
						pExtWalDnNode->setPt1(pNode->getPt3());
				}
				if (dat.kIntWalExist) {
					pos = pIntWalUpList->FindIndex(i-1);
					pNode = (WallRubberNode*)pIntWalUpList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pIntWalUpNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) 
						pIntWalUpNode->setPt1(pNode->getPt3());

					pos = pIntWalDnList->FindIndex(i-1);
					pNode = (WallRubberNode*)pIntWalDnList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pIntWalDnNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) 
						pIntWalDnNode->setPt1(pNode->getPt3());
				}
				if (dat.kIntFinExist) {
					pos = pIntFinList->FindIndex(i-1);
					pNode = (WallRubberNode*)pIntFinList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pIntFinNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) 
						pIntFinNode->setPt1(pNode->getPt3());
				}
			}

			// 교차점을 저장한다.
			if (dat.kExtFinExist)
				pExtFinNode->setPt2(ipt.m_ExtFin);
			if (dat.kExtWalExist) {
				pExtWalUpNode->setPt2(ipt.m_ExtWalUp);
				pExtWalDnNode->setPt2(ipt.m_ExtWalDn);
			}
			if (dat.kIntWalExist) {
				pIntWalUpNode->setPt2(ipt.m_IntWalUp);
				pIntWalDnNode->setPt2(ipt.m_IntWalDn);
			}
			if (dat.kIntFinExist) 			
				pIntFinNode->setPt2(ipt.m_IntFin);

			// 노드를 추가한다.
			if (dat.kExtFinExist)
				pExtFinList->AddTail(pExtFinNode);
			if (dat.kExtWalExist) {
				pExtWalUpList->AddTail(pExtWalUpNode);
				pExtWalDnList->AddTail(pExtWalDnNode);
			}
			if (dat.kIntWalExist) {
				pIntWalUpList->AddTail(pIntWalUpNode);
				pIntWalDnList->AddTail(pIntWalDnNode);
			}
			if (dat.kIntFinExist) 
				pIntFinList->AddTail(pIntFinNode);
		}
		// 3. kArcWall && kLineWall
		else if (prevNode->getMode() == kArcWall && nextNode->getMode() == kLineWall) {
			ArcWallOffset(prevNode->getPt1(), prevNode->getPt2(), prevNode->getPt3(),
				dat, prevNode->getJustify(), off1);
			LineWallOffset(nextNode->getPt1(), nextNode->getPt2(), 
				dat, nextNode->getJustify(), off2);

			// 교차점을 계산한다.
			ArcLineIntersect(dat, off1, off2, ipt);

			if (i == 0) {
				if (dat.kExtFinExist) {
					pExtFinNode->setPt1(off1.m_ExtFin.pt1);
					pExtFinNode->setPt2(off1.m_ExtFin.pt2);
				}
				if (dat.kExtWalExist) {
					pExtWalUpNode->setPt1(off1.m_ExtWalUp.pt1);
					pExtWalUpNode->setPt2(off1.m_ExtWalUp.pt2);
					pExtWalDnNode->setPt1(off1.m_ExtWalDn.pt1);
					pExtWalDnNode->setPt2(off1.m_ExtWalDn.pt2);
				}
				if (dat.kIntWalExist) {
					pIntWalUpNode->setPt1(off1.m_IntWalUp.pt1);
					pIntWalUpNode->setPt2(off1.m_IntWalUp.pt2);
					pIntWalDnNode->setPt1(off1.m_IntWalDn.pt1);
					pIntWalDnNode->setPt2(off1.m_IntWalDn.pt2);
				}
				if (dat.kIntFinExist) {
					pIntFinNode->setPt1(off1.m_IntFin.pt1);
					pIntFinNode->setPt2(off1.m_IntFin.pt2);
				}
			}
			else {
				if (dat.kExtFinExist) {
					pos = pExtFinList->FindIndex(i-1);
					pNode = (WallRubberNode*)pExtFinList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pExtFinNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) {
						Adesk::Boolean ret = pNode->getFind();
						if (ret == Adesk::kTrue)
							pExtFinNode->setPt1(pNode->getPt3());
						else if (ret == Adesk::kFalse)
							pExtFinNode->setPt1(pNode->getPt4());
					}
					pExtFinNode->setPt2(off1.m_ExtFin.pt2);
				}
				if (dat.kExtWalExist) {
					pos = pExtWalUpList->FindIndex(i-1);
					pNode = (WallRubberNode*)pExtWalUpList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pExtWalUpNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) {
						Adesk::Boolean ret = pNode->getFind();
						if (ret == Adesk::kTrue)
							pExtWalUpNode->setPt1(pNode->getPt3());
						else if (ret == Adesk::kFalse)
							pExtWalUpNode->setPt1(pNode->getPt4());
					}
					pExtWalUpNode->setPt2(off1.m_ExtWalUp.pt2);

					pos = pExtWalDnList->FindIndex(i-1);
					pNode = (WallRubberNode*)pExtWalDnList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pExtWalDnNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) {
						Adesk::Boolean ret = pNode->getFind();
						if (ret == Adesk::kTrue)
							pExtWalDnNode->setPt1(pNode->getPt3());
						else if (ret == Adesk::kFalse)
							pExtWalDnNode->setPt1(pNode->getPt4());
					}
					pExtWalDnNode->setPt2(off1.m_ExtWalDn.pt2);
				}
				if (dat.kIntWalExist) {
					pos = pIntWalUpList->FindIndex(i-1);
					pNode = (WallRubberNode*)pIntWalUpList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pIntWalUpNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) {
						Adesk::Boolean ret = pNode->getFind();
						if (ret == Adesk::kTrue)
							pIntWalUpNode->setPt1(pNode->getPt3());
						else if (ret == Adesk::kFalse)
							pIntWalUpNode->setPt1(pNode->getPt4());
					}
					pIntWalUpNode->setPt2(off1.m_IntWalUp.pt2);

					pos = pIntWalDnList->FindIndex(i-1);
					pNode = (WallRubberNode*)pIntWalDnList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pIntWalDnNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) {
						Adesk::Boolean ret = pNode->getFind();
						if (ret == Adesk::kTrue)
							pIntWalDnNode->setPt1(pNode->getPt3());
						else if (ret == Adesk::kFalse)
							pIntWalDnNode->setPt1(pNode->getPt4());
					}
					pIntWalDnNode->setPt2(off1.m_IntWalDn.pt2);
				}
				if (dat.kIntFinExist) {
					pos = pIntFinList->FindIndex(i-1);
					pNode = (WallRubberNode*)pIntFinList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pIntFinNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) {
						Adesk::Boolean ret =pNode->getFind();
						if (ret == Adesk::kTrue)				
							pIntFinNode->setPt1(pNode->getPt3());
						else if (ret == Adesk::kFalse)
							pIntFinNode->setPt1(pNode->getPt4());
					}
					pIntFinNode->setPt2(off1.m_IntFin.pt2);
				}
			}

			// 교차점을 저장한다.
			if (dat.kExtFinExist)
				pExtFinNode->setPt3(ipt.m_ExtFin);
			if (dat.kExtWalExist) {
				pExtWalUpNode->setPt3(ipt.m_ExtWalUp);
				pExtWalDnNode->setPt3(ipt.m_ExtWalDn);
			}
			if (dat.kIntWalExist) {
				pIntWalUpNode->setPt3(ipt.m_IntWalUp);
				pIntWalDnNode->setPt3(ipt.m_IntWalDn);
			}
			if (dat.kIntFinExist) 			
				pIntFinNode->setPt3(ipt.m_IntFin);

			// 노드를 추가한다.
			if (dat.kExtFinExist)
				pExtFinList->AddTail(pExtFinNode);
			if (dat.kExtWalExist) {
				pExtWalUpList->AddTail(pExtWalUpNode);
				pExtWalDnList->AddTail(pExtWalDnNode);
			}
			if (dat.kIntWalExist) {
				pIntWalUpList->AddTail(pIntWalUpNode);
				pIntWalDnList->AddTail(pIntWalDnNode);
			}
			if (dat.kIntFinExist) 
				pIntFinList->AddTail(pIntFinNode);
		}
		// 4. kArcWall && kArcWall
		else if (prevNode->getMode() == kArcWall && nextNode->getMode() == kArcWall) {
			ArcWallOffset(prevNode->getPt1(), prevNode->getPt2(), prevNode->getPt3(),
				dat, prevNode->getJustify(), off1);
			ArcWallOffset(nextNode->getPt1(), nextNode->getPt2(), nextNode->getPt3(),
				dat, nextNode->getJustify(), off2);

			// 교차점을 계산한다.
			ArcArcIntersect(dat, off1, off2, ipt, info);

			if (i == 0) {
				if (dat.kExtFinExist) {
					pExtFinNode->setPt1(off1.m_ExtFin.pt1);
					pExtFinNode->setPt2(off1.m_ExtFin.pt2);
				}
				if (dat.kExtWalExist) {
					pExtWalUpNode->setPt1(off1.m_ExtWalUp.pt1);
					pExtWalUpNode->setPt2(off1.m_ExtWalUp.pt2);
					pExtWalDnNode->setPt1(off1.m_ExtWalDn.pt1);
					pExtWalDnNode->setPt2(off1.m_ExtWalDn.pt2);
				}
				if (dat.kIntWalExist) {
					pIntWalUpNode->setPt1(off1.m_IntWalUp.pt1);
					pIntWalUpNode->setPt2(off1.m_IntWalUp.pt2);
					pIntWalDnNode->setPt1(off1.m_IntWalDn.pt1);
					pIntWalDnNode->setPt2(off1.m_IntWalDn.pt2);
				}
				if (dat.kIntFinExist) {
					pIntFinNode->setPt1(off1.m_IntFin.pt1);
					pIntFinNode->setPt2(off1.m_IntFin.pt2);
				}
			}
			else {
				if (dat.kExtFinExist) {
					pos = pExtFinList->FindIndex(i-1);
					pNode = (WallRubberNode*)pExtFinList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall) 
						pExtFinNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) {
						Adesk::Boolean ret = pNode->getFind();
						if (ret == Adesk::kTrue)
							pExtFinNode->setPt1(pNode->getPt3());					
						else if (ret == Adesk::kFalse)
							pExtFinNode->setPt1(pNode->getPt4());					
					}
					pExtFinNode->setPt2(off1.m_ExtFin.pt2);
				}
				if (dat.kExtWalExist) {
					pos = pExtWalUpList->FindIndex(i-1);
					pNode = (WallRubberNode*)pExtWalUpList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pExtWalUpNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) {
						Adesk::Boolean ret = pNode->getFind();
						if (ret == Adesk::kTrue)
							pExtWalUpNode->setPt1(pNode->getPt3());
						else if (ret == Adesk::kFalse)
							pExtWalUpNode->setPt1(pNode->getPt4());
					}
					pExtWalUpNode->setPt2(off1.m_ExtWalUp.pt2);

					pos = pExtWalDnList->FindIndex(i-1);
					pNode = (WallRubberNode*)pExtWalDnList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pExtWalDnNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) {
						Adesk::Boolean ret = pNode->getFind();
						if (ret == Adesk::kTrue)
							pExtWalDnNode->setPt1(pNode->getPt3());
						else if (ret == Adesk::kFalse)
							pExtWalDnNode->setPt1(pNode->getPt4());
					}
					pExtWalDnNode->setPt2(off1.m_ExtWalDn.pt2);
				}
				if (dat.kIntWalExist) {
					pos = pIntWalUpList->FindIndex(i-1);
					pNode = (WallRubberNode*)pIntWalUpList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pIntWalUpNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) {
						Adesk::Boolean ret = pNode->getFind();
						if (ret == Adesk::kTrue)
							pIntWalUpNode->setPt1(pNode->getPt3());
						else if (ret == Adesk::kFalse)
							pIntWalUpNode->setPt1(pNode->getPt4());
					}
					pIntWalUpNode->setPt2(off1.m_IntWalUp.pt2);

					pos = pIntWalDnList->FindIndex(i-1);
					pNode = (WallRubberNode*)pIntWalDnList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pIntWalDnNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) {
						Adesk::Boolean ret = pNode->getFind();
						if (ret == Adesk::kTrue)
							pIntWalDnNode->setPt1(pNode->getPt3());
						else if (ret == Adesk::kFalse)
							pIntWalDnNode->setPt1(pNode->getPt4());
					}
					pIntWalDnNode->setPt2(off1.m_IntWalDn.pt2);
				}
				if (dat.kIntFinExist) {
					pos = pIntFinList->FindIndex(i-1);
					pNode = (WallRubberNode*)pIntFinList->GetAt(pos);

					stat = pNode->getMode();
					if (stat == kLineWall)
						pIntFinNode->setPt1(pNode->getPt2());					
					else if (stat == kArcWall) {
						Adesk::Boolean ret = pNode->getFind();
						if (ret == Adesk::kTrue)
							pIntFinNode->setPt1(pNode->getPt3());
						else if (ret == Adesk::kFalse)
							pIntFinNode->setPt1(pNode->getPt4());
					}
					pIntFinNode->setPt2(off1.m_IntFin.pt2);
				}
			}

			// 교차점을 저장한다.
			if (dat.kExtFinExist) {
				pExtFinNode->setPt3(ipt.m_ExtFin);
				
				pExtFinNode->setFind(info.m_bExtFin);				
				if (info.m_bExtFin == Adesk::kFalse) 
					pExtFinNode->setPt4(info.m_ptExtFin);				
			}
			if (dat.kExtWalExist) {
				pExtWalUpNode->setPt3(ipt.m_ExtWalUp);
				pExtWalDnNode->setPt3(ipt.m_ExtWalDn);

				pExtWalUpNode->setFind(info.m_bExtWalUp);
				pExtWalDnNode->setFind(info.m_bExtWalDn);
				if (info.m_bExtWalUp == Adesk::kFalse) 
					pExtWalUpNode->setPt4(info.m_ptExtWalUp);
				if (info.m_bExtWalDn == Adesk::kFalse) 
					pExtWalDnNode->setPt4(info.m_ptExtWalDn);				
			}
			if (dat.kIntWalExist) {
				pIntWalUpNode->setPt3(ipt.m_IntWalUp);
				pIntWalDnNode->setPt3(ipt.m_IntWalDn);

				pIntWalUpNode->setFind(info.m_bIntWalUp);
				pIntWalDnNode->setFind(info.m_bIntWalDn);
				if (info.m_bIntWalUp == Adesk::kFalse)
					pIntWalUpNode->setPt4(info.m_ptIntWalUp);
				if (info.m_bIntWalDn == Adesk::kFalse)
					pIntWalDnNode->setPt4(info.m_ptIntWalDn);
			}
			if (dat.kIntFinExist) {
				pIntFinNode->setPt3(ipt.m_IntFin);
				
				pIntFinNode->setFind(info.m_bIntFin);
				if (info.m_bIntFin == Adesk::kFalse)
					pIntFinNode->setPt4(info.m_ptIntFin);
			}

			// 노드를 추가한다.
			if (dat.kExtFinExist)
				pExtFinList->AddTail(pExtFinNode);
			if (dat.kExtWalExist) {
				pExtWalUpList->AddTail(pExtWalUpNode);
				pExtWalDnList->AddTail(pExtWalDnNode);
			}
			if (dat.kIntWalExist) {
				pIntWalUpList->AddTail(pIntWalUpNode);
				pIntWalDnList->AddTail(pIntWalDnNode);
			}
			if (dat.kIntFinExist) 
				pIntFinList->AddTail(pIntFinNode);
		}
	}
	
	pos = pPickList->FindIndex(len-2);
	prevNode = (WallPickNode*)pPickList->GetAt(pos);
	pos = pPickList->FindIndex(len-1);
	nextNode = (WallPickNode*)pPickList->GetAt(pos);

	if (dat.kExtFinExist) {
		len = pExtFinList->GetCount();

		pos = pExtFinList->FindIndex(len-1);
		pNode = (WallRubberNode*)pExtFinList->GetAt(pos);

		pExtFinNode = new WallRubberNode;

		// 1. kLineWall && kLineWall
		if (prevNode->getMode() == kLineWall && nextNode->getMode() == kLineWall) {
			pExtFinNode->setMode(nextNode->getMode());
			pExtFinNode->setPt1(pNode->getPt2());
			pExtFinNode->setPt2(off2.m_ExtFin.pt2);
		}
		// 2. kLineWall && kArcWall
		else if (prevNode->getMode() == kLineWall && nextNode->getMode() == kArcWall) {
			pExtFinNode->setMode(nextNode->getMode());
			pExtFinNode->setPt1(pNode->getPt2());
			pExtFinNode->setPt2(off2.m_ExtFin.pt2);
			pExtFinNode->setPt3(off2.m_ExtFin.pt3);
		}
		// 3. kArcWall && kLineWall
		else if (prevNode->getMode() == kArcWall && nextNode->getMode() == kLineWall) {			
			pExtFinNode->setMode(nextNode->getMode());
			pExtFinNode->setPt1(pNode->getPt3());
			pExtFinNode->setPt2(off2.m_ExtFin.pt2);
		}
		// 4. kArcWall && kArcWall
		else if (prevNode->getMode() == kArcWall && nextNode->getMode() == kArcWall) {
			pExtFinNode->setMode(nextNode->getMode());
			Adesk::Boolean ret = pNode->getFind();
			if (ret == Adesk::kTrue)
				pExtFinNode->setPt1(pNode->getPt3());
			else if (ret == Adesk::kFalse)
				pExtFinNode->setPt1(pNode->getPt4());
			pExtFinNode->setPt2(off2.m_ExtFin.pt2);
			pExtFinNode->setPt3(off2.m_ExtFin.pt3);
		}
		pExtFinList->AddTail(pExtFinNode);
	}

	if (dat.kExtWalExist) {
		// 외부 벽체 1 처리 
		len = pExtWalUpList->GetCount();

		pos = pExtWalUpList->FindIndex(len-1);
		pNode = (WallRubberNode*)pExtWalUpList->GetAt(pos);

		pExtWalUpNode = new WallRubberNode;

		// 1. kLineWall && kLineWall
		if (prevNode->getMode() == kLineWall && nextNode->getMode() == kLineWall) {
			pExtWalUpNode->setMode(nextNode->getMode());
			pExtWalUpNode->setPt1(pNode->getPt2());
			pExtWalUpNode->setPt2(off2.m_ExtWalUp.pt2);
		}
		// 2. kLineWall && kArcWall
		else if (prevNode->getMode() == kLineWall && nextNode->getMode() == kArcWall) {
			pExtWalUpNode->setMode(nextNode->getMode());
			pExtWalUpNode->setPt1(pNode->getPt2());
			pExtWalUpNode->setPt2(off2.m_ExtWalUp.pt2);
			pExtWalUpNode->setPt3(off2.m_ExtWalUp.pt3);
		}
		// 3. kArcWall && kLineWall
		else if (prevNode->getMode() == kArcWall && nextNode->getMode() == kLineWall) {
			pExtWalUpNode->setMode(nextNode->getMode());
			pExtWalUpNode->setPt1(pNode->getPt3());
			pExtWalUpNode->setPt2(off2.m_ExtWalUp.pt2);
		}
		// 4. kArcWall && kArcWall
		else if (prevNode->getMode() == kArcWall && nextNode->getMode() == kArcWall) {
			pExtWalUpNode->setMode(nextNode->getMode());
			Adesk::Boolean ret = pNode->getFind();
			if (ret == Adesk::kTrue)
				pExtWalUpNode->setPt1(pNode->getPt3());
			else if (ret == Adesk::kFalse)
				pExtWalUpNode->setPt1(pNode->getPt4());
			pExtWalUpNode->setPt2(off2.m_ExtWalUp.pt2);
			pExtWalUpNode->setPt3(off2.m_ExtWalUp.pt3);
		}
		pExtWalUpList->AddTail(pExtWalUpNode);

		// 외부 벽체 2 처리 
		len = pExtWalDnList->GetCount();

		pos = pExtWalDnList->FindIndex(len-1);
		pNode = (WallRubberNode*)pExtWalDnList->GetAt(pos);

		pExtWalDnNode = new WallRubberNode;

		// 1. kLineWall && kLineWall
		if (prevNode->getMode() == kLineWall && nextNode->getMode() == kLineWall) {
			pExtWalDnNode->setMode(nextNode->getMode());
			pExtWalDnNode->setPt1(pNode->getPt2());
			pExtWalDnNode->setPt2(off2.m_ExtWalDn.pt2);
		}
		// 2. kLineWall && kArcWall
		else if (prevNode->getMode() == kLineWall && nextNode->getMode() == kArcWall) {
			pExtWalDnNode->setMode(nextNode->getMode());
			pExtWalDnNode->setPt1(pNode->getPt2());
			pExtWalDnNode->setPt2(off2.m_ExtWalDn.pt2);
			pExtWalDnNode->setPt3(off2.m_ExtWalDn.pt3);
		}
		// 3. kArcWall && kLineWall
		else if (prevNode->getMode() == kArcWall && nextNode->getMode() == kLineWall) {
			pExtWalDnNode->setMode(nextNode->getMode());
			pExtWalDnNode->setPt1(pNode->getPt3());
			pExtWalDnNode->setPt2(off2.m_ExtWalDn.pt2);
		}
		// 4. kArcWall && kArcWall
		else if (prevNode->getMode() == kArcWall && nextNode->getMode() == kArcWall) {
			pExtWalDnNode->setMode(nextNode->getMode());
			Adesk::Boolean ret = pNode->getFind();
			if (ret == Adesk::kTrue)
				pExtWalDnNode->setPt1(pNode->getPt3());
			else if (ret == Adesk::kFalse)
				pExtWalDnNode->setPt1(pNode->getPt4());
			pExtWalDnNode->setPt2(off2.m_ExtWalDn.pt2);
			pExtWalDnNode->setPt3(off2.m_ExtWalDn.pt3);
		}
		pExtWalDnList->AddTail(pExtWalDnNode);
	}

	if (dat.kIntWalExist) {
		// 내부 벽체 1 처리
		len = pIntWalUpList->GetCount();

		pos = pIntWalUpList->FindIndex(len-1);
		pNode = (WallRubberNode*)pIntWalUpList->GetAt(pos);

		pIntWalUpNode = new WallRubberNode;

		// 1. kLineWall && kLineWall
		if (prevNode->getMode() == kLineWall && nextNode->getMode() == kLineWall) {
			pIntWalUpNode->setMode(nextNode->getMode());
			pIntWalUpNode->setPt1(pNode->getPt2());
			pIntWalUpNode->setPt2(off2.m_IntWalUp.pt2);
		}
		// 2. kLineWall && kArcWall
		else if (prevNode->getMode() == kLineWall && nextNode->getMode() == kArcWall) {
			pIntWalUpNode->setMode(nextNode->getMode());
			pIntWalUpNode->setPt1(pNode->getPt2());
			pIntWalUpNode->setPt2(off2.m_IntWalUp.pt2);
			pIntWalUpNode->setPt3(off2.m_IntWalUp.pt3);
		}
		// 3. kArcWall && kLineWall
		else if (prevNode->getMode() == kArcWall && nextNode->getMode() == kLineWall) {
			pIntWalUpNode->setMode(nextNode->getMode());
			pIntWalUpNode->setPt1(pNode->getPt3());
			pIntWalUpNode->setPt2(off2.m_IntWalUp.pt2);
		}
		// 4. kArcWall && kArcWall
		else if (prevNode->getMode() == kArcWall && nextNode->getMode() == kArcWall) {
			pIntWalUpNode->setMode(nextNode->getMode());
			Adesk::Boolean ret = pNode->getFind();
			if (ret == Adesk::kTrue)
				pIntWalUpNode->setPt1(pNode->getPt3());
			else if (ret == Adesk::kFalse)
				pIntWalUpNode->setPt1(pNode->getPt4());
			pIntWalUpNode->setPt2(off2.m_IntWalUp.pt2);
			pIntWalUpNode->setPt3(off2.m_IntWalUp.pt3);
		}
		pIntWalUpList->AddTail(pIntWalUpNode);

		// 내부 벽체 2 처리
		len = pIntWalDnList->GetCount();

		pos = pIntWalDnList->FindIndex(len-1);
		pNode = (WallRubberNode*)pIntWalDnList->GetAt(pos);

		pIntWalDnNode = new WallRubberNode;

		// 1. kLineWall && kLineWall
		if (prevNode->getMode() == kLineWall && nextNode->getMode() == kLineWall) {
			pIntWalDnNode->setMode(nextNode->getMode());
			pIntWalDnNode->setPt1(pNode->getPt2());
			pIntWalDnNode->setPt2(off2.m_IntWalDn.pt2);
		}
		// 2. kLineWall && kArcWall
		else if (prevNode->getMode() == kLineWall && nextNode->getMode() == kArcWall) {
			pIntWalDnNode->setMode(nextNode->getMode());
			pIntWalDnNode->setPt1(pNode->getPt2());
			pIntWalDnNode->setPt2(off2.m_IntWalDn.pt2);
			pIntWalDnNode->setPt3(off2.m_IntWalDn.pt3);
		}
		// 3. kArcWall && kLineWall
		else if (prevNode->getMode() == kArcWall && nextNode->getMode() == kLineWall) {
			pIntWalDnNode->setMode(nextNode->getMode());
			pIntWalDnNode->setPt1(pNode->getPt3());
			pIntWalDnNode->setPt2(off2.m_IntWalDn.pt2);
		}
		// 4. kArcWall && kArcWall
		else if (prevNode->getMode() == kArcWall && nextNode->getMode() == kArcWall) {
			pIntWalDnNode->setMode(nextNode->getMode());
			Adesk::Boolean ret = pNode->getFind();
			if (ret == Adesk::kTrue)
				pIntWalDnNode->setPt1(pNode->getPt3());
			else if (ret == Adesk::kFalse)
				pIntWalDnNode->setPt1(pNode->getPt4());
			pIntWalDnNode->setPt2(off2.m_IntWalDn.pt2);
			pIntWalDnNode->setPt3(off2.m_IntWalDn.pt3);
		}
		pIntWalDnList->AddTail(pIntWalDnNode);
	}

	if (dat.kIntFinExist) {
		len = pIntFinList->GetCount();

		pos = pIntFinList->FindIndex(len-1);
		pNode = (WallRubberNode*)pIntFinList->GetAt(pos);

		pIntFinNode = new WallRubberNode;

		// 1. kLineWall && kLineWall
		if (prevNode->getMode() == kLineWall && nextNode->getMode() == kLineWall) {
			pIntFinNode->setMode(nextNode->getMode());
			pIntFinNode->setPt1(pNode->getPt2());
			pIntFinNode->setPt2(off2.m_IntFin.pt2);
		}
		// 2. kLineWall && kArcWall
		else if (prevNode->getMode() == kLineWall && nextNode->getMode() == kArcWall) {
			pIntFinNode->setMode(nextNode->getMode());
			pIntFinNode->setPt1(pNode->getPt2());
			pIntFinNode->setPt2(off2.m_IntFin.pt2);
			pIntFinNode->setPt3(off2.m_IntFin.pt3);
		}
		// 3. kArcWall && kLineWall
		else if (prevNode->getMode() == kArcWall && nextNode->getMode() == kLineWall) {
			pIntFinNode->setMode(nextNode->getMode());
			pIntFinNode->setPt1(pNode->getPt3());
			pIntFinNode->setPt2(off2.m_IntFin.pt2);
		}
		// 4. kArcWall && kArcWall
		else if (prevNode->getMode() == kArcWall && nextNode->getMode() == kArcWall) {
			pIntFinNode->setMode(nextNode->getMode());
			Adesk::Boolean ret = pNode->getFind();
			if(ret == Adesk::kTrue)
				pIntFinNode->setPt1(pNode->getPt3());
			else if (ret == Adesk::kFalse)
				pIntFinNode->setPt1(pNode->getPt4());
			pIntFinNode->setPt2(off2.m_IntFin.pt2);
			pIntFinNode->setPt3(off2.m_IntFin.pt3);
		}
		pIntFinList->AddTail(pIntFinNode);
	}
	
	// 가상선을 그린다.
	if (dat.kExtFinExist) {
		count = 0;
		pos = pExtFinList->GetHeadPosition();
		while(pos) {
			pNode = (WallRubberNode*)pExtFinList->GetNext(pos);

			stat = pNode->getMode();			
			if (stat == kLineWall) {
				if (bCreate == Adesk::kTrue) {
					if (count == 0) {
						rxEntity::createLine(prevExtFinId, pNode->getPt1(), pNode->getPt2(),
							dat.kExtFinLayer, dat.kExtFinColor);

						// 직선의 새로운 옵셋 좌표를 지정한다.
						newOff1.m_ExtFin.pt1 = pNode->getPt1();
						newOff1.m_ExtFin.pt2 = pNode->getPt2();
					}
					else if (count > 0) {
						rxEntity::createLine(nextExtFinId, pNode->getPt1(), pNode->getPt2(),
							dat.kExtFinLayer, dat.kExtFinColor);

						// 직선의 새로운 옵셋 좌표를 지정한다.
						newOff2.m_ExtFin.pt1 = pNode->getPt1();
						newOff2.m_ExtFin.pt2 = pNode->getPt2();
					}
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawLine(pNode->getPt1(), pNode->getPt2(), FALSE);			
			}
			else if (stat == kArcWall) {
				if (bCreate == Adesk::kTrue) {
					if (count == 0) {
						rxEntity::createArc(prevExtFinId, pNode->getPt1(), pNode->getPt2(), pNode->getPt3(),
							dat.kExtFinLayer, dat.kExtFinColor);

						// 원호의 새로운 옵셋 좌표를 지정한다.
						newOff1.m_ExtFin.pt1 = pNode->getPt1();
						newOff1.m_ExtFin.pt2 = pNode->getPt2();
						newOff1.m_ExtFin.pt3 = pNode->getPt3();
					}
					else if (count > 0) {
						rxEntity::createArc(nextExtFinId, pNode->getPt1(), pNode->getPt2(), pNode->getPt3(),
							dat.kExtFinLayer, dat.kExtFinColor);

						// 원호의 새로운 옵셋 좌표를 지정한다.
						newOff2.m_ExtFin.pt1 = pNode->getPt1();
						newOff2.m_ExtFin.pt2 = pNode->getPt2();
						newOff2.m_ExtFin.pt3 = pNode->getPt3();
					}
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(pNode->getPt1(), pNode->getPt2(), pNode->getPt3(), FALSE);
			}

			count++;
		}
	}
	
	if (dat.kExtWalExist) {
		count = 0;
		pos = pExtWalUpList->GetHeadPosition();
		while(pos) {
			pNode = (WallRubberNode*)pExtWalUpList->GetNext(pos);

			stat = pNode->getMode();

			if (count == 0) 
				prevStat = stat;
			else if (count > 0) 
				nextStat = stat;

			if (stat == kLineWall) {
				if (bCreate == Adesk::kTrue) {
					if (count == 0) {
						rxEntity::createLine(prevExtWalUpId, pNode->getPt1(), pNode->getPt2(),
							dat.kExtWalLayer, dat.kExtWalColor);

						// 직선의 새로운 옵셋 좌표를 지정한다.
						newOff1.m_ExtWalUp.pt1 = pNode->getPt1();
						newOff1.m_ExtWalUp.pt2 = pNode->getPt2();
					}
					else if (count > 0) {
						rxEntity::createLine(nextExtWalUpId, pNode->getPt1(), pNode->getPt2(),
							dat.kExtWalLayer, dat.kExtWalColor);

						// 직선의 새로운 옵셋 좌표를 지정한다.
						newOff2.m_ExtWalUp.pt1 = pNode->getPt1();
						newOff2.m_ExtWalUp.pt2 = pNode->getPt2();
					}
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawLine(pNode->getPt1(), pNode->getPt2(), FALSE);
			}
			else if (stat == kArcWall) {
				if (bCreate == Adesk::kTrue) {
					if (count == 0) {
						rxEntity::createArc(prevExtWalUpId, pNode->getPt1(), pNode->getPt2(), pNode->getPt3(),
							dat.kExtWalLayer, dat.kExtWalColor);

						// 원호의 새로운 옵셋 좌표를 지정한다.
						newOff1.m_ExtWalUp.pt1 = pNode->getPt1();
						newOff1.m_ExtWalUp.pt2 = pNode->getPt2();
						newOff1.m_ExtWalUp.pt3 = pNode->getPt3();
					}
					else if (count > 0) {
						rxEntity::createArc(nextExtWalUpId, pNode->getPt1(), pNode->getPt2(), pNode->getPt3(),
							dat.kExtWalLayer, dat.kExtWalColor);

						// 원호의 새로운 옵셋 좌표를 지정한다.
						newOff2.m_ExtWalUp.pt1 = pNode->getPt1();
						newOff2.m_ExtWalUp.pt2 = pNode->getPt2();
						newOff2.m_ExtWalUp.pt3 = pNode->getPt3();
					}
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(pNode->getPt1(), pNode->getPt2(), pNode->getPt3(), FALSE);
			}

			count++;
		}

		count = 0;
		pos = pExtWalDnList->GetHeadPosition();
		while(pos) {
			pNode = (WallRubberNode*)pExtWalDnList->GetNext(pos);

			stat = pNode->getMode();
			if (stat == kLineWall) {
				if (bCreate == Adesk::kTrue) {
					if (count == 0) {
						// 1998.12.26 수정
						if (!dat.kIntWalExist)
							rxEntity::createLine(prevExtWalDnId, pNode->getPt1(), pNode->getPt2(),
								dat.kExtWalLayer, dat.kExtWalColor);
						else
							rxEntity::createLine(prevExtWalDnId, pNode->getPt1(), pNode->getPt2(),
								dat.kMidWalLayer, dat.kMidWalColor);

						// 직선의 새로운 옵셋 좌표를 지정한다.
						newOff1.m_ExtWalDn.pt1 = pNode->getPt1();
						newOff1.m_ExtWalDn.pt2 = pNode->getPt2();
					}
					else if (count > 0) {
						// 1998.12.26 수정
						if (!dat.kIntWalExist)
							rxEntity::createLine(nextExtWalDnId, pNode->getPt1(), pNode->getPt2(),
								dat.kExtWalLayer, dat.kExtWalColor);
						else
							rxEntity::createLine(nextExtWalDnId, pNode->getPt1(), pNode->getPt2(),
								dat.kMidWalLayer, dat.kMidWalColor);

						// 직선의 새로운 옵셋 좌표를 지정한다.
						newOff2.m_ExtWalDn.pt1 = pNode->getPt1();
						newOff2.m_ExtWalDn.pt2 = pNode->getPt2();
					}
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawLine(pNode->getPt1(), pNode->getPt2(), FALSE);
			}
			else if (stat == kArcWall) {
				if (bCreate == Adesk::kTrue) {
					if (count == 0) {
						// 1998.12.26 수정
						if (!dat.kIntWalExist)
							rxEntity::createArc(prevExtWalDnId, pNode->getPt1(), pNode->getPt2(), pNode->getPt3(),
								dat.kExtWalLayer, dat.kExtWalColor);
						else
							rxEntity::createArc(prevExtWalDnId, pNode->getPt1(), pNode->getPt2(), pNode->getPt3(),
								dat.kMidWalLayer, dat.kMidWalColor);

						// 원호의 새로운 옵셋 좌표를 지정한다.
						newOff1.m_ExtWalDn.pt1 = pNode->getPt1();
						newOff1.m_ExtWalDn.pt2 = pNode->getPt2();
						newOff1.m_ExtWalDn.pt3 = pNode->getPt3();
					}
					else if (count > 0) {
						// 1998.12.26 수정
						if (!dat.kIntWalExist)
							rxEntity::createArc(nextExtWalDnId, pNode->getPt1(), pNode->getPt2(), pNode->getPt3(),
								dat.kExtWalLayer, dat.kExtWalColor);
						else
							rxEntity::createArc(nextExtWalDnId, pNode->getPt1(), pNode->getPt2(), pNode->getPt3(),
								dat.kMidWalLayer, dat.kMidWalColor);

						// 원호의 새로운 옵셋 좌표를 지정한다.
						newOff2.m_ExtWalDn.pt1 = pNode->getPt1();
						newOff2.m_ExtWalDn.pt2 = pNode->getPt2();
						newOff2.m_ExtWalDn.pt3 = pNode->getPt3();
					}
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(pNode->getPt1(), pNode->getPt2(), pNode->getPt3(), FALSE);
			}

			count++;
		}		
	}
	
	if (dat.kIntWalExist) {
		count = 0;
		pos = pIntWalUpList->GetHeadPosition();
		while(pos) {
			pNode = (WallRubberNode*)pIntWalUpList->GetNext(pos);

			stat = pNode->getMode();
			if (stat == kLineWall) {
				if (bCreate == Adesk::kTrue) {
					if (count == 0) {
						// 1998.12.26 수정
						rxEntity::createLine(prevIntWalUpId, pNode->getPt1(), pNode->getPt2(),
							dat.kMidWalLayer, dat.kMidWalColor);

						// 직선의 새로운 옵셋 좌표를 지정한다.
						newOff1.m_IntWalUp.pt1 = pNode->getPt1();
						newOff1.m_IntWalUp.pt2 = pNode->getPt2();
					}
					else if (count > 0) {
						// 1998.12.26 수정
						rxEntity::createLine(nextIntWalUpId, pNode->getPt1(), pNode->getPt2(),
							dat.kMidWalLayer, dat.kMidWalColor);

						// 직선의 새로운 옵셋 좌표를 지정한다.
						newOff2.m_IntWalUp.pt1 = pNode->getPt1();
						newOff2.m_IntWalUp.pt2 = pNode->getPt2();
					}
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawLine(pNode->getPt1(), pNode->getPt2(), FALSE);
			}
			else if (stat == kArcWall) {
				if (bCreate == Adesk::kTrue) {
					if (count == 0) {
						// 1998.12.26 수정
						rxEntity::createArc(prevIntWalUpId, pNode->getPt1(), pNode->getPt2(), pNode->getPt3(),
							dat.kMidWalLayer, dat.kMidWalColor);

						// 원호의 새로운 옵셋 좌표를 지정한다.
						newOff1.m_IntWalUp.pt1 = pNode->getPt1();
						newOff1.m_IntWalUp.pt2 = pNode->getPt2();
						newOff1.m_IntWalUp.pt3 = pNode->getPt3();
					}
					else if (count > 0) {
						// 1998.12.26 수정
						rxEntity::createArc(nextIntWalUpId, pNode->getPt1(), pNode->getPt2(), pNode->getPt3(),
							dat.kMidWalLayer, dat.kMidWalColor);

						// 원호의 새로운 옵셋 좌표를 지정한다.
						newOff2.m_IntWalUp.pt1 = pNode->getPt1();
						newOff2.m_IntWalUp.pt2 = pNode->getPt2();
						newOff2.m_IntWalUp.pt3 = pNode->getPt3();
					}
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(pNode->getPt1(), pNode->getPt2(), pNode->getPt3(), FALSE);
			}

			count++;
		}

		count = 0;
		pos = pIntWalDnList->GetHeadPosition();
		while(pos) {
			pNode = (WallRubberNode*)pIntWalDnList->GetNext(pos);

			stat = pNode->getMode();
			if (stat == kLineWall) {
				if (bCreate == Adesk::kTrue) {
					if (count == 0) {
						rxEntity::createLine(prevIntWalDnId, pNode->getPt1(), pNode->getPt2(),
							dat.kIntWalLayer, dat.kIntWalColor);

						// 직선의 새로운 옵셋 좌표를 지정한다.
						newOff1.m_IntWalDn.pt1 = pNode->getPt1();
						newOff1.m_IntWalDn.pt2 = pNode->getPt2();
					}
					else if (count > 0) {
						rxEntity::createLine(nextIntWalDnId, pNode->getPt1(), pNode->getPt2(),
							dat.kIntWalLayer, dat.kIntWalColor);

						// 직선의 새로운 옵셋 좌표를 지정한다.
						newOff2.m_IntWalDn.pt1 = pNode->getPt1();
						newOff2.m_IntWalDn.pt2 = pNode->getPt2();
					}
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawLine(pNode->getPt1(), pNode->getPt2(), FALSE);
			}
			else if (stat == kArcWall) {
				if (bCreate == Adesk::kTrue) {
					if (count == 0) {
						rxEntity::createArc(prevIntWalDnId, pNode->getPt1(), pNode->getPt2(), pNode->getPt3(),
							dat.kIntWalLayer, dat.kIntWalColor);

						// 원호의 새로운 옵셋 좌표를 지정한다.
						newOff1.m_IntWalDn.pt1 = pNode->getPt1();
						newOff1.m_IntWalDn.pt2 = pNode->getPt2();
						newOff1.m_IntWalDn.pt3 = pNode->getPt3();
					}
					else if (count > 0) {
						rxEntity::createArc(nextIntWalDnId, pNode->getPt1(), pNode->getPt2(), pNode->getPt3(),
							dat.kIntWalLayer, dat.kIntWalColor);

						// 원호의 새로운 옵셋 좌표를 지정한다.
						newOff2.m_IntWalDn.pt1 = pNode->getPt1();
						newOff2.m_IntWalDn.pt2 = pNode->getPt2();
						newOff2.m_IntWalDn.pt3 = pNode->getPt3();
					}
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(pNode->getPt1(), pNode->getPt2(), pNode->getPt3(), FALSE);
			}

			count++;
		}
	}

	if (dat.kIntFinExist) {
		count = 0;
		pos = pIntFinList->GetHeadPosition();
		while(pos) {
			pNode = (WallRubberNode*)pIntFinList->GetNext(pos);

			stat = pNode->getMode();
			if (stat == kLineWall) {
				if (bCreate == Adesk::kTrue) {
					if (count == 0) {
						rxEntity::createLine(prevIntFinId, pNode->getPt1(), pNode->getPt2(),
							dat.kIntFinLayer, dat.kIntFinColor);

						// 직선의 새로운 옵셋 좌표를 지정한다.
						newOff1.m_IntFin.pt1 = pNode->getPt1();
						newOff1.m_IntFin.pt2 = pNode->getPt2();
					}
					else if (count > 0) {
						rxEntity::createLine(nextIntFinId, pNode->getPt1(), pNode->getPt2(),
							dat.kIntFinLayer, dat.kIntFinColor);

						// 직선의 새로운 옵셋 좌표를 지정한다.
						newOff2.m_IntFin.pt1 = pNode->getPt1();
						newOff2.m_IntFin.pt2 = pNode->getPt2();
					}
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawLine(pNode->getPt1(), pNode->getPt2(), FALSE);
			}
			else if (stat == kArcWall) {
				if (bCreate == Adesk::kTrue) {
					if (count == 0) {
						rxEntity::createArc(prevIntFinId, pNode->getPt1(), pNode->getPt2(), pNode->getPt3(),
							dat.kIntFinLayer, dat.kIntFinColor);

						// 원호의 새로운 옵셋 좌표를 지정한다.
						newOff1.m_IntFin.pt1 = pNode->getPt1();
						newOff1.m_IntFin.pt2 = pNode->getPt2();
						newOff1.m_IntFin.pt3 = pNode->getPt3();
					}
					else if (count > 0) {
						rxEntity::createArc(nextIntFinId, pNode->getPt1(), pNode->getPt2(), pNode->getPt3(),
							dat.kIntFinLayer, dat.kIntFinColor);

						// 원호의 새로운 옵셋 좌표를 지정한다.
						newOff2.m_IntFin.pt1 = pNode->getPt1();
						newOff2.m_IntFin.pt2 = pNode->getPt2();
						newOff2.m_IntFin.pt3 = pNode->getPt3();
					}
				}
				else if (bCreate == Adesk::kFalse)
					rxUtils::grdrawArc(pNode->getPt1(), pNode->getPt2(), pNode->getPt3(), FALSE);
			}

			count++;
		}		
	}

	// Cap process
	if (bCap == Adesk::kTrue) {
		if (prevStat == kLineWall && nextStat == kLineWall) {
			LineWallMoreCap(Adesk::kTrue, dat,
							prevExtFinId,
							prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
							prevIntFinId);
			LineWallMoreCap(Adesk::kFalse, dat,
							nextExtFinId,
							nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
							nextIntFinId);
		}
		else if (prevStat == kLineWall && nextStat == kArcWall) {			
			LineWallMoreCap(Adesk::kTrue, dat,
							prevExtFinId,
							prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
							prevIntFinId);
			ArcWallMoreCap(Adesk::kFalse, dat, newOff2,
						   nextExtFinId,
						   nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
						   nextIntFinId);
		}
		else if (prevStat == kArcWall && nextStat == kLineWall) {			
			ArcWallMoreCap(Adesk::kTrue, dat, newOff1,
						   prevExtFinId,
						   prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
						   prevIntFinId);
			LineWallMoreCap(Adesk::kFalse, dat,
							nextExtFinId,
							nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
							nextIntFinId);
		}
		else if (prevStat == kArcWall && nextStat == kArcWall) {			
			ArcWallMoreCap(Adesk::kTrue, dat, newOff1,
						   prevExtFinId,
						   prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
						   prevIntFinId);
			ArcWallMoreCap(Adesk::kFalse, dat, newOff2,
						   nextExtFinId,
						   nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
						   nextIntFinId);
		}
	}

	// Close process
	if (bClose == Adesk::kTrue) {
		pos = pPickList->FindIndex(0);
		prevNode = (WallPickNode*)pPickList->GetAt(pos);

		pos = pPickList->FindIndex(len);
		nextNode = (WallPickNode*)pPickList->GetAt(pos);
		
		// 1. kLineWall && kLineWall
		if (prevStat == kLineWall && nextStat == kLineWall) {
			LineLineClose(dat, newOff1, newOff2,
						  prevNode, nextNode,
						  prevExtFinId,
						  prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
						  prevIntFinId,
						  nextExtFinId,
						  nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
						  nextIntFinId);
		}
		// 2. kLineWall && kArcWall
		else if (prevStat == kLineWall && nextStat == kArcWall) {
			LineArcClose(dat, newOff1, newOff2,
						 prevNode, nextNode,
						 prevExtFinId,
						 prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
						 prevIntFinId,
						 nextExtFinId,
						 nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
						 nextIntFinId);
		}
		// 3. kArcWall && kLineWall
		else if (prevStat == kArcWall && nextStat == kLineWall) {
			ArcLineClose(dat, newOff1, newOff2,
						 prevNode, nextNode,
						 prevExtFinId,
						 prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
						 prevIntFinId,
						 nextExtFinId,
						 nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
						 nextIntFinId);
		}
		// 4. kArcWall && kArcWall
		else if (prevStat == kArcWall && nextStat == kArcWall) {
			ArcArcClose(dat, newOff1, newOff2,
						prevNode, nextNode,
						prevExtFinId,
						prevExtWalUpId, prevExtWalDnId, prevIntWalUpId, prevIntWalDnId,
						prevIntFinId,
						nextExtFinId,
						nextExtWalUpId, nextExtWalDnId, nextIntWalUpId, nextIntWalDnId,
						nextIntFinId);
		}
	}

	// Auto break process
	Acad::ErrorStatus es;
	BreakWallInfo firstInfo, secondInfo;

	if (dat.kAutoBreak == Adesk::kTrue && nAutoBreak == kMoreAutoBreak) {
		double ang;
		AcGePoint3d pt1, pt2;

		// 첫번째 벽체의 정보를 얻어온다.
		WallPickNode* pNode = (WallPickNode*)pPickList->GetHead();
		ang = rxGeo::angle(pNode->getPt1(), pNode->getPt2());
		rxGeo::polar(pNode->getPt1(), ang + rxGeo::kPi, dat.kExtWalWidth / 3, pt1);
		rxGeo::polar(pNode->getPt1(), ang, dat.kExtWalWidth / 3, pt2);
		GetBreakWallInfo(pt1, pt2, firstInfo);

		// 두번째 벽체의 정보를 얻어온다.
		pNode = (WallPickNode*)pPickList->GetTail();
		ang = rxGeo::angle(pNode->getPt2(), pNode->getPt1());
		rxGeo::polar(pNode->getPt2(), ang + rxGeo::kPi, dat.kExtWalWidth / 3, pt1);
		rxGeo::polar(pNode->getPt2(), ang, dat.kExtWalWidth / 3, pt2);
		GetBreakWallInfo(pt1, pt2, secondInfo);
	}

	if (dat.kAutoBreak && nAutoBreak == kMoreAutoBreak) {
		TCHAR option[2];  
		AcDbObjectId objId1, objId2, objId3;
		AcGePoint3d finFirstIpt1, finFirstIpt2, finSecondIpt1, finSecondIpt2;
		AcGePoint3d walFirstIpt1, walFirstIpt2, walFirstIpt3, walFirstIpt4;
		AcGePoint3d walSecondIpt1, walSecondIpt2, walSecondIpt3, walSecondIpt4;

		// 단일 벽체 처리
		if (dat.kExtWalExist && !dat.kIntWalExist) {
			// 벽체선들의 교차점을 계산한다.
			rxGeo::intersPt(prevExtWalUpId, firstInfo.kWalId, walFirstIpt1);
			rxGeo::intersPt(prevExtWalDnId, firstInfo.kWalId, walFirstIpt2);
			rxGeo::intersPt(nextExtWalUpId, secondInfo.kWalId, walSecondIpt1);
			rxGeo::intersPt(nextExtWalDnId, secondInfo.kWalId, walSecondIpt2);

			// 벽체선을 정리해 준다.
			es = rxEntity::modifyLine(prevExtWalUpId, walFirstIpt1, newOff1.m_ExtWalUp.pt2);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}
			es = rxEntity::modifyLine(prevExtWalDnId, walFirstIpt2, newOff1.m_ExtWalDn.pt2);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}
			es = rxEntity::modifyLine(nextExtWalUpId, walSecondIpt1, newOff2.m_ExtWalUp.pt1);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}
			es = rxEntity::modifyLine(nextExtWalDnId, walSecondIpt2, newOff2.m_ExtWalDn.pt1);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}

			// 기준 벽체와 레이어가 같은 경우에만 절단한다.
			if (firstInfo.kWalExist == Adesk::kTrue) {
				if (IsSameLayer(firstInfo.kWalId, prevExtWalUpId)) {
					if (dat.kMessageOnOff == Adesk::kTrue) {
						_tcscpy(option, _T("Y"));  
						ads_getstring(0, _T("\n>> First Wall Break <Yes> ? [Y]es/[N]o : "), option);  
						if (_tcscmp(option, _T("")) == 0)   
							_tcscpy(option, _T("Y"));  

						if (_tcscmp(option, _T("Y")) == 0 || _tcscmp(option, _T("y")) == 0)  
							rxEntity::breakLine(firstInfo.kWalId, walFirstIpt1, walFirstIpt2, objId1, objId2);
					}
					else {
						rxEntity::breakLine(firstInfo.kWalId, walFirstIpt1, walFirstIpt2, objId1, objId2);
					}
				}
			}

			if (secondInfo.kWalExist == Adesk::kTrue) {
				if (IsSameLayer(secondInfo.kWalId, nextExtWalUpId)) {
					if (dat.kMessageOnOff == Adesk::kTrue) {
						_tcscpy(option, _T("Y"));  
						ads_getstring(0, _T("\n>> Second Wall Break <Yes> ? [Y]es/[N]o : "), option);   
						if (_tcscmp(option, _T("")) == 0)   
							_tcscpy(option, _T("Y"));  

						if (_tcscmp(option, _T("Y")) == 0 || _tcscmp(option, _T("y")) == 0)  
							rxEntity::breakLine(secondInfo.kWalId, walSecondIpt1, walSecondIpt2, objId1, objId2);
					}
					else {
						rxEntity::breakLine(secondInfo.kWalId, walSecondIpt1, walSecondIpt2, objId1, objId2);
					}
				}
			}
			
			// 마감선들의 교차점을 계산한다.
			if (firstInfo.kFinExist) {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtWalUp.pt1, newOff1.m_ExtWalUp.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_ExtWalDn.pt1, newOff1.m_ExtWalDn.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtFin.pt1, newOff1.m_ExtFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_ExtWalDn.pt1, newOff1.m_ExtWalDn.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtWalUp.pt1, newOff1.m_ExtWalUp.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_IntFin.pt1, newOff1.m_IntFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtFin.pt1, newOff1.m_ExtFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_IntFin.pt1, newOff1.m_IntFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
			}
			else {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtWalUp.pt1, newOff1.m_ExtWalUp.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_ExtWalDn.pt1, newOff1.m_ExtWalDn.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtFin.pt1, newOff1.m_ExtFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_ExtWalDn.pt1, newOff1.m_ExtWalDn.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtWalUp.pt1, newOff1.m_ExtWalUp.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_IntFin.pt1, newOff1.m_IntFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtFin.pt1, newOff1.m_ExtFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_IntFin.pt1, newOff1.m_IntFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
			}

			if (secondInfo.kFinExist) {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtWalUp.pt1, newOff2.m_ExtWalUp.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_ExtWalDn.pt1, newOff2.m_ExtWalDn.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtFin.pt1, newOff2.m_ExtFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_ExtWalDn.pt1, newOff2.m_ExtWalDn.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtWalUp.pt1, newOff2.m_ExtWalUp.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_IntFin.pt1, newOff2.m_IntFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtFin.pt1, newOff2.m_ExtFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_IntFin.pt1, newOff2.m_IntFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
			}
			else {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtWalUp.pt1, newOff2.m_ExtWalUp.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_ExtWalDn.pt1, newOff2.m_ExtWalDn.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtFin.pt1, newOff2.m_ExtFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_ExtWalDn.pt1, newOff2.m_ExtWalDn.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtWalUp.pt1, newOff2.m_ExtWalUp.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_IntFin.pt1, newOff2.m_IntFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtFin.pt1, newOff2.m_ExtFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_IntFin.pt1, newOff2.m_IntFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
			}

			// 마감선을 정리해 준다.
			if (dat.kExtFinExist) {
				es = rxEntity::modifyLine(prevExtFinId, finFirstIpt1, newOff1.m_ExtFin.pt2);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
				es = rxEntity::modifyLine(nextExtFinId, finSecondIpt1, newOff2.m_ExtFin.pt1);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
			} 
			if (dat.kIntFinExist) {
				es = rxEntity::modifyLine(prevIntFinId, finFirstIpt2, newOff1.m_IntFin.pt2);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
				es = rxEntity::modifyLine(nextIntFinId, finSecondIpt2, newOff2.m_IntFin.pt1);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
			}
			
			if (firstInfo.kFinExist)
				rxEntity::breakLine(firstInfo.kFinId, finFirstIpt1, finFirstIpt2, objId1, objId2);
			if (secondInfo.kFinExist)
				rxEntity::breakLine(secondInfo.kFinId, finSecondIpt1, finSecondIpt2, objId1, objId2);
		}
		// 이중 벽체 처리
		else if (dat.kExtWalExist && dat.kIntWalExist) {
			// 벽체선들의 교차점을 계산한다.
			rxGeo::intersPt(prevExtWalUpId, firstInfo.kWalId, walFirstIpt1);
			rxGeo::intersPt(prevExtWalDnId, firstInfo.kWalId, walFirstIpt2);
			rxGeo::intersPt(prevIntWalUpId, firstInfo.kWalId, walFirstIpt3);
			rxGeo::intersPt(prevIntWalDnId, firstInfo.kWalId, walFirstIpt4);
			rxGeo::intersPt(nextExtWalUpId, secondInfo.kWalId, walSecondIpt1);
			rxGeo::intersPt(nextExtWalDnId, secondInfo.kWalId, walSecondIpt2);
			rxGeo::intersPt(nextIntWalUpId, secondInfo.kWalId, walSecondIpt3);
			rxGeo::intersPt(nextIntWalDnId, secondInfo.kWalId, walSecondIpt4);

			// 벽체선을 정리해 준다.
			es = rxEntity::modifyLine(prevExtWalUpId, walFirstIpt1, newOff1.m_ExtWalUp.pt2);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}
			es = rxEntity::modifyLine(prevExtWalDnId, walFirstIpt2, newOff1.m_ExtWalDn.pt2);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}
			es = rxEntity::modifyLine(prevIntWalUpId, walFirstIpt3, newOff1.m_IntWalUp.pt2);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));   
				return;
			}
			es = rxEntity::modifyLine(prevIntWalDnId, walFirstIpt4, newOff1.m_IntWalDn.pt2);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}
			es = rxEntity::modifyLine(nextExtWalUpId, walSecondIpt1, newOff2.m_ExtWalUp.pt1);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}
			es = rxEntity::modifyLine(nextExtWalDnId, walSecondIpt2, newOff2.m_ExtWalDn.pt1);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}
			es = rxEntity::modifyLine(nextIntWalUpId, walSecondIpt3, newOff2.m_IntWalUp.pt1);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}
			es = rxEntity::modifyLine(nextIntWalDnId, walSecondIpt4, newOff2.m_IntWalDn.pt1);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}

			// 기준벽체와 레이어가 같은 경우에만 절단한다.
			if (firstInfo.kWalExist == Adesk::kTrue) {
				if (IsSameLayer(firstInfo.kWalId, prevExtWalUpId)) {
					if (dat.kMessageOnOff == Adesk::kTrue) {
						_tcscpy(option, _T("Y"));  
						ads_getstring(0, _T("\n>> First Wall Break <Yes> ? [Y]es/[N]o : "), option);  
						if (_tcscmp(option, _T("")) == 0)   
							_tcscpy(option, _T("Y"));  

						if (_tcscmp(option, _T("Y")) == 0 || _tcscmp(option, _T("y")) == 0) {  
							rxEntity::breakLine(firstInfo.kWalId, 
								walFirstIpt1, walFirstIpt2, walFirstIpt3, walFirstIpt4, objId1, objId2, objId3);
							rxSymTbl::changeLayer(objId2, (LPCTSTR)dat.kMidWalLayer);
						}
					}
					else {
						rxEntity::breakLine(firstInfo.kWalId, 
							walFirstIpt1, walFirstIpt2, walFirstIpt3, walFirstIpt4, objId1, objId2, objId3);
						rxSymTbl::changeLayer(objId2, (LPCTSTR)dat.kMidWalLayer);
					}
				}
			}

			if (secondInfo.kWalExist == Adesk::kTrue) {
				if (IsSameLayer(secondInfo.kWalId, nextExtWalUpId)) {
					if (dat.kMessageOnOff == Adesk::kTrue) {
						_tcscpy(option, _T("Y"));  
						ads_getstring(0, _T("\n>> Second Wall Break <Yes> ? [Y]es/[N]o : "), option);  
						if (_tcscmp(option, _T("")) == 0)   
							_tcscpy(option, _T("Y"));  

						if (_tcscmp(option, _T("Y")) == 0 || _tcscmp(option, _T("y")) == 0) {  
							rxEntity::breakLine(secondInfo.kWalId, 
								walSecondIpt1, walSecondIpt2, walSecondIpt3, walSecondIpt4, objId1, objId2, objId3);
							rxSymTbl::changeLayer(objId2, (LPCTSTR)dat.kMidWalLayer);
						}
					}
					else {
						rxEntity::breakLine(secondInfo.kWalId, 
							walSecondIpt1, walSecondIpt2, walSecondIpt3, walSecondIpt4, objId1, objId2, objId3);
						rxSymTbl::changeLayer(objId2, (LPCTSTR)dat.kMidWalLayer);
					}
				}
			}

			// 마감선들의 교차점을 계산한다.
			if (firstInfo.kFinExist) {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtWalUp.pt1, newOff1.m_ExtWalUp.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_IntWalDn.pt1, newOff1.m_IntWalDn.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtFin.pt1, newOff1.m_ExtFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_IntWalDn.pt1, newOff1.m_IntWalDn.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtWalUp.pt1, newOff1.m_ExtWalUp.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_IntFin.pt1, newOff1.m_IntFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtFin.pt1, newOff1.m_ExtFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_IntFin.pt1, newOff1.m_IntFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
			}
			else {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtWalUp.pt1, newOff1.m_ExtWalUp.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_IntWalDn.pt1, newOff1.m_IntWalDn.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtFin.pt1, newOff1.m_ExtFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_IntWalDn.pt1, newOff1.m_IntWalDn.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtWalUp.pt1, newOff1.m_ExtWalUp.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_IntFin.pt1, newOff1.m_IntFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff1.m_ExtFin.pt1, newOff1.m_ExtFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(newOff1.m_IntFin.pt1, newOff1.m_IntFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
			}

			if (secondInfo.kFinExist) {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtWalUp.pt1, newOff2.m_ExtWalUp.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_IntWalDn.pt1, newOff2.m_IntWalDn.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtFin.pt1, newOff2.m_ExtFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_IntWalDn.pt1, newOff2.m_IntWalDn.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtWalUp.pt1, newOff2.m_ExtWalUp.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_IntFin.pt1, newOff2.m_IntFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtFin.pt1, newOff2.m_ExtFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_IntFin.pt1, newOff2.m_IntFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
			}
			else {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtWalUp.pt1, newOff2.m_ExtWalUp.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_IntWalDn.pt1, newOff2.m_IntWalDn.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtFin.pt1, newOff2.m_ExtFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_IntWalDn.pt1, newOff2.m_IntWalDn.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtWalUp.pt1, newOff2.m_ExtWalUp.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_IntFin.pt1, newOff2.m_IntFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(newOff2.m_ExtFin.pt1, newOff2.m_ExtFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(newOff2.m_IntFin.pt1, newOff2.m_IntFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
			}

			// 마감선을 정리해 준다.
			if (dat.kExtFinExist) {
				es = rxEntity::modifyLine(prevExtFinId, finFirstIpt1, newOff1.m_ExtFin.pt2);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
				es = rxEntity::modifyLine(nextExtFinId, finSecondIpt1, newOff2.m_ExtFin.pt1);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
			}
			if (dat.kIntFinExist) {
				es = rxEntity::modifyLine(prevIntFinId, finFirstIpt2, newOff1.m_IntFin.pt2);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
				es = rxEntity::modifyLine(nextIntFinId, finSecondIpt2, newOff2.m_IntFin.pt1);
				if (es != Acad::eOk) {
					AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
					return;
				}
			}

			if (firstInfo.kFinExist)
				rxEntity::breakLine(firstInfo.kFinId, finFirstIpt1, finFirstIpt2, objId1, objId2);
			if (secondInfo.kFinExist)
				rxEntity::breakLine(secondInfo.kFinId, finSecondIpt1, finSecondIpt2, objId1, objId2);
		}
	}

	// 할당했던 메모리를 해제한다.
	if (pExtFinList)
		delete pExtFinList;
	if (pExtWalUpList)
		delete pExtWalUpList;
	if (pExtWalDnList)
		delete pExtWalDnList;
	if (pIntWalUpList)
		delete pIntWalUpList;
	if (pIntWalDnList)
		delete pIntWalDnList;
	if (pIntFinList)
		delete pIntFinList;
}

void
LineWallRubberDraw(const kWallData dat, const WallOffsetPt off, const CObList* pPickList,
				   const Adesk::Boolean bCreate, const Adesk::Boolean bCap,
				   const AutoBreakType nAutoBreak)
{
	Acad::ErrorStatus es;
	WallIntersPt ipt;
	AcDbObjectId ExtFinId, ExtWalUpId, ExtWalDnId, IntWalUpId, IntWalDnId, IntFinId;
	BreakWallInfo firstInfo, secondInfo;

	if (dat.kAutoBreak == Adesk::kTrue && nAutoBreak == kOneAutoBreak) {
		double ang;
		AcGePoint3d pt1, pt2;

		WallPickNode* pNode = (WallPickNode*)pPickList->GetHead();
		//ang = rxGeo::angle(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2);
		ang = rxGeo::angle(pNode->getPt1(), pNode->getPt2());
	
		// 첫번째 벽체의 정보를 얻어온다.
		rxGeo::polar(off.m_ExtWalUp.pt1, ang + rxGeo::kPi, dat.kExtWalWidth / 3, pt1);
		rxGeo::polar(off.m_ExtWalUp.pt1, ang, dat.kExtWalWidth / 3, pt2);
		GetBreakWallInfo(pt1, pt2, firstInfo);
		
		// 두번째 벽체의 정보를 얻어온다.
		rxGeo::polar(off.m_ExtWalUp.pt2, ang, dat.kExtWalWidth / 3, pt1);
		rxGeo::polar(off.m_ExtWalUp.pt2, ang + rxGeo::kPi, dat.kExtWalWidth / 3, pt2);
		GetBreakWallInfo(pt1, pt2, secondInfo);
	}
	
	// 가상선을 그려준다.
	if (dat.kExtFinExist) {
		if (bCreate == Adesk::kTrue)
			rxEntity::createLine(ExtFinId, off.m_ExtFin.pt1, off.m_ExtFin.pt2, dat.kExtFinLayer);
		else if (bCreate == Adesk::kFalse)
			rxUtils::grdrawLine(off.m_ExtFin.pt1, off.m_ExtFin.pt2, FALSE);
	}
	
	if (dat.kExtWalExist) {
		if (bCreate == Adesk::kTrue) {
			rxEntity::createLine(ExtWalUpId, off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2, 
				dat.kExtWalLayer, dat.kExtWalColor);
			// 1998.12.26 수정
			if (!dat.kIntWalExist)
				rxEntity::createLine(ExtWalDnId, off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, 
					dat.kExtWalLayer, dat.kExtWalColor);
			else
				rxEntity::createLine(ExtWalDnId, off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, 
					dat.kMidWalLayer, dat.kMidWalColor);
		}
		else if (bCreate == Adesk::kFalse) {
			rxUtils::grdrawLine(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2, FALSE);
			rxUtils::grdrawLine(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, FALSE);
		}
	}
	
	if (dat.kIntWalExist) {
		if (bCreate == Adesk::kTrue) {
			// 1998.12.26 수정
			rxEntity::createLine(IntWalUpId, off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, 
				dat.kMidWalLayer, dat.kMidWalColor);
			rxEntity::createLine(IntWalDnId, off.m_IntWalDn.pt1, off.m_IntWalDn.pt2, 
				dat.kIntWalLayer, dat.kIntWalColor);
		}
		else if (bCreate == Adesk::kFalse) {
			rxUtils::grdrawLine(off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, FALSE);
			rxUtils::grdrawLine(off.m_IntWalDn.pt1, off.m_IntWalDn.pt2, FALSE);
		}
	}
	
	if (dat.kIntFinExist) {
		if (bCreate == Adesk::kTrue) 
			rxEntity::createLine(IntFinId, off.m_IntFin.pt1, off.m_IntFin.pt2, 
			dat.kIntFinLayer, dat.kIntFinColor);
		else if (bCreate == Adesk::kFalse)
			rxUtils::grdrawLine(off.m_IntFin.pt1, off.m_IntFin.pt2, FALSE);
	}

	// Cap process
	if (bCap == Adesk::kTrue)
		LineWallOneCap(dat, off, ExtFinId, ExtWalDnId, IntWalUpId, IntFinId);

	// Auto break process
	if (dat.kAutoBreak && nAutoBreak == kOneAutoBreak) {
		TCHAR option[2];   
		AcDbObjectId objId1, objId2, objId3;
		AcGePoint3d finFirstIpt1, finFirstIpt2, finSecondIpt1, finSecondIpt2;
		AcGePoint3d walFirstIpt1, walFirstIpt2, walFirstIpt3, walFirstIpt4;
		AcGePoint3d walSecondIpt1, walSecondIpt2, walSecondIpt3, walSecondIpt4;
		
		// 단일 벽체 처리
		if (dat.kExtWalExist && !dat.kIntWalExist) {
			// 벽체선들의 교차점을 계산한다.
			rxGeo::intersPt(ExtWalUpId, firstInfo.kWalId, walFirstIpt1);
			rxGeo::intersPt(ExtWalDnId, firstInfo.kWalId, walFirstIpt2);
			rxGeo::intersPt(ExtWalUpId, secondInfo.kWalId, walSecondIpt1);
			rxGeo::intersPt(ExtWalDnId, secondInfo.kWalId, walSecondIpt2);

			// 벽체선을 정리해 준다.
			es = rxEntity::modifyLine(ExtWalUpId, walFirstIpt1, walSecondIpt1);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}
			es = rxEntity::modifyLine(ExtWalDnId, walFirstIpt2, walSecondIpt2);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}
			
			// 기준 벽체와 레이어가 같은 경우에만 절단한다.
			if (firstInfo.kWalExist == Adesk::kTrue) {
				if (IsSameLayer(firstInfo.kWalId, ExtWalUpId)) {
					if (dat.kMessageOnOff == Adesk::kTrue) {
						_tcscpy(option, _T("Y"));  
						ads_getstring(0, _T("\n>> First Wall Break <Yes> ? [Y]es/[N]o : "), option);  
						if (_tcscmp(option, _T("")) == 0)   
							_tcscpy(option, _T("Y"));  

						if (_tcscmp(option, _T("Y")) == 0 || _tcscmp(option, _T("y")) == 0)  
							rxEntity::breakLine(firstInfo.kWalId, walFirstIpt1, walFirstIpt2, objId1, objId2);
					}
					else {
						rxEntity::breakLine(firstInfo.kWalId, walFirstIpt1, walFirstIpt2, objId1, objId2);
					}
				}
			}

			if (secondInfo.kWalExist == Adesk::kTrue) {
				// 1998.12.28 수정
				//if (IsSameLayer(secondInfo.kWalId, ExtWalDnId)) {
				if (IsSameLayer(secondInfo.kWalId, ExtWalUpId)) {
					if (dat.kMessageOnOff == Adesk::kTrue) {
						_tcscpy(option, _T("Y"));  
						ads_getstring(0, _T("\n>> Second Wall Break <Yes> ? [Y]es/[N]o : "), option);   
						if (_tcscmp(option, _T("")) == 0)    
							_tcscpy(option, _T("Y"));   

						if (_tcscmp(option, _T("Y")) == 0 || _tcscmp(option, _T("y")) == 0)   
							rxEntity::breakLine(secondInfo.kWalId, walSecondIpt1, walSecondIpt2, objId1, objId2);
					}
					else {
						rxEntity::breakLine(secondInfo.kWalId, walSecondIpt1, walSecondIpt2, objId1, objId2);
					}
				}
			}
			
			// 마감선들의 교차점을 계산한다.
			if (firstInfo.kFinExist) {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
			}
			else {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {					
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
			}
			
			if (secondInfo.kFinExist) {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
			}
			else {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {					
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
			}

			// 마감선을 정리해 준다.
			if (dat.kExtFinExist)
				rxEntity::modifyLine(ExtFinId, finFirstIpt1, finSecondIpt1);
			if (dat.kIntFinExist)
				rxEntity::modifyLine(IntFinId, finFirstIpt2, finSecondIpt2);
			if (firstInfo.kFinExist)
				rxEntity::breakLine(firstInfo.kFinId, finFirstIpt1, finFirstIpt2, objId1, objId2);
			if (secondInfo.kFinExist)
				rxEntity::breakLine(secondInfo.kFinId, finSecondIpt1, finSecondIpt2, objId1, objId2);
		}
		// 이중 벽체 처리
		else if (dat.kExtWalExist && dat.kIntWalExist) {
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
			es = rxEntity::modifyLine(ExtWalUpId, walFirstIpt1, walSecondIpt1);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}
			es = rxEntity::modifyLine(ExtWalDnId, walFirstIpt2, walSecondIpt2);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}
			es = rxEntity::modifyLine(IntWalUpId, walFirstIpt3, walSecondIpt3);
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}
			es = rxEntity::modifyLine(IntWalDnId, walFirstIpt4, walSecondIpt4);			
			if (es != Acad::eOk) {
				AfxMessageBox(_T("벽체를 자동 절단할 수 없습니다."));  
				return;
			}
			
			// 기준 벽체와 레이어가 같은 경우에만 절단한다.
			if (firstInfo.kWalExist == Adesk::kTrue) {
				if (IsSameLayer(firstInfo.kWalId, ExtWalUpId)) {
					if (dat.kMessageOnOff == Adesk::kTrue) {
						_tcscpy(option, _T("Y"));  
						ads_getstring(0, _T("\n>> First Wall Break <Yes> ? [Y]es/[N]o : "), option);  
						if (_tcscmp(option, _T("")) == 0)   
							_tcscpy(option, _T("Y"));  

						if (_tcscmp(option, _T("Y")) == 0 || _tcscmp(option, _T("y")) == 0) {  
							rxEntity::breakLine(firstInfo.kWalId, 
								walFirstIpt1, walFirstIpt2, walFirstIpt3, walFirstIpt4, objId1, objId2, objId3);
							rxSymTbl::changeLayer(objId2, (LPCTSTR)dat.kMidWalLayer);
						}
					}
					else {
						rxEntity::breakLine(firstInfo.kWalId, 
							walFirstIpt1, walFirstIpt2, walFirstIpt3, walFirstIpt4, objId1, objId2, objId3);
						rxSymTbl::changeLayer(objId2, (LPCTSTR)dat.kMidWalLayer);
					}
				}
			}

			if (secondInfo.kWalExist == Adesk::kTrue) {
				// 1998.12.27 수정
				//if (IsSameLayer(secondInfo.kWalId, ExtWalDnId)) {
				if (IsSameLayer(secondInfo.kWalId, ExtWalUpId)) {
					if (dat.kMessageOnOff == Adesk::kTrue) {
						_tcscpy(option, _T("Y"));  
						ads_getstring(0, _T("\n>> Second Wall Break <Yes> ? [Y]es/[N]o : "), option);  
						if (_tcscmp(option, _T("")) == 0)   
							_tcscpy(option, _T("Y"));  

						if (_tcscmp(option, _T("Y")) == 0 || _tcscmp(option, _T("y")) == 0) {  
							rxEntity::breakLine(secondInfo.kWalId, 
								walSecondIpt1, walSecondIpt2, walSecondIpt3, walSecondIpt4, objId1, objId2, objId3);
							rxSymTbl::changeLayer(objId2, (LPCTSTR)dat.kMidWalLayer);
						}
					}
					else {
						rxEntity::breakLine(secondInfo.kWalId, 
							walSecondIpt1, walSecondIpt2, walSecondIpt3, walSecondIpt4, objId1, objId2, objId3);
						rxSymTbl::changeLayer(objId2, (LPCTSTR)dat.kMidWalLayer);
					}
				}
			}
			
			// 마감선들의 교차점을 계산한다.
			if (firstInfo.kFinExist) {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_IntWalDn.pt1, off.m_IntWalDn.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_IntWalDn.pt1, off.m_IntWalDn.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						firstInfo.kFinPt1, firstInfo.kFinPt2, finFirstIpt2);
				}
			}
			else {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_IntWalDn.pt1, off.m_IntWalDn.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_IntWalDn.pt1, off.m_IntWalDn.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {					
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						firstInfo.kWalPt1, firstInfo.kWalPt2, finFirstIpt2);
				}
			}
			
			if (secondInfo.kFinExist) {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_IntWalDn.pt1, off.m_IntWalDn.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_IntWalDn.pt1, off.m_IntWalDn.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						secondInfo.kFinPt1, secondInfo.kFinPt2, finSecondIpt2);
				}
			}
			else {
				if (!dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_IntWalDn.pt1, off.m_IntWalDn.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && !dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_IntWalDn.pt1, off.m_IntWalDn.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
				else if (!dat.kExtFinExist && dat.kIntFinExist) {
					rxGeo::intersPt(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
				else if (dat.kExtFinExist && dat.kIntFinExist) {					
					rxGeo::intersPt(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt1);
					rxGeo::intersPt(off.m_IntFin.pt1, off.m_IntFin.pt2,
						secondInfo.kWalPt1, secondInfo.kWalPt2, finSecondIpt2);
				}
			}

			// 마감선을 정리해 준다.
			if (dat.kExtFinExist)
				rxEntity::modifyLine(ExtFinId, finFirstIpt1, finSecondIpt1);
			if (dat.kIntFinExist)
				rxEntity::modifyLine(IntFinId, finFirstIpt2, finSecondIpt2);
			if (firstInfo.kFinExist)
				rxEntity::breakLine(firstInfo.kFinId, finFirstIpt1, finFirstIpt2, objId1, objId2);			
			if (secondInfo.kFinExist)
				rxEntity::breakLine(secondInfo.kFinId, finSecondIpt1, finSecondIpt2, objId1, objId2);
		}
	}
}

void
LineWallOneCap(const kWallData dat, const WallOffsetPt off,
			   const AcDbObjectId ExtFinId, const AcDbObjectId ExtWalId,
			   const AcDbObjectId IntWalId, const AcDbObjectId IntFinId)
{
	Adesk::Int16 finWidth, walWidth;

	if (dat.kExtWalExist && !dat.kIntWalExist) {
		rxEntity::createLine(off.m_ExtWalUp.pt1, off.m_ExtWalDn.pt1,
			dat.kExtWalLayer, dat.kExtWalColor);
		rxEntity::createLine(off.m_ExtWalUp.pt2, off.m_ExtWalDn.pt2,
			dat.kExtWalLayer, dat.kExtWalColor);

		if (dat.kExtFinExist && !dat.kIntFinExist) {
			finWidth = dat.kExtFinWidth;
			walWidth = (Adesk::Int16)(dat.kExtFinWidth + dat.kExtWalWidth);
			LineWallOneCapProc1(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
								finWidth, walWidth, ExtFinId,
								off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
								dat.kExtFinLayer, dat.kExtFinColor, 
								Adesk::kTrue);
		}
		else if (!dat.kExtFinExist && dat.kIntFinExist) {
			finWidth = dat.kIntFinWidth;
			walWidth = (Adesk::Int16)(dat.kIntFinWidth + dat.kExtWalWidth);
			LineWallOneCapProc1(off.m_IntFin.pt1, off.m_IntFin.pt2,
								finWidth, walWidth, IntFinId,
								off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
								dat.kIntFinLayer, dat.kIntFinColor,
								Adesk::kFalse);
		}
		else if (dat.kExtFinExist && dat.kIntFinExist) {
			LineWallOneCapProc2(dat, 
							    off.m_ExtFin.pt1, off.m_ExtFin.pt2, 
								off.m_IntFin.pt1, off.m_IntFin.pt2,
								ExtFinId, IntFinId,
								dat.kExtFinLayer, dat.kExtFinColor, 
								dat.kIntFinLayer, dat.kIntFinColor);
		}
	}
	else if(dat.kExtWalExist && dat.kIntWalExist) {
		rxEntity::createLine(off.m_ExtWalUp.pt1, off.m_IntWalDn.pt1,
			dat.kExtWalLayer, dat.kExtWalColor);
		rxEntity::createLine(off.m_ExtWalUp.pt2, off.m_IntWalDn.pt2,
			dat.kExtWalLayer, dat.kExtWalColor);

		if (!dat.kExtFinExist && !dat.kIntFinExist) {
			// 1998.12.28 수정
			/*LineWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
								off.m_IntWalUp.pt1, off.m_IntWalUp.pt2,
								dat.kExtWalWidth, dat.kExtWalWidth, ExtWalId, IntWalId,
								dat.kExtWalLayer, dat.kExtWalColor);*/
			LineWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
								off.m_IntWalUp.pt1, off.m_IntWalUp.pt2,
								dat.kExtWalWidth, dat.kExtWalWidth, ExtWalId, IntWalId,
								dat.kMidWalLayer, dat.kMidWalColor);
		}
		else if (dat.kExtFinExist && !dat.kIntFinExist) {
			finWidth = dat.kExtFinWidth;
			walWidth = (Adesk::Int16)(dat.kExtFinWidth + dat.kExtWalWidth + dat.kMidWalWidth + dat.kIntWalWidth);
			LineWallOneCapProc1(off.m_ExtFin.pt1, off.m_ExtFin.pt2,
								finWidth, walWidth, ExtFinId, 
								off.m_IntWalDn.pt1, off.m_IntWalDn.pt2,
								dat.kExtFinLayer, dat.kExtFinColor,
								Adesk::kTrue);
			// 1998.12.28 수정
			/*LineWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
								off.m_IntWalUp.pt1, off.m_IntWalUp.pt2,
								dat.kExtWalWidth, dat.kExtWalWidth, ExtWalId, IntWalId,
								dat.kExtWalLayer, dat.kExtWalColor);*/
			LineWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
								off.m_IntWalUp.pt1, off.m_IntWalUp.pt2,
								dat.kExtWalWidth, dat.kExtWalWidth, ExtWalId, IntWalId,
								dat.kMidWalLayer, dat.kMidWalColor);
		}
		else if (!dat.kExtFinExist && dat.kIntFinExist) {
			finWidth = dat.kIntFinWidth;
			walWidth = (Adesk::Int16)(dat.kIntFinWidth + dat.kIntWalWidth + dat.kMidWalWidth + dat.kExtWalWidth);
			LineWallOneCapProc1(off.m_IntFin.pt1, off.m_IntFin.pt2,
								finWidth, walWidth, IntFinId,
								off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2,
								dat.kIntFinLayer, dat.kIntFinColor,
								Adesk::kFalse);
			// 1998.12.28 수정
			/*LineWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
								off.m_IntWalUp.pt1, off.m_IntWalUp.pt2,
								dat.kExtWalWidth, dat.kIntWalWidth, ExtWalId, IntWalId,
								dat.kExtWalLayer, dat.kIntWalColor);*/
			LineWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
								off.m_IntWalUp.pt1, off.m_IntWalUp.pt2,
								dat.kExtWalWidth, dat.kIntWalWidth, ExtWalId, IntWalId,
								dat.kMidWalLayer, dat.kMidWalColor);
		}
		else if (dat.kExtFinExist && dat.kIntFinExist) {
			LineWallOneCapProc2(dat,
								off.m_ExtFin.pt1, off.m_ExtFin.pt2, 
								off.m_IntFin.pt1, off.m_IntFin.pt2,
								ExtFinId, IntFinId,
								dat.kExtFinLayer, dat.kExtFinColor, 
								dat.kIntFinLayer, dat.kIntFinColor);
			// 1998.12.28 수정
			/*LineWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
								off.m_IntWalUp.pt1, off.m_IntWalUp.pt2,
								dat.kExtWalWidth, dat.kIntWalWidth, ExtWalId, IntWalId,
								dat.kExtWalLayer, dat.kIntWalColor);*/
			LineWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2,
								off.m_IntWalUp.pt1, off.m_IntWalUp.pt2,
								dat.kExtWalWidth, dat.kIntWalWidth, ExtWalId, IntWalId,
								dat.kMidWalLayer, dat.kMidWalColor);
		}
	}
}

void
LineWallOneCapProc1(const AcGePoint3d bpt1, const AcGePoint3d bpt2,
					const Adesk::Int16 finWidth, const Adesk::Int16 walWidth, AcDbObjectId objId, 
					const AcGePoint3d tpt1, const AcGePoint3d tpt2,
					const CString FinLayer, const Adesk::Int16 FinColor,
					const Adesk::Boolean bToggle)
{
	double ang;
	AcGePoint3d spt, ept, tpt;

	ang = rxGeo::angle(bpt1, bpt2);

	rxGeo::polar(bpt1, ang + rxGeo::kRad180, finWidth, spt);
	rxGeo::polar(bpt2, ang, finWidth, ept);
	rxEntity::modifyLine(objId, spt, ept);
	
	if (bToggle == Adesk::kTrue)
		rxGeo::polar(spt, ang - rxGeo::kRad90, walWidth, tpt);
	else if (bToggle == Adesk::kFalse)
		rxGeo::polar(spt, ang + rxGeo::kRad90, walWidth, tpt);
	rxEntity::createLine(spt, tpt, FinLayer, FinColor);
	rxEntity::createLine(tpt, tpt1, FinLayer, FinColor);

	if (bToggle == Adesk::kTrue)
		rxGeo::polar(ept, ang - rxGeo::kRad90, walWidth, tpt);
	else if (bToggle == Adesk::kFalse)
		rxGeo::polar(ept, ang + rxGeo::kRad90, walWidth, tpt);
	rxEntity::createLine(ept, tpt, FinLayer, FinColor);
	rxEntity::createLine(tpt, tpt2, FinLayer, FinColor);
}

void
LineWallOneCapProc2(const kWallData dat, 
					const AcGePoint3d bpt1, const AcGePoint3d bpt2,
					const AcGePoint3d bpt3, const AcGePoint3d bpt4,
					AcDbObjectId ExtFinId, AcDbObjectId IntFinId,
					const CString ExtFinLayer, const Adesk::Int16 ExtFinColor,
					const CString IntFinLayer, const Adesk::Int16 IntFinColor)
{
	double ang;
	Adesk::Int16 width;
	AcGePoint3d spt1, ept1, spt2, ept2;

	ang = rxGeo::angle(bpt1, bpt2);
	width = dat.kExtFinWidth >= dat.kIntFinWidth ? dat.kExtFinWidth : dat.kIntFinWidth;

	rxGeo::polar(bpt1, ang + rxGeo::kRad180, width, spt1);
	rxGeo::polar(bpt2, ang, width, ept1);
	rxEntity::modifyLine(ExtFinId, spt1, ept1);

	rxGeo::polar(bpt3, ang + rxGeo::kRad180, width, spt2);
	rxGeo::polar(bpt4, ang, width, ept2);
	rxEntity::modifyLine(IntFinId, spt2, ept2);

	if (dat.kExtFinWidth >= dat.kIntFinWidth) {
		rxEntity::createLine(spt1, spt2, ExtFinLayer, ExtFinColor);
		rxEntity::createLine(ept1, ept2, ExtFinLayer, ExtFinColor);
	}
	else {	
		rxEntity::createLine(spt1, spt2, IntFinLayer, IntFinColor);
		rxEntity::createLine(ept1, ept2, IntFinLayer, IntFinColor);
	}
}

void
LineWallOneCapProc3(const AcGePoint3d bpt1, const AcGePoint3d bpt2,
					const AcGePoint3d bpt3, const AcGePoint3d bpt4,
					const Adesk::Int16 ExtWidth, const Adesk::Int16 IntWidth, 
					AcDbObjectId ExtWalId, AcDbObjectId IntWalId,
					const CString WalLayer, const Adesk::Int16 WalColor)
{
	double ang, dist;
	AcGePoint3d spt1, ept1, spt2, ept2;

	ang = rxGeo::angle(bpt1, bpt2);
	dist = ExtWidth >= IntWidth ? ExtWidth : IntWidth;

	rxGeo::polar(bpt1, ang, dist, spt1);
	rxGeo::polar(bpt2, ang + rxGeo::kRad180, dist, ept1);
	rxEntity::modifyLine(ExtWalId, spt1, ept1);

	rxGeo::polar(bpt3, ang, dist, spt2);
	rxGeo::polar(bpt4, ang + rxGeo::kRad180, dist, ept2);
	rxEntity::modifyLine(IntWalId, spt2, ept2);

	rxEntity::createLine(spt1, spt2, WalLayer, WalColor);
	rxEntity::createLine(ept1, ept2, WalLayer, WalColor);
}					

void
LineWallMoreCap(const Adesk::Boolean bFront, const kWallData dat,
				const AcDbObjectId ExtFinId,
				const AcDbObjectId ExtWalUpId, const AcDbObjectId ExtWalDnId,
				const AcDbObjectId IntWalUpId, const AcDbObjectId IntWalDnId,
				const AcDbObjectId IntFinId)
{
	Adesk::Int16 finWidth, walWidth;
	
	if (dat.kExtWalExist && !dat.kIntWalExist) {
		AcDbLine* pExtWalUp = new AcDbLine;
		pExtWalUp = (AcDbLine*)rxUtils::openAcDbEntity(ExtWalUpId, AcDb::kForWrite);
		AcDbLine* pExtWalDn = new AcDbLine;
		pExtWalDn = (AcDbLine*)rxUtils::openAcDbEntity(ExtWalDnId, AcDb::kForWrite);

		if (bFront == Adesk::kTrue) {
			rxEntity::createLine(pExtWalUp->startPoint(), pExtWalDn->startPoint(), 
				dat.kExtWalLayer, dat.kExtWalColor);
		}
		else if (bFront == Adesk::kFalse) {
			rxEntity::createLine(pExtWalUp->endPoint(), pExtWalDn->endPoint(),
				dat.kExtWalLayer, dat.kExtWalColor);
		}

		if (dat.kExtFinExist && !dat.kIntFinExist) {			
			AcDbLine* pExtFin = new AcDbLine;
			pExtFin = (AcDbLine*)rxUtils::openAcDbEntity(ExtFinId, AcDb::kForWrite);

			finWidth = dat.kExtFinWidth;
			walWidth = (Adesk::Int16)(dat.kExtFinWidth + dat.kExtWalWidth);
			LineWallMoreCapProc1(pExtFin->startPoint(), pExtFin->endPoint(),
								 finWidth, walWidth, pExtFin,
								 pExtWalDn->startPoint(), pExtWalDn->endPoint(),
								 dat.kExtFinLayer, dat.kExtFinColor,
								 Adesk::kTrue, bFront);

			pExtFin->close();
		}
		else if(!dat.kExtFinExist && dat.kIntFinExist) {
			AcDbLine* pIntFin = new AcDbLine;
			pIntFin = (AcDbLine*)rxUtils::openAcDbEntity(IntFinId, AcDb::kForWrite);

			finWidth = dat.kIntFinWidth;
			walWidth = (Adesk::Int16)(dat.kIntFinWidth + dat.kExtWalWidth);
			LineWallMoreCapProc1(pIntFin->startPoint(), pIntFin->endPoint(),
								 finWidth, walWidth, pIntFin,
								 pExtWalUp->startPoint(), pExtWalUp->endPoint(),
								 dat.kIntFinLayer, dat.kIntFinColor,
								 Adesk::kFalse, bFront);

			pIntFin->close();
		}
		else if (dat.kExtFinExist && dat.kIntFinExist) {
			AcDbLine* pExtFin = new AcDbLine;
			pExtFin = (AcDbLine*)rxUtils::openAcDbEntity(ExtFinId, AcDb::kForWrite);
			AcDbLine* pIntFin = new AcDbLine;
			pIntFin = (AcDbLine*)rxUtils::openAcDbEntity(IntFinId, AcDb::kForWrite);

			LineWallMoreCapProc2(dat,
								 pExtFin->startPoint(), pExtFin->endPoint(),
								 pIntFin->startPoint(), pIntFin->endPoint(),
								 pExtFin, pIntFin,
								 dat.kExtFinLayer, dat.kExtFinColor, 
								 dat.kIntFinLayer, dat.kIntFinColor,
								 bFront);

			pExtFin->close();
			pIntFin->close();
		}

		pExtWalUp->close();
		pExtWalDn->close();
	}
	else if (dat.kExtWalExist && dat.kIntWalExist) {
		AcDbLine* pExtWalUp = new AcDbLine;
		pExtWalUp = (AcDbLine*)rxUtils::openAcDbEntity(ExtWalUpId, AcDb::kForWrite);
		AcDbLine* pIntWalDn = new AcDbLine;
		pIntWalDn = (AcDbLine*)rxUtils::openAcDbEntity(IntWalDnId, AcDb::kForWrite);

		if (bFront == Adesk::kTrue) {
			rxEntity::createLine(pExtWalUp->startPoint(), pIntWalDn->startPoint(), 
				dat.kIntWalLayer, dat.kIntWalColor);
		}
		else if (bFront == Adesk::kFalse) {
			rxEntity::createLine(pExtWalUp->endPoint(), pIntWalDn->endPoint(),
				dat.kIntWalLayer, dat.kIntWalColor);
		}

		if (!dat.kExtFinExist && !dat.kIntFinExist) {
			AcDbLine* pExtWalDn = new AcDbLine;
			pExtWalDn = (AcDbLine*)rxUtils::openAcDbEntity(ExtWalDnId, AcDb::kForWrite);
			AcDbLine* pIntWalUp = new AcDbLine;
			pIntWalUp = (AcDbLine*)rxUtils::openAcDbEntity(IntWalUpId, AcDb::kForWrite);

			// 1998.12.28 수정
			/*LineWallMoreCapProc3(pExtWalDn->startPoint(), pExtWalDn->endPoint(),
								 pIntWalUp->startPoint(), pIntWalUp->endPoint(),
								 dat.kExtWalWidth, dat.kIntWalWidth, pExtWalDn, pIntWalUp,
								 dat.kExtWalLayer, dat.kExtWalColor, 
								 bFront);*/
			LineWallMoreCapProc3(pExtWalDn->startPoint(), pExtWalDn->endPoint(),
								 pIntWalUp->startPoint(), pIntWalUp->endPoint(),
								 dat.kExtWalWidth, dat.kIntWalWidth, pExtWalDn, pIntWalUp,
								 dat.kMidWalLayer, dat.kMidWalColor, 
								 bFront);

			pExtWalDn->close();
			pIntWalUp->close();
		}
		else if (dat.kExtFinExist && !dat.kIntFinExist) {
			AcDbLine* pExtFin = new AcDbLine;
			pExtFin = (AcDbLine*)rxUtils::openAcDbEntity(ExtFinId, AcDb::kForWrite);

			finWidth = dat.kExtFinWidth;
			walWidth = (Adesk::Int16)(dat.kExtFinWidth + dat.kExtWalWidth + dat.kMidWalWidth + dat.kIntWalWidth);
			LineWallMoreCapProc1(pExtFin->startPoint(), pExtFin->endPoint(),
								 finWidth, walWidth, pExtFin,
								 pIntWalDn->startPoint(), pIntWalDn->endPoint(),
								 dat.kExtFinLayer, dat.kExtFinColor,
								 Adesk::kTrue, bFront);

			AcDbLine* pExtWalDn = new AcDbLine;
			pExtWalDn = (AcDbLine*)rxUtils::openAcDbEntity(ExtWalDnId, AcDb::kForWrite);
			AcDbLine* pIntWalUp = new AcDbLine;
			pIntWalUp = (AcDbLine*)rxUtils::openAcDbEntity(IntWalUpId, AcDb::kForWrite);

			// 1998.12.28 수정
			/*LineWallMoreCapProc3(pExtWalDn->startPoint(), pExtWalDn->endPoint(),
								 pIntWalUp->startPoint(), pIntWalUp->endPoint(),
								 dat.kExtWalWidth, dat.kExtWalWidth, pExtWalDn, pIntWalUp,
								 dat.kExtWalLayer, dat.kExtWalColor,
								 bFront);*/
			LineWallMoreCapProc3(pExtWalDn->startPoint(), pExtWalDn->endPoint(),
								 pIntWalUp->startPoint(), pIntWalUp->endPoint(),
								 dat.kExtWalWidth, dat.kExtWalWidth, pExtWalDn, pIntWalUp,
								 dat.kMidWalLayer, dat.kMidWalColor,
								 bFront);

			pExtFin->close();
			pExtWalDn->close();
			pIntWalUp->close();
		}
		else if(!dat.kExtFinExist && dat.kIntFinExist) {
			AcDbLine* pIntFin = new AcDbLine;
			pIntFin = (AcDbLine*)rxUtils::openAcDbEntity(IntFinId, AcDb::kForWrite);

			finWidth = dat.kIntFinWidth;
			walWidth = (Adesk::Int16)(dat.kIntFinWidth + dat.kIntWalWidth + dat.kMidWalWidth + dat.kExtWalWidth);
			LineWallMoreCapProc1(pIntFin->startPoint(), pIntFin->endPoint(),
								 finWidth, walWidth, pIntFin,
								 pExtWalUp->startPoint(), pExtWalUp->endPoint(),
								 dat.kIntFinLayer, dat.kIntFinColor,
								 Adesk::kFalse, bFront);

			AcDbLine* pExtWalDn = new AcDbLine;
			pExtWalDn = (AcDbLine*)rxUtils::openAcDbEntity(ExtWalDnId, AcDb::kForWrite);
			AcDbLine* pIntWalUp = new AcDbLine;
			pIntWalUp = (AcDbLine*)rxUtils::openAcDbEntity(IntWalUpId, AcDb::kForWrite);

			// 1998.12.28 수정
			/*LineWallMoreCapProc3(pExtWalDn->startPoint(), pExtWalDn->endPoint(),
								 pIntWalUp->startPoint(), pIntWalUp->endPoint(),
								 dat.kExtWalWidth, dat.kExtWalWidth, pExtWalDn, pIntWalUp,
								 dat.kExtWalLayer, dat.kExtWalColor,
								 bFront);*/
			LineWallMoreCapProc3(pExtWalDn->startPoint(), pExtWalDn->endPoint(),
								 pIntWalUp->startPoint(), pIntWalUp->endPoint(),
								 dat.kExtWalWidth, dat.kExtWalWidth, pExtWalDn, pIntWalUp,
								 dat.kMidWalLayer, dat.kMidWalColor,
								 bFront);

			pIntFin->close();
			pExtWalDn->close();
			pIntWalUp->close();
		}
		else if (dat.kExtFinExist && dat.kIntFinExist) {
			AcDbLine* pExtFin = new AcDbLine;
			pExtFin = (AcDbLine*)rxUtils::openAcDbEntity(ExtFinId, AcDb::kForWrite);
			AcDbLine* pIntFin = new AcDbLine;
			pIntFin = (AcDbLine*)rxUtils::openAcDbEntity(IntFinId, AcDb::kForWrite);

			LineWallMoreCapProc2(dat,
								 pExtFin->startPoint(), pExtFin->endPoint(),
								 pIntFin->startPoint(), pIntFin->endPoint(),
								 pExtFin, pIntFin,
								 dat.kExtFinLayer, dat.kExtFinColor, 
								 dat.kIntFinLayer, dat.kIntFinColor,
								 bFront);

			AcDbLine* pExtWalDn = new AcDbLine;
			pExtWalDn = (AcDbLine*)rxUtils::openAcDbEntity(ExtWalDnId, AcDb::kForWrite);
			AcDbLine* pIntWalUp = new AcDbLine;
			pIntWalUp = (AcDbLine*)rxUtils::openAcDbEntity(IntWalUpId, AcDb::kForWrite);

			// 1998.12.28 수정
			/*LineWallMoreCapProc3(pExtWalDn->startPoint(), pExtWalDn->endPoint(),
								 pIntWalUp->startPoint(), pIntWalUp->endPoint(),
								 dat.kExtWalWidth, dat.kExtWalWidth, pExtWalDn, pIntWalUp,
								 dat.kExtWalLayer, dat.kExtWalColor,
								 bFront);*/
			LineWallMoreCapProc3(pExtWalDn->startPoint(), pExtWalDn->endPoint(),
								 pIntWalUp->startPoint(), pIntWalUp->endPoint(),
								 dat.kExtWalWidth, dat.kExtWalWidth, pExtWalDn, pIntWalUp,
								 dat.kMidWalLayer, dat.kMidWalColor,
								 bFront);

			pExtFin->close();
			pIntFin->close();
			pExtWalDn->close();
			pIntWalUp->close();
		}

		pExtWalUp->close();
		pIntWalDn->close();
	}
}

void
LineWallMoreCapProc1(const AcGePoint3d bpt1, const AcGePoint3d bpt2,
					 const Adesk::Int16 finWidth, const Adesk::Int16 walWidth, AcDbLine* pLine, 
					 const AcGePoint3d tpt1, const AcGePoint3d tpt2,
					 const CString FinLayer, const Adesk::Int16 FinColor,
					 const Adesk::Boolean bToggle, const Adesk::Boolean bFront)
{
	double ang;
	AcGePoint3d spt, ept, tpt;

	ang = rxGeo::angle(bpt1, bpt2);

	if (bFront == Adesk::kTrue) {
		rxGeo::polar(bpt1, ang + rxGeo::kRad180, finWidth, spt);
		ept = bpt2;
	}
	else if (bFront == Adesk::kFalse) {
		spt = bpt1;
		rxGeo::polar(bpt2, ang, finWidth, ept);
	}
	rxEntity::modifyLine(pLine, spt, ept);
	
	if (bFront == Adesk::kTrue) {
		if (bToggle == Adesk::kTrue)
			rxGeo::polar(spt, ang - rxGeo::kRad90, walWidth, tpt);
		else if (bToggle == Adesk::kFalse)
			rxGeo::polar(spt, ang + rxGeo::kRad90, walWidth, tpt);
		rxEntity::createLine(spt, tpt, FinLayer, FinColor);
		rxEntity::createLine(tpt, tpt1, FinLayer, FinColor);
	}
	else if (bFront == Adesk::kFalse) {
		if (bToggle == Adesk::kTrue)
			rxGeo::polar(ept, ang - rxGeo::kRad90, walWidth, tpt);
		else if (bToggle == Adesk::kFalse)
			rxGeo::polar(ept, ang + rxGeo::kRad90, walWidth, tpt);
		rxEntity::createLine(ept, tpt, FinLayer, FinColor);
		rxEntity::createLine(tpt, tpt2, FinLayer, FinColor);
	}
}

void
LineWallMoreCapProc2(const kWallData dat, 
					 const AcGePoint3d bpt1, const AcGePoint3d bpt2,
					 const AcGePoint3d bpt3, const AcGePoint3d bpt4,
					 AcDbLine* pLine1, AcDbLine* pLine2,
					 const CString ExtFinLayer, const Adesk::Int16 ExtFinColor,
					 const CString IntFinLayer, const Adesk::Int16 IntFinColor,
					 Adesk::Boolean bFront)
{
	double ang;
	Adesk::Int16 width;
	AcGePoint3d spt1, ept1, spt2, ept2;

	ang = rxGeo::angle(bpt1, bpt2);
	width = dat.kExtFinWidth >= dat.kIntFinWidth ? dat.kExtFinWidth : dat.kIntFinWidth;

	if (bFront == Adesk::kTrue) {		
		rxGeo::polar(bpt1, ang + rxGeo::kRad180, width, spt1);
		ept1 = bpt2;
	}
	else if (bFront == Adesk::kFalse) {
		spt1 = bpt1;
		rxGeo::polar(bpt2, ang, width, ept1);
	}
	rxEntity::modifyLine(pLine1, spt1, ept1);

	if (bFront == Adesk::kTrue) {
		rxGeo::polar(bpt3, ang + rxGeo::kRad180, width, spt2);
		ept2 = bpt4;
	}
	else if (bFront == Adesk::kFalse) {
		spt2 = bpt3;
		rxGeo::polar(bpt4, ang, width, ept2);
	}
	rxEntity::modifyLine(pLine2, spt2, ept2);

	if (dat.kExtFinWidth >= dat.kIntFinWidth) {
		if (bFront == Adesk::kTrue)
			rxEntity::createLine(spt1, spt2, ExtFinLayer, ExtFinColor);
		else if (bFront == Adesk::kFalse)
			rxEntity::createLine(ept1, ept2, ExtFinLayer, ExtFinColor);
	}
	else {	
		if (bFront == Adesk::kTrue)
			rxEntity::createLine(spt1, spt2, IntFinLayer, IntFinColor);
		else if (bFront == Adesk::kFalse)
			rxEntity::createLine(ept1, ept2, IntFinLayer, IntFinColor);
	}
}

void
LineWallMoreCapProc3(const AcGePoint3d bpt1, const AcGePoint3d bpt2,
					 const AcGePoint3d bpt3, const AcGePoint3d bpt4,
					 const Adesk::Int16 ExtWidth, const Adesk::Int16 IntWidth, 
					 AcDbLine* pLine1, AcDbLine* pLine2,
					 const CString WalLayer, const Adesk::Int16 WalColor,
					 const Adesk::Boolean bFront)
{
	double ang, dist;
	AcGePoint3d spt1, ept1, spt2, ept2;

	ang = rxGeo::angle(bpt1, bpt2);
	dist = ExtWidth >= IntWidth ? IntWidth : ExtWidth;

	if (bFront == Adesk::kTrue) {
		rxGeo::polar(bpt1, ang, dist, spt1);
		ept1 = bpt2;
	}
	else if (bFront == Adesk::kFalse) {
		spt1 = bpt1;
		rxGeo::polar(bpt2, ang + rxGeo::kRad180, dist, ept1);
	}
	rxEntity::modifyLine(pLine1, spt1, ept1);

	if (bFront == Adesk::kTrue) {
		rxGeo::polar(bpt3, ang, dist, spt2);
		ept2 = bpt4;
	}
	else if (bFront == Adesk::kFalse) {
		spt2 = bpt3;
		rxGeo::polar(bpt4, ang + rxGeo::kRad180, dist, ept2);
	}
	rxEntity::modifyLine(pLine2, spt2, ept2);

	if (bFront == Adesk::kTrue)
		rxEntity::createLine(spt1, spt2, WalLayer, WalColor);
	else if (bFront == Adesk::kFalse)
		rxEntity::createLine(ept1, ept2, WalLayer, WalColor);
}

void
ArcWallRubberDraw(const kWallData dat, const WallOffsetPt off, const CObList* pPickList,
				  const Adesk::Boolean bCreate, const Adesk::Boolean bCap,
				  const AutoBreakType nAutoBreak)
{
	AcDbObjectId ExtFinId, IntFinId, ExtWalId, IntWalId;

	// 가상선을 그려준다.
	if (dat.kExtFinExist) {
		if (bCreate == Adesk::kTrue)
			rxEntity::createArc(ExtFinId, off.m_ExtFin.pt1, off.m_ExtFin.pt2, off.m_ExtFin.pt3, 
				dat.kExtFinLayer, dat.kExtFinColor);
		else if (bCreate == Adesk::kFalse)
			rxUtils::grdrawArc(off.m_ExtFin.pt1, off.m_ExtFin.pt2, off.m_ExtFin.pt3, FALSE);
	}
	if (dat.kExtWalExist) {
		if (bCreate == Adesk::kTrue) {
			rxEntity::createArc(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2, off.m_ExtWalUp.pt3, 
				dat.kExtWalLayer, dat.kExtWalColor);
			// 1998.12.26 수정
			if (!dat.kIntWalExist)
				rxEntity::createArc(ExtWalId, off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3, 
					dat.kExtWalLayer, dat.kExtWalColor);
			else
				rxEntity::createArc(ExtWalId, off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3, 
					dat.kMidWalLayer, dat.kMidWalColor);
		}
		else if (bCreate == Adesk::kFalse) {
			rxUtils::grdrawArc(off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2, off.m_ExtWalUp.pt3, FALSE);
			rxUtils::grdrawArc(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3, FALSE);
		}
	}
	if (dat.kIntWalExist) {
		if (bCreate == Adesk::kTrue) {
			// 1998.12.26 수정
			rxEntity::createArc(IntWalId, off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3, 
				dat.kMidWalLayer, dat.kMidWalColor);
			rxEntity::createArc(off.m_IntWalDn.pt1, off.m_IntWalDn.pt2, off.m_IntWalDn.pt3, 
				dat.kIntWalLayer, dat.kIntWalColor);
		}
		else if (bCreate == Adesk::kFalse) {
			rxUtils::grdrawArc(off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,FALSE);
			rxUtils::grdrawArc(off.m_IntWalDn.pt1, off.m_IntWalDn.pt2, off.m_IntWalDn.pt3,FALSE);
		}
	}
	if (dat.kIntFinExist) {
		if (bCreate == Adesk::kTrue)
			rxEntity::createArc(IntFinId, off.m_IntFin.pt1, off.m_IntFin.pt2, off.m_IntFin.pt3, 
				dat.kIntFinLayer, dat.kIntFinColor);
		else if (bCreate == Adesk::kFalse)
			rxUtils::grdrawArc(off.m_IntFin.pt1, off.m_IntFin.pt2, off.m_IntFin.pt3, FALSE);
	}

	// Cap process
	if (bCap == Adesk::kTrue) 
		ArcWallOneCap(dat, off, ExtFinId, ExtWalId, IntWalId, IntFinId);
}

void
ArcWallOneCap(const kWallData dat, const WallOffsetPt off, 
			  const AcDbObjectId ExtFinId, const AcDbObjectId ExtWalId,
			  const AcDbObjectId IntWalId, const AcDbObjectId IntFinId)
{
	Adesk::Int16 finWidth, walWidth;

	if (dat.kExtWalExist && !dat.kIntWalExist) {
		rxEntity::createLine(off.m_ExtWalUp.pt1, off.m_ExtWalDn.pt1,
			dat.kExtWalLayer, dat.kExtWalColor);
		rxEntity::createLine(off.m_ExtWalUp.pt3, off.m_ExtWalDn.pt3,
			dat.kExtWalLayer, dat.kExtWalColor);

		if (dat.kExtFinExist && !dat.kIntFinExist) {
			finWidth = dat.kExtFinWidth;
			walWidth = (Adesk::Int16)(dat.kExtFinWidth + dat.kExtWalWidth);
			ArcWallOneCapProc1(off.m_ExtFin.pt1, off.m_ExtFin.pt2, off.m_ExtFin.pt3,
							   finWidth, walWidth, ExtFinId,
							   off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							   dat.kExtFinLayer, dat.kExtFinColor,
							   Adesk::kTrue);
		}
		else if (!dat.kExtFinExist && dat.kIntFinExist) {
			finWidth = dat.kIntFinWidth;
			walWidth = (Adesk::Int16)(dat.kIntFinWidth + dat.kExtWalWidth);
			ArcWallOneCapProc1(off.m_IntFin.pt1, off.m_IntFin.pt2, off.m_IntFin.pt3,
							   finWidth, walWidth, IntFinId,
							   off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2, off.m_ExtWalUp.pt3,
							   dat.kIntFinLayer, dat.kIntFinColor,
							   Adesk::kFalse);
		}
		else if (dat.kExtFinExist && dat.kIntFinExist) {			
			ArcWallOneCapProc2(dat, off.m_ExtFin.pt1, off.m_ExtFin.pt2, off.m_ExtFin.pt3,
							   off.m_IntFin.pt1, off.m_IntFin.pt2, off.m_IntFin.pt3,
							   ExtFinId, IntFinId,
							   dat.kExtFinLayer, dat.kExtFinColor,
							   dat.kIntFinLayer, dat.kIntFinColor);
		}
	}
	else if(dat.kExtWalExist && dat.kIntWalExist) {
		rxEntity::createLine(off.m_ExtWalUp.pt1, off.m_IntWalDn.pt1,
			dat.kExtWalLayer, dat.kExtWalColor);
		rxEntity::createLine(off.m_ExtWalUp.pt3, off.m_IntWalDn.pt3,
			dat.kExtWalLayer, dat.kExtWalColor);

		if (!dat.kExtFinExist && !dat.kIntFinExist) {
			//finWidth = dat.kExtFinWidth;
			//walWidth = dat.kExtFinWidth + dat.kExtWalWidth + dat.kMidWalWidth + dat.kIntWalWidth;

			// 1998.12.28 수정
			/*ArcWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							   off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							   dat.kExtWalWidth, dat.kIntWalWidth, ExtWalId, IntWalId,
							   dat.kExtWalLayer, dat.kExtWalColor);*/
			ArcWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							   off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							   dat.kExtWalWidth, dat.kIntWalWidth, ExtWalId, IntWalId,
							   dat.kMidWalLayer, dat.kMidWalColor);
		}
		else if (dat.kExtFinExist && !dat.kIntFinExist) {
			finWidth = dat.kExtFinWidth;
			walWidth = (Adesk::Int16)(dat.kExtFinWidth + dat.kExtWalWidth + dat.kMidWalWidth + dat.kIntWalWidth);
			ArcWallOneCapProc1(off.m_ExtFin.pt1, off.m_ExtFin.pt2, off.m_ExtFin.pt3,
							   finWidth, walWidth, ExtFinId, 
							   off.m_IntWalDn.pt1, off.m_IntWalDn.pt2, off.m_IntWalDn.pt3,
							   dat.kExtFinLayer, dat.kExtFinColor,
							   Adesk::kTrue);
			// 1998.12.28 수정
			/*ArcWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							   off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							   dat.kExtWalWidth, dat.kIntWalWidth, ExtWalId, IntWalId,
							   dat.kExtWalLayer, dat.kExtWalColor);*/
			ArcWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							   off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							   dat.kExtWalWidth, dat.kIntWalWidth, ExtWalId, IntWalId,
							   dat.kMidWalLayer, dat.kMidWalColor);
		}
		else if (!dat.kExtFinExist && dat.kIntFinExist) {
			finWidth = dat.kIntFinWidth;
			walWidth = (Adesk::Int16)(dat.kIntFinWidth + dat.kIntWalWidth + dat.kMidWalWidth + dat.kExtWalWidth);
			ArcWallOneCapProc1(off.m_IntFin.pt1, off.m_IntFin.pt2, off.m_IntFin.pt3,
			   				   finWidth, walWidth, IntFinId,
							   off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2, off.m_ExtWalUp.pt3,
							   dat.kIntFinLayer, dat.kIntFinColor,
							   Adesk::kFalse);
			// 1998.12.28 수정
			/*ArcWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							   off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							   dat.kExtWalWidth, dat.kIntWalWidth, ExtWalId, IntWalId,
							   dat.kExtWalLayer, dat.kExtWalColor);*/
			ArcWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							   off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							   dat.kExtWalWidth, dat.kIntWalWidth, ExtWalId, IntWalId,
							   dat.kMidWalLayer, dat.kMidWalColor);
		}
		else if (dat.kExtFinExist && dat.kIntFinExist) {
			ArcWallOneCapProc2(dat, off.m_ExtFin.pt1, off.m_ExtFin.pt2, off.m_ExtFin.pt3,
							   off.m_IntFin.pt1, off.m_IntFin.pt2, off.m_IntFin.pt3,
							   ExtFinId, IntFinId,
							   dat.kExtFinLayer, dat.kExtFinColor,
							   dat.kIntFinLayer, dat.kIntFinColor);
			// 1998.12.28 수정
			/*ArcWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							   off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							   dat.kExtWalWidth, dat.kIntWalWidth, ExtWalId, IntWalId,
							   dat.kExtWalLayer, dat.kExtWalColor);*/
			ArcWallOneCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							   off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							   dat.kExtWalWidth, dat.kIntWalWidth, ExtWalId, IntWalId,
							   dat.kMidWalLayer, dat.kMidWalColor);
		}
	}
}

void
ArcWallOneCapProc1(const AcGePoint3d bpt1, const AcGePoint3d bpt2, const AcGePoint3d bpt3,
				   const Adesk::Int16 finWidth, const Adesk::Int16 walWidth, AcDbObjectId objId, 
				   const AcGePoint3d bpt4, const AcGePoint3d bpt5, const AcGePoint3d bpt6,
				   const CString FinLayer, const Adesk::Int16 FinColor,
				   const Adesk::Boolean bToggle)
{
	double ang1, ang2, rad;
	rxGeo::IntersStatus stat;
	AcGePoint3d cpt, spt1, ept1, spt2, ept2, ipt1, ipt2, tpt1, tpt2;
	AcGePoint3d temp1, temp2, mpt1, mpt2;

	ang1 = rxGeo::angle(bpt1, bpt4);
	if (bToggle == Adesk::kTrue) {
		rxGeo::polar(bpt1, ang1 - rxGeo::kRad90, finWidth, tpt1);
		rxGeo::polar(bpt4, ang1 - rxGeo::kRad90, finWidth, tpt2);

		rxGeo::polar(bpt1, ang1 - rxGeo::kRad90, finWidth / 2, temp1);
		rxGeo::polar(bpt4, ang1 - rxGeo::kRad90, finWidth / 2, temp2);
	}
	else if (bToggle == Adesk::kFalse) {
		rxGeo::polar(bpt1, ang1 + rxGeo::kRad90, finWidth, tpt1);
		rxGeo::polar(bpt4, ang1 + rxGeo::kRad90, finWidth, tpt2);

		rxGeo::polar(bpt1, ang1 + rxGeo::kRad90, finWidth / 2, temp1);
		rxGeo::polar(bpt4, ang1 + rxGeo::kRad90, finWidth / 2, temp2);
	}

	// 외부 마감의 시작점
	rxGeo::arcInfo(bpt1, bpt2, bpt3, cpt, rad);
	stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
	if (stat == rxGeo::kOneInters)
		spt1 = ipt1;	
	else if (stat == rxGeo::kTwoInters) {
		if (tpt1.distanceTo(ipt1) < tpt1.distanceTo(ipt2))
			spt1 = ipt1;
		else
			spt1 = ipt2;
	}
	
	stat = rxGeo::intersPt(temp1, temp2, cpt, rad, ipt1, ipt2);
	if (stat == rxGeo::kOneInters)
		mpt1 = ipt1;
	else if (stat == rxGeo::kTwoInters) {
		if (temp1.distanceTo(ipt1) < temp1.distanceTo(ipt2))
			mpt1 = ipt1;
		else 
			mpt1 = ipt2;
	}
	
	ang2 = rxGeo::angle(bpt3, bpt6);
	if (bToggle == Adesk::kTrue) {
		rxGeo::polar(bpt3, ang2 + rxGeo::kRad90, finWidth, tpt1);
		rxGeo::polar(bpt6, ang2 + rxGeo::kRad90, finWidth, tpt2);

		rxGeo::polar(bpt3, ang2 + rxGeo::kRad90, finWidth / 2, temp1);
		rxGeo::polar(bpt6, ang2 + rxGeo::kRad90, finWidth / 2, temp2);
	}
	else if (bToggle == Adesk::kFalse) {
		rxGeo::polar(bpt3, ang2 - rxGeo::kRad90, finWidth, tpt1);
		rxGeo::polar(bpt6, ang2 - rxGeo::kRad90, finWidth, tpt2);

		rxGeo::polar(bpt3, ang2 - rxGeo::kRad90, finWidth / 2, temp1);
		rxGeo::polar(bpt6, ang2 - rxGeo::kRad90, finWidth / 2, temp2);
	}
	
	// 외부 마감의 끝점
	rxGeo::arcInfo(bpt1, bpt2, bpt3, cpt, rad);
	stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
	if (stat == rxGeo::kOneInters)
		ept1 = ipt1;	
	else if (stat == rxGeo::kTwoInters) {
		if (tpt2.distanceTo(ipt1) < tpt2.distanceTo(ipt2))
			ept1 = ipt1;
		else
			ept1 = ipt2;
	}

	stat = rxGeo::intersPt(temp1, temp2, cpt, rad, ipt1, ipt2);
	if (stat == rxGeo::kOneInters)
		mpt2 = ipt1;
	else if (stat == rxGeo::kTwoInters) {
		if (temp2.distanceTo(ipt1) < temp2.distanceTo(ipt2))
			mpt2 = ipt1;
		else
			mpt2 = ipt2;
	}
	
	rxGeo::polar(spt1, ang1, walWidth, spt2);
	rxGeo::polar(mpt1, ang1, walWidth, mpt1);

	rxGeo::polar(ept1, ang2, walWidth, ept2);	
	rxGeo::polar(mpt2, ang2, walWidth, mpt2);

	rxEntity::modifyArc(objId, spt1, bpt2, ept1);

	rxEntity::createLine(spt1, spt2, FinLayer, FinColor);
	rxEntity::createArc(spt2, mpt1, bpt4, FinLayer, FinColor);

	rxEntity::createLine(ept1, ept2, FinLayer, FinColor);	
	rxEntity::createArc(ept2, mpt2, bpt6, FinLayer, FinColor);	
}

void
ArcWallOneCapProc2(const kWallData dat, 
				   const AcGePoint3d bpt1, const AcGePoint3d bpt2, const AcGePoint3d bpt3,
				   const AcGePoint3d bpt4, const AcGePoint3d bpt5, const AcGePoint3d bpt6,
				   AcDbObjectId ExtFinId, AcDbObjectId IntFinId,
				   const CString ExtFinLayer, const Adesk::Int16 ExtFinColor,
				   const CString IntFinLayer, const Adesk::Int16 IntFinColor)
{
	double ang, rad;
	Adesk::Int16 width;
	rxGeo::IntersStatus stat;
	AcGePoint3d cpt, spt1, ept1, spt2, ept2, tpt1, tpt2, ipt1, ipt2;

	width = dat.kExtFinWidth >= dat.kIntFinWidth ? dat.kExtFinWidth : dat.kIntFinWidth;

	ang = rxGeo::angle(bpt1, bpt4);
	rxGeo::polar(bpt1, ang - rxGeo::kRad90, width, tpt1);
	rxGeo::polar(bpt4, ang - rxGeo::kRad90, width, tpt2);

	// 외부 마감의 시작점
	rxGeo::arcInfo(bpt1, bpt2, bpt3, cpt, rad);
	stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
	if (stat == rxGeo::kOneInters)
		spt1 = ipt1;	
	else if (stat == rxGeo::kTwoInters) {
		if (tpt1.distanceTo(ipt1) < tpt1.distanceTo(ipt2))
			spt1 = ipt1;
		else
			spt1 = ipt2;
	}
	
	// 내부 마감의 시작점
	rxGeo::arcInfo(bpt4, bpt5, bpt6, cpt, rad);
	stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
	if (stat == rxGeo::kOneInters)
		spt2 = ipt1;
	else if (stat == rxGeo::kTwoInters) {
		if (tpt2.distanceTo(ipt1) < tpt2.distanceTo(ipt2)) 
			spt2 = ipt1;
		else
			spt2 = ipt2;
	}
		
	ang = rxGeo::angle(bpt3, bpt6);
	rxGeo::polar(bpt3, ang + rxGeo::kRad90, width, tpt1);
	rxGeo::polar(bpt6, ang + rxGeo::kRad90, width, tpt2);

	// 외부 마감의 끝점
	rxGeo::arcInfo(bpt1, bpt2, bpt3, cpt, rad);
	stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
	if (stat == rxGeo::kOneInters)
		ept1 = ipt1;
	else if (stat == rxGeo::kTwoInters) {
		if (tpt1.distanceTo(ipt1) < tpt1.distanceTo(ipt2))
			ept1 = ipt1;
		else 
			ept1 = ipt2;
	}

	// 내부 마감의 끝점
	rxGeo::arcInfo(bpt4, bpt5, bpt6, cpt, rad);
	stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
	if (stat == rxGeo::kOneInters)
		ept2 = ipt1;
	else if (stat == rxGeo::kTwoInters) {
		if (tpt2.distanceTo(ipt1) < tpt2.distanceTo(ipt2))
			ept2 = ipt1;
		else
			ept2 = ipt2;
	}
	
	rxEntity::modifyArc(ExtFinId, spt1, bpt2, ept1);
	rxEntity::modifyArc(IntFinId, spt2, bpt5, ept2);

	if (dat.kExtFinWidth > dat.kIntFinWidth) {
		rxEntity::createLine(spt1, spt2, dat.kExtFinLayer, dat.kExtFinColor);
		rxEntity::createLine(ept1, ept2, dat.kExtFinLayer, dat.kExtFinColor);
	}
	else {
		rxEntity::createLine(spt1, spt2, dat.kIntFinLayer, dat.kIntFinColor);
		rxEntity::createLine(ept1, ept2, dat.kIntFinLayer, dat.kIntFinColor);
	}
}

void
ArcWallOneCapProc3(const AcGePoint3d bpt1, const AcGePoint3d bpt2, const AcGePoint3d bpt3, 
				   const AcGePoint3d bpt4, const AcGePoint3d bpt5, const AcGePoint3d bpt6,
				   const Adesk::Int16 ExtWidth, const Adesk::Int16 IntWidth,
				   AcDbObjectId ExtWalId, AcDbObjectId IntWalId,
				   const CString WalLayer, const Adesk::Int16 WalColor)
{
	double ang, rad, dist;
	rxGeo::IntersStatus stat;
	AcGePoint3d cpt, spt1, ept1, spt2, ept2, ipt1, ipt2, tpt1, tpt2;

	dist = ExtWidth >= IntWidth ? IntWidth : ExtWidth;

	ang = rxGeo::angle(bpt1, bpt4);
	rxGeo::polar(bpt1, ang + rxGeo::kRad90, dist, tpt1);
	rxGeo::polar(bpt4, ang + rxGeo::kRad90, dist, tpt2);
	
	// 외부 벽체 시작점
	rxGeo::arcInfo(bpt1, bpt2, bpt3, cpt, rad);
	stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
	if (stat == rxGeo::kOneInters)
		spt1 = ipt1;
	else if (stat == rxGeo::kTwoInters) {
		if (tpt1.distanceTo(ipt1) < tpt1.distanceTo(ipt2))
			spt1 = ipt1;
		else 
			spt1 = ipt2;
	}

	// 내부 벽체 시작점
	rxGeo::arcInfo(bpt4, bpt5, bpt6, cpt, rad);
	stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
	if (stat == rxGeo::kOneInters)
		spt2 = ipt1;
	else if (stat == rxGeo::kTwoInters) {
		if (tpt2.distanceTo(ipt1) < tpt2.distanceTo(ipt2))
			spt2 = ipt1;
		else 
			spt2 = ipt2;
	}	
	
	ang = rxGeo::angle(bpt3, bpt6);
	rxGeo::polar(bpt3, ang - rxGeo::kRad90, dist, tpt1);
	rxGeo::polar(bpt6, ang - rxGeo::kRad90, dist, tpt2);

	// 외부 벽체 끝점
	rxGeo::arcInfo(bpt1, bpt2, bpt3, cpt, rad);
	stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
	if (stat == rxGeo::kOneInters)
		ept1 = ipt1;
	else if (stat == rxGeo::kTwoInters) {
		if (tpt1.distanceTo(ipt1) < tpt1.distanceTo(ipt2))
			ept1 = ipt1;
		else 
			ept1 = ipt2;
	}

	// 내부 벽체 끝점
	rxGeo::arcInfo(bpt4, bpt5, bpt6, cpt, rad);
	stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
	if (stat == rxGeo::kOneInters)
		ept2 = ipt2;
	else if(stat == rxGeo::kTwoInters) {
		if (tpt2.distanceTo(ipt1) < tpt2.distanceTo(ipt2))
			ept2 = ipt1;
		else
			ept2 = ipt2;
	}	

	rxEntity::modifyArc(ExtWalId, spt1, bpt2, ept1);
	rxEntity::modifyArc(IntWalId, spt2, bpt5, ept2);

	rxEntity::createLine(spt1, spt2, WalLayer, WalColor);
	rxEntity::createLine(ept1, ept2, WalLayer, WalColor);
}

void
ArcWallMoreCap(const Adesk::Boolean bFront, const kWallData dat, const WallOffsetPt off,
			   const AcDbObjectId ExtFinId, 
			   const AcDbObjectId ExtWalUpId, const AcDbObjectId ExtWalDnId, 
			   const AcDbObjectId IntWalUpId, const AcDbObjectId IntWalDnId,
			   const AcDbObjectId IntFinId)
{
	Adesk::Int16 finWidth, walWidth;

	if (dat.kExtWalExist && !dat.kIntWalExist) {
		if (bFront == Adesk::kTrue)
			rxEntity::createLine(off.m_ExtWalUp.pt1, off.m_ExtWalDn.pt1,
				dat.kExtWalLayer, dat.kExtWalColor);
		else if (bFront == Adesk::kFalse)
			rxEntity::createLine(off.m_ExtWalUp.pt3, off.m_ExtWalDn.pt3,
				dat.kExtWalLayer, dat.kExtWalColor);

		if (dat.kExtFinExist && !dat.kIntFinExist) {
			finWidth = dat.kExtFinWidth;
			walWidth = (Adesk::Int16)(dat.kExtFinWidth + dat.kExtWalWidth);
			ArcWallMoreCapProc1(off.m_ExtFin.pt1, off.m_ExtFin.pt2, off.m_ExtFin.pt3,
							    finWidth, walWidth, ExtFinId,
							    off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							    dat.kExtFinLayer, dat.kExtFinColor,
							    Adesk::kTrue, bFront);
		}
		else if (!dat.kExtFinExist && dat.kIntFinExist) {
			finWidth = dat.kIntFinWidth;
			walWidth = (Adesk::Int16)(dat.kIntFinWidth + dat.kExtWalWidth);
			ArcWallMoreCapProc1(off.m_IntFin.pt1, off.m_IntFin.pt2, off.m_IntFin.pt3,
							    finWidth, walWidth, IntFinId,
							    off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2, off.m_ExtWalUp.pt3,
							    dat.kIntFinLayer, dat.kIntFinColor,
							    Adesk::kFalse, bFront);
		}
		else if (dat.kExtFinExist && dat.kIntFinExist) {
			ArcWallMoreCapProc2(dat, off.m_ExtFin.pt1, off.m_ExtFin.pt2, off.m_ExtFin.pt3,
							    off.m_IntFin.pt1, off.m_IntFin.pt2, off.m_IntFin.pt3,
							    ExtFinId, IntFinId,
							    dat.kExtFinLayer, dat.kExtFinColor,
							    dat.kIntFinLayer, dat.kIntFinColor, bFront);
		}
	}
	else if (dat.kExtWalExist && dat.kIntWalExist) {
		if (bFront == Adesk::kTrue)
			rxEntity::createLine(off.m_ExtWalUp.pt1, off.m_IntWalDn.pt1,
				dat.kExtWalLayer, dat.kExtWalColor);
		else if (bFront == Adesk::kFalse)
			rxEntity::createLine(off.m_ExtWalUp.pt3, off.m_IntWalDn.pt3,
				dat.kExtWalLayer, dat.kExtWalColor);

		if (!dat.kExtFinExist && !dat.kIntFinExist) {
			finWidth = dat.kExtFinWidth;
			walWidth = (Adesk::Int16)(dat.kExtFinWidth + dat.kExtWalWidth + dat.kMidWalWidth + dat.kIntWalWidth);
			// 1998.12.28 수정
			/*ArcWallMoreCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							    off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							    dat.kExtWalWidth, dat.kIntWalWidth, ExtWalDnId, IntWalUpId,
							    dat.kExtWalLayer, dat.kExtWalColor,
							    bFront);*/
			ArcWallMoreCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							    off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							    dat.kExtWalWidth, dat.kIntWalWidth, ExtWalDnId, IntWalUpId,
							    dat.kMidWalLayer, dat.kMidWalColor,
							    bFront);
		}
		else if (dat.kExtFinExist && !dat.kIntFinExist) {
			finWidth = dat.kExtFinWidth;
			walWidth = (Adesk::Int16)(dat.kExtFinWidth + dat.kExtWalWidth + dat.kMidWalWidth + dat.kIntWalWidth);
			ArcWallMoreCapProc1(off.m_ExtFin.pt1, off.m_ExtFin.pt2, off.m_ExtFin.pt3,
							    finWidth, walWidth, ExtFinId, 
							    off.m_IntWalDn.pt1, off.m_IntWalDn.pt2, off.m_IntWalDn.pt3,
							    dat.kExtFinLayer, dat.kExtFinColor,
							    Adesk::kTrue, bFront);
			// 1998.12.28 수정
			/*ArcWallMoreCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							    off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							    dat.kExtWalWidth, dat.kIntWalWidth, ExtWalDnId, IntWalUpId,
							    dat.kExtWalLayer, dat.kExtWalColor,
								bFront);*/
			ArcWallMoreCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							    off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							    dat.kExtWalWidth, dat.kIntWalWidth, ExtWalDnId, IntWalUpId,
							    dat.kMidWalLayer, dat.kMidWalColor,
								bFront);
		}
		else if (!dat.kExtFinExist && dat.kIntFinExist) {
			finWidth = dat.kIntFinWidth;
			walWidth = (Adesk::Int16)(dat.kIntFinWidth + dat.kIntWalWidth + dat.kMidWalWidth + dat.kExtWalWidth);
			ArcWallMoreCapProc1(off.m_IntFin.pt1, off.m_IntFin.pt2, off.m_IntFin.pt3,
			   				    finWidth, walWidth, IntFinId,
							    off.m_ExtWalUp.pt1, off.m_ExtWalUp.pt2, off.m_ExtWalUp.pt3,
							    dat.kIntFinLayer, dat.kIntFinColor,
							    Adesk::kFalse, bFront);
			// 1998.12.28 수정
			/*ArcWallMoreCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							    off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							    dat.kExtWalWidth, dat.kIntWalWidth, ExtWalDnId, IntWalUpId,
							    dat.kExtWalLayer, dat.kExtWalColor,
								bFront);*/
			ArcWallMoreCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							    off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							    dat.kExtWalWidth, dat.kIntWalWidth, ExtWalDnId, IntWalUpId,
							    dat.kMidWalLayer, dat.kMidWalColor,
								bFront);
		}
		else if (dat.kExtFinExist && dat.kIntFinExist) {
			ArcWallMoreCapProc2(dat, off.m_ExtFin.pt1, off.m_ExtFin.pt2, off.m_ExtFin.pt3,
							    off.m_IntFin.pt1, off.m_IntFin.pt2, off.m_IntFin.pt3,
							    ExtFinId, IntFinId,
							    dat.kExtFinLayer, dat.kExtFinColor,
							    dat.kIntFinLayer, dat.kIntFinColor,
								bFront);
			// 1998.12.28 수정
			/*ArcWallMoreCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							    off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							    dat.kExtWalWidth, dat.kIntWalWidth, ExtWalDnId, IntWalUpId,
							    dat.kExtWalLayer, dat.kExtWalColor,
								bFront);*/
			ArcWallMoreCapProc3(off.m_ExtWalDn.pt1, off.m_ExtWalDn.pt2, off.m_ExtWalDn.pt3,
							    off.m_IntWalUp.pt1, off.m_IntWalUp.pt2, off.m_IntWalUp.pt3,
							    dat.kExtWalWidth, dat.kIntWalWidth, ExtWalDnId, IntWalUpId,
							    dat.kMidWalLayer, dat.kMidWalColor,
								bFront);
		}
	}
}

void
ArcWallMoreCapProc1(const AcGePoint3d bpt1, const AcGePoint3d bpt2, const AcGePoint3d bpt3,
					const Adesk::Int16 finWidth, const Adesk::Int16 walWidth, AcDbObjectId objId, 
					const AcGePoint3d bpt4, const AcGePoint3d bpt5, const AcGePoint3d bpt6,
					const CString FinLayer, const Adesk::Int16 FinColor,
					const Adesk::Boolean bToggle, const Adesk::Boolean bFront)
{
	double ang1, ang2, rad;
	rxGeo::IntersStatus stat;
	AcGePoint3d cpt, spt1, ept1, spt2, ept2, ipt1, ipt2, tpt1, tpt2;
	AcGePoint3d temp1, temp2, mpt1, mpt2;

	if (bFront == Adesk::kTrue) {
		ang1 = rxGeo::angle(bpt1, bpt4);
		if (bToggle == Adesk::kTrue) {
			rxGeo::polar(bpt1, ang1 - rxGeo::kRad90, finWidth, tpt1);
			rxGeo::polar(bpt4, ang1 - rxGeo::kRad90, finWidth, tpt2);

			rxGeo::polar(bpt1, ang1 - rxGeo::kRad90, finWidth / 2, temp1);
			rxGeo::polar(bpt4, ang1 - rxGeo::kRad90, finWidth / 2, temp2);
		}
		else if (bToggle == Adesk::kFalse) {
			rxGeo::polar(bpt1, ang1 + rxGeo::kRad90, finWidth, tpt1);
			rxGeo::polar(bpt4, ang1 + rxGeo::kRad90, finWidth, tpt2);

			rxGeo::polar(bpt1, ang1 + rxGeo::kRad90, finWidth / 2, temp1);
			rxGeo::polar(bpt4, ang1 + rxGeo::kRad90, finWidth / 2, temp2);
		}

		// 외부 마감의 시작점
		rxGeo::arcInfo(bpt1, bpt2, bpt3, cpt, rad);
		stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
		if (stat == rxGeo::kOneInters)
			spt1 = ipt1;	
		else if (stat == rxGeo::kTwoInters) {
			if (tpt1.distanceTo(ipt1) < tpt1.distanceTo(ipt2))
				spt1 = ipt1;
			else
				spt1 = ipt2;
		}
		
		stat = rxGeo::intersPt(temp1, temp2, cpt, rad, ipt1, ipt2);
		if (stat == rxGeo::kOneInters)
			mpt1 = ipt1;
		else if (stat == rxGeo::kTwoInters) {
			if (temp1.distanceTo(ipt1) < temp1.distanceTo(ipt2))
				mpt1 = ipt1;
			else 
				mpt1 = ipt2;
		}

		ept1 = bpt3;
		ept2 = bpt6;
	}
	else if (bFront == Adesk::kFalse) {
		ang2 = rxGeo::angle(bpt3, bpt6);
		if (bToggle == Adesk::kTrue) {
			rxGeo::polar(bpt3, ang2 + rxGeo::kRad90, finWidth, tpt1);
			rxGeo::polar(bpt6, ang2 + rxGeo::kRad90, finWidth, tpt2);

			rxGeo::polar(bpt3, ang2 + rxGeo::kRad90, finWidth / 2, temp1);
			rxGeo::polar(bpt6, ang2 + rxGeo::kRad90, finWidth / 2, temp2);
		}
		else if (bToggle == Adesk::kFalse) {
			rxGeo::polar(bpt3, ang2 - rxGeo::kRad90, finWidth, tpt1);
			rxGeo::polar(bpt6, ang2 - rxGeo::kRad90, finWidth, tpt2);

			rxGeo::polar(bpt3, ang2 - rxGeo::kRad90, finWidth / 2, temp1);
			rxGeo::polar(bpt6, ang2 - rxGeo::kRad90, finWidth / 2, temp2);
		}
		
		// 외부 마감의 끝점
		rxGeo::arcInfo(bpt1, bpt2, bpt3, cpt, rad);
		stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
		if (stat == rxGeo::kOneInters)
			ept1 = ipt1;	
		else if (stat == rxGeo::kTwoInters) {
			if (tpt2.distanceTo(ipt1) < tpt2.distanceTo(ipt2))
				ept1 = ipt1;
			else
				ept1 = ipt2;
		}

		stat = rxGeo::intersPt(temp1, temp2, cpt, rad, ipt1, ipt2);
		if (stat == rxGeo::kOneInters)
			mpt2 = ipt1;
		else if (stat == rxGeo::kTwoInters) {
			if (temp2.distanceTo(ipt1) < temp2.distanceTo(ipt2))
				mpt2 = ipt1;
			else
				mpt2 = ipt2;
		}

		spt1 = bpt1;
		spt2 = bpt4;
	}

	if (bFront == Adesk::kTrue) {
		rxGeo::polar(spt1, ang1, walWidth, spt2);
		rxGeo::polar(mpt1, ang1, walWidth, mpt1);
	}
	else if (bFront == Adesk::kFalse) {
		rxGeo::polar(ept1, ang2, walWidth, ept2);	
		rxGeo::polar(mpt2, ang2, walWidth, mpt2);
	}

	rxEntity::modifyArc(objId, spt1, bpt2, ept1);

	if (bFront == Adesk::kTrue) {
		rxEntity::createLine(spt1, spt2, FinLayer, FinColor);
		rxEntity::createArc(spt2, mpt1, bpt4, FinLayer, FinColor);
	}
	else if (bFront == Adesk::kFalse) {
		rxEntity::createLine(ept1, ept2, FinLayer, FinColor);	
		rxEntity::createArc(ept2, mpt2, bpt6, FinLayer, FinColor);	
	}
}

void
ArcWallMoreCapProc2(const kWallData dat, 
					const AcGePoint3d bpt1, const AcGePoint3d bpt2, const AcGePoint3d bpt3,
					const AcGePoint3d bpt4, const AcGePoint3d bpt5, const AcGePoint3d bpt6,
					AcDbObjectId ExtFinId, AcDbObjectId IntFinId,
					const CString ExtFinLayer, const Adesk::Int16 ExtFinColor,
					const CString IntFinLayer, const Adesk::Int16 IntFinColor,
					const Adesk::Boolean bFront)
{
	double ang, rad;
	Adesk::Int16 width;
	rxGeo::IntersStatus stat;
	AcGePoint3d cpt, spt1, ept1, spt2, ept2, tpt1, tpt2, ipt1, ipt2;

	width = dat.kExtFinWidth >= dat.kIntFinWidth ? dat.kExtFinWidth : dat.kIntFinWidth;

	if (bFront == Adesk::kTrue) {
		ang = rxGeo::angle(bpt1, bpt4);
		rxGeo::polar(bpt1, ang - rxGeo::kRad90, width, tpt1);
		rxGeo::polar(bpt4, ang - rxGeo::kRad90, width, tpt2);

		// 외부 마감의 시작점
		rxGeo::arcInfo(bpt1, bpt2, bpt3, cpt, rad);
		stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
		if (stat == rxGeo::kOneInters)
			spt1 = ipt1;	
		else if (stat == rxGeo::kTwoInters) {
			if (tpt1.distanceTo(ipt1) < tpt1.distanceTo(ipt2))
				spt1 = ipt1;
			else
				spt1 = ipt2;
		}
		
		// 내부 마감의 시작점
		rxGeo::arcInfo(bpt4, bpt5, bpt6, cpt, rad);
		stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
		if (stat == rxGeo::kOneInters)
			spt2 = ipt1;
		else if (stat == rxGeo::kTwoInters) {
			if (tpt2.distanceTo(ipt1) < tpt2.distanceTo(ipt2)) 
				spt2 = ipt1;
			else
				spt2 = ipt2;
		}

		ept1 = bpt3;
		ept2 = bpt6;
	}
	else if (bFront == Adesk::kFalse) {
		ang = rxGeo::angle(bpt3, bpt6);
		rxGeo::polar(bpt3, ang + rxGeo::kRad90, width, tpt1);
		rxGeo::polar(bpt6, ang + rxGeo::kRad90, width, tpt2);

		// 외부 마감의 끝점
		rxGeo::arcInfo(bpt1, bpt2, bpt3, cpt, rad);
		stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
		if (stat == rxGeo::kOneInters) 
			ept1 = ipt1;		
		else if (stat == rxGeo::kTwoInters) {
			if (tpt1.distanceTo(ipt1) < tpt1.distanceTo(ipt2)) 
				ept1 = ipt1;
			else 
				ept1 = ipt2;
		}

		// 내부 마감의 끝점
		rxGeo::arcInfo(bpt4, bpt5, bpt6, cpt, rad);
		stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
		if (stat == rxGeo::kOneInters)
			ept2 = ipt1;
		else if (stat == rxGeo::kTwoInters) {
			if (tpt2.distanceTo(ipt1) < tpt2.distanceTo(ipt2))
				ept2 = ipt1;
			else
				ept2 = ipt2;
		}

		spt1 = bpt1;
		spt2 = bpt4;
	}

	rxEntity::modifyArc(ExtFinId, spt1, bpt2, ept1);
	rxEntity::modifyArc(IntFinId, spt2, bpt5, ept2);

	if (dat.kExtFinWidth > dat.kIntFinWidth) {
		if (bFront == Adesk::kTrue)
			rxEntity::createLine(spt1, spt2, dat.kExtFinLayer, dat.kExtFinColor);
		else if (bFront == Adesk::kFalse)
			rxEntity::createLine(ept1, ept2, dat.kExtFinLayer, dat.kExtFinColor);
	}
	else {
		if (bFront == Adesk::kTrue)
			rxEntity::createLine(spt1, spt2, dat.kIntFinLayer, dat.kIntFinColor);
		else if (bFront == Adesk::kFalse)
			rxEntity::createLine(ept1, ept2, dat.kIntFinLayer, dat.kIntFinColor);
	}
}

void
ArcWallMoreCapProc3(const AcGePoint3d bpt1, const AcGePoint3d bpt2, const AcGePoint3d bpt3, 
					const AcGePoint3d bpt4, const AcGePoint3d bpt5, const AcGePoint3d bpt6,
					const Adesk::Int16 ExtWidth, const Adesk::Int16 IntWidth,
					AcDbObjectId ExtWalId, AcDbObjectId IntWalId,
					const CString WalLayer, const Adesk::Int16 WalColor,
					const Adesk::Boolean bFront)
{
	double ang, rad, dist;
	rxGeo::IntersStatus stat;
	AcGePoint3d cpt, spt1, ept1, spt2, ept2, ipt1, ipt2, tpt1, tpt2;

	dist = ExtWidth >= IntWidth ? IntWidth : ExtWidth;

	if (bFront == Adesk::kTrue) {
		ang = rxGeo::angle(bpt1, bpt4);
		rxGeo::polar(bpt1, ang + rxGeo::kRad90, dist, tpt1);
		rxGeo::polar(bpt4, ang + rxGeo::kRad90, dist, tpt2);

		// 외부 벽체 시작점
		rxGeo::arcInfo(bpt1, bpt2, bpt3, cpt, rad);
		stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
		if (stat == rxGeo::kOneInters)
			spt1 = ipt1;
		else if (stat == rxGeo::kTwoInters) {
			if (tpt1.distanceTo(ipt1) < tpt1.distanceTo(ipt2))
				spt1 = ipt1;
			else 
				spt1 = ipt2;
		}

		// 내부 벽체 시작점
		rxGeo::arcInfo(bpt4, bpt5, bpt6, cpt, rad);
		stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
		if (stat == rxGeo::kOneInters)
			spt2 = ipt1;
		else if (stat == rxGeo::kTwoInters) {
			if (tpt2.distanceTo(ipt1) < tpt2.distanceTo(ipt2))
				spt2 = ipt1;
			else 
				spt2 = ipt2;
		}

		ept1 = bpt3;
		ept2 = bpt6;
	}
	else if (bFront == Adesk::kFalse) {	
		ang = rxGeo::angle(bpt3, bpt6);
		rxGeo::polar(bpt3, ang - rxGeo::kRad90, dist, tpt1);
		rxGeo::polar(bpt6, ang - rxGeo::kRad90, dist, tpt2);

		// 외부 벽체 끝점
		rxGeo::arcInfo(bpt1, bpt2, bpt3, cpt, rad);
		stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
		if (stat == rxGeo::kOneInters)
			ept1 = ipt1;
		else if (stat == rxGeo::kTwoInters) {
			if (tpt1.distanceTo(ipt1) < tpt1.distanceTo(ipt2))
				ept1 = ipt1;
			else 
				ept1 = ipt2;
		}

		// 내부 벽체 끝점
		rxGeo::arcInfo(bpt4, bpt5, bpt6, cpt, rad);
		stat = rxGeo::intersPt(tpt1, tpt2, cpt, rad, ipt1, ipt2);
		if (stat == rxGeo::kOneInters)
			ept2 = ipt2;
		else if(stat == rxGeo::kTwoInters) {
			if (tpt2.distanceTo(ipt1) < tpt2.distanceTo(ipt2))
				ept2 = ipt1;
			else
				ept2 = ipt2;
		}	

		spt1 = bpt1;
		spt2 = bpt4;
	}

	rxEntity::modifyArc(ExtWalId, spt1, bpt2, ept1);
	rxEntity::modifyArc(IntWalId, spt2, bpt5, ept2);

	if (bFront == Adesk::kTrue)
		rxEntity::createLine(spt1, spt2, WalLayer, WalColor);
	else if (bFront == Adesk::kFalse)
		rxEntity::createLine(ept1, ept2, WalLayer, WalColor);
}

void
LineLineClose(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
			  const WallPickNode* pNode1, const WallPickNode* pNode2,
			  const AcDbObjectId prevExtFinId,
			  const AcDbObjectId prevExtWalUpId, const AcDbObjectId prevExtWalDnId,
			  const AcDbObjectId prevIntWalUpId, const AcDbObjectId prevIntWalDnId,
			  const AcDbObjectId prevIntFinId,
			  const AcDbObjectId nextExtFinId,
			  const AcDbObjectId nextExtWalUpId, const AcDbObjectId nextExtWalDnId,
			  const AcDbObjectId nextIntWalUpId, const AcDbObjectId nextIntWalDnId,
			  const AcDbObjectId nextIntFinId)
{
	WallOffsetPt newOff;
	WallIntersPt ipt1, ipt2;

	LineWallOffset(pNode2->getPt2(), pNode1->getPt1(), dat, pNode2->getJustify(), newOff);

	// 시작 벽체와의 교차점을 구한다.
	LineLineIntersect(dat, newOff, off1, ipt1);

	// 마지막 벽체와의 교차점을 구한다.
	LineLineIntersect(dat, off2, newOff, ipt2);

	// 시작 벽체의 시작점을 수정한다.
	if (dat.kExtFinExist)
		rxEntity::modifyLine(prevExtFinId, ipt1.m_ExtFin, off1.m_ExtFin.pt2);
	if (dat.kExtWalExist) {
		rxEntity::modifyLine(prevExtWalUpId, ipt1.m_ExtWalUp, off1.m_ExtWalUp.pt2);
		rxEntity::modifyLine(prevExtWalDnId, ipt1.m_ExtWalDn, off1.m_ExtWalDn.pt2);
	}
	if (dat.kIntWalExist) {
		rxEntity::modifyLine(prevIntWalUpId, ipt1.m_IntWalUp, off1.m_IntWalUp.pt2);
		rxEntity::modifyLine(prevIntWalDnId, ipt1.m_IntWalDn, off1.m_IntWalDn.pt2);
	}
	if (dat.kIntFinExist)
		rxEntity::modifyLine(prevIntFinId, ipt1.m_IntFin, off1.m_IntFin.pt2);

	// 마지막 벽체의 끝점을 수정한다.
	if (dat.kExtFinExist)
		rxEntity::modifyLine(nextExtFinId, off2.m_ExtFin.pt1, ipt2.m_ExtFin);
	if (dat.kExtWalExist) {
		rxEntity::modifyLine(nextExtWalUpId, off2.m_ExtWalUp.pt1, ipt2.m_ExtWalUp);
		rxEntity::modifyLine(nextExtWalDnId, off2.m_ExtWalDn.pt1, ipt2.m_ExtWalDn);
	}
	if (dat.kIntWalExist) {
		rxEntity::modifyLine(nextIntWalUpId, off2.m_IntWalUp.pt1, ipt2.m_IntWalUp);
		rxEntity::modifyLine(nextIntWalDnId, off2.m_IntWalDn.pt1, ipt2.m_IntWalDn);
	}
	if (dat.kIntFinExist)
		rxEntity::modifyLine(nextIntFinId, off2.m_IntFin.pt1, ipt2.m_IntFin);

	// 닫혀지는 벽체를 그려준다.
	if (dat.kExtFinExist) 
		rxEntity::createLine(ipt2.m_ExtFin, ipt1.m_ExtFin, 
			dat.kExtFinLayer, dat.kExtFinColor);
	
	if (dat.kExtWalExist) {
		rxEntity::createLine(ipt2.m_ExtWalUp, ipt1.m_ExtWalUp,
			dat.kExtWalLayer, dat.kExtWalColor);
		// 1998.12.26 수정
		if (!dat.kIntWalExist)
			rxEntity::createLine(ipt2.m_ExtWalDn, ipt1.m_ExtWalDn,
				dat.kExtWalLayer, dat.kExtWalColor);
		else
			rxEntity::createLine(ipt2.m_ExtWalDn, ipt1.m_ExtWalDn,
				dat.kMidWalLayer, dat.kMidWalColor);
	}
	
	if (dat.kIntWalExist) {
		// 1998.12.26 수정
		rxEntity::createLine(ipt2.m_IntWalUp, ipt1.m_IntWalUp,
			dat.kMidWalLayer, dat.kMidWalColor);
		rxEntity::createLine(ipt2.m_IntWalDn, ipt1.m_IntWalDn,
			dat.kIntWalLayer, dat.kIntWalColor);
	}
	
	if (dat.kIntFinExist) 
		rxEntity::createLine(ipt2.m_IntFin, ipt1.m_IntFin, 
			dat.kIntFinLayer, dat.kIntFinColor);
}

void
LineArcClose(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
			 const WallPickNode* pNode1, const WallPickNode* pNode2,
			 const AcDbObjectId prevExtFinId,
			 const AcDbObjectId prevExtWalUpId, const AcDbObjectId prevExtWalDnId,
			 const AcDbObjectId prevIntWalUpId, const AcDbObjectId prevIntWalDnId,
			 const AcDbObjectId prevIntFinId,
			 const AcDbObjectId nextExtFinId,
			 const AcDbObjectId nextExtWalUpId, const AcDbObjectId nextExtWalDnId,
			 const AcDbObjectId nextIntWalUpId, const AcDbObjectId nextIntWalDnId,
			 const AcDbObjectId nextIntFinId)
{
	WallOffsetPt newOff;
	WallIntersPt ipt1, ipt2;

	LineWallOffset(pNode2->getPt3(), pNode1->getPt1(), dat, pNode2->getJustify(), newOff);

	// 시작 벽체와의 교차점을 구한다.
	LineLineIntersect(dat, newOff, off1, ipt1);

	// 마지막 벽체와의 교차점을 구한다.
	ArcLineIntersect(dat, off2, newOff, ipt2);

	// 시작 벽체의 시작점을 수정한다.
	if (dat.kExtFinExist)
		rxEntity::modifyLine(prevExtFinId, ipt1.m_ExtFin, off1.m_ExtFin.pt2);
	if (dat.kExtWalExist) {
		rxEntity::modifyLine(prevExtWalUpId, ipt1.m_ExtWalUp, off1.m_ExtWalUp.pt2);
		rxEntity::modifyLine(prevExtWalDnId, ipt1.m_ExtWalDn, off1.m_ExtWalDn.pt2);
	}
	if (dat.kIntWalExist) {
		rxEntity::modifyLine(prevIntWalUpId, ipt1.m_IntWalUp, off1.m_IntWalUp.pt2);
		rxEntity::modifyLine(prevIntWalDnId, ipt1.m_IntWalDn, off1.m_IntWalDn.pt2);
	}
	if (dat.kIntFinExist)
		rxEntity::modifyLine(prevIntFinId, ipt1.m_IntFin, off1.m_IntFin.pt2);

	// 마지막 벽체의 끝점을 수정한다.
	if (dat.kExtFinExist)
		rxEntity::modifyArc(nextExtFinId, off2.m_ExtFin.pt1, off2.m_ExtFin.pt2, ipt2.m_ExtFin);
	if (dat.kExtWalExist) {
		rxEntity::modifyArc(nextExtWalUpId, off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2, ipt2.m_ExtWalUp);
		rxEntity::modifyArc(nextExtWalDnId, off2.m_ExtWalDn.pt1, off2.m_ExtWalDn.pt2, ipt2.m_ExtWalDn);
	}
	if (dat.kIntWalExist) {
		rxEntity::modifyArc(nextIntWalUpId, off2.m_IntWalUp.pt1, off2.m_IntWalUp.pt2, ipt2.m_IntWalUp);
		rxEntity::modifyArc(nextIntWalDnId, off2.m_IntWalDn.pt1, off2.m_IntWalDn.pt2, ipt2.m_IntWalDn);
	}
	if (dat.kIntFinExist)
		rxEntity::modifyArc(nextIntFinId, off2.m_IntFin.pt1, off2.m_IntFin.pt2, ipt2.m_IntFin);

	// 닫혀지는 벽체를 그려준다.
	if (dat.kExtFinExist) 
		rxEntity::createLine(ipt2.m_ExtFin, ipt1.m_ExtFin, 
			dat.kExtFinLayer, dat.kExtFinColor);
	
	if (dat.kExtWalExist) {
		rxEntity::createLine(ipt2.m_ExtWalUp, ipt1.m_ExtWalUp,
			dat.kExtWalLayer, dat.kExtWalColor);
		// 1998.12.26 수정
		if (!dat.kIntWalExist)
			rxEntity::createLine(ipt2.m_ExtWalDn, ipt1.m_ExtWalDn,
				dat.kExtWalLayer, dat.kExtWalColor);
		else
			rxEntity::createLine(ipt2.m_ExtWalDn, ipt1.m_ExtWalDn,
				dat.kMidWalLayer, dat.kMidWalColor);
	}
	
	if (dat.kIntWalExist) {
		// 1998.12.26 수정
		rxEntity::createLine(ipt2.m_IntWalUp, ipt1.m_IntWalUp,
			dat.kMidWalLayer, dat.kMidWalColor);
		rxEntity::createLine(ipt2.m_IntWalDn, ipt1.m_IntWalDn,
			dat.kIntWalLayer, dat.kIntWalColor);
	}
	
	if (dat.kIntFinExist) 
		rxEntity::createLine(ipt2.m_IntFin, ipt1.m_IntFin, 
			dat.kIntFinLayer, dat.kIntFinColor);
}

void
ArcLineClose(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
			 const WallPickNode* pNode1, const WallPickNode* pNode2,
			 const AcDbObjectId prevExtFinId,
			 const AcDbObjectId prevExtWalUpId, const AcDbObjectId prevExtWalDnId,
			 const AcDbObjectId prevIntWalUpId, const AcDbObjectId prevIntWalDnId,
			 const AcDbObjectId prevIntFinId,
			 const AcDbObjectId nextExtFinId,
			 const AcDbObjectId nextExtWalUpId, const AcDbObjectId nextExtWalDnId,
			 const AcDbObjectId nextIntWalUpId, const AcDbObjectId nextIntWalDnId,
			 const AcDbObjectId nextIntFinId)
{
	WallOffsetPt newOff;
	WallIntersPt ipt1, ipt2;

	LineWallOffset(pNode2->getPt2(), pNode1->getPt1(), dat, pNode2->getJustify(), newOff);

	// 시작 벽체와의 교차점을 구한다.
	LineArcIntersect(dat, newOff, off1, ipt1);

	// 마지막 벽체와의 교차점을 구한다.
	LineLineIntersect(dat, off2, newOff, ipt2);

	// 시작 벽체의 시작점을 수정한다.
	if (dat.kExtFinExist)
		rxEntity::modifyArc(prevExtFinId, ipt1.m_ExtFin, off1.m_ExtFin.pt2, off1.m_ExtFin.pt3);
	if (dat.kExtWalExist) {
		rxEntity::modifyArc(prevExtWalUpId, ipt1.m_ExtWalUp, off1.m_ExtWalUp.pt2, off1.m_ExtWalUp.pt3);
		rxEntity::modifyArc(prevExtWalDnId, ipt1.m_ExtWalDn, off1.m_ExtWalDn.pt2, off1.m_ExtWalDn.pt3);
	}
	if (dat.kIntWalExist) {
		rxEntity::modifyArc(prevIntWalUpId, ipt1.m_IntWalUp, off1.m_IntWalUp.pt2, off1.m_IntWalUp.pt3);
		rxEntity::modifyArc(prevIntWalDnId, ipt1.m_IntWalDn, off1.m_IntWalDn.pt2, off1.m_IntWalDn.pt3);
	}
	if (dat.kIntFinExist)
		rxEntity::modifyArc(prevIntFinId, ipt1.m_IntFin, off1.m_IntFin.pt2, off1.m_IntFin.pt3);

	// 마지막 벽체의 끝점을 수정한다.
	if (dat.kExtFinExist)
		rxEntity::modifyLine(nextExtFinId, off2.m_ExtFin.pt1, ipt2.m_ExtFin);
	if (dat.kExtWalExist) {
		rxEntity::modifyLine(nextExtWalUpId, off2.m_ExtWalUp.pt1, ipt2.m_ExtWalUp);
		rxEntity::modifyLine(nextExtWalDnId, off2.m_ExtWalDn.pt1, ipt2.m_ExtWalDn);
	}
	if (dat.kIntWalExist) {
		rxEntity::modifyLine(nextIntWalUpId, off2.m_IntWalUp.pt1, ipt2.m_IntWalUp);
		rxEntity::modifyLine(nextIntWalDnId, off2.m_IntWalDn.pt1, ipt2.m_IntWalDn);
	}
	if (dat.kIntFinExist)
		rxEntity::modifyLine(nextIntFinId, off2.m_IntFin.pt1, ipt2.m_IntFin);

	// 닫혀지는 벽체를 그려준다.
	if (dat.kExtFinExist) 
		rxEntity::createLine(ipt2.m_ExtFin, ipt1.m_ExtFin, 
			dat.kExtFinLayer, dat.kExtFinColor);
	
	if (dat.kExtWalExist) {
		rxEntity::createLine(ipt2.m_ExtWalUp, ipt1.m_ExtWalUp,
			dat.kExtWalLayer, dat.kExtWalColor);
		// 1998.12.26 수정
		if (!dat.kIntWalExist)
			rxEntity::createLine(ipt2.m_ExtWalDn, ipt1.m_ExtWalDn,
				dat.kExtWalLayer, dat.kExtWalColor);
		else
			rxEntity::createLine(ipt2.m_ExtWalDn, ipt1.m_ExtWalDn,
				dat.kMidWalLayer, dat.kMidWalColor);
	}

	if (dat.kIntWalExist) {
		// 1998.12.26 수정
		rxEntity::createLine(ipt2.m_IntWalUp, ipt1.m_IntWalUp,
			dat.kMidWalLayer, dat.kMidWalColor);
		rxEntity::createLine(ipt2.m_IntWalDn, ipt1.m_IntWalDn,
			dat.kIntWalLayer, dat.kIntWalColor);
	}

	if (dat.kIntFinExist) 
		rxEntity::createLine(ipt2.m_IntFin, ipt1.m_IntFin, 
			dat.kIntFinLayer, dat.kIntFinColor);
}

void
ArcArcClose(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
			const WallPickNode* pNode1, const WallPickNode* pNode2,
			const AcDbObjectId prevExtFinId,
			const AcDbObjectId prevExtWalUpId, const AcDbObjectId prevExtWalDnId,
			const AcDbObjectId prevIntWalUpId, const AcDbObjectId prevIntWalDnId,
			const AcDbObjectId prevIntFinId,
			const AcDbObjectId nextExtFinId,
			const AcDbObjectId nextExtWalUpId, const AcDbObjectId nextExtWalDnId,
			const AcDbObjectId nextIntWalUpId, const AcDbObjectId nextIntWalDnId,
			const AcDbObjectId nextIntFinId)
{
	WallOffsetPt newOff;
	WallIntersPt ipt1, ipt2;

	LineWallOffset(pNode2->getPt3(), pNode1->getPt1(), dat, pNode2->getJustify(), newOff);

	// 시작 벽체와의 교차점을 구한다.
	LineArcIntersect(dat, newOff, off1, ipt1);

	// 마지막 벽체와의 교차점을 구한다.
	ArcLineIntersect(dat, off2, newOff, ipt2);

	// 시작 벽체의 시작점을 수정한다.
	if (dat.kExtFinExist)
		rxEntity::modifyArc(prevExtFinId, ipt1.m_ExtFin, off1.m_ExtFin.pt2, off1.m_ExtFin.pt3);
	if (dat.kExtWalExist) {
		rxEntity::modifyArc(prevExtWalUpId, ipt1.m_ExtWalUp, off1.m_ExtWalUp.pt2, off1.m_ExtWalUp.pt3);
		rxEntity::modifyArc(prevExtWalDnId, ipt1.m_ExtWalDn, off1.m_ExtWalDn.pt2, off1.m_ExtWalDn.pt3);
	}
	if (dat.kIntWalExist) {
		rxEntity::modifyArc(prevIntWalUpId, ipt1.m_IntWalUp, off1.m_IntWalUp.pt2, off1.m_IntWalUp.pt3);
		rxEntity::modifyArc(prevIntWalDnId, ipt1.m_IntWalDn, off1.m_IntWalDn.pt2, off1.m_IntWalDn.pt3);
	}
	if (dat.kIntFinExist)
		rxEntity::modifyArc(prevIntFinId, ipt1.m_IntFin, off1.m_IntFin.pt2, off1.m_IntFin.pt3);

	// 마지막 벽체의 끝점을 수정한다.
	if (dat.kExtFinExist)
		rxEntity::modifyArc(nextExtFinId, off2.m_ExtFin.pt1, off2.m_ExtFin.pt2, ipt2.m_ExtFin);
	if (dat.kExtWalExist) {
		rxEntity::modifyArc(nextExtWalUpId, off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2, ipt2.m_ExtWalUp);
		rxEntity::modifyArc(nextExtWalDnId, off2.m_ExtWalDn.pt1, off2.m_ExtWalDn.pt2, ipt2.m_ExtWalDn);
	}
	if (dat.kIntWalExist) {
		rxEntity::modifyArc(nextIntWalUpId, off2.m_IntWalUp.pt1, off2.m_IntWalUp.pt2, ipt2.m_IntWalUp);
		rxEntity::modifyArc(nextIntWalDnId, off2.m_IntWalDn.pt1, off2.m_IntWalDn.pt2, ipt2.m_IntWalDn);
	}
	if (dat.kIntFinExist)
		rxEntity::modifyArc(nextIntFinId, off2.m_IntFin.pt1, off2.m_IntFin.pt2, ipt2.m_IntFin);

	// 닫혀지는 벽체를 그려준다.
	if (dat.kExtFinExist) 
		rxEntity::createLine(ipt2.m_ExtFin, ipt1.m_ExtFin, 
			dat.kExtFinLayer, dat.kExtFinColor);
	
	if (dat.kExtWalExist) {
		rxEntity::createLine(ipt2.m_ExtWalUp, ipt1.m_ExtWalUp,
			dat.kExtWalLayer, dat.kExtWalColor);
		// 1998.12.26 수정
		if (!dat.kIntWalExist)
			rxEntity::createLine(ipt2.m_ExtWalDn, ipt1.m_ExtWalDn,
				dat.kExtWalLayer, dat.kExtWalColor);
		else
			rxEntity::createLine(ipt2.m_ExtWalDn, ipt1.m_ExtWalDn,
				dat.kMidWalLayer, dat.kMidWalColor);
	}
	
	if (dat.kIntWalExist) {
		// 1998.12.26 수정
		rxEntity::createLine(ipt2.m_IntWalUp, ipt1.m_IntWalUp,
			dat.kMidWalLayer, dat.kMidWalColor);
		rxEntity::createLine(ipt2.m_IntWalDn, ipt1.m_IntWalDn,
			dat.kIntWalLayer, dat.kIntWalColor);
	}
	
	if (dat.kIntFinExist) 
		rxEntity::createLine(ipt2.m_IntFin, ipt1.m_IntFin, 
			dat.kIntFinLayer, dat.kIntFinColor);
}

void
LineWallOffset(const AcGePoint3d pt1, const AcGePoint3d pt2,
			   const kWallData dat, const Adesk::Int16 justify, WallOffsetPt& off)
{
	double ang;

	ang = rxGeo::angle(pt1, pt2);

	if (dat.kExtWalExist && !dat.kIntWalExist) {
		if (dat.kExtFinExist) {
			rxGeo::polar(pt1, ang + rxGeo::kRad90, dat.kExtFinWidth + justify, off.m_ExtFin.pt1);
			rxGeo::polar(pt2, ang + rxGeo::kRad90, dat.kExtFinWidth + justify, off.m_ExtFin.pt2);
			rxGeo::polar(off.m_ExtFin.pt1, ang - rxGeo::kRad90, dat.kExtFinWidth, off.m_ExtWalUp.pt1);
			rxGeo::polar(off.m_ExtFin.pt2, ang - rxGeo::kRad90, dat.kExtFinWidth, off.m_ExtWalUp.pt2);
		}
		else {
			rxGeo::polar(pt1, ang + rxGeo::kRad90, justify, off.m_ExtWalUp.pt1);
			rxGeo::polar(pt2, ang + rxGeo::kRad90, justify, off.m_ExtWalUp.pt2);			
		}		
		
		rxGeo::polar(off.m_ExtWalUp.pt1, ang - rxGeo::kRad90, dat.kExtWalWidth, off.m_ExtWalDn.pt1);
		rxGeo::polar(off.m_ExtWalUp.pt2, ang - rxGeo::kRad90, dat.kExtWalWidth, off.m_ExtWalDn.pt2);

		if (dat.kIntFinExist) {
			rxGeo::polar(off.m_ExtWalDn.pt1, ang - rxGeo::kRad90, dat.kIntFinWidth, off.m_IntFin.pt1);
			rxGeo::polar(off.m_ExtWalDn.pt2, ang - rxGeo::kRad90, dat.kIntFinWidth, off.m_IntFin.pt2);
		}
	}	
	else if (dat.kExtWalExist && dat.kIntWalExist) {
		if (dat.kExtFinExist) {
			rxGeo::polar(pt1, ang + rxGeo::kRad90, dat.kExtFinWidth + justify, off.m_ExtFin.pt1);			
			rxGeo::polar(pt2, ang + rxGeo::kRad90, dat.kExtFinWidth + justify, off.m_ExtFin.pt2);
			rxGeo::polar(off.m_ExtFin.pt1, ang - rxGeo::kRad90, dat.kExtFinWidth, off.m_ExtWalUp.pt1);			
			rxGeo::polar(off.m_ExtFin.pt2, ang - rxGeo::kRad90, dat.kExtFinWidth, off.m_ExtWalUp.pt2);
		}
		else {
			rxGeo::polar(pt1, ang + rxGeo::kRad90, justify, off.m_ExtWalUp.pt1);
			rxGeo::polar(pt2, ang + rxGeo::kRad90, justify, off.m_ExtWalUp.pt2);			
		}

		rxGeo::polar(off.m_ExtWalUp.pt1, ang - rxGeo::kRad90, dat.kExtWalWidth, off.m_ExtWalDn.pt1);
		rxGeo::polar(off.m_ExtWalUp.pt2, ang - rxGeo::kRad90, dat.kExtWalWidth, off.m_ExtWalDn.pt2);
		rxGeo::polar(off.m_ExtWalDn.pt1, ang - rxGeo::kRad90, dat.kMidWalWidth, off.m_IntWalUp.pt1);
		rxGeo::polar(off.m_ExtWalDn.pt2, ang - rxGeo::kRad90, dat.kMidWalWidth, off.m_IntWalUp.pt2);
		rxGeo::polar(off.m_IntWalUp.pt1, ang - rxGeo::kRad90, dat.kIntWalWidth, off.m_IntWalDn.pt1);
		rxGeo::polar(off.m_IntWalUp.pt2, ang - rxGeo::kRad90, dat.kIntWalWidth, off.m_IntWalDn.pt2);
		
		if (dat.kIntFinExist) {
			rxGeo::polar(off.m_IntWalDn.pt1, ang - rxGeo::kRad90, dat.kIntFinWidth, off.m_IntFin.pt1);
			rxGeo::polar(off.m_IntWalDn.pt2, ang - rxGeo::kRad90, dat.kIntFinWidth, off.m_IntFin.pt2);
		}
	}
}

void
ArcWallOffset(const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3,
			  const kWallData dat, const Adesk::Int16 justify, WallOffsetPt& off)
{
	double ang1, ang2, ang3, rad;
	AcGePoint3d cpt;

	rxGeo::arcInfo(pt1, pt2, pt3, cpt, rad);

	if (rxGeo::checkSide(pt1, pt3, pt2) == rxGeo::kLeftSide) {
		ang1 = rxGeo::angle(cpt, pt1);
		ang2 = rxGeo::angle(cpt, pt2);
		ang3 = rxGeo::angle(cpt, pt3);
	}
	else if (rxGeo::checkSide(pt1, pt3, pt2) == rxGeo::kRightSide) {
		ang1 = rxGeo::angle(pt1, cpt);
		ang2 = rxGeo::angle(pt2, cpt);
		ang3 = rxGeo::angle(pt3, cpt);
	}

	if (dat.kExtWalExist && !dat.kIntWalExist) {
		if (dat.kExtFinExist) {
			rxGeo::polar(pt1, ang1, dat.kExtFinWidth + justify, off.m_ExtFin.pt1);
			rxGeo::polar(pt2, ang2, dat.kExtFinWidth + justify, off.m_ExtFin.pt2);
			rxGeo::polar(pt3, ang3, dat.kExtFinWidth + justify, off.m_ExtFin.pt3);
			rxGeo::polar(off.m_ExtFin.pt1, ang1 + rxGeo::kRad180, dat.kExtFinWidth, off.m_ExtWalUp.pt1);
			rxGeo::polar(off.m_ExtFin.pt2, ang2 + rxGeo::kRad180, dat.kExtFinWidth, off.m_ExtWalUp.pt2);
			rxGeo::polar(off.m_ExtFin.pt3, ang3 + rxGeo::kRad180, dat.kExtFinWidth, off.m_ExtWalUp.pt3);
		}
		else {
			rxGeo::polar(pt1, ang1, justify, off.m_ExtWalUp.pt1);
			rxGeo::polar(pt2, ang2, justify, off.m_ExtWalUp.pt2);			
			rxGeo::polar(pt3, ang3, justify, off.m_ExtWalUp.pt3);
		}		
		
		rxGeo::polar(off.m_ExtWalUp.pt1, ang1 + rxGeo::kRad180, dat.kExtWalWidth, off.m_ExtWalDn.pt1);
		rxGeo::polar(off.m_ExtWalUp.pt2, ang2 + rxGeo::kRad180, dat.kExtWalWidth, off.m_ExtWalDn.pt2);
		rxGeo::polar(off.m_ExtWalUp.pt3, ang3 + rxGeo::kRad180, dat.kExtWalWidth, off.m_ExtWalDn.pt3);

		if (dat.kIntFinExist) {
			rxGeo::polar(off.m_ExtWalDn.pt1, ang1 + rxGeo::kRad180, dat.kIntFinWidth, off.m_IntFin.pt1);
			rxGeo::polar(off.m_ExtWalDn.pt2, ang2 + rxGeo::kRad180, dat.kIntFinWidth, off.m_IntFin.pt2);
			rxGeo::polar(off.m_ExtWalDn.pt3, ang3 + rxGeo::kRad180, dat.kIntFinWidth, off.m_IntFin.pt3);
		}
	}	
	else if (dat.kExtWalExist && dat.kIntWalExist) {
		if (dat.kExtFinExist) {
			rxGeo::polar(pt1, ang1, dat.kExtFinWidth + justify, off.m_ExtFin.pt1);			
			rxGeo::polar(pt2, ang2, dat.kExtFinWidth + justify, off.m_ExtFin.pt2);
			rxGeo::polar(pt3, ang3, dat.kExtFinWidth + justify, off.m_ExtFin.pt3);
			rxGeo::polar(off.m_ExtFin.pt1, ang1 + rxGeo::kRad180, dat.kExtFinWidth, off.m_ExtWalUp.pt1);			
			rxGeo::polar(off.m_ExtFin.pt2, ang2 + rxGeo::kRad180, dat.kExtFinWidth, off.m_ExtWalUp.pt2);
			rxGeo::polar(off.m_ExtFin.pt3, ang3 + rxGeo::kRad180, dat.kExtFinWidth, off.m_ExtWalUp.pt3);
		}
		else {
			rxGeo::polar(pt1, ang1, justify, off.m_ExtWalUp.pt1);
			rxGeo::polar(pt2, ang2, justify, off.m_ExtWalUp.pt2);			
			rxGeo::polar(pt3, ang3, justify, off.m_ExtWalUp.pt3);			
		}

		rxGeo::polar(off.m_ExtWalUp.pt1, ang1 + rxGeo::kRad180, dat.kExtWalWidth, off.m_ExtWalDn.pt1);		
		rxGeo::polar(off.m_ExtWalUp.pt2, ang2 + rxGeo::kRad180, dat.kExtWalWidth, off.m_ExtWalDn.pt2);		
		rxGeo::polar(off.m_ExtWalUp.pt3, ang3 + rxGeo::kRad180, dat.kExtWalWidth, off.m_ExtWalDn.pt3);		
		rxGeo::polar(off.m_ExtWalDn.pt1, ang1 + rxGeo::kRad180, dat.kMidWalWidth, off.m_IntWalUp.pt1);		
		rxGeo::polar(off.m_ExtWalDn.pt2, ang2 + rxGeo::kRad180, dat.kMidWalWidth, off.m_IntWalUp.pt2);
		rxGeo::polar(off.m_ExtWalDn.pt3, ang3 + rxGeo::kRad180, dat.kMidWalWidth, off.m_IntWalUp.pt3);
		rxGeo::polar(off.m_IntWalUp.pt1, ang1 + rxGeo::kRad180, dat.kIntWalWidth, off.m_IntWalDn.pt1);
		rxGeo::polar(off.m_IntWalUp.pt2, ang2 + rxGeo::kRad180, dat.kIntWalWidth, off.m_IntWalDn.pt2);
		rxGeo::polar(off.m_IntWalUp.pt3, ang3 + rxGeo::kRad180, dat.kIntWalWidth, off.m_IntWalDn.pt3);
		
		if (dat.kIntFinExist) {
			rxGeo::polar(off.m_IntWalDn.pt1, ang1 + rxGeo::kRad180, dat.kIntFinWidth, off.m_IntFin.pt1);			
			rxGeo::polar(off.m_IntWalDn.pt2, ang2 + rxGeo::kRad180, dat.kIntFinWidth, off.m_IntFin.pt2);
			rxGeo::polar(off.m_IntWalDn.pt3, ang3 + rxGeo::kRad180, dat.kIntFinWidth, off.m_IntFin.pt3);
		}
	}
}

void
LineLineIntersect(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
				  WallIntersPt& ipt)
{
	Adesk::Boolean ret;

	if (dat.kExtFinExist) {
		ret = rxGeo::intersPt(off1.m_ExtFin.pt1, off1.m_ExtFin.pt2, 
						      off2.m_ExtFin.pt1, off2.m_ExtFin.pt2, ipt.m_ExtFin);
		if (ret == Adesk::kFalse)
			ipt.m_ExtFin = off1.m_ExtFin.pt2;
	}

	if (dat.kExtWalExist) {
		ret = rxGeo::intersPt(off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2, 
							  off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2, ipt.m_ExtWalUp);
		if (ret == Adesk::kFalse)
			ipt.m_ExtWalUp = off1.m_ExtWalUp.pt2;

		ret = rxGeo::intersPt(off1.m_ExtWalDn.pt1, off1.m_ExtWalDn.pt2, 
							  off2.m_ExtWalDn.pt1, off2.m_ExtWalDn.pt2, ipt.m_ExtWalDn);
		if (ret == Adesk::kFalse)
			ipt.m_ExtWalDn = off1.m_ExtWalDn.pt2;
	}

	if (dat.kIntWalExist) {
		ret = rxGeo::intersPt(off1.m_IntWalUp.pt1, off1.m_IntWalUp.pt2, 
							  off2.m_IntWalUp.pt1, off2.m_IntWalUp.pt2, ipt.m_IntWalUp);
		if (ret == Adesk::kFalse)
			ipt.m_IntWalUp = off1.m_IntWalUp.pt2;

		ret = rxGeo::intersPt(off1.m_IntWalDn.pt1, off1.m_IntWalDn.pt2, 
							  off2.m_IntWalDn.pt1, off2.m_IntWalDn.pt2, ipt.m_IntWalDn);
		if (ret == Adesk::kFalse)
			ipt.m_IntWalDn = off1.m_IntWalDn.pt2;
	}

	if (dat.kIntFinExist) {
		ret = rxGeo::intersPt(off1.m_IntFin.pt1, off1.m_IntFin.pt2, 
							  off2.m_IntFin.pt1, off2.m_IntFin.pt2, ipt.m_IntFin);
		if (ret == Adesk::kFalse)
			ipt.m_IntFin = off1.m_IntFin.pt2;
	}
}

void
LineArcIntersect(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
				 WallIntersPt& ipt)
{
	rxGeo::IntersStatus ret;
	double rad;
	AcGePoint3d cpt, ipt1, ipt2;

	if (dat.kExtFinExist) {
		rxGeo::arcInfo(off2.m_ExtFin.pt1, off2.m_ExtFin.pt2, off2.m_ExtFin.pt3, cpt, rad);
		ret = rxGeo::intersPt(off1.m_ExtFin.pt1, off1.m_ExtFin.pt2, cpt, rad, ipt1, ipt2);
		if (ret == rxGeo::kNoInters)
			ipt.m_ExtFin = off1.m_ExtFin.pt2;
		else if (ret == rxGeo::kOneInters || ret == rxGeo::kTwoInters) 
			ipt.m_ExtFin = ipt1;
	}

	if (dat.kExtWalExist) {
		rxGeo::arcInfo(off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2, off2.m_ExtWalUp.pt3, cpt, rad);
		ret = rxGeo::intersPt(off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2, cpt, rad, ipt1, ipt2);
		if (ret == rxGeo::kNoInters)
			ipt.m_ExtWalUp = off1.m_ExtWalUp.pt2;
		else if (ret == rxGeo::kOneInters || ret == rxGeo::kTwoInters) 
			ipt.m_ExtWalUp = ipt1;

		rxGeo::arcInfo(off2.m_ExtWalDn.pt1, off2.m_ExtWalDn.pt2, off2.m_ExtWalDn.pt3, cpt, rad);
		ret = rxGeo::intersPt(off1.m_ExtWalDn.pt1, off1.m_ExtWalDn.pt2, cpt, rad, ipt1, ipt2);
		if (ret == rxGeo::kNoInters)
			ipt.m_ExtWalDn = off1.m_ExtWalDn.pt2;
		else if (ret == rxGeo::kOneInters || ret == rxGeo::kTwoInters) 
			ipt.m_ExtWalDn = ipt1;
	}

	if (dat.kIntWalExist) {
		rxGeo::arcInfo(off2.m_IntWalUp.pt1, off2.m_IntWalUp.pt2, off2.m_IntWalUp.pt3, cpt, rad);
		ret = rxGeo::intersPt(off1.m_IntWalUp.pt1, off1.m_IntWalUp.pt2, cpt, rad, ipt1, ipt2);
		if (ret == rxGeo::kNoInters)
			ipt.m_IntWalUp = off1.m_IntWalUp.pt2;
		else if (ret == rxGeo::kOneInters || ret == rxGeo::kTwoInters) 
			ipt.m_IntWalUp = ipt1;

		rxGeo::arcInfo(off2.m_IntWalDn.pt1, off2.m_IntWalDn.pt2, off2.m_IntWalDn.pt3, cpt, rad);
		ret = rxGeo::intersPt(off1.m_IntWalDn.pt1, off1.m_IntWalDn.pt2, cpt, rad, ipt1, ipt2);
		if (ret == rxGeo::kNoInters)
			ipt.m_IntWalDn = off1.m_IntWalDn.pt2;
		else if (ret == rxGeo::kOneInters || ret == rxGeo::kTwoInters) 
			ipt.m_IntWalDn = ipt1;
	}

	if (dat.kIntFinExist) {
		rxGeo::arcInfo(off2.m_IntFin.pt1, off2.m_IntFin.pt2, off2.m_IntFin.pt3, cpt, rad);
		ret = rxGeo::intersPt(off1.m_IntFin.pt1, off1.m_IntFin.pt2, cpt, rad, ipt1, ipt2);
		if (ret == rxGeo::kNoInters)
			ipt.m_IntFin = off1.m_IntFin.pt2;
		else if (ret == rxGeo::kOneInters || ret == rxGeo::kTwoInters) 
			ipt.m_IntFin = ipt1;
	}
}

void
ArcLineIntersect(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
				 WallIntersPt& ipt)
{
	rxGeo::IntersStatus ret;
	double rad;
	AcGePoint3d cpt, ipt1, ipt2;

	if (dat.kExtFinExist) {
		rxGeo::arcInfo(off1.m_ExtFin.pt1, off1.m_ExtFin.pt2, off1.m_ExtFin.pt3, cpt, rad);
		ret = rxGeo::intersPt(off2.m_ExtFin.pt1, off2.m_ExtFin.pt2, cpt, rad, ipt1, ipt2);
		if (ret == rxGeo::kNoInters)
			ipt.m_ExtFin = off1.m_ExtFin.pt3;
		else if (ret == rxGeo::kOneInters || ret == rxGeo::kTwoInters) 
			ipt.m_ExtFin = ipt1;
	}

	if (dat.kExtWalExist) {
		rxGeo::arcInfo(off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2, off1.m_ExtWalUp.pt3, cpt, rad);
		ret = rxGeo::intersPt(off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2, cpt, rad, ipt1, ipt2);
		if (ret == rxGeo::kNoInters)
			ipt.m_ExtWalUp = off1.m_ExtWalUp.pt3;
		else if (ret == rxGeo::kOneInters || ret == rxGeo::kTwoInters) 
			ipt.m_ExtWalUp = ipt1;

		rxGeo::arcInfo(off1.m_ExtWalDn.pt1, off1.m_ExtWalDn.pt2, off1.m_ExtWalDn.pt3, cpt, rad);
		ret = rxGeo::intersPt(off2.m_ExtWalDn.pt1, off2.m_ExtWalDn.pt2, cpt, rad, ipt1, ipt2);
		if (ret == rxGeo::kNoInters)
			ipt.m_ExtWalDn = off1.m_ExtWalDn.pt3;
		else if (ret == rxGeo::kOneInters || ret == rxGeo::kTwoInters) 
			ipt.m_ExtWalDn = ipt1;
	}

	if (dat.kIntWalExist) {
		rxGeo::arcInfo(off1.m_IntWalUp.pt1, off1.m_IntWalUp.pt2, off1.m_IntWalUp.pt3, cpt, rad);
		ret = rxGeo::intersPt(off2.m_IntWalUp.pt1, off2.m_IntWalUp.pt2, cpt, rad, ipt1, ipt2);
		if (ret == rxGeo::kNoInters)
			ipt.m_IntWalUp = off1.m_IntWalUp.pt3;
		else if (ret == rxGeo::kOneInters || ret == rxGeo::kTwoInters) 
			ipt.m_IntWalUp = ipt1;

		rxGeo::arcInfo(off1.m_IntWalDn.pt1, off1.m_IntWalDn.pt2, off1.m_IntWalDn.pt3, cpt, rad);
		ret = rxGeo::intersPt(off2.m_IntWalDn.pt1, off2.m_IntWalDn.pt2, cpt, rad, ipt1, ipt2);
		if (ret == rxGeo::kNoInters)
			ipt.m_IntWalDn = off1.m_IntWalDn.pt3;
		else if (ret == rxGeo::kOneInters || ret == rxGeo::kTwoInters) 
			ipt.m_IntWalDn = ipt1;
	}

	if (dat.kIntFinExist) {
		rxGeo::arcInfo(off1.m_IntFin.pt1, off1.m_IntFin.pt2, off1.m_IntFin.pt3, cpt, rad);
		ret = rxGeo::intersPt(off2.m_IntFin.pt1, off2.m_IntFin.pt2, cpt, rad, ipt1, ipt2);
		if (ret == rxGeo::kNoInters)
			ipt.m_IntFin = off1.m_IntFin.pt3;
		else if (ret == rxGeo::kOneInters || ret == rxGeo::kTwoInters) 
			ipt.m_IntFin = ipt1;
	}
}

void
ArcArcIntersect(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
				WallIntersPt& ipt, ArcArcInfo& info)
{
	rxGeo::IntersStatus ret;
	AcGePoint3d ipt1, ipt2;
	AcGeCircArc3d arc1, arc2;
	
	if (dat.kExtFinExist) {
		arc1.set(off1.m_ExtFin.pt1, off1.m_ExtFin.pt2, off1.m_ExtFin.pt3);
		arc2.set(off2.m_ExtFin.pt1, off2.m_ExtFin.pt2, off2.m_ExtFin.pt3);
		ret = rxGeo::intersPt(arc1, arc2, ipt1, ipt2);
		if (ret == rxGeo::kNoInters) {
			ipt.m_ExtFin = off1.m_ExtFin.pt3;
			
			info.m_bExtFin = Adesk::kFalse;
			info.m_ptExtFin = off2.m_ExtFin.pt1;
		}
		else if (ret == rxGeo::kOneInters) {
			ipt.m_ExtFin = ipt1;

			info.m_bExtFin = Adesk::kTrue;
		}
		else if (ret == rxGeo::kTwoInters) {
			if (arc1.isOn(ipt1)) 
				ipt.m_ExtFin = ipt1;
			else if (arc1.isOn(ipt2)) 
				ipt.m_ExtFin = ipt2;

			info.m_bExtFin = Adesk::kTrue;
		}
	}

	if (dat.kExtWalExist) {
		arc1.set(off1.m_ExtWalUp.pt1, off1.m_ExtWalUp.pt2, off1.m_ExtWalUp.pt3);
		arc2.set(off2.m_ExtWalUp.pt1, off2.m_ExtWalUp.pt2, off2.m_ExtWalUp.pt3);
		ret = rxGeo::intersPt(arc1, arc2, ipt1, ipt2);
		if (ret == rxGeo::kNoInters) {
			ipt.m_ExtWalUp = off1.m_ExtWalUp.pt3;

			info.m_bExtWalUp = Adesk::kFalse;
			info.m_ptExtWalUp = off2.m_ExtWalUp.pt1;
		}
		else if (ret == rxGeo::kOneInters) {
			ipt.m_ExtWalUp = ipt1;

			info.m_bExtWalUp = Adesk::kTrue;
		}
		else if (ret == rxGeo::kTwoInters) {
			if (arc1.isOn(ipt1))
				ipt.m_ExtWalUp = ipt1;
			else if (arc1.isOn(ipt2))
				ipt.m_ExtWalUp = ipt2;

			info.m_bExtWalUp = Adesk::kTrue;
		}

		arc1.set(off1.m_ExtWalDn.pt1, off1.m_ExtWalDn.pt2, off1.m_ExtWalDn.pt3);
		arc2.set(off2.m_ExtWalDn.pt1, off2.m_ExtWalDn.pt2, off2.m_ExtWalDn.pt3);
		ret = rxGeo::intersPt(arc1, arc2, ipt1, ipt2);
		if (ret == rxGeo::kNoInters) {
			ipt.m_ExtWalDn = off1.m_ExtWalDn.pt3;

			info.m_bExtWalDn = Adesk::kFalse;
			info.m_ptExtWalDn = off2.m_ExtWalDn.pt1;
		}
		else if (ret == rxGeo::kOneInters) {
			ipt.m_ExtWalDn = ipt1;

			info.m_bExtWalDn = Adesk::kTrue;
		}
		else if (ret == rxGeo::kTwoInters) {
			if (arc1.isOn(ipt1))
				ipt.m_ExtWalDn = ipt1;
			else if (arc1.isOn(ipt2))
				ipt.m_ExtWalDn = ipt2;

			info.m_bExtWalDn = Adesk::kTrue;
		}
	}

	if (dat.kIntWalExist) {
		arc1.set(off1.m_IntWalUp.pt1, off1.m_IntWalUp.pt2, off1.m_IntWalUp.pt3);
		arc2.set(off2.m_IntWalUp.pt1, off2.m_IntWalUp.pt2, off2.m_IntWalUp.pt3);
		ret = rxGeo::intersPt(arc1, arc2, ipt1, ipt2);
		if (ret == rxGeo::kNoInters) {
			ipt.m_IntWalUp = off1.m_IntWalUp.pt3;

			info.m_bIntWalUp = Adesk::kFalse;
			info.m_ptIntWalUp = off2.m_IntWalUp.pt1;
		}
		else if (ret == rxGeo::kOneInters) {
			ipt.m_IntWalUp = ipt1;

			info.m_bIntWalUp = Adesk::kTrue;
		}
		else if (ret == rxGeo::kTwoInters) {
			if (arc1.isOn(ipt1))
				ipt.m_IntWalUp = ipt1;
			else if (arc1.isOn(ipt2))
				ipt.m_IntWalUp = ipt2;

			info.m_bIntWalUp = Adesk::kTrue;
		}

		arc1.set(off1.m_IntWalDn.pt1, off1.m_IntWalDn.pt2, off1.m_IntWalDn.pt3);
		arc2.set(off2.m_IntWalDn.pt1, off2.m_IntWalDn.pt2, off2.m_IntWalDn.pt3);
		ret = rxGeo::intersPt(arc1, arc2, ipt1, ipt2);
		if (ret == rxGeo::kNoInters) {
			ipt.m_IntWalDn = off1.m_IntWalDn.pt3;

			info.m_bIntWalDn = Adesk::kFalse;
			info.m_ptIntWalDn = off2.m_IntWalDn.pt1;
		}
		else if (ret == rxGeo::kOneInters) {
			ipt.m_IntWalDn = ipt1;

			info.m_bIntWalDn = Adesk::kTrue;
		}
		else if (ret == rxGeo::kTwoInters) {
			if (arc1.isOn(ipt1))
				ipt.m_IntWalDn = ipt1;
			else if (arc1.isOn(ipt2))
				ipt.m_IntWalDn = ipt2;

			info.m_bIntWalDn = Adesk::kTrue;
		}
	}

	if (dat.kIntFinExist) {
		arc1.set(off1.m_IntFin.pt1, off1.m_IntFin.pt2, off1.m_IntFin.pt3);
		arc2.set(off2.m_IntFin.pt1, off2.m_IntFin.pt2, off2.m_IntFin.pt3);
		ret = rxGeo::intersPt(arc1, arc2, ipt1, ipt2);
		if (ret == rxGeo::kNoInters)  {
			ipt.m_IntFin = off1.m_IntFin.pt3;

			info.m_bIntFin = Adesk::kFalse;
			info.m_ptIntFin = off2.m_IntFin.pt1;
		}
		else if (ret == rxGeo::kOneInters) {
			ipt.m_IntFin = ipt1;

			info.m_bIntFin = Adesk::kTrue;
		}
		else if (ret == rxGeo::kTwoInters) { 
			if (arc1.isOn(ipt1))
				ipt.m_IntFin = ipt1;
			else if (arc1.isOn(ipt2))
				ipt.m_IntFin = ipt2;

			info.m_bIntFin = Adesk::kTrue;
		}
	}
}

AutoBreakStatus
IsWallPicked(const AcGePoint3d pt)
{
	AutoBreakStatus ret = kNoBreakWallSelect;
	rxSelSet ssGrp;
	rxSelSet::SelSetStatus stat;
	AcDbEntity* pEnt;

	CString cenlayer;
	//cenlayer.Format("%s", Check_Layer("C01"));
	Check_Layer(_T("C01"), cenlayer.GetBuffer(100)); // modified by lado   
	stat = ssGrp.crossingSelect(pt, pt);
	if (stat == rxSelSet::kSelected) {		
		for(long i = 0L;i < ssGrp.length();i++) {
			pEnt = ssGrp.openAt(i);

			// 중심선을 선택하는 경우
			if (cenlayer.CompareNoCase(pEnt->layer()) == 0) {
				//ret = kNoBreakWallSelect;							
				pEnt->close();
				continue;
			}
			// 원호 벽체를 선택하는 경우
			else if (pEnt->isKindOf(AcDbCircle::desc()) == Adesk::kTrue ||
				pEnt->isKindOf(AcDbArc::desc()) == Adesk::kTrue) 
				ret = kBreakArcWallSelect;
			// 마감선을 선택한 경우
			//else if (strcmp(pEnt->layer(), "FIN") == 0) 
			//	ret = kBreakFinishSelect;			
			else 
				ret = kBreakWallSelect;

			pEnt->close();
		}
	}
	else if (stat == rxSelSet::kNone || stat == rxSelSet::kCanceled) 
		ret = kNoBreakWallSelect;
	
	return ret;
}

void
GetBreakWallInfo(const AcGePoint3d pt1, const AcGePoint3d pt2, BreakWallInfo& info)
{
	rxSelSet ssGrp;
	rxSelSet::SelSetStatus stat;
	
	stat = ssGrp.crossingSelect(pt1, pt2);
	CString cenlayer, finlayer, collayer;
	//finlayer.Format("%s", Check_Layer("C12"));
	Check_Layer(_T("C12"), finlayer.GetBuffer(100));  
	//cenlayer.Format("%s", Check_Layer("C01"));
	Check_Layer(_T("C01"), cenlayer.GetBuffer(100));  
	//collayer.Format("%s", Check_Layer("C04"));
	Check_Layer(_T("C04"), collayer.GetBuffer(100)); // modified by lado     
	if (stat == rxSelSet::kSelected) {
		rxSelSetIterator ssIter(ssGrp);
		AcDbEntity* pEnt;

		info.kFinExist = info.kWalExist = Adesk::kFalse;

		for(ssIter.atFirst();!ssIter.done();ssIter.next()) {			
			pEnt = ssIter.openEntity();
			if (pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
				AcDbLine* pLine = (AcDbLine*)pEnt;
				if (cenlayer.CompareNoCase(pLine->layer()) == 0) {
					pLine->close();
					continue;
				}
				else if (finlayer.CompareNoCase(pLine->layer()) == 0) {
					info.kFinExist = Adesk::kTrue;
					info.kFinPt1 = pLine->startPoint();					
					info.kFinPt2 = pLine->endPoint();
					ssIter.objId(info.kFinId);
				}
				else if (collayer.CompareNoCase(pLine->layer()) == 0) {
					info.kWalExist = Adesk::kTrue;
					info.kWalPt1 = pLine->startPoint();
					info.kWalPt2 = pLine->endPoint();
					ssIter.objId(info.kWalId);
				}
				else {
					info.kWalExist = Adesk::kFalse;
					info.kWalPt1 = pLine->startPoint();
					info.kWalPt2 = pLine->endPoint();
					ssIter.objId(info.kWalId);
				}
				pLine->close();
			}			
		}
		
		pEnt->close();
	}
}

Adesk::Boolean
IsSameLayer(const AcDbObjectId objId1, const AcDbObjectId objId2)
{
	AcDbEntity* pEnt1 = (AcDbEntity*)rxUtils::openAcDbEntity(objId1);
	if (pEnt1 == NULL)
		return Adesk::kFalse;
	
	AcDbEntity* pEnt2 = (AcDbEntity*)rxUtils::openAcDbEntity(objId2);
	if (pEnt2 == NULL) {
		pEnt1->close();
		return Adesk::kFalse;
	}

	if (_tcscmp(pEnt1->layer(), pEnt2->layer()) != 0) {   
		pEnt1->close();
		pEnt2->close();
		return Adesk::kFalse;
	}

	pEnt1->close();
	pEnt2->close();
		
	return Adesk::kTrue;
}

Adesk::Boolean
IsWallExist(const CObList* pPickList)
{
	Adesk::Boolean ret = Adesk::kFalse;
	int nRemain, nCount = 0;
	rxSelSet ssGrp;
	rxSelSet::SelSetStatus stat;
	POSITION pos;
	AcGePoint3d pt1, pt2;
	WallPickNode* pNode = (WallPickNode*)pPickList->GetHead();

	pos = pPickList->GetHeadPosition();
	CString collayer;
	//collayer.Format("%s", Check_Layer("C04"));
	Check_Layer(_T("C04"), collayer.GetBuffer(100)); // modified by lado    
	while(pos) {
		pNode = (WallPickNode*)pPickList->GetNext(pos);
		pt1 = pNode->getPt1();
		pt2 = pNode->getPt2();

		stat = ssGrp.crossingSelect(pt1, pt2);
		if (stat == rxSelSet::kSelected) {
			rxSelSetIterator ssIter(ssGrp);
			AcDbEntity* pEnt;

			for(ssIter.atFirst();!ssIter.done();ssIter.next()) {
				pEnt = ssIter.openEntity();
				if (pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
					AcDbLine* pLine = (AcDbLine*)pEnt;
					if (collayer.CompareNoCase(pLine->layer()) == 0) 
						nCount++;
					pLine->close();
				}
			}		
			pEnt->close();
		}
	}

	nRemain = nCount % 2;
	if (nRemain == 0)
		ret = Adesk::kFalse;
	else if (nRemain == 1)
		ret = Adesk::kTrue;
	
	return ret;
}

void
RedrawWallRubberLine(GrclearState state)
{	
	ads_redraw(NULL, NULL);
	
	// get the current vport
	struct resbuf cvport;
	TCHAR* sysvar = _T("CVPORT");   
	ads_getvar(sysvar, &cvport);
	int vport = cvport.resval.rint;
   
	// get the current drawings block table
    AcDbBlockTable *pBlockTable;

    if (acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead) != Acad::eOk) {
		//ads_printf("Error getting block table\n");
		ads_printf(_T("<*ERROR*> 블럭 테이블을 얻을 수 없습니다."));   
		return;
    }

	if (vport == 1) {
		AcDbIntArray vports; 
		GrclearPspace(vports, pBlockTable, state);
		for (Adesk::Int16 curr = 0; curr < vports.length(); curr++)
			ProcessMsViewport(vports.at(curr), pBlockTable, state);		
	} 
	else
		GrclearMspace(pBlockTable, state);
	
	// done with the block table
	pBlockTable->close();
}

// process paperspace viewports
void 
ProcessMsViewport(Adesk::Int16 cvp, AcDbBlockTable* pBlockTable, GrclearState state)
{
	struct resbuf *ocv = NULL, *ncv = NULL, *oce = NULL, *nce = NULL;

	// save old/set new vport
	ncv = ads_newrb(RTSHORT);
	ncv->resval.rint = cvp;
	nce = ads_newrb(RTSHORT);
	nce->resval.rint = 0;
	ads_getvar(_T("cmdecho"), oce);  
	ads_setvar(_T("cmdecho"), nce);  
	
	// activate vport
	ads_command(RTSTR, _T("_.MSPACE"), RTNONE);  
	ads_getvar(_T("cvport"), ocv);  
	ads_setvar(_T("cvport"), ncv);  
	
	// clear mspace graphics
	GrclearMspace(pBlockTable, state);			
	
	// set old vport
	ads_setvar(_T("cvport"), ocv);  
	ads_command(RTSTR, _T("_.PSPACE"), RTNONE);		  		
	ads_setvar(_T("cmdecho"), oce);  
	
	ads_relrb(ncv);
	ads_relrb(ocv);
	ads_relrb(oce);
	ads_relrb(nce);
}

// clears coolwhips display of paperspace ents
void
GrclearPspace(AcDbIntArray& vports, AcDbBlockTable* pBlockTable, GrclearState state)
{
	Acad::ErrorStatus es;

	// get the block table
    AcDbBlockTableRecord *pBlockTableRecord;
    es = pBlockTable->getAt(ACDB_PAPER_SPACE, pBlockTableRecord, AcDb::kForRead);
	
	// the a new iterator for this space
	AcDbBlockTableRecordIterator* pBlockTableRecordIter;
	es = pBlockTableRecord->newIterator(pBlockTableRecordIter);
	
	// loop thru all the entities in this space
	for (; !pBlockTableRecordIter->done(); pBlockTableRecordIter->step()) {	
		// get the current entity id
		AcDbObjectId objId;
		es = pBlockTableRecordIter->getEntityId(objId);
		
		// get the ename for the redraw
		ads_name en;
		es = acdbGetAdsName(en, objId);	
		AcDbEntity *pEnt;
		
		// find out what we have, if it is a viewport and not number 1
		// then set that viewport and run clear on the contents of it
		pBlockTableRecordIter->getEntity(pEnt, AcDb::kForRead);
		if (pEnt->isA() == AcDbViewport::desc()) {
			AcDbViewport* pViewport;
			pViewport = AcDbViewport::cast(pEnt);
			Adesk::Int16 cvp = 0;
			cvp = pViewport->number();
			
			// update the array of vport id's
			if ( cvp != 1 )
				vports.append(cvp);		
		}

		// use redraw to change CoolWhips drawable rep of the ent	

		//// NOTE: In the Beta 1 release of AutoCAD r14 the redraw function 
		//// with the hide option can not be used on an AcDbImage object.  
		//// In later builds the check for AcDbImage may not be needed.
		//   
		////if(!pEnt->isKindOf(AcDbImage::desc())) {
		//	ads_redraw(en, state);
		////}
		
		AcDbObjectId id = pEnt->layerId();

		AcDbLayerTableRecord *LTR;
		es = acdbOpenObject(LTR, id, AcDb::kForRead);
		if (es == Acad::eOk){
			if(!LTR->isOff()){
				ads_redraw(en, state);
			}
			LTR->close();
		}

		pEnt->close();
	}

	// done with the iterator 
	delete pBlockTableRecordIter;
    pBlockTableRecord->close();
}

// clears coolwhips display of model ents

void
GrclearMspace(AcDbBlockTable* pBlockTable, GrclearState state)
{	
	Acad::ErrorStatus es;
	
	// get the block table
    AcDbBlockTableRecord *pBlockTableRecord;
    es = pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord, AcDb::kForRead);
	
	// the a new iterator for this space
	AcDbBlockTableRecordIterator* pBlockTableRecordIter;
	es = pBlockTableRecord->newIterator(pBlockTableRecordIter);
	
	// loop thru all the entities in this space
	for (; !pBlockTableRecordIter->done(); pBlockTableRecordIter->step()) {	
		// get the current entity id
		AcDbObjectId objId;
		es = pBlockTableRecordIter->getEntityId(objId);
		
		// get the ename for the redraw
		ads_name en;
		es = acdbGetAdsName(en, objId);
		AcDbEntity *pEnt;

		// find out what we have, if it is an AcDbImage object don't redraw it

		// NOTE: In the Beta 1 release of AutoCAD r14 the redraw function 
		// with the hide option can not be used on an AcDbImage object.  
		// In later builds the check for AcDbImage may not be needed.

		pBlockTableRecordIter->getEntity(pEnt, AcDb::kForRead);

		////ads_printf("%s\n", pEnt->isA()->name());
		////if(!pEnt->isKindOf(AcDbImage::desc())) {
		//	ads_redraw(en, state);
		////}

	    AcDbObjectId id = pEnt->layerId();

		AcDbLayerTableRecord *LTR;
		es = acdbOpenObject(LTR, id, AcDb::kForRead);
		if (es == Acad::eOk){
			if(!LTR->isOff()){
				ads_redraw(en, state);
			}
			LTR->close();
		}
		pEnt->close();
	}
	
	// done with the iterator 
	delete pBlockTableRecordIter;
	pBlockTableRecord->close();
}