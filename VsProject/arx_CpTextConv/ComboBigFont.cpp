// ComboBigFont.cpp : implementation file
//

#include "stdafx.h"
#include "ComboBigFont.h"
//#include <fstream.h> // blocked for R16..






/////////////////////////////////////////////////////////////////////////////
// CComboBigFont

CComboBigFont::CComboBigFont()
{
	m_pParant = NULL;
}

CComboBigFont::~CComboBigFont()
{
	ResetContent();
	if (m_pBitmapAcadFont) delete m_pBitmapAcadFont;
}


BEGIN_MESSAGE_MAP(CComboBigFont, CComboBox)
	//{{AFX_MSG_MAP(CComboBigFont)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CComboBigFont message handlers


void CComboBigFont::PreSubclassWindow() 
{
	m_pBitmapAcadFont = new CBitmap;
	m_pBitmapAcadFont->LoadBitmap(_T("ACADFONT")); 
	
	CComboBox::PreSubclassWindow();
}

void CComboBigFont::Init(CString csCurFontName, CWnd *pParant)
{
	m_pParant = pParant;
	if (!IsWindowEnabled()) return;

	int id;
	if (csCurFontName.IsEmpty()) id = 0;
	else {
		id = FindString(-1, (LPCTSTR)csCurFontName);
		if (id == CB_ERR) id = 0;
	}
	SetCurSel(id);
}

void CComboBigFont::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	//-- by iknow... 2006.6.16 --// 2007 문제 발생으로 지원하지 않도록 수정...
	
	CDC		dcContext;
	CRect	rItemRect(lpDrawItemStruct->rcItem);
	CRect	rTextRect(rItemRect);
	CRect	rBlockRect;
	CBrush	brFrameBrush;
	int		iItem = lpDrawItemStruct->itemID;
	int		iAction = lpDrawItemStruct->itemAction;
	int		iState = lpDrawItemStruct->itemState;
	COLORREF crColor = 0;
	COLORREF crNormal = GetSysColor(COLOR_WINDOW);
	COLORREF crSelected = GetSysColor(COLOR_HIGHLIGHT);
	COLORREF crText = GetSysColor(COLOR_WINDOWTEXT);

	if(iItem < 0) return;

	CString csString;
	GetLBText(iItem, csString);

	if (!dcContext.Attach(lpDrawItemStruct->hDC)) return;

	brFrameBrush.CreateStockObject(BLACK_BRUSH);
	rTextRect.left = rItemRect.left + 20;

	SIZE size;
	::GetTextExtentPoint32(lpDrawItemStruct->hDC, csString, 
		csString.GetLength(), &size);

	rTextRect.right = rTextRect.left + size.cx + 2;

	if (iState & ODS_SELECTED) { 
		// If Selected
		//Set Inverted Text Color (With Mask)
		dcContext.SetTextColor((0x00FFFFFF & ~(crText)));
		//Set BG To Highlight Color
		dcContext.SetBkColor(crSelected);
		//Erase Item
		dcContext.FillSolidRect(&rTextRect, crSelected);
	}
	else {
		// If Not Selected Set Standard Attributes
		dcContext.SetTextColor(crText); // Set Text Color
		dcContext.SetBkColor(crNormal); // Set BG Color
		// Erase Item
		dcContext.FillSolidRect(&rTextRect, crNormal);
	}

	//-- by iknow... 2006.6.15 --// 2007 비트맵 문제.. 막아둠..
	//// Bitmap output
	//CDC *pDisplayMemDC = new CDC;
	//pDisplayMemDC->CreateCompatibleDC(&dcContext);
	//CBitmap *pOldBitMap;
	//
	//pOldBitMap = (CBitmap *)pDisplayMemDC->SelectObject(m_pBitmapAcadFont);
	//
	//if (!(iState & ODS_DISABLED))
	//{
	//	dcContext.BitBlt(rItemRect.left, rItemRect.top, 16, 16, 
	//		pDisplayMemDC, 0, 0, SRCCOPY);
	//}
	//dcContext.SelectObject(pOldBitMap);
	//delete pDisplayMemDC;

	// Text Output
	if (iState & ODS_DISABLED) {
		crNormal = GetSysColor(COLOR_INACTIVECAPTIONTEXT);
		dcContext.FillSolidRect(&rTextRect, crNormal);
		crColor = GetSysColor(COLOR_WINDOWTEXT);
		dcContext.SetTextColor(crColor);
	}
	else {
		if (iItem != -1) {
			dcContext.SetBkMode(TRANSPARENT);
			dcContext.TextOut(rItemRect.left + 20, rItemRect.top+3, csString);
		}
	}

	if (iState & ODS_FOCUS)	// If Item Has The Focus
		dcContext.DrawFocusRect(&rTextRect);// Draw Focus Rect
	
	dcContext.Detach();	

}

void CComboBigFont::OnSelchange() 
{
	int nIndex = GetCurSel();
	if (nIndex == CB_ERR) {
		m_csCurFontName.Empty();
	}
	else GetLBText(nIndex, m_csCurFontName);

	if (m_pParant) {
		m_pParant->SendMessage(WM_COMBOBIGFONT_SELCHANGE, (WPARAM)this,
			(LPARAM)m_csCurFontName.GetBuffer(m_csCurFontName.GetLength())); 
	}

}

int CComboBigFont::IsExistFont(CString csFont)
{
	if (csFont.IsEmpty()) return(-1);

	int id = FindString(-1, (LPCTSTR)csFont);
	if (id == CB_ERR) return(-1);
	return(id);
}

