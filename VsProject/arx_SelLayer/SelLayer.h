// SelLayer.h : main header file for the SELLAYER DLL
//

#if !defined(AFX_SELLAYER_H__D2F261C8_E490_11D3_9FE2_004845807D0F__INCLUDED_)
#define AFX_SELLAYER_H__D2F261C8_E490_11D3_9FE2_004845807D0F__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#ifndef __AFXWIN_H__
	#error include _T('stdafx.h') before including this file for PCH 
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CSelLayerApp
// See SelLayer.cpp for the implementation of this class
//

class CSelLayerApp : public CWinApp
{
public:
	CSelLayerApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSelLayerApp)
	//}}AFX_VIRTUAL

	//{{AFX_MSG(CSelLayerApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SELLAYER_H__D2F261C8_E490_11D3_9FE2_004845807D0F__INCLUDED_)
