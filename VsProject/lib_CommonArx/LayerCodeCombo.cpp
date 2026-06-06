// LayerCodeCombo.cpp : implementation file
//

#include "stdafx.h"
#include "LayerCodeCombo.h"

//-- by iknow... 2006.4.14 --//
#include "common.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



/////////////////////////////////////////////////////////////////////////////
// LayerCodeCombo

LayerCodeCombo::LayerCodeCombo()
{
}

LayerCodeCombo::~LayerCodeCombo()
{
	CleanUp();
}

BEGIN_MESSAGE_MAP(LayerCodeCombo, CComboBox)
	//{{AFX_MSG_MAP(LayerCodeCombo)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// LayerCodeCombo message handlers

void LayerCodeCombo::Init(LPCTSTR lpszSectionCode, UINT nMode, LPCTSTR lpszCode)
{
	CStringArray codeArray, layerArray;
	if (!CheckLayer(lpszSectionCode, nMode, codeArray, layerArray))	return;

	CleanUp();
	int nSize = layerArray.GetSize();
	for (int i=0;i<nSize;i++)
	{		
		int nPos = AddString(layerArray.GetAt(i));
		if (nPos==-1)	continue;

		LPCTSTR lpszData = _tcsdup(codeArray.GetAt(i));
		SetItemData(nPos, (DWORD_PTR)lpszData);		//-- by iknow... 2007.5.2 --// x64 Migration
	}

	if (lpszCode!=NULL && _tcslen(lpszCode)!=0)
		SetCurSelCode(lpszCode);
}

void LayerCodeCombo::CleanUp()
{
	int nCount = GetCount();
	for (int i=0;i<nCount;i++)
	{
		LPCTSTR lpszData = (LPCTSTR)GetItemData(i);
		if (lpszData!=NULL)
			free((void*)lpszData);
	}

	ResetContent();
}

int LayerCodeCombo::SetCurSelCode(LPCTSTR lpszCode)
{
	int nCount = GetCount();
	for (int i=0;i<nCount;i++)
	{
		LPCTSTR lpszData = (LPCTSTR)GetItemData(i);
		if (_tcsicmp(lpszCode, lpszData)==0)
			return SetCurSel(i);
	}
	return SetCurSel(0);
}

CString LayerCodeCombo::GetCurSelCode()
{
	int nSel = GetCurSel();
	if (nSel!=CB_ERR)
	{
		LPCTSTR lpszData = (LPCTSTR)GetItemData(nSel);
		if (lpszData!=NULL)
			return CString(lpszData);
	}
	return CString(_T(""));
}

void LayerCodeCombo::OnSelchange() 
{
	// TODO: Add your control notification handler code here
	//GetParent()->SendMessage(WM_LAYERCODE_COMBO_SELCHANGE, (WPARAM)GetDlgCtrlID(), (LPARAM)GetCurSel());	
}

void LayerCodeCombo::DrawItem( LPDRAWITEMSTRUCT pDIStruct )
{
	CString strCode;

	CDC dcContext;
	CRect rItemRect( pDIStruct->rcItem );
	CRect rBlockRect( rItemRect );
	CRect rTextRect( rBlockRect );
	CBrush brFrameBrush;
	int iFourthWidth = 0;
	int iItem = pDIStruct->itemID;
	int iAction = pDIStruct->itemAction;
	int iState = pDIStruct->itemState;
	COLORREF crColour = NULL;
	COLORREF crNormal = GetSysColor( COLOR_WINDOW );
	COLORREF crSelected = GetSysColor( COLOR_HIGHLIGHT );
	COLORREF crText = GetSysColor( COLOR_WINDOWTEXT );

	if( !dcContext.Attach( pDIStruct->hDC ) )
	{
		return;
	}

	iFourthWidth = rBlockRect.Height();	//-- by iknow... 2006.4.14 --//
	brFrameBrush.CreateStockObject( BLACK_BRUSH );

	if( iState & ODS_SELECTED )
	{
		dcContext.SetTextColor(	( 0x00FFFFFF & ~( crText ) ) );
		dcContext.SetBkColor( crSelected );
		dcContext.FillSolidRect( &rBlockRect, crSelected );
	}
	else
	{
		dcContext.SetTextColor( crText );
		dcContext.SetBkColor( crNormal );
		dcContext.FillSolidRect( &rBlockRect, crNormal );
	}

	if( iState & ODS_FOCUS )
	{
		dcContext.DrawFocusRect( &rItemRect );
	}

	// calculate text area.
	rTextRect.left += ( iFourthWidth + 2 );
	rTextRect.top += 2;

	// calculate colour block area.
	rBlockRect.DeflateRect( CSize( 2, 2 ) );
	rBlockRect.right = iFourthWidth;

	// draw colour text and block.
	if( iItem != -1 )
	{
		LPCTSTR lpszData = (LPCTSTR)GetItemData(iItem);
		if (lpszData!=NULL)
		{
			int nColor = 7;
			TCHAR szBuf[_MAX_PATH] = {0};
			if (CheckLayerColor(lpszData, nColor, FALSE, szBuf))
			{
				crColour = acedGetRGB(nColor);	// 기본값 7로...
				dcContext.FillSolidRect( &rBlockRect, crColour );

				dcContext.SetBkMode( TRANSPARENT );
				dcContext.TextOut( rTextRect.left, rTextRect.top, szBuf );

				dcContext.FrameRect( &rBlockRect, &brFrameBrush );
			}
		}
	}

	dcContext.Detach();
}


