///////////////////////////////////////////////////////////////////////////////
//	CpListCtrlEx2.h
//
//	(C) KYS CAD Laboratory. 1998. All rights reserved.

#ifndef __CPLISTCTRLEX2__H__INCLUDED
#define __CPLISTCTRLEX2__H__INCLUDED

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

/////////////////////////////////////////////////////////////////////////////
// CpListCtrlEx2 window

class CpListCtrlEx2 : public CListCtrl
{
	DECLARE_DYNCREATE(CpListCtrlEx2)

// Construction
public:
	CpListCtrlEx2();

	CpListCtrlEx2& operator=(CpListCtrlEx2& obj);

// Attributes
protected:
	BOOL		m_bFullRowSel;
	BOOL		m_bIsNumeric;
	int			m_nItem;

public:
	BOOL		m_bClientWidthSel;

	// 현재 m_bFullRowSel 모드를 세팅한다.
	BOOL		SetFullRowSel(BOOL bFullRowSel);
	
	// 현재 m_bFullRowSel 모드값을 얻어온다.
	BOOL		GetFullRowSel() const;

	// 숫자/문자 모드 정렬 방법을 선택한다.
	void		SetIsNumeric(BOOL bIsNumeric);

	// 현재 선택된 Row와 Column의 위치를 얻어온다.
	int			HitTestEx(CPoint& point, int* nCol);

	// 현재 선택된 Row 값을 얻어온다.
	int			GetCurSel() const;

// Operations
public:

// Overrides
protected:
	virtual void	DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpListCtrlEx2)
	protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CpListCtrlEx2();

protected:
	static LPCTSTR	MakeShortString(CDC* pDC, LPCTSTR lpszLong, int nColumnLen, int nOffset);
	void			RepaintSelectedItems();

	// Implementation - client area width
	int				m_cxClient;

	// Implamentation - state area width
	int				m_cxStateImageOffset;
	afx_msg LRESULT	OnSetImageList(WPARAM wParam, LPARAM lParam);

	// Implementation - list view colors
	COLORREF		m_crTextColor;
	COLORREF		m_crTextBackColor;
	COLORREF		m_crBackGroundColor;

	afx_msg LRESULT OnSetTextColor(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetTextBkColor(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetBkColor(WPARAM wParam, LPARAM lParam);

	// Generated message map functions
protected:
	//{{AFX_MSG(CpListCtrlEx2)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnColumnclick(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // __KCLISTCTRLEX__H__INCLUDED
