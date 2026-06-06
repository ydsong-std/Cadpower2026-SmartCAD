// CpRename.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "CpRename.h"
#include "CpRenameDlg.h"
#include "DirectRenameDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCpRenameApp

BEGIN_MESSAGE_MAP(CCpRenameApp, CWinApp)
	//{{AFX_MSG_MAP(CCpRenameApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCpRenameApp construction

CCpRenameApp::CCpRenameApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CCpRenameApp object

CCpRenameApp theApp;

HINSTANCE _hdllInstance;	//-- by iknow... 2006.6.27 --// 공통헤더 링크에러 방지...

/////////////////////////////////////////////////////////////////////////////
// CCpRenameApp initialization


BOOL CCpRenameApp::InitInstance()
{
	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return FALSE;
	}
	
	CString strTemp(m_pszHelpFilePath);
	CString strPath;
	int pos = strTemp.ReverseFind(_T('\\')); 
	strPath = strTemp.Mid(0,pos+1);
	
	CCpRenameDlg dlg;	
	dlg.SetPath(strPath);

	m_pMainWnd = &dlg;
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}

