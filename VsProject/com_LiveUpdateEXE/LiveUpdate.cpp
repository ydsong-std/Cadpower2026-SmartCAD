// LiveUpdate.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "LiveUpdate.h"
#include "LiveUpdateDlg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLiveUpdateApp

BEGIN_MESSAGE_MAP(CLiveUpdateApp, CWinApp)
	//{{AFX_MSG_MAP(CLiveUpdateApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLiveUpdateApp construction

CLiveUpdateApp::CLiveUpdateApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CLiveUpdateApp object

CLiveUpdateApp theApp;

HINSTANCE _hdllInstance;	//-- by iknow... 2006.6.27 --// 공통헤더 링크에러 방지...


/////////////////////////////////////////////////////////////////////////////
// CLiveUpdateApp initialization

BOOL CLiveUpdateApp::InitInstance()
{
	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	CString strSrc = acpxDataLocation() + _T("\\") + UPDATE_DLL_DEF;
	CString strTgt = acpxDataLocation() + _T("\\") + UPDATE_DLL_INST;	
	::CopyFile(strSrc, strTgt, FALSE);

	typedef BOOL (*CallFunc) ();
	CallFunc lpCallFunc;

	HINSTANCE hDll = NULL;
 
	hDll = ::LoadLibrary(strTgt);
	if (!hDll) 
	{
		LPVOID lpMsgBuf;
		FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
			NULL, 
			GetLastError(),
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
			(LPTSTR) &lpMsgBuf,	
			0, 
			NULL 
			);


		
		CString debug;
		debug.Format(_T("\nError>> %d : %s"), GetLastError(), (LPCTSTR)lpMsgBuf);
		//AfxMessageBox(debug);

		return FALSE;
	}

// 체크, 만??? 필요한가?
// 자주 체크 하지 않을경우를 위해...
	if (_tcsicmp(m_lpCmdLine, _T("/upd"))==0)
		lpCallFunc = (CallFunc)::GetProcAddress(hDll, "ExecuteUpdate");	// 업데이트 강제 시도
	else if (_tcsicmp(m_lpCmdLine, _T("/auto"))==0)
		lpCallFunc = (CallFunc)::GetProcAddress(hDll, "AutoRunUpdate");	// 업데이트 주기별 체크후 실행..
	else
		lpCallFunc = (CallFunc)::GetProcAddress(hDll, "ConfigUpdate");	// 환경설정

	if (lpCallFunc)
		lpCallFunc();
	::FreeLibrary(hDll);
//

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}
