// CpRegister.h : main header file for the CPREGISTER application
//

#if !defined(AFX_CPREGISTER_H__63BC3FEF_B78A_4DA5_BED5_6C757877BEE2__INCLUDED_)
#define AFX_CPREGISTER_H__63BC3FEF_B78A_4DA5_BED5_6C757877BEE2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include _T('stdafx.h') before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CCpRegisterApp:
// See CpRegister.cpp for the implementation of this class
//

class CCpRegisterApp : public CWinApp
{
public:
	CCpRegisterApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCpRegisterApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CCpRegisterApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPREGISTER_H__63BC3FEF_B78A_4DA5_BED5_6C757877BEE2__INCLUDED_)
