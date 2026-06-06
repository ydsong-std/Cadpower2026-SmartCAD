#if !defined(__RG_COLORLISTCTRL__)
#define __RG_COLORLISTCTRL__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// RgColorListCtrl.h : header file
//

#include "RgListCtrlExt.h"
/////////////////////////////////////////////////////////////////////////////
// NsColorListCtrl window

class  RgColorListCtrl : public RgListCtrlExt
{
// Construction
public:
	RgColorListCtrl();

// Attributes
public:
	COLORREF	m_BackColor;
	COLORREF	m_LineColor;
	COLORREF	m_HighColor;
	BOOL		m_bSelectable;
	int			m_SubImageItem;
	RgIntArray	m_SubImageIndexList;

	int		m_RowHeight;		// MeasureItem에서 계산된 높이
	int		m_RowAddheight;		// 폰트크기에 더해지는 높이
	int		GetRowHeight()	{ return m_RowHeight; }

	BOOL	m_bMakeShortPath;
	void	SetMakeShortPathMode(BOOL bMode=true) { m_bMakeShortPath=bMode; }
	CString MakeShortString(CDC* pDC, LPCTSTR lpszLong, int nColumnLen);

	void  SetBackColor(COLORREF color) { m_BackColor = color; }
	void  SetLineColor(COLORREF color) { m_LineColor = color; }
	void  SetHighColor(COLORREF color) { m_HighColor = color; }
	void  SetSelectable(BOOL mode) { m_bSelectable=mode; }

	RgStringArray	m_strHighTag;
	void AddHighTag(LPCTSTR lpstr)
	{
		m_strHighTag.Append(lpstr);
	}

	void SetItemSelect(int index)
	{
		SetItemState(index, LVIS_SELECTED|LVIS_FOCUSED,	LVIS_SELECTED|LVIS_FOCUSED);
	};

	int GetSelectItem()
	{
		return GetNextItem( -1, LVNI_SELECTED);
	};

	BOOL DeleteAllItems();
	void SetColorFullRect(int height=-1);
	int  SetListCtrl(int index, RgStringArray& slist, int image=-1);
	void SetSubImage(int index) { m_SubImageItem=index; }
	void AddSubImageItem(int image) { m_SubImageIndexList.Append(image); }

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(RgColorListCtrl)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual ~RgColorListCtrl();

	// Generated message map functions
protected:
	//{{AFX_MSG(RgColorListCtrl)
	afx_msg void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(__RG_COLORLISTCTRL__)
