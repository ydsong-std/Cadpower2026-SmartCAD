#if !defined(AFX_CBBUTTON_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_)
#define AFX_CBBUTTON_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// CBButton.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCBButton window

class CCBButton : public CButton
{
// Construction
public:
	CCBButton();
	~CCBButton();
// Attributes
public:
	CBitmap m_bitmap;
	CToolTipCtrl *m_ToolTip;
	UINT m_ID;
	COLORREF m_bkcolor;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCBButton)
	protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
public:
	bool SetBitmap(HBITMAP hbmp, bool stretch);
	void UpdateToolTip(CString tooltip);
	void SetToolTip(CString tooltip);
	void DeleteObject();
	bool SetInfo(UINT btnID, CWnd * pParent, UINT resourceID, bool stretch);
	bool Attach(UINT btnID, CWnd *pParent);
	bool LoadBitmap(UINT resourceID, bool stretch);
	bool LoadBitmap(CString filename, bool stretch);
	void SetBkColor(COLORREF color);

	// Generated message map functions
protected:
	//{{AFX_MSG(CCBButton)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
public:
//	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
//	virtual BOOL Create(LPCTSTR lpszCaption, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CBBUTTON_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_)
