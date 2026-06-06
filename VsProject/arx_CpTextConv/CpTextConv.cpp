// CpTextConv.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include <afxdllx.h>
#include "AcExtensionModule.h"
#include "TextConvDlg.h"
#include <rxmfcapi.h>


//#include "swlock.h"
//#include "isActivecmd.h"


static HWND hWndACAD = NULL;
CTextConvDlg* pTextConvDlg = NULL;

bool startTextConvDlg();
bool endTextConvDlg();


//////////////////////////////////////////////////////////////////////////////
//void CpTextConvFunc()
extern "C" void TextConv()
{
	ads_printf(_T("\n>> TextConv..."));

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	if (!pTextConvDlg) {
		if (!startTextConvDlg()) 
			ads_printf(_T("\n>>명령을 실행할 수 없습니다.")); 
	}
	else pTextConvDlg->ShowWindow(SW_SHOW);

}
/////////////////////////////////////////////////////////////////////////
bool startTextConvDlg()
{
	CAcModuleResourceOverride useThisDllResource;

	HWND hwndAcad = acedGetAcadFrame()->m_hWnd;

	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);

	if (!hwndAcad) {
		AfxMessageBox(_T("Unable to locate SmartCAD parent window.")); 
		return false;
	}

	CWnd* pWnd = CWnd::FromHandle(hwndAcad);
	if ((pTextConvDlg = new CTextConvDlg(pWnd)) == NULL) {
		AfxMessageBox(_T("Unable to allocate a TextConvDlg.") ); 
		return false;
	}

	int bSuccess = pTextConvDlg->Create(pWnd);
	if (!bSuccess)
		ads_printf(_T("\n>> 다이얼로그를 생성할 수 없습니다.")); 
	else {
		pTextConvDlg->ShowWindow(SW_SHOW);
	}
		
	return bSuccess ? true : false;

}
/////////////////////////////////////////////////////////////////////////
bool endTextConvDlg()
{
	if (!pTextConvDlg) return true;

	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);

	int bOk = pTextConvDlg->DestroyWindow();
	delete pTextConvDlg;
	pTextConvDlg = NULL;

	return bOk ? true : false;

}
/////////////////////////////////////////////////////////////////////////
//void sendCommandToAutoCAD(CString cmd)
//{
    //CWnd *pWnd = acedGetAcadDockCmdLine();

    //int len = cmd.GetLength();
    //for (int i=0; i < len ; i++)
    //    pWnd->SendMessage(WM_CHAR, (TCHAR)cmd[i], 0);

//}
///////////////////////////////////////////////////////////////////////////
//void CpTextConvPurgeFunc()
extern "C" void CpTextConvPurge()
{
	struct resbuf rb;
	rb.restype = RTSHORT;
	rb.resval.rint = 0;
	ads_setvar(_T("cmdecho"), &rb); 
	ads_command(RTSTR, _T("_qsave"), RTNONE); 
	ads_command(RTSTR, _T("purge"), 
				RTSTR, _T("ST"), 
				RTSTR, _T("*"), 
				RTSTR, _T("N"), 
				RTNONE);
}
//////////////////////////////////////////////////////////////////////////////