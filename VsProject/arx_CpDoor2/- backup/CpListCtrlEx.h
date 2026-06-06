#ifndef __CpListCtrlEx_H__
#define __CpListCtrlEx_H__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// CpListCtrlEx.h : header file
//

//편집중 일어나는 상태값
#define ITEM_KILLFOCUS  0
#define ITEM_ENTER		1
#define ITEM_ESC		2

/////////////////////////////////////////////////////////////////////////////
// CpListCtrlEx window

class CpListCtrlEx : public CListCtrl
{
// Construction
public:
	CpListCtrlEx();
	int HitTestEx(CPoint &point, int *col) const;
	CEdit *EditSubLabel(int nItem, int nCol);

	//UcTitleTip		wndToolTip;
// Attributes
protected:
	BOOL m_bFullRowSel;
	BOOL m_bStateIcons;
	BOOL m_bClientWidthSel;

// Operations
public:
	void SelectItem(int index);
	BOOL SetFullRowSel(BOOL bFillRowSel);
	BOOL GetFullRowSel();
	int  GetNextCheckedItem(int iItem);

	BOOL SetViewType(DWORD dwViewType);
	DWORD GetViewType();
	CImageList* SetImageList(CImageList* pImageList, int nImageList);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpListCtrlEx)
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
	virtual ~CpListCtrlEx();
	virtual void DrawItem( LPDRAWITEMSTRUCT lpDrawItemStruct );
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
	//{{AFX_MSG(CpListCtrlEx)
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	//}}AFX_MSG
	afx_msg void OnEndlabeledit(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg LRESULT OnSetTextColor(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetTextBkColor(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetBkColor(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetImageList(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

// InPlaceEdit.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CpInPlaceEdit window

class CpInPlaceEdit : public CEdit
{
// Construction
public:
	CpInPlaceEdit(int iItem, int iSubItem, CString sInitText);

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpInPlaceEdit)
	public:
		virtual BOOL PreTranslateMessage(MSG *pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CpInPlaceEdit();

	// Generated message map functions
protected:
	//{{AFX_MSG(CpInPlaceEdit)
		afx_msg void OnKillFocus(CWnd *pNewWnd);
		afx_msg void OnNcDestroy();
		afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
		afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
private:
	int m_iItem;
	int m_iSubItem;
	CString m_sInitText;
	UINT m_uCode;
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CpListCtrlEx_H__63900B63_9226_11D1_BF6E_0000C09671EC__INCLUDED_)
