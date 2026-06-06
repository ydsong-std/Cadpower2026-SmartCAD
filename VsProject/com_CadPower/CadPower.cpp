// CadPower.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include <io.h>
#include "CadPower.h"
#include "CadPowerDlg.h"
#include "AuthCheckBySvr.h"
//#include "CPReg.h"
//#include "../lib_ComFiles/RegistryEx.h"

#define MAX_PATHLEN 4096

//////////////////////////////////////////////////////////////////////////


//-- by iknow... 2007.5.30 --// AutoCAD LT 나중 설치 지원. (UAC 지원)
BOOL RunElevated(HWND hwnd, LPCTSTR pszPath, LPCTSTR pszParameters = NULL,LPCTSTR pszDirectory = NULL )
{
	SHELLEXECUTEINFO shex;
	memset( &shex, 0, sizeof( shex) );
	shex.cbSize        = sizeof( SHELLEXECUTEINFO ); 
	shex.fMask        = 0; 
	shex.hwnd        = hwnd;
	shex.lpVerb        = _T("runas"); 
	shex.lpFile        = pszPath; 
	shex.lpParameters    = pszParameters; 
	shex.lpDirectory    = pszDirectory; 
	shex.nShow        = SW_NORMAL; 
	return ::ShellExecuteEx( &shex );
}

static BOOL IsExistFile (const TCHAR* sFilePath)	
{
	WIN32_FIND_DATA fd;
	HANDLE hFind = FindFirstFile( sFilePath, &fd );
	if ( hFind != INVALID_HANDLE_VALUE )
		FindClose( hFind );

	return hFind != INVALID_HANDLE_VALUE;
}

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCadPowerApp


BEGIN_MESSAGE_MAP(CCadPowerApp, CWinApp)
	//{{AFX_MSG_MAP(CCadPowerApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCadPowerApp construction

CCadPowerApp::CCadPowerApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CCadPowerApp object

CCadPowerApp theApp;

HINSTANCE _hdllInstance;	//-- by iknow... 2006.6.27 --// 공통헤더 링크에러 방지...

/////////////////////////////////////////////////////////////////////////////
// CCadPowerApp initialization

BOOL CCadPowerApp::InitInstance()
{
//	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif
	
	/////////////////////////	
	TCHAR dwgPath[MAX_PATHLEN] = {0}; 
	ATOM Atom = GlobalAddAtom(m_lpCmdLine);
    GlobalGetAtomName(Atom, dwgPath, MAX_PATHLEN); 
	if(_tcslen(dwgPath) > 0)
	{
		HWND hWnd = FindWindow(0, acpxProductName() + _T("_CADPOWER_DETECTIVE_DLG"));
		if(hWnd != 0){
			SendMessage(hWnd, WM_USER+1000, Atom,0);
			return FALSE;
		}
	}
	/////////////////////////

	//-- by iknow... 2006.10.31 --// 라이브 업데이트 수행...	
	::ShellExecute(NULL, NULL, UPDATE_EXE_NAME, _T(" /auto"), acpxDataLocation(), SW_SHOWNORMAL);
	//CString sUpdateExe = acpxDataLocation() + _T("\\") +UPDATE_EXE_NAME;
	//ExecuteEXE(sUpdateExe, _T("/auto"), SW_SHOWNORMAL);

	::OutputDebugString(acpxDataLocation());

	CString strAcKey;
	CCadPowerDlg dlg;
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
		strAcKey = dlg.GetSelectedString();
		if (strAcKey.IsEmpty())
		{
			LOCK_ERROR_MSG(5);
			return FALSE;
		}
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
		return FALSE;
	}

	::OutputDebugString(strAcKey);
	m_acInfo.SetKey(strAcKey);


	if (!LOCK_WIZ(strAcKey)){	

		return FALSE;		// 2007.1 x64 Migration
	}
	//return FALSE;

	CAuthCheckBySvr authCheck;
	if (authCheck.CheckProcess() == FALSE)
	{
		return FALSE;
	}
	
	EnableLoad(TRUE); // CadPower.irx load

	ExecuteAcadAclt(_T("SmartCAD.EXE"));

	//EnableLoad(FALSE);   // 포스넷 요청으로 주석처리 2015-01-23 오후4:00

	//if (IsEnableDwgDDE())	SetDwgDDE(TRUE);		// vista 테스트 해볼것..

	return FALSE;
}

BOOL CCadPowerApp::ExecuteAcadAclt(LPCTSTR lpszApp)
{
	CString strSupportPaths=_T(""), strSupportTempPaths=_T(""), strTrustedPaths=_T(""), strTrustedTempPaths=_T("");

	CStringArray strAppendPaths;
	GenCpSupportPath(strAppendPaths);
	
	
	UpdateSupportPath(strSupportPaths, TRUE);
	FilterProductPath(strSupportPaths, strAppendPaths);
	UpdateTrustedPath(strTrustedPaths, TRUE);
	FilterProductPath(strTrustedPaths, strAppendPaths);

	for (int i=0;i<strAppendPaths.GetSize();i++)
	{
		strSupportTempPaths += strAppendPaths[i];
		strSupportTempPaths += _T(";");

		strTrustedTempPaths += strAppendPaths[i];
		strTrustedTempPaths += _T(";");
	}
	strSupportTempPaths += strSupportPaths;
	strTrustedTempPaths += strSupportPaths;
	UpdateSupportPath(strSupportTempPaths, FALSE);
	UpdateTrustedPath(strTrustedTempPaths, FALSE);


	CString strExePath = _T("\"") + m_acInfo.Location() + _T("\\") + lpszApp + _T("\"");
	CString strParam = theApp.m_lpCmdLine;


	ShellExec(strExePath, strParam, _T(""), SW_SHOWNORMAL);

	UpdateSupportPath(strSupportPaths, TRUE);
	FilterProductPath(strSupportPaths, strAppendPaths);
	UpdateSupportPath(strSupportPaths, FALSE);

	UpdateTrustedPath(strTrustedPaths, TRUE);
	FilterProductPath(strTrustedPaths, strAppendPaths);
	UpdateTrustedPath(strTrustedPaths, FALSE);

	return TRUE;
}

BOOL CCadPowerApp::GenCpSupportPath(CStringArray& array)
{	
	//-- by iknow... 2007.4.18 --// 경로변경..
	array.Add(acpxDataLocation() + acpxGetArxPathString(m_acInfo.AcRelease()) );	
	array.Add(acpxDataLocation() + acpxGetArxPathString(m_acInfo.AcRelease()) + L"\\Icons");
	array.Add(acpxLocation());
	array.Add(acpxLocation(2));
	array.Add(acpxLocation(5));


	return TRUE;
}

// << AppKey >>\Profiles\<< Profile Name >>\General\ACAD
// << AppKey >>\Profiles\<< Profile Name >>\General\Support
void CCadPowerApp::FilterProductPath(CString& rString, CStringArray& array)
{
	CString strTmp;
	int nLen = array.GetSize();

	LPTSTR lpsz1 = rString.GetBuffer(0);
	TCHAR seps[]   = _T(";");
	TCHAR* token = _tcstok(lpsz1, seps);
	while( token != NULL )
	{
		BOOL bInc = FALSE;
		for (int i=0;i<nLen;i++)
			if (array[i].CompareNoCase(token)==0)
				bInc = TRUE;

		if (!bInc)
		{
			strTmp += token;
			strTmp += _T(";");
		}
		token = _tcstok(NULL, seps);
	}
	rString = strTmp;
}


BOOL CCadPowerApp::UpdateSupportPath(CString& rStrPath, BOOL bGet)
{
	// 레지스트리...
	TCHAR szRoot[_MAX_PATH] = { 0 };
	TCHAR* pMgroup = NULL;			// ACLT
	TCHAR _szKey[_MAX_PATH];
	_tcscpy(_szKey, m_acInfo.Key());

	pMgroup = _tcsrchr(_szKey, _T('\\'));		// SOFTWARE\Autodesk\AutoCAD LT\R11\ 
	if (pMgroup)								// ACLT-4001:409 
	{
		_tcsncpy(szRoot, _szKey, pMgroup - _szKey);
	}

	CString strRoot = szRoot;

	CString strFullPath = strRoot + _T("\\Profiles");
	RegKey reg;

	reg.Open(strFullPath, HKEY_CURRENT_USER, TRUE);
	CString strPName = reg.GetString(_T(""));
	reg.Close();

	strFullPath = strFullPath + _T("\\") + strPName + _T("\\Config");
	reg.Open(strFullPath, HKEY_CURRENT_USER, bGet);

	CString name = _T("SupportFilePath");
	if (bGet)
		rStrPath = reg.GetString(name);
	else
		reg.SetValue(name, rStrPath);
	reg.Close();

	return TRUE;
}

BOOL CCadPowerApp::UpdateTrustedPath(CString& rStrPath, BOOL bGet)
{
	// 레지스트리...
	TCHAR szRoot[_MAX_PATH] = { 0 };
	TCHAR* pMgroup = NULL;			// ACLT
	TCHAR _szKey[_MAX_PATH];
	_tcscpy(_szKey, m_acInfo.Key());

	pMgroup = _tcsrchr(_szKey, _T('\\'));		// SOFTWARE\Autodesk\AutoCAD LT\R11\ 
	if (pMgroup)								// ACLT-4001:409 
	{
		_tcsncpy(szRoot, _szKey, pMgroup - _szKey);
	}

	CString strRoot = szRoot;

	CString strFullPath = strRoot + _T("\\Profiles");
	RegKey reg;

	reg.Open(strFullPath, HKEY_CURRENT_USER, TRUE);
	CString strPName = reg.GetString(_T(""));
	reg.Close();

	strFullPath = strFullPath + _T("\\") + strPName + _T("\\Config");
	reg.Open(strFullPath, HKEY_CURRENT_USER, bGet);

	CString name = _T("SRCHPATH");
	if (bGet)
		rStrPath = reg.GetString(name);
	else
		reg.SetValue(name, rStrPath);

	reg.Close();

	return TRUE;
}

