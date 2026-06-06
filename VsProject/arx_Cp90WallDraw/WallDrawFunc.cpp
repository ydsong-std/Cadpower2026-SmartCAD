#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h"
//#include "rxLib.h"
//#include "common.h"
//#include "IsActiveCmd.h"
//#include "swLock.h"


#include "WallCommonHeader.h"
#include "WallDrawCFG.h"
#include "WallDrawDlg.h"



//static HWND hWndACAD = NULL;
//CWallDrawDlg* m_pWallDrawDlg = NULL;
CWallDrawCFG* m_pWallDrawCFG = NULL;
//Adesk::Boolean m_bCreateWallDrawDlg = Adesk::kFalse;
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

//extern char *Check_Layer(char *); // blocked by lado

extern void
PointDrawProc();
extern void
CenterOffsetDrawProc();
extern void
TwoPointDrawProc();
extern void
ColumnWallDrawProc();

BOOL InitWallCFG();
void WallDrawProc(void);

extern "C" void WallDraw()
{
	ads_printf(_T("\n>> Wall Draw"));  

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if(isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);  
		return;
	}

	cpads_init();

	WallDrawProc();

	cpads_reco();
//	ads_retvoid(); // blocked by lado
}

void
WallDrawProc(void)
{
	//if (!m_pWallDrawDlg && !startWallDrawDlg())
	//	ads_printf("\n>> 벽체 그리기 명령을 실행할 수 없습니다.");
	if (m_pWallDrawCFG == NULL) {
		if (!InitWallCFG())
			return;
	}

	//환경 저장/////////////////////
	AcDbObjectId oldlayerid;
	int osmode, ortho;
	oldlayerid = acdbCurDwg()->clayer(); //현재 레이어 기억....
	struct resbuf rb;
    rb.restype = RTSHORT;
    ads_getvar(_T("OSMODE"), &rb);  
	osmode = rb.resval.rint;
	ads_getvar(_T("ORTHOMODE"), &rb);  
	ortho = rb.resval.rint;
	/////////////////////////////////////

	CAcModuleResourceOverride thisResource;
	CWallDrawDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if (dlg.DoModal() == IDOK) {		
		int nMethod = m_pWallDrawCFG->getDrawMethod();
		switch(nMethod) {
		case kPointDraw: // "포인트 지정"
			PointDrawProc();
			break;
		case kCenterSelect: // "중심선 선택"
			CenterOffsetDrawProc();
			break;
		case kTwoPointDraw: // "두점 지정"
			TwoPointDrawProc();
			break;
		case kColumnWall: // "기둥 벽체"
			ColumnWallDrawProc();
			break;
		}
	}
	
	//환경 복원/////////////////////
	acdbCurDwg()->setClayer(oldlayerid); 
    rb.restype = RTSHORT;
	rb.resval.rint = osmode;
    ads_setvar(_T("OSMODE"), &rb);  
	rb.resval.rint = ortho;
	ads_setvar(_T("ORTHOMODE"), &rb);  
	/////////////////////////////////////
}

