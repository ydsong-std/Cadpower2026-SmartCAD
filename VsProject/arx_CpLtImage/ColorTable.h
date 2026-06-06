// ColorTable.h: interface for the CColorTable class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_COLORTABLE_H__B6102B2D_9F50_11D4_9FE4_004845807D0F__INCLUDED_)
#define AFX_COLORTABLE_H__B6102B2D_9F50_11D4_9FE4_004845807D0F__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include <afxtempl.h>

class CColorTable : public CWnd  
{
public:
	CRect GetRect(int index);
	void Add(COLORREF color);
	CColorTable();
	virtual ~CColorTable();

	CTime m_time; //for checking Mouse LButton Double Click 
	int m_Index; //Color Index
	UINT VCOUNT; //세로축 영역의 수
	UINT MARGIN; //색상들 사이의 여백
	CList<COLORREF, COLORREF> m_list;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColorTable)
	public:
	virtual BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd);
	//}}AFX_VIRTUAL
protected:
	//{{AFX_MSG(CColorTable)
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif // !defined(AFX_COLORTABLE_H__B6102B2D_9F50_11D4_9FE4_004845807D0F__INCLUDED_)
