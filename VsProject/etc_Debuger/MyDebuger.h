// MyDebuger.h : main header file for the MYDEBUGER application
//

#if !defined(AFX_MYDEBUGER_H__6865F092_435A_4C71_B0B6_309E50521F07__INCLUDED_)
#define AFX_MYDEBUGER_H__6865F092_435A_4C71_B0B6_309E50521F07__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include _T('stdafx.h') before including this file for PCH // Unicode 2006.05
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CMyDebugerApp:
// See MyDebuger.cpp for the implementation of this class
//

class CMyDebugerApp : public CWinApp
{
public:
	CMyDebugerApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMyDebugerApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CMyDebugerApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MYDEBUGER_H__6865F092_435A_4C71_B0B6_309E50521F07__INCLUDED_)
