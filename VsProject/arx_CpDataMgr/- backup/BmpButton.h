#if !defined(AFX_BmpButton_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_)
#define AFX_BmpButton_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// BmpButton.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CBmpButton window

class CBmpButton : public CButton
{
// Construction
public:
	CBmpButton();
	~CBmpButton();
// Attributes
public:
	CBitmap m_bitmap;
	CToolTipCtrl *m_ToolTip;
	COLORREF m_bkcolor, m_transcolor;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBmpButton)
	protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
public:
	void UpdateToolTip(CString tooltip);
	void SetToolTip(CString tooltip);
	void DeleteObject();
	bool SetInfo(UINT btnID, CWnd * pParent, UINT resourceID, bool stretch);
	bool Attach(UINT btnID, CWnd *pParent);
	bool LoadBitmap(UINT resourceID, bool stretch);
	bool LoadBitmap(CString filename, bool stretch);
	bool LoadBitmap(HBITMAP hBitmap, bool stretch);
	void SetBkColor(COLORREF color);
	void SetTransparentColor(COLORREF color);
	void DrawTransparent(CDC*pDC, int x, int y, CBitmap& orgBMP, COLORREF crColor);

	// Generated message map functions
protected:
	//{{AFX_MSG(CBmpButton)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BmpButton_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_)
