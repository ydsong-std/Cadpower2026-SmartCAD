// ColorBar.h: interface for the CColorBar class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_COLORBAR_H__B6102B2C_9F50_11D4_9FE4_004845807D0F__INCLUDED_)
#define AFX_COLORBAR_H__B6102B2C_9F50_11D4_9FE4_004845807D0F__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include <afxtempl.h>

class CColorBar : public CWnd
{
public:
	void SetBoundary(BOOL draw); //외각선을 그릴지 여부
	CRect GetRect(int index);
	COLORREF GetBkColor();
	void SetBkColor(COLORREF color);
	void Add(COLORREF color);
	CColorBar();
	virtual ~CColorBar();	

	CTime m_time; //for checking Mouse LButton Double Click
	int m_Index; //선택 칼라 인덱스
	BOOL BOUNDARY; //외곽선
	UINT MARGIN; //색상들 사이의 여백
	COLORREF m_bkColor;
	CList<COLORREF, COLORREF> m_list;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColorBar)
	public:
	virtual BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd);
	//}}AFX_VIRTUAL
protected:
	//{{AFX_MSG(CColorBar)
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif // !defined(AFX_COLORBAR_H__B6102B2C_9F50_11D4_9FE4_004845807D0F__INCLUDED_)
