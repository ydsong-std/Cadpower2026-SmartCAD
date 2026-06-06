#if !defined(AFX_LISTCTRLEX_H__63900B63_9226_11D1_BF6E_0000C09671EC__INCLUDED_)
#define AFX_LISTCTRLEX_H__63900B63_9226_11D1_BF6E_0000C09671EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ListCtrlEx.h : header file

/////////////////////////////////////////////////////////////////////////////
// CTitleTip window

#define TITLETIP_CLASSNAME _T("ZTitleTip")

/**
* Titletips similar to tooltips. For ListView controls, TitleTips are used to
* display text of those cells which are not wide enough to display the text
* completely. TitleTips show up as soon as the mouse moves over the cell.
*/

class CTitleTip : public CWnd
{
	// Construction
public:
	CTitleTip();
	virtual ~CTitleTip();

	CFont m_font;
	
	// Attributes
public:
	
	// Operations
public:
	
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTitleTip)
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL Create(CWnd* pParentWnd);
	//}}AFX_VIRTUAL
	
	// Implementation
public:
	void Hide();
	int  GetHorzSpace() {return m_iHorzSpace;}
	void SetBackground(HBRUSH brshBackground);
	void SetBkColor(COLORREF crColor);
	void SetTextColor(COLORREF crColor);
	void Show(CRect rectPos, CRect rectTitle, CString sTitleText, int xoffset = 0);

	static void RegisterWindowClass();
	
protected:
	CWnd* m_pParentWnd;
	CRect m_rectTitle, m_rectPos, m_rectOrgPos;
	HBRUSH m_brshBackground;
	COLORREF m_clrBackground;
	COLORREF m_clrText;
	int m_iHorzSpace;

	// Generated message map functions
protected:
	//{{AFX_MSG(CTitleTip)
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// CListCtrlEx window

class CListCtrlEx : public CListCtrl
{
// Construction
public:
	CListCtrlEx();
	int HitTestEx(CPoint &point, int *col) const;
	CEdit *ShowInPlaceEdit(int nItem, int nCol);
	CComboBox *ShowInPlaceCombo(int nItem, int nCol,
								CStringList &lstItems, int nSel); // added by lado

//	CTitleTip	wndToolTip; // blocked by lado - 이거 살려두면 이상해진다.
// Attributes
protected:
//	BOOL m_bFullRowSel; // blocked by lado
	BOOL m_bStateIcons;
	BOOL m_bClientWidthSel;

// Operations
public:
	void SelectItem(int index);
//	BOOL SetFullRowSel(BOOL bFillRowSel); // blocked by lado
//	BOOL GetFullRowSel(); // blocked by lado
	int  GetNextCheckedItem(int iItem);

	BOOL SetViewType(DWORD dwViewType);
	DWORD GetViewType();
	CImageList* SetImageList(CImageList* pImageList, int nImageList);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListCtrlEx)
	protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	void UnCheckAll();
	void CheckAll();
	void CheckToggleItem(int iItem);
	void CheckItem(int iItem);
	void UnCheckItem(int iItem);
	virtual ~CListCtrlEx();
//	virtual void DrawItem( LPDRAWITEMSTRUCT lpDrawItemStruct );
protected:
	static LPCTSTR MakeShortString(CDC* pDC, LPCTSTR lpszLong, int nColumnLen, int nOffset);
	void RepaintSelectedItems();
	void InitToolTip();

// Implementation - client area width
	int m_cxClient;

// Implementation - state icon width
	int m_cxStateImageOffset;

	int m_nItem, m_nCol; //이전 셀정보

// Implementation - list view colors
	COLORREF m_clrText;
	COLORREF m_clrTextBk;
	COLORREF m_clrBkgnd;

	// Generated message map functions
protected:
	//{{AFX_MSG(CListCtrlEx)
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
//	afx_msg void OnPaint(); // blocked by lado
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	//}}AFX_MSG
	afx_msg void OnEndlabeledit(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg LRESULT OnSetTextColor(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetTextBkColor(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetBkColor(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetImageList(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// CInPlaceEdit window

class CInPlaceEdit : public CEdit
{
// Construction
public:
	CInPlaceEdit(int iItem, int iSubItem, CString sInitText);

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInPlaceEdit)
	public:
		virtual BOOL PreTranslateMessage(MSG *pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CInPlaceEdit();

	// Generated message map functions
protected:
	//{{AFX_MSG(CInPlaceEdit)
		afx_msg void OnKillFocus(CWnd *pNewWnd);
		afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
		afx_msg void OnNcDestroy();
		afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
private:
	int m_iItem;
	int m_iSubItem;
	CString m_sInitText;
	UINT m_uChar;
};

/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// CInPlaceCombo window

class CInPlaceCombo : public CComboBox
{
// Construction
public:
	CInPlaceCombo(int iItem, int iSubItem, CStringList *plstItems, int nSel);

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInPlaceCombo)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CInPlaceCombo();

	// Generated message map functions
protected:
	//{{AFX_MSG(CInPlaceCombo)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnNcDestroy();
	afx_msg void OnCloseup();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
private:
	int 	m_iItem;
	int 	m_iSubItem;
	CStringList m_lstItems;
	int 	m_nSel;
	BOOL	m_bESC;				// To indicate whether ESC key was pressed
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LISTCTRLEX_H__63900B63_9226_11D1_BF6E_0000C09671EC__INCLUDED_)
