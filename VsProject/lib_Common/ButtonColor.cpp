/////////////////////////////////////////////////////////////////////////////
// colorBtn.cpp : implementation file for the CButtonColor class
//
// Written by Bob Ryan (ryan@cyberzone.net)
// Copyright (c) 1998.
//
// This code may be freely distributable in any application.  If
// you make any changes to the source, please let me know so that
// I might make a better version of the class.
//
// This file is provided "as is" with no expressed or implied warranty.
// The author accepts no liability for any damage/loss of business that
// this product may cause.
//
/////////////////////////////////////////////////////////////////////////////


#include "stdafx.h"
#include "ButtonColor.h"
  

// no automatic class substitution for this file!
#ifdef CButtonColor
#undef CButtonColor      CButtonColor
#endif

#define GetGreenColor(rgb)	(((rgb) >> 8) & 0xff)
#define GetRedColor(rgb)	(((rgb) >> 16) & 0xff)
#define GetBlueColor(rgb)   ((rgb) & 0xff)

// CButtonColor
IMPLEMENT_DYNAMIC(CButtonColor, CButton)

//-- by iknow... 2006.3.21 --//
BEGIN_MESSAGE_MAP(CButtonColor, CButton)
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

void CButtonColor::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_nFreezeMode>0)	return;
	CButton::OnLButtonDown(nFlags, point);
}
void CButtonColor::SetFreezeMode(int nFreezeMode)		
{ 
	m_nFreezeMode = nFreezeMode; 
	RedrawWindow();
}


CButtonColor::CButtonColor() 
{  
#if (_MFC_VER < 0x0250)
  hwndOwner = NULL;  // initialize hwndOwner for GetOwner() and SetOwner() support in MFC < 2.5
#endif 

   m_nFreezeMode = 0;
} 



CButtonColor::~CButtonColor()
{
} 



BOOL CButtonColor::Attach(const UINT nID, 
						  CWnd* pParent, 
						  const COLORREF BkColor, 
						  const COLORREF TextColor, 
						  const COLORREF DisabledColor, 
						  const UINT nBevel)
{
	if (!SubclassDlgItem(nID, pParent))
		return FALSE;

	m_fg = TextColor;
	m_bg = BkColor; 
	m_disabled = DisabledColor;
	m_bevel = nBevel;

	return TRUE;
} 


void CButtonColor::DrawItem(LPDRAWITEMSTRUCT lpDIS)
{
	CDC* pDC = CDC::FromHandle(lpDIS->hDC);

	UINT state = lpDIS->itemState; 
	CRect focusRect, btnRect, colorRect;
	focusRect.CopyRect(&lpDIS->rcItem); 
	btnRect.CopyRect(&lpDIS->rcItem); 
	colorRect.CopyRect(&lpDIS->rcItem); 

	//
	// Set the focus rectangle to just past the border decoration
	//
	focusRect.DeflateRect(GetBevel()+1, GetBevel()+1);
      
	//
	// Retrieve the button's caption
	//
	CString buffer;
    GetWindowText(buffer);

	if (buffer.IsEmpty()) { //Text가 없다면....
		colorRect.left += 5;
		colorRect.right -= 15;
		colorRect.top += 4;
		colorRect.bottom -= 4;
		focusRect.CopyRect(colorRect);
		focusRect.DeflateRect(1, 1);
	}

	//
	// Draw and label the button using draw methods 
	//
	//
	// Now, depending upon the state, redraw the button (down image) if it is selected,
	// place a focus rectangle on it, or redisplay the caption if it is disabled
	//
	COLORREF tricolor, fillcolor;
	tricolor = RGB(0, 0, 0);
	fillcolor = GetBkColor();
	BOOL disible = FALSE;
	if (state & ODS_DISABLED) {
		disible = TRUE;
		tricolor = RGB(128, 128, 128);
		COLORREF r, g, b;
		r = GetRedColor(fillcolor) | 128;
		if (r > 200) r -= 100;
		g = GetGreenColor(fillcolor) | 128;
		if (g > 200) r -= 100;
		b = GetBlueColor(fillcolor) | 128;
		if (b > 200) r -= 100;
		fillcolor = RGB(r, g, b);
    } 
	DrawFilledRect(pDC, colorRect, fillcolor); 
	DrawFrame(pDC, btnRect, GetBevel());
	if (state & ODS_FOCUS) {
		DrawFocusRect(lpDIS->hDC, (LPRECT)&focusRect);
		if (state & ODS_SELECTED) { 
    		DrawFrame(pDC, btnRect, -1);
			DrawFocusRect(lpDIS->hDC, (LPRECT)&focusRect);
		}
	}
    
	if (buffer.IsEmpty()) 
	{
		DrawDivision(pDC, btnRect);

		if (m_nFreezeMode==0)		//-- by iknow... 2006.3.21 --//
			DrawTriangle(pDC, btnRect, tricolor);

	} 
	else
	{
		if (m_nFreezeMode<=1)		//-- by iknow... 2006.3.21 --//
			DrawButtonText(pDC, btnRect, buffer, disible);
	}
} 


