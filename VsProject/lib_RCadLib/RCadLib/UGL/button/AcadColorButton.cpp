#include "stdafx.h"
//#include "acadColorButton.h"
  
#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

// CAcadColorButton
IMPLEMENT_DYNAMIC(CAcadColorButton, CButton)


//-- by iknow... 2006.3.21 --//
BEGIN_MESSAGE_MAP(CAcadColorButton, CButton)
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()


//-- by iknow... 2006.3.21 --//
void CAcadColorButton::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	if (m_nFreezeMode>0)	return;

	CButton::OnLButtonDown(nFlags, point);
}

//-- by iknow... 2006.3.21 --//	1.화살제거, 버튼 동작 중지.   2. 색채움. 문자까지..중지.
void CAcadColorButton::SetFreezeMode(int nFreezeMode)		
{ 
	m_nFreezeMode = nFreezeMode; 
	RedrawWindow();
}

CAcadColorButton::CAcadColorButton() 
{  
#if (_MFC_VER < 0x0250)
  hwndOwner = NULL;  // initialize hwndOwner for GetOwner() and SetOwner() support in MFC < 2.5
#endif 
	m_fg = ::GetSysColor(COLOR_WINDOWTEXT);
	m_bg = ::GetSysColor(COLOR_3DFACE);
	m_disabled = !::GetSysColor(COLOR_3DFACE);
	m_bevel = 1;
	DIVISIONPOS = 18;
	TRIANGLEWIDTH = DIVISIONPOS/3;

	m_nFreezeMode = 0;	//-- by iknow... 2006.3.21 --//
} 

CAcadColorButton::~CAcadColorButton()
{
} 



BOOL CAcadColorButton::Attach(const UINT nID, CWnd* pParent, const COLORREF BkColor, const COLORREF TextColor, const COLORREF DisabledColor, const UINT nBevel)
{
	if (!SubclassDlgItem(nID, pParent))
		return FALSE;

	m_fg = TextColor;
	m_bg = BkColor; 
	m_disabled = DisabledColor;
	m_bevel = nBevel;

	return TRUE;
} 


void CAcadColorButton::DrawItem(LPDRAWITEMSTRUCT lpDIS)
{
	CDC* pDC = CDC::FromHandle(lpDIS->hDC);

	UINT state = lpDIS->itemState; 
	CRect btnRect, colorRect, textRect;
	btnRect.CopyRect(&lpDIS->rcItem); 
	colorRect.CopyRect(&lpDIS->rcItem); 
	textRect.CopyRect(&lpDIS->rcItem);

	//focusRect.DeflateRect(GetBevel()+1, GetBevel()+1);
	//DIVISIONPOS = btnRect.Height();
	TRIANGLEWIDTH = DIVISIONPOS/3;
      
	CString buffer;
    GetWindowText(buffer);

	CSize ts = pDC->GetTextExtent(_T("BYLAYERXX"));
	colorRect.left += 5;
	colorRect.top += 4;
	colorRect.bottom -= 4;
	colorRect.right = colorRect.left + btnRect.Width()-DIVISIONPOS-ts.cx;

	textRect.left = colorRect.right + 4;
	textRect.right -= DIVISIONPOS;
	textRect.top += 4;
	textRect.bottom -= 4;

	COLORREF tricolor, fillcolor;
	tricolor = RGB(0, 0, 0);
	fillcolor = GetBkColor();
	BOOL disible = FALSE;
	if (state & ODS_DISABLED) {
		disible = TRUE;
		tricolor = RGB(128, 128, 128);
		COLORREF r, g, b;
		r = GetRValue(fillcolor) | 128;
		if (r > 200) r -= 100;
		g = GetGValue(fillcolor) | 128;
		if (g > 200) r -= 100;
		b = GetBValue(fillcolor) | 128;
		if (b > 200) r -= 100;
		fillcolor = RGB(r, g, b);
    } 
    
	DrawDivision(pDC, btnRect);

	if (m_nFreezeMode==0)		//-- by iknow... 2006.3.21 --//
		DrawTriangle(pDC, btnRect, tricolor);

	if (m_nFreezeMode<=1)		//-- by iknow... 2006.3.21 --//
		DrawButtonText(pDC, textRect, buffer, disible);

	DrawFrame(pDC, btnRect, GetBevel());
	if (state & ODS_FOCUS) {
		if (state & ODS_SELECTED) 
    		DrawFrame(pDC, btnRect, -1);
	}

	if (m_nFreezeMode<=1)		//-- by iknow... 2006.3.21 --//
		DrawFilledRect(pDC, colorRect, fillcolor); 
} 


