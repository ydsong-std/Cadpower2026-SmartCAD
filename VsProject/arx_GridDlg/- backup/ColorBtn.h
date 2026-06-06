#ifndef __COLORBTN_H__
#define __COLORBTN_H__

/////////////////////////////////////////////////////////////////////////////
// colorBtn.h : header file for the CColorButton class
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

class CColorButton : public CButton
{
DECLARE_DYNAMIC(CColorButton)
public:
	void SetTextColor(COLORREF color);
	void SetBkColor(COLORREF bcolor);
	COLORREF GetTextColor() { return m_fg; }	
	COLORREF GetBkColor() { return m_bg; }
    COLORREF GetDisabledColor() { return m_disabled; }
	UINT GetBevel() { return m_bevel; }
	CColorButton(); 
	virtual ~CColorButton(); 

	BOOL Attach(const UINT nID, CWnd* pParent, 
		const COLORREF BGColor = ::GetSysColor(COLOR_3DFACE),	
		const COLORREF FGColor = ::GetSysColor(COLOR_WINDOWTEXT),
		const COLORREF DisabledColor = !::GetSysColor(COLOR_3DFACE),
		const UINT nBevel = 2
	);

	
protected:
	void DrawTriangle(CDC *DC, CRect btnRect, COLORREF color);
	void DrawDivision(CDC *DC, CRect btnrect);
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDIS);
	void DrawFrame(CDC *DC, CRect R, int Inset);
	void DrawFilledRect(CDC *DC, CRect R, COLORREF color);
	void DrawLine(CDC *DC, CRect EndPoints, COLORREF color);
	void DrawLine(CDC *DC, long left, long top, long right, long bottom, COLORREF color);
	void DrawButtonText(CDC *DC, CRect R, CString Buf, BOOL disible);

	
private:
	COLORREF m_fg, m_bg, m_disabled;
	UINT m_bevel;

};
#endif 
