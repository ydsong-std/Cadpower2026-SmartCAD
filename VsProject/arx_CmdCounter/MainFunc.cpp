// made by lado

#include "StdAfx.h"
#include "MainFunc.h"
//#include "swLock.h"
//#include "CpAcVariable.h"	//-- by iknow... 2004.12.10 --//	refactoring...
//#include "CpVersion.h"
#include "ImportFunc.h"
#include "DetectiveDlg.h"

//BOOL CALLBACK EnumWndProc(HWND hWnd, LPARAM lParam);

void CpHelp()
{


	TCHAR* buf = NULL;  
	CpAcVariable varCMDNAMES(_T("CMDNAMES"));  
	if (_tcslen(varCMDNAMES) > 0 &&  
		_tcsicmp(varCMDNAMES, _T("SETVAR")) != 0 &&  
		_tcsicmp(varCMDNAMES, _T("CPHELP")) != 0 &&  
		_tcsicmp(varCMDNAMES, _T("_??")) != 0) {  
		buf = _tcsdup(varCMDNAMES);  
		TCHAR *pos = _tcsrchr(buf, _T('\''));  
		if (pos) buf[pos-buf] = _T('\0');  

		_tcsupr(buf);  
		pos = _tcsstr(buf, _T("_"));  
		if (pos && pos == buf) {
			free(buf);
			buf = _tcsdup(pos+1);  
		}
	}

	CallCpHelp(buf);

	if (buf) free(buf);

}

DetectiveDlg *gf_pDetDlg = NULL;

void StartDetectiveModeless()
{
	CAcModuleResourceOverride useThisDllResource;

	HWND hwndAcad = acedGetAcadFrame()->m_hWnd;

	CWnd* pWnd = CWnd::FromHandle(hwndAcad);
	if ((gf_pDetDlg = new DetectiveDlg(pWnd)) == NULL) {
		AfxMessageBox(_T("Unable to allocate a Detective Dialog.") );
		return;
	}

	BOOL bSuccess = gf_pDetDlg->Create(pWnd);
	if (!bSuccess) ads_printf(_T("\n>> Detective 다이얼로그를 생성할 수 없습니다."));
	else gf_pDetDlg->ShowWindow(SW_HIDE);

	gf_pDetDlg->SetWindowText(acpxProductName() + _T("_CADPOWER_DETECTIVE_DLG"));
}

void EndDetectiveModeless()
{
	if(gf_pDetDlg != NULL)
		delete gf_pDetDlg;
}