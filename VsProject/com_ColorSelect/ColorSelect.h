// ColorSelect.h : main header file for the COLORSELECT DLL
//

#if !defined(AFX_COLORSELECT_H__11F8D6C9_124D_11D5_8EA5_0050BF4268DF__INCLUDED_)
#define AFX_COLORSELECT_H__11F8D6C9_124D_11D5_8EA5_0050BF4268DF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include _T('stdafx.h') before including this file for PCH  
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CColorSelectApp
// See ColorSelect.cpp for the implementation of this class
//

class CColorSelectApp : public CWinApp
{
public:
	CColorSelectApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColorSelectApp)
	//}}AFX_VIRTUAL

	//{{AFX_MSG(CColorSelectApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COLORSELECT_H__11F8D6C9_124D_11D5_8EA5_0050BF4268DF__INCLUDED_)
