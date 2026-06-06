#ifndef __ACADCOLORBTN_H__
#define __ACADCOLORBTN_H__

class CAcadColorButton : public CButton
{
DECLARE_DYNAMIC(CAcadColorButton)
public:
	void SetTextColor(COLORREF color);
	void SetBkColor(COLORREF bcolor);
	COLORREF GetTextColor() { return m_fg; }	
	COLORREF GetBkColor() { return m_bg; }
    COLORREF GetDisabledColor() { return m_disabled; }
	UINT GetBevel() { return m_bevel; }
	CAcadColorButton(const COLORREF BGColor = GetSysColor(COLOR_3DFACE),	
		const COLORREF FGColor = GetSysColor(COLOR_WINDOWTEXT),
		const COLORREF DisabledColor = !GetSysColor(COLOR_3DFACE),
		const UINT nBevel = 1); 
	virtual ~CAcadColorButton(); 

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
	UINT DIVISIONPOS;
	UINT TRIANGLEWIDTH;
};
#endif 
