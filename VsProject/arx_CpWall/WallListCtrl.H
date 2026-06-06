#if !defined(AFX_WallListCtrl_H__63900B63_9226_11D1_BF6E_0000C09671EC__INCLUDED_)
#define AFX_WallListCtrl_H__63900B63_9226_11D1_BF6E_0000C09671EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// WallListCtrl.h : header file
#include "titletip.h"
#include "inPlaceEdit.h"
//


#define WM_ITEM_UPDATE   WM_USER+1

struct T_ITEM_UPDATE
{
public:
	DWORD dwData;
	CString* cbData;
	NMHDR* lpData;
};


/////////////////////////////////////////////////////////////////////////////
// CWallListCtrl window

class CWallListCtrl : public CListCtrl
{
// Construction
public:
	CWallListCtrl();
	int HitTestEx(CPoint &point, int *col) const;
	CEdit *EditSubLabel(int nItem, int nCol);

	CTitleTip	wndToolTip;
// Attributes
protected:
	BOOL m_bFullRowSel;
	BOOL m_bStateIcons;
	BOOL m_bClientWidthSel;
	BOOL m_bType;

// Operations
public:
	void SetType(BOOL type) {
		m_bType = type;
	}
	void SelectItem(int index);
	BOOL SetFullRowSel(BOOL bFillRowSel);
	BOOL GetFullRowSel();
	int  GetNextCheckedItem(int iItem);

	BOOL SetViewType(DWORD dwViewType);
	DWORD GetViewType();
	CImageList* SetImageList(CImageList* pImageList, int nImageList);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWallListCtrl)
	protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	BOOL IsExistString(int iItem, int iSubItem, CString str);
	void UnCheckAll();
	void CheckAll();
	void CheckToggleItem(int iItem);
	void CheckItem(int iItem);
	void UnCheckItem(int iItem);
	virtual ~CWallListCtrl();
	virtual void DrawItem( LPDRAWITEMSTRUCT lpDrawItemStruct );
protected:
	static LPCTSTR MakeShortString(CDC* pDC, LPCTSTR lpszLong, int nColumnLen, int nOffset);
	void RepaintSelectedItems();
	void InitToolTip();

// Implementation - client area width
	int m_cxClient;

// Implementation - state icon width
	int m_cxStateImageOffset;

	int m_nItem, m_nCol; //¿Ã¿¸ ºø¡§∫∏

// Implementation - list view colors
	COLORREF m_clrText;
	COLORREF m_clrTextBk;
	COLORREF m_clrBkgnd;

	// Generated message map functions
protected:
	//{{AFX_MSG(CWallListCtrl)
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnEndlabeledit(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	afx_msg LRESULT OnSetTextColor(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetTextBkColor(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetBkColor(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetImageList(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WallListCtrl_H__63900B63_9226_11D1_BF6E_0000C09671EC__INCLUDED_)