void CButtonColor::DrawFrame(CDC *DC, CRect R, int Inset)
{ 
	COLORREF dark, light, tlColor, brColor;
	int i, width;
	width = (Inset < 0)? GetBevel() : Inset;
	
	light = ::GetSysColor(COLOR_BTNHIGHLIGHT);
	dark = ::GetSysColor(COLOR_BTNSHADOW);

	if ( Inset < 0 ) {
		tlColor = dark;
		brColor = light;
	} else {
		tlColor = light;
		brColor = dark;
	}
	for (i = 0; i < width; i += 1) {
		DrawLine(DC, R.left, R.top, R.right, R.top, tlColor);							// Across top
		DrawLine(DC, R.left, R.top, R.left, R.bottom, tlColor);							// Down left
	  	DrawLine(DC, R.left + 1, R.bottom - 1, R.right, R.bottom - 1, brColor);		// Across bottom
		DrawLine(DC, R.right - 1, R.top + 1, R.right - 1, R.bottom, brColor);		// Down right
	  	InflateRect(R, -1, -1);
	}
}



void CButtonColor::DrawFilledRect(CDC *DC, CRect R, COLORREF color)
{ 
	CBrush B;
	CPen pen, *oldpen;
	pen.CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
	oldpen = DC->SelectObject(&pen);
	B.CreateSolidBrush(color);
	DC->FillRect(R, &B);
	DC->SelectObject(oldpen);
	pen.DeleteObject();
	B.DeleteObject();
}
 

void CButtonColor::DrawLine(CDC *DC, CRect EndPoints, COLORREF color)
{ 
	CPen newPen;
	newPen.CreatePen(PS_SOLID, 1, color);
	CPen *oldPen = DC->SelectObject(&newPen);
	DC->MoveTo(EndPoints.left, EndPoints.top);
	DC->LineTo(EndPoints.right, EndPoints.bottom);
	DC->SelectObject(oldPen);
    newPen.DeleteObject();
}

void CButtonColor::DrawLine(CDC *DC, long left, long top, long right, long bottom, COLORREF color)
{ 
	CPen newPen;
	newPen.CreatePen(PS_SOLID, 1, color);
	CPen *oldPen = DC->SelectObject(&newPen);
	DC->MoveTo(left, top);
	DC->LineTo(right, bottom);
	DC->SelectObject(oldPen);
    newPen.DeleteObject();
}


void CButtonColor::DrawButtonText(CDC *DC, CRect R, CString Buf, BOOL disible)
{
	COLORREF TextColor = GetTextColor(), r, g, b;
	if (disible) {
		r = GetRedColor(TextColor) | 128;
		g = GetGreenColor(TextColor) | 128;
		b = GetBlueColor(TextColor) | 128;
		TextColor = RGB(r, g, b);
	}
    COLORREF prevColor = DC->SetTextColor(TextColor);
    DC->SetBkMode(TRANSPARENT);
	DC->DrawText(Buf, Buf.GetLength(), R, DT_CENTER|DT_VCENTER|DT_SINGLELINE);
	DC->SetTextColor(prevColor);
}

void CButtonColor::SetBkColor(COLORREF bcolor)
{
	m_bg = bcolor;
	Invalidate();
}

void CButtonColor::DrawDivision(CDC *DC, CRect btnrect)
{
	// The division
	CPen dkgray, *oldpen;
    CPen whitepen;

	whitepen.CreatePen(PS_SOLID, 1, ::GetSysColor(COLOR_BTNHIGHLIGHT));
    dkgray.CreatePen(PS_SOLID, 1, ::GetSysColor(COLOR_BTNSHADOW)); 

    oldpen = DC->SelectObject(&whitepen);
    
    DC->MoveTo(btnrect.right-10, btnrect.top+4);
    DC->LineTo(btnrect.right-10, btnrect.bottom-4);

    DC->SelectObject(dkgray);

    DC->MoveTo(btnrect.right-11, btnrect.top+4);
    DC->LineTo(btnrect.right-11, btnrect.bottom-4);

	DC->SelectObject(oldpen);
	whitepen.DeleteObject();
	dkgray.DeleteObject();
}

void CButtonColor::DrawTriangle(CDC * DC, CRect btnRect, COLORREF color)
{
	CPen pen, *oldpen;
	
	pen.CreatePen(PS_SOLID, 1, color);
    
	oldpen = DC->SelectObject(&pen);
    DC->MoveTo(btnRect.right-4,(btnRect.bottom/2)-1);
    DC->LineTo(btnRect.right-9,(btnRect.bottom/2)-1);

    DC->MoveTo(btnRect.right-5,(btnRect.bottom/2));
    DC->LineTo(btnRect.right-8,(btnRect.bottom/2));

    DC->SetPixel(btnRect.right-4,(btnRect.bottom/2)-1,color);
    DC->SetPixel(btnRect.right-5,(btnRect.bottom/2),color);
    DC->SetPixel(btnRect.right-6,(btnRect.bottom/2)+1,color);
	
	DC->SelectObject(oldpen);
	pen.DeleteObject();
}

void CButtonColor::SetTextColor(COLORREF color)
{
	m_fg = color;
	Invalidate();
}
