/*
 *  PathDisplay.h
 *
 *  CPathDisplay interface
 *    A simple class for displaying long filespecs in static text controls
 *
 */

#ifndef _PathDisplay_h
#define _PathDisplay_h

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

/////////////////////////////////////////////////////////////////////////////
// CPathDisplay window

class CPathDisplay : public CStatic
{
// Construction
public:
	CPathDisplay(DWORD  dwFormat = DT_LEFT | DT_NOPREFIX | DT_VCENTER,
				BOOL   bPathEllipsis = FALSE);

// Attributes
public:
	COLORREF	m_crTextColor;
    COLORREF	m_crBkColor;
	CString		m_text;
	CToolTipCtrl	m_tooltip;
// Operations
public:
	BOOL    IsPath() { return m_bPathEllipsis; }
	void    SetPath(BOOL bPathEllipsis)  { m_bPathEllipsis = bPathEllipsis; } 
	DWORD   GetFormat() { return m_dwFormat; } 
	void    SetFormat (DWORD dwFormat) { m_dwFormat = dwFormat; } 
	void	SetText(CString str);
	CString GetText();
	void	SetBkColor(COLORREF color);
	void	SetTextColor(COLORREF color);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPathDisplay)
	protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetInfo(UINT nID, CWnd *pParent, bool Path);
	virtual ~CPathDisplay();

protected:
	UINT m_nID;
	bool m_isToolTip;
	void CreateToolTip();
	void UpdateToolTip();
	// Generated message map functions
protected:
	//{{AFX_MSG(CPathDisplay)
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	BOOL    m_bPathEllipsis;    // flag: draw text as path
	DWORD   m_dwFormat;         // text format
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif

// End PathDisplay.h
