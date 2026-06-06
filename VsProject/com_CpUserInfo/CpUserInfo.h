// CpUserInfo.h : main header file for the CPUSERINFO DLL
//

#if !defined(AFX_CPUSERINFO_H__A7CC0E55_C854_4E5D_95AC_CF72ADBD4B01__INCLUDED_)
#define AFX_CPUSERINFO_H__A7CC0E55_C854_4E5D_95AC_CF72ADBD4B01__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include _T('stdafx.h') before including this file for PCH 
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CCpUserInfoApp
// See CpUserInfo.cpp for the implementation of this class
//

class CCpUserInfoApp : public CWinApp
{
public:
	CCpUserInfoApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCpUserInfoApp)
	//}}AFX_VIRTUAL

	//{{AFX_MSG(CCpUserInfoApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPUSERINFO_H__A7CC0E55_C854_4E5D_95AC_CF72ADBD4B01__INCLUDED_)
