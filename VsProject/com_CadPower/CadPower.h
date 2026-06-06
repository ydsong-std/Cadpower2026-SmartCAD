// CadPower.h : main header file for the CADPOWER application
//

#if !defined(AFX_CADPOWER_H__B9DB3A67_C172_49C7_8479_D3A3159F1D11__INCLUDED_)
#define AFX_CADPOWER_H__B9DB3A67_C172_49C7_8479_D3A3159F1D11__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include _T('stdafx.h') before including this file for PCH 
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CCadPowerApp:
// See CadPower.cpp for the implementation of this class
//

static BOOL IsExistFile (const TCHAR* sFilePath);	

class CCadPowerApp : public CWinApp
{
public:
	CCadPowerApp();

private:
	CString CmdLineParse(CString cppath, CString acadpath);
	BOOL ExecuteEXE(CString exe, CString parameters, WORD wShowWindow);
	BOOL ShellExec(CString exe, CString parameters, CString directory, WORD wShowWindow);

	BOOL ExecuteAcadAclt(LPCTSTR lpszApp);

	BOOL GenCpSupportPath(CStringArray& array);
	void FilterProductPath(CString& rString, CStringArray& array);
	BOOL UpdateSupportPath(CString& rStrPath, BOOL bGet);
	BOOL UpdateTrustedPath(CString& rStrPath, BOOL bGet);

	void EnableLoad(BOOL bEnabled = TRUE);
	BOOL EnableLoad2Acad(BOOL bEnabled = TRUE);

	CpAcInfo m_acInfo;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCadPowerApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CCadPowerApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CADPOWER_H__B9DB3A67_C172_49C7_8479_D3A3159F1D11__INCLUDED_)
