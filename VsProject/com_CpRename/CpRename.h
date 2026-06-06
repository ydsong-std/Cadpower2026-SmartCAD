// CpRename.h : main header file for the CPRENAME application
//

#if !defined(AFX_CPRENAME_H__E1241175_96EA_4D6E_AB36_26903A76C112__INCLUDED_)
#define AFX_CPRENAME_H__E1241175_96EA_4D6E_AB36_26903A76C112__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include _T('stdafx.h') before including this file for PCH 
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CCpRenameApp:
// See CpRename.cpp for the implementation of this class
//

class CCpRenameApp : public CWinApp
{
public:
	CCpRenameApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCpRenameApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CCpRenameApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPRENAME_H__E1241175_96EA_4D6E_AB36_26903A76C112__INCLUDED_)