//-- by iknow... 2004.11.19 --// 
//	포토샵.. 특정 프린터 등록정보 창 등에서.. 멈춰서는 경우 발생하여..대체..
//	WaitForSingleObject 를 대체함...
int MessageLoop(HANDLE* lphObjects, int cObjects)
{
    while (TRUE) {
        DWORD result;
        MSG msg;
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)){
            if (msg.message == WM_QUIT) return 1;
            DispatchMessage(&msg);
        }
        result = MsgWaitForMultipleObjects(cObjects, lphObjects, FALSE, INFINITE, QS_ALLINPUT);
		if (result == (WAIT_OBJECT_0 + cObjects))
			continue;
        else
            break;
    }
	return 1;
}

// 이건 솔직히 Study용 function이다. ㅎㅎ... - by lado
BOOL CCadPowerApp::ExecuteEXE(CString exe, CString parameters, WORD wShowWindow)
{
	STARTUPINFO stInfo;
	PROCESS_INFORMATION prInfo;
	BOOL bResult;

	//memset(&stInfo, 0, sizeof(STARTUPINFO));
	::ZeroMemory(&stInfo, sizeof(STARTUPINFO));
	stInfo.cb = sizeof(STARTUPINFO);
	stInfo.dwFlags=STARTF_USESHOWWINDOW;
	stInfo.wShowWindow=SW_SHOWNORMAL;

	CString tmp;
	tmp.Format(_T("%s %s"), exe, parameters);

	// CreateProcess...
	bResult = ::CreateProcess(NULL, tmp.GetBuffer(1024), NULL, NULL, FALSE, 
							NORMAL_PRIORITY_CLASS, NULL, NULL, &stInfo, &prInfo);
	tmp.ReleaseBuffer();

	if (bResult) { // 실행한 후 해당 process가 종료될 때까지 기다린다.
		//-- by iknow... 2004.11.19 --//	WaitForSingleObject 대체...
		::CloseHandle (prInfo.hThread);
		MessageLoop(&prInfo.hProcess, 1);

		::CloseHandle (prInfo.hProcess);
	}
	else {

	}

	return bResult;
}

// Win98에서 위 함수가 제대로 실행되지 않는 경우가 있다. 그 경우 이 함수를 사용한다.
BOOL CCadPowerApp::ShellExec(CString exe, CString parameters, CString directory, WORD wShowWindow)
{
	SHELLEXECUTEINFO execInfo;
	BOOL bResult;

	::ZeroMemory(&execInfo, sizeof(SHELLEXECUTEINFO));
	execInfo.cbSize = sizeof(SHELLEXECUTEINFO);
	execInfo.fMask = SEE_MASK_NOCLOSEPROCESS;
	execInfo.lpFile = exe;
	execInfo.lpVerb = __TEXT("open");
	execInfo.lpParameters = parameters;
	execInfo.lpDirectory = directory;
	execInfo.nShow = (int)wShowWindow;
	bResult = ::ShellExecuteEx(&execInfo);

	if (bResult) { // 실행한 후 해당 process가 종료될 때까지 기다린다.
//-- by iknow... 2004.11.19 --//	WaitForSingleObject 대체...
		MessageLoop(&execInfo.hProcess, 1);
//		::WaitForSingleObject (execInfo.hProcess, INFINITE); // wait until the process terminates..
		::CloseHandle (execInfo.hProcess);
	}
	else {

	}

	return bResult;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

void CCadPowerApp::EnableLoad(BOOL bEnabled)
{
	EnableLoad2Acad(bEnabled);	
}

BOOL CCadPowerApp::EnableLoad2Acad(BOOL bEnabled)
{
//-- by iknow... 2007.4.20 --// MBCS 로 할것..
// 기존 .rx 사용방법으로 재수정...  
	// DEMAND LOAD 실행안돼는경우 가끔발생 로딩방법 acad.rx 로 수정.
	// bEnabled ->	cadpower.irx 포함된 acad.rx 만들기
	// !bEnabled -> 빈 acad.rx 만들기
	

	CString strRelease = acpxGetArxPathString(m_acInfo.AcRelease()); // "\\R17"
	::OutputDebugString(strRelease);
	CString strRxFilePath = acpxDataLocation() + strRelease + _T("\\Icad.irx");

	::OutputDebugString(strRxFilePath);
	

	FILE* pF = _tfopen(strRxFilePath, _T("wt"));
	if (pF==NULL)	return FALSE;

	
	if (bEnabled)
	{
		//-- by iknow... 2007.5.9 --// CP2008 출시시 오류..
		CString strArxPath = acpxDataLocation() + strRelease + _T("\\") + STRING_MODULE_LOADER;
		//CString strArxPath = acpxLocation() + strRelease + _T("\\") + STRING_MODULE_LOADER;		
		//fprintf(pF, CT2A(strArxPath));	
		fprintf(pF, CT2A(strArxPath));
		fprintf(pF, "\n");			
	}

	fclose(pF);

	return TRUE;
}


