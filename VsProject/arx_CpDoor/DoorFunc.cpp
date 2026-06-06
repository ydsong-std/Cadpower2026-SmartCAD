///////////////////////////////////////////////////////////////////////////////
//
//	DoorFunc.cpp
//		- made by lado - 2002/03/15
//

#include "StdAfx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "common.h"
//#include "cvar.h"
//#include "AcadStdAfx.h"
//#include "rxLib.h"
//#include "AcExtensionModule.h"
//#include "swlock.h"
//#include "IsActiveCmd.h"

#include "DoorFunc.h"

#include "DoorCFG.h"
#include "DoorPlanDlg.h"
//#include "CpOsMode.h"	//-- by iknow... 2006.5.15 --//


//////////////////////////////////////////////////////////////////////////////////////
// 평면 문 그리기
//////////////////////////////////////////////////////////////////////////////////////

CDoorCFG* m_pDoorCFG = NULL;

CStringArray DoorSizeList;
CStringArray FrameWidthList;
CStringArray PosValueList;

#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif
void dod_main_draw();

void DoorPlanProc(void);
BOOL InitDoorCFG();

void DoorPlanDraw(void)
{
	ads_printf(_T("\n>> Door Plan Draw"));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return;
	}

	//-- by iknow... 2004.04.23 --//
	//cpads_init();
	CString clayer, color;
	int ortho;
	double pwid;
	VarGetString(_T("CLAYER"), clayer);	
	VarGetShort(_T("ORTHOMODE"), ortho);	
	VarGetString(_T("CECOLOR"), color);	
	VarGetReal(_T("PLINEWID"), pwid);	
	VarSetReal(_T("PLINEWID"), 0);	
	VarSetShort(_T("CMDECHO"), 0);	
	CpOsMode::GetPtr()->initialize();

	DoorPlanProc();

	VarSetString(_T("CLAYER"), clayer);	
	VarSetShort(_T("ORTHOMODE"), ortho);	
	VarSetString(_T("CECOLOR"), color);	
	VarSetReal(_T("PLINEWID"), pwid);	
	VarSetShort(_T("CMDECHO"), 1);	
	CpOsMode::GetPtr()->restore();
	//cpads_reco();
}

void DoorPlanProc(void)
{
	if (m_pDoorCFG == NULL) {
		if (!InitDoorCFG())
			return;
	}

	/////////////////////////////////////////////////////////////////////////
	// Modal dialog
	CAcModuleResourceOverride thisResource;
	CDoorPlanDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if (dlg.DoModal() == IDCANCEL)
		return;
	dod_main_draw();
}

BOOL InitDoorCFG()
{
	if ((m_pDoorCFG = new CDoorCFG()) == NULL) {
		AfxMessageBox(_T("메모리가 부족합니다."));	
		return FALSE;
	}

	DoorSizeList.RemoveAll();
	PosValueList.RemoveAll();
	FrameWidthList.RemoveAll();

//-- by iknow... 2003.12.04 --//
//	초기 실행시마다 기본값을 사용되도록하던것을. 저장값을 불러 오도록 수정.
	m_pDoorCFG->loadDoorCFG();
	CString szTemp;

	szTemp.Format(_T("%d"), m_pDoorCFG->getDoorSize());	
	DoorSizeList.Add(szTemp);

	szTemp.Format(_T("%d"), m_pDoorCFG->getPositionValue());	
	PosValueList.Add(szTemp);

	szTemp.Format(_T("%d"), m_pDoorCFG->getFrameWidth());	
	FrameWidthList.Add(szTemp);

	return TRUE;

//	/////////////////////////////////////////////////////////////////////////
//	// 초기 설정을 한다.
//	/////////////////////////////////////////////////////////////////////////		
//	CString szTemp;
//
//	// Detail/Sample
//	m_pDoorCFG->setDetailSimple(CDoorCFG::Detail);
//	// 유형
//	m_pDoorCFG->setDoorType(CDoorCFG::DoorType1);
//	// 크기
//	m_pDoorCFG->setDoorSize(900);
//	szTemp.Format("%d", m_pDoorCFG->getDoorSize());
//	DoorSizeList.Add(szTemp);
//	// 문턱
//	m_pDoorCFG->setSillType(CDoorCFG::Sill);
//	// 위치
//	m_pDoorCFG->setPosition(CDoorCFG::Center);
//	// 위치값
//	m_pDoorCFG->setPositionValue(0);
//	szTemp.Format("%d", m_pDoorCFG->getPositionValue());
//	PosValueList.Add(szTemp);
//	// 방법
//	m_pDoorCFG->setMethod(CDoorCFG::OnePoint);
//	// 벽끝선에서 거리
//	m_pDoorCFG->setWallDist(100);
//	// 문틀 체크
//	m_pDoorCFG->setFrameCheck(TRUE);
//	// 문틀폭
//	m_pDoorCFG->setFrameWidth(120);
//	szTemp.Format("%d", m_pDoorCFG->getFrameWidth());
//	FrameWidthList.Add(szTemp);
//	// Wood/Steel
//	m_pDoorCFG->setWoodSteel(CDoorCFG::Wood);
//	// 문틀유형
//	m_pDoorCFG->setFrameType(CDoorCFG::FrameType1);
//	// 마감선 두께 체크
//	m_pDoorCFG->setFinishCheck(TRUE);
//	// 마감선 두께
//	m_pDoorCFG->setFinishWidth(25);
//	// 마구리 정리
//	m_pDoorCFG->setTrimType(CDoorCFG::TrimType1);
//
//	// 문 레이어
//	//m_pDoorCFG->setDoorLayer(_T("WID"));
//	//szTemp.Format("%s", setlayer("C07"));
//	setlayer("C07", szTemp.GetBuffer(100)); // modified by lado - 2002/03/15
//	m_pDoorCFG->setDoorLayer(szTemp);
//	// 문 색상
//	m_pDoorCFG->setDoorColor(rxDefs::kByLayer);
//	// 문틀 색상
//	m_pDoorCFG->setFrameColor(rxDefs::kByLayer);
//	// 문턱 색상
//	m_pDoorCFG->setSillColor(rxDefs::kByLayer);
//
//	m_pDoorCFG->setGapSize(0);
//
//	return TRUE;
}
