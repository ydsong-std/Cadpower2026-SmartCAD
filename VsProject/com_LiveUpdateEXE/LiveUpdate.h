// LiveUpdate.h : main header file for the LIVEUPDATE application
//

#if !defined(AFX_LIVEUPDATE_H__94DA749A_E53E_4C5E_B0A8_C12F389BBA60__INCLUDED_)
#define AFX_LIVEUPDATE_H__94DA749A_E53E_4C5E_B0A8_C12F389BBA60__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CLiveUpdateApp:
// See LiveUpdate.cpp for the implementation of this class
//

class CLiveUpdateApp : public CWinApp
{
public:
	CLiveUpdateApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLiveUpdateApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CLiveUpdateApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LIVEUPDATE_H__94DA749A_E53E_4C5E_B0A8_C12F389BBA60__INCLUDED_)
