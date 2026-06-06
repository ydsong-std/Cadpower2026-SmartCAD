#if !defined(__RG_HEADERCTRL_H__)
#define __RG_HEADERCTRL_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// RgHeaderCtrlExt.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// NsHeaderCtrlEx window

class  RgHeaderCtrlExt : public CHeaderCtrl
{
// Construction
public:
	RgHeaderCtrlExt();

// Attributes
public:
	COLORREF m_FillColor;

// Operations
public:
	void SubclassWnd(CListCtrl* pListCtrl);
	void SetFillColor(COLORREF color) { m_FillColor=color; }

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(RgHeaderCtrlExt)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~RgHeaderCtrlExt();

	// Generated message map functions
protected:
	//{{AFX_MSG(RgHeaderCtrlExt)
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()

	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(__NS_HEADERCTRL_H__)