void CAcadColorButton::DrawFrame(CDC *DC, CRect R, int Inset)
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



void CAcadColorButton::DrawFilledRect(CDC *DC, CRect R, COLORREF color)
{ 
	DC->Rectangle(R);
	R.DeflateRect(1, 1);
	DC->FillSolidRect(R, color);
}
 

void CAcadColorButton::DrawLine(CDC *DC, CRect EndPoints, COLORREF color)
{ 
	CPen newPen;
	newPen.CreatePen(PS_SOLID, 1, color);
	CPen *oldPen = DC->SelectObject(&newPen);
	DC->MoveTo(EndPoints.left, EndPoints.top);
	DC->LineTo(EndPoints.right, EndPoints.bottom);
	DC->SelectObject(oldPen);
    newPen.DeleteObject();
}

void CAcadColorButton::DrawLine(CDC *DC, long left, long top, long right, long bottom, COLORREF color)
{ 
	CPen newPen;
	newPen.CreatePen(PS_SOLID, 1, color);
	CPen *oldPen = DC->SelectObject(&newPen);
	DC->MoveTo(left, top);
	DC->LineTo(right, bottom);
	DC->SelectObject(oldPen);
    newPen.DeleteObject();
}


void CAcadColorButton::DrawButtonText(CDC *DC, CRect R, CString Buf, BOOL disible)
{
	COLORREF TextColor = GetTextColor(), r, g, b;
	if (disible) {
		r = GetRValue(TextColor) | 128;
		g = GetGValue(TextColor) | 128;
		b = GetBValue(TextColor) | 128;
		TextColor = RGB(r, g, b);
	}
    COLORREF prevColor = DC->SetTextColor(TextColor);
    DC->SetBkMode(TRANSPARENT);
	DC->DrawText(Buf, Buf.GetLength(), R, DT_LEFT|DT_VCENTER|DT_SINGLELINE);
	DC->SetTextColor(prevColor);
}

void CAcadColorButton::SetBkColor(COLORREF bcolor)
{
	m_bg = bcolor;
	Invalidate();
}

void CAcadColorButton::DrawDivision(CDC *DC, CRect btnrect)
{
	// The division
	CPen dkgray, *oldpen;
    CPen whitepen;

	whitepen.CreatePen(PS_SOLID, 1, ::GetSysColor(COLOR_BTNHIGHLIGHT));
    dkgray.CreatePen(PS_SOLID, 1, ::GetSysColor(COLOR_BTNSHADOW)); 

    oldpen = DC->SelectObject(&whitepen);
    
    DC->MoveTo(btnrect.right-DIVISIONPOS, btnrect.top+4);
    DC->LineTo(btnrect.right-DIVISIONPOS, btnrect.bottom-4);

    DC->SelectObject(dkgray);

    DC->MoveTo(btnrect.right-DIVISIONPOS-1, btnrect.top+4);
    DC->LineTo(btnrect.right-DIVISIONPOS-1, btnrect.bottom-4);

	DC->SelectObject(oldpen);
	whitepen.DeleteObject();
	dkgray.DeleteObject();
}

void CAcadColorButton::DrawTriangle(CDC * DC, CRect btnRect, COLORREF color)
{
	CBrush brush, *oldBrush;
	brush.CreateSolidBrush(color);
	oldBrush = DC->SelectObject(&brush);
	CPoint PT[3];
	PT[0].x = btnRect.right - DIVISIONPOS + (DIVISIONPOS - TRIANGLEWIDTH)/2;
	PT[0].y = DIVISIONPOS/3; //(DIVISIONPOS - TRIANGLEWIDTH)/2;
	PT[1].x = PT[0].x + TRIANGLEWIDTH;
	PT[1].y = PT[0].y;
	PT[2].x = PT[0].x + TRIANGLEWIDTH/2;
	PT[2].y = btnRect.Height()-(DIVISIONPOS - TRIANGLEWIDTH)*3/5;//2/3;
	DC->Polygon(PT, 3);

	DC->SelectObject(oldBrush);
	brush.DeleteObject();
}

void CAcadColorButton::SetTextColor(COLORREF color)
{
	m_fg = color;
	Invalidate();
}