BOOL
InitWallCFG()
{
	if ((m_pWallDrawCFG = new CWallDrawCFG()) == NULL) {
		AfxMessageBox(_T("메모리가 부족합니다."));  
		return Adesk::kFalse;
	}

	// 초기 설정을 한다.
	m_pWallDrawCFG->setWallTypePos(0);
	m_pWallDrawCFG->setTopFinPos(0);
	m_pWallDrawCFG->setTopFin(0);
	m_pWallDrawCFG->setOutThk(0);
	m_pWallDrawCFG->setSpcThk(0);
	m_pWallDrawCFG->setInThk(0);
	m_pWallDrawCFG->setBotFinPos(0);
	m_pWallDrawCFG->setBotFin(0);
	m_pWallDrawCFG->setCenLocPos(0);
	m_pWallDrawCFG->setCenLocValue(-1);
	m_pWallDrawCFG->setDrawMethod(kPointDraw);
	m_pWallDrawCFG->setAutoBreak(FALSE);
	m_pWallDrawCFG->setMessageOnOff(FALSE);

	TCHAR temp[100];   
	//m_pWallDrawCFG->setFinLayer(Check_Layer("C12"));  
	Check_Layer(_T("C12"), temp); m_pWallDrawCFG->setFinLayer(temp); // modified by lado   
	m_pWallDrawCFG->setFinColor(rxDefs::kByLayer);
	//m_pWallDrawCFG->setColLayer(Check_Layer("C04"));
	Check_Layer(_T("C04"), temp); m_pWallDrawCFG->setColLayer(temp); // modified by lado    
	m_pWallDrawCFG->setColColor(rxDefs::kByLayer);
	//m_pWallDrawCFG->setWalLayer(Check_Layer("C05"));
	Check_Layer(_T("C05"), temp); m_pWallDrawCFG->setWalLayer(temp); // modified by lado   
	m_pWallDrawCFG->setWalColor(rxDefs::kByLayer);

	m_pWallDrawCFG->initList();

	return TRUE;
}

/*Adesk::Boolean
startWallDrawDlg(void)
{
	CAcModuleResourceOverride useThisDllResource;

	HWND hwndAcad = acedGetAcadFrame()->m_hWnd;

	if (!hwndAcad)
		return Adesk::kFalse;

	if (m_bCreateWallDrawDlg == Adesk::kFalse) {
		if ((m_pWallDrawCFG = new CWallDrawCFG()) == NULL) {
			AfxMessageBox("메모리가 부족합니다.");
			return Adesk::kFalse;
		}

		// 초기 설정을 한다.
		m_pWallDrawCFG->setWallTypePos(0);
		m_pWallDrawCFG->setTopFinPos(0);
		m_pWallDrawCFG->setTopFin(0);
		m_pWallDrawCFG->setOutThk(0);
		m_pWallDrawCFG->setSpcThk(0);
		m_pWallDrawCFG->setInThk(0);
		m_pWallDrawCFG->setBotFinPos(0);
		m_pWallDrawCFG->setBotFin(0);
		m_pWallDrawCFG->setCenLocPos(0);
		m_pWallDrawCFG->setCenLocValue(0);
		m_pWallDrawCFG->setDrawMethod(CWallDrawDlg::kPointDraw);
		m_pWallDrawCFG->setAutoBreak(FALSE);
		m_pWallDrawCFG->setMessageOnOff(FALSE);

		m_pWallDrawCFG->setFinLayer(_T("FIN"));
		m_pWallDrawCFG->setFinColor(rxDefs::kByLayer);
		m_pWallDrawCFG->setColLayer(_T("COL"));
		m_pWallDrawCFG->setColColor(rxDefs::kByLayer);
		m_pWallDrawCFG->setWalLayer(_T("WAL"));
		m_pWallDrawCFG->setWalColor(rxDefs::kByLayer);

		m_bCreateWallDrawDlg = Adesk::kTrue;
	}

	CWnd* pWnd = CWnd::FromHandle(hwndAcad);
	if ((m_pWallDrawDlg = new CWallDrawDlg(pWnd)) == NULL) {
		AfxMessageBox("메모리가 부족합니다.");
		return Adesk::kFalse;
	}

	BOOL bSuccess = m_pWallDrawDlg->Create(pWnd);
	if (!bSuccess)
		ads_printf("\n>> 다이얼로그를 생성할 수 없습니다.");
		
	return bSuccess ? Adesk::kTrue : Adesk::kFalse;
}

Adesk::Boolean
endWallDrawDlg(void)
{
	if (!m_pWallDrawDlg)
		return Adesk::kTrue;

	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);

	Boolean bOk = m_pWallDrawDlg->DestroyWindow();
	if (bOk)
		m_pWallDrawDlg = NULL;

	return bOk;
}*/
