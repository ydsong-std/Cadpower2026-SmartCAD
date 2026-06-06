#include "stdafx.h"
#include "ApColorButton.h"


// CImagePrieviewStatic
IMPLEMENT_DYNAMIC(ApColorButton, CButton)

ApColorButton::ApColorButton() : CButton()
{		
}

ApColorButton::~ApColorButton()
{
}

void ApColorButton::SetColor(COLORREF col)
{
	m_color=col;
	Invalidate();
}

BEGIN_MESSAGE_MAP(ApColorButton, CButton)
END_MESSAGE_MAP()


void ApColorButton::DrawItem(LPDRAWITEMSTRUCT	lpDIS)
{
	CDC* pDC = CDC::FromHandle(lpDIS->hDC);

	CRect btnRect;	
	btnRect.CopyRect(&lpDIS->rcItem); 

	pDC-> FillSolidRect(&(lpDIS->rcItem), m_color);

	int state = lpDIS->itemState;
	if (state & ODS_SELECTED){		
		pDC->Draw3dRect(0,0,btnRect.Width(),btnRect.Height(),GetSysColor(COLOR_BTNSHADOW),GetSysColor(COLOR_BTNHILIGHT));
	}
	else{
		pDC->Draw3dRect(0,0,btnRect.Width(),btnRect.Height(),RGB(0,0,0),RGB(0,0,0));
	}
	

}

