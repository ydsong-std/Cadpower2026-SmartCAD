//----------------------------------------------------------------
//
//  ColumnDrawProc.cpp
// 
//  Author		: Lim seok woo
//  Date		: 1999.02.12
//  Description : 
//
//----------------------------------------------------------------

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"   
//#include "common.h"

#include "ColumnCFG.h"
#include "ColumnDlg.h"
#include "ColumnDrawProc.h"

CColumnCFG* m_pColumnCFG = NULL;

//extern char *Check_Layer(char *);
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

BOOL
InitColumnCFG();

void 
ColumnDrawProc(void)
{
	if (m_pColumnCFG == NULL) {
		if (!InitColumnCFG())
			return;
	}

	CAcModuleResourceOverride thisResource;
	CColumnDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if (dlg.DoModal() == IDOK) {
		COD_Main();
	}
}

BOOL 
InitColumnCFG()
{
	if ((m_pColumnCFG = new CColumnCFG()) == NULL) {
		AfxMessageBox(_T("메모리가 부족합니다.")); 
		return FALSE;
	}

	/////////////////////////////////////////////////////////////////////////
	// 초기 설정을 한다.
	/////////////////////////////////////////////////////////////////////////		
	CString szTemp;

	// 기둥 유형
	m_pColumnCFG->setType(CColumnCFG::kColumnType1);
	// 기둥 크기 (A)
	m_pColumnCFG->setHorSize(600);	
	// 기둥 크기 (B)
	m_pColumnCFG->setVerSize(600);
	// 기둥 위치 (X)
	m_pColumnCFG->setHorPos(300);
	// 기둥 위치 (Y)
	m_pColumnCFG->setVerPos(300);
	// 리스트 위치
	m_pColumnCFG->setListPos(0);
	// 철골 높이
	m_pColumnCFG->setStlHeight(0);
	// 철골 폭
	m_pColumnCFG->setStlWidth(0);
	// 철골 웨브 두께
	m_pColumnCFG->setStlWeb(0);
	// 철골 플랜지 두께
	m_pColumnCFG->setStlFlange(0);
	// 마감 여부
	m_pColumnCFG->isSetFinish(TRUE);
	// 마감 두께
	m_pColumnCFG->setFinish(25);
	// 해치 여부
	m_pColumnCFG->isSetHatch(TRUE);
	// 해치 두께
	m_pColumnCFG->setHatch(15);
	// 기둥회전각도 여부
	m_pColumnCFG->isSetColRotate(TRUE);
	// 기둥회전 각도
	m_pColumnCFG->setColRotate(0);
	// 철골회전각도 여부
	m_pColumnCFG->isSetStlRotate(TRUE);
	// 철골회전각도
	m_pColumnCFG->setStlRotate(0);
	// 벽체 자동 절단 여부
	m_pColumnCFG->isSetAutoBreak(TRUE);
	// 그리기 방법
	m_pColumnCFG->setMethod(CColumnCFG::kColumnMethod1);

	TCHAR temp[100]; // added by lado 
	// 기둥 레이어 & 색상
	//m_pColumnCFG->setColLayer(Check_Layer("C02"));
	Check_Layer(_T("C02"), temp); m_pColumnCFG->setColLayer(temp); // modified by lado      
	m_pColumnCFG->setColColor(rxDefs::kByLayer);

	// 마감선 레이어 & 색상
	//m_pColumnCFG->setFinLayer(Check_Layer("C12"));
	Check_Layer(_T("C12"), temp); m_pColumnCFG->setFinLayer(temp); // modified by lado        
	m_pColumnCFG->setFinColor(rxDefs::kByLayer);

	// 철골 레이어 & 색상
	//m_pColumnCFG->setStlLayer(Check_Layer("C05"));
	Check_Layer(_T("C05"), temp); m_pColumnCFG->setStlLayer(temp); // modified by lado          
	m_pColumnCFG->setStlColor(rxDefs::kByLayer);

	// 해치 레이어 & 색상
	//m_pColumnCFG->setHatLayer(Check_Layer("C13"));
	Check_Layer(_T("C13"), temp); m_pColumnCFG->setHatLayer(temp); // modified by lado      
	m_pColumnCFG->setHatColor(rxDefs::kByLayer);

	return TRUE;
}