// (C) Copyright 2002-2005 by Autodesk, Inc. 
//
// Permission to use, copy, modify, and distribute this software in
// object code form for any purpose and without fee is hereby granted, 
// provided that the above copyright notice appears in all copies and 
// that both that copyright notice and the limited warranty and
// restricted rights notice below appear in all supporting 
// documentation.
//
// AUTODESK PROVIDES THIS PROGRAM "AS IS" AND WITH ALL FAULTS. 
// AUTODESK SPECIFICALLY DISCLAIMS ANY IMPLIED WARRANTY OF
// MERCHANTABILITY OR FITNESS FOR A PARTICULAR USE.  AUTODESK, INC. 
// DOES NOT WARRANT THAT THE OPERATION OF THE PROGRAM WILL BE
// UNINTERRUPTED OR ERROR FREE.
//
// Use, duplication, or disclosure by the U.S. Government is subject to 
// restrictions set forth in FAR 52.227-19 (Commercial Computer
// Software - Restricted Rights) and DFAR 252.227-7013(c)(1)(ii)
// (Rights in Technical Data and Computer Software), as applicable.
//

//-----------------------------------------------------------------------------
//----- MyPalette.cpp : Implementation of CMyPalette
//-----------------------------------------------------------------------------
#include "StdAfx.h"
//#include "CustPalette.h"

//-----------------------------------------------------------------------------
//- Import the MSXML functionality
#import "msxml.dll" named_guids
//using namespace MSXML ;

//-----------------------------------------------------------------------------
IMPLEMENT_DYNAMIC (CustPalette, CAdUiPalette)

BEGIN_MESSAGE_MAP(CustPalette, CAdUiPalette)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_SIZING()
END_MESSAGE_MAP()

//-----------------------------------------------------------------------------
CustPalette::CustPalette (HINSTANCE hInstance) : CAdUiPalette (){
	m_pDlg = NULL
}

//-----------------------------------------------------------------------------
CustPalette::~CustPalette () {
	if(m_pDlg != NULL){
		delete m_pDlg;
		m_pDlg = NULL;
	}
}

//-----------------------------------------------------------------------------
//- Load the input data from xml.
BOOL CustPalette::Load (IUnknown *pUnk) {	
	//- Call base class first 
	CAdUiPalette::Load (pUnk) ;
	//- Initialise for XML
	CComQIPtr<MSXML::IXMLDOMNode> pNode(pUnk) ;
	MSXML::IXMLDOMNodePtr pChild, pChild1 ;

	// TODO: read in data from palette XML

	return (TRUE) ;
}

//-----------------------------------------------------------------------------
//- Save the input data to xml.
BOOL CustPalette::Save (IUnknown *pUnk) {
	//- Call base class first 
	CAdUiPalette::Save (pUnk) ;
	//- initialise for XML
	CComQIPtr<MSXML::IXMLDOMNode> pNode(pUnk) ;
	MSXML::IXMLDOMNodePtr pChild, pChild1 ;

	// TODO: save data to palette XML

	return (TRUE) ;
}

//-----------------------------------------------------------------------------
//- Used to add a dialog resource
int CustPalette::OnCreate (LPCREATESTRUCT lpCreateStruct) {
	if ( CAdUiPalette::OnCreate (lpCreateStruct) == -1 )
		return (-1) ;
	//- Create it and set the parent as the dockctrl bar
	m_ChildDlg.Create (IDD_CUSTPALETTE, this) ;

	CRect rect ;
	GetWindowRect (&rect) ;

	//- Move the window over so we can see the control lines
	m_ChildDlg.MoveWindow (0, 0, rect.Width (), rect.Height (), TRUE) ;
	return (0) ;
}

void LayerPalette::AttachDlg(UINT uId, CDialog* pDlg)
{	
	m_pDlg = pDlg;
	m_pDlg->Create(uId, this);
}
//-----------------------------------------------------------------------------
//- Called by the palette set when the palette is made active
void CustPalette::OnSetActive () {
	return (CAdUiPalette::OnSetActive ()) ;
}

//-----------------------------------------------------------------------------
//- Called by AutoCAD to steal focus from the palette
bool CustPalette::CanFrameworkTakeFocus () {
	//- Not simply calling IsFloating() (a BOOL) avoids warning C4800
	return (GetPaletteSet ()->IsFloating () == TRUE ? true : false) ;
}

//-----------------------------------------------------------------------------
void CustPalette::OnSize (UINT nType, int cx, int cy) {
	CAdUiPalette::OnSize (nType, cx, cy) ;
	
	if(!m_pDlg)
		return;

	if (m_pDlg != NULL && ::IsWindow (m_pDlg->GetSafeHwnd ()) ) {
		//- Forward the call

		m_pDlg->OnSize (nType, cx, cy) ;
	}
}

