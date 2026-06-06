#if !defined(AFX_INFOPRINTVIEW_H__93B4A062_B1AA_11D1_8DCF_0000C05171EC__INCLUDED_)
#define AFX_INFOPRINTVIEW_H__93B4A062_B1AA_11D1_8DCF_0000C05171EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// InfoPrintView.h : header file
//

#include "TextDlg.h"

/////////////////////////////////////////////////////////////////////////////
// CInfoPrintView view

class CInfoPrintView : public CView
{
protected:
	
	DECLARE_DYNCREATE(CInfoPrintView)

// Attributes
public:
	int   m_ColumnSPC[4];		//Column간격
	int   m_OffsetLeft;			//용지의 좌측 여백
	int   m_OffsetRight;		//용지의 우측 여백
	int   m_OffsetTop;			//용지의 상단 여백
	int   m_OffsetColumn;		//Column 사이의 여백
	int   m_RowBlankSpace;		//글자줄사이의 여백 높이값
	int	  m_TextRowHeight;		//글자높이와 글자줄사이의 여백을 포함한 높이값

	int		m_HorizRes;
	int		m_VertRes;
	int		m_ReportType;
	int		m_BlockLineCount;
	int		m_LineNo;
	tFILELIST<tROOMRECORD> m_DataList;

// Operations
public:
	
	CInfoPrintView(); // protected constructor used by dynamic creation
	virtual ~CInfoPrintView();

	void SetInfoPrintView(int ReportType, tFILELIST<tROOMRECORD> mDaTaList);

	void SetFontBoldOnOff(bool value);
	void DefaultText(CDC *pDC, CString title, CRect rect);
	void SetCompany(CString Company);
	void SetWriter(CString str);
	void SetDate(CString str);
	void SetFontSize(int Height);
	void DefaultFont();
	void Line(CDC *pDC, int sx, int sy, int ex, int ey);
	void MyPrepareDC(CDC *pDC);
	void Printing();

	void PrintCpFinTexTList(CDC* pDC, CPrintInfo* pInfo);
	void DrawPrintHead(CDC* pDC, CPrintInfo* pInfo);
	void PrintRoomData(CDC* pDC, CPrintInfo* pInfo, tROOMRECORD* pData);
	void SetColumnWidth(CDC* pDC);

	CRect m_rect;		//실사용 용지의 크기
	CFont m_font;
	CPen m_pen;
	CString m_date, m_writer, m_company;
	double m_rate;		// A4용지 크기에 대한 실사용 용지의 크기 비율
	long m_MX;
	long m_MY;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInfoPrintView)
	protected:
	virtual void OnDraw(CDC* pDC);      // overridden to draw this view
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

// Implementation
//protected:
	
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	//{{AFX_MSG(CInfoPrintView)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INFOPRINTVIEW_H__93B4A062_B1AA_11D1_8DCF_0000C05171EC__INCLUDED_)
