#if !defined(AFX_INFOPRINTVIEW_H__93B4A062_B1AA_11D1_8DCF_0000C05171EC__INCLUDED_)
#define AFX_INFOPRINTVIEW_H__93B4A062_B1AA_11D1_8DCF_0000C05171EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// InfoPrintView.h : header file
//#include "cpReg.h"
//#include "cpRegUser.h"
//

/////////////////////////////////////////////////////////////////////////////
// CInfoPrintView view

class CInfoPrintView : public CView
{
protected:
	
	DECLARE_DYNCREATE(CInfoPrintView)

// Attributes
public:
//	CPReg m_cpReg;
//	CpUserInfo m_ui;
// Operations
public:
	CInfoPrintView();           // protected constructor used by dynamic creation
	virtual ~CInfoPrintView();

	void SetAutoCADInfo(CString sn, CString pn)
	{ m_autosn = sn; m_autoproduct = pn; }
	void SetCADPOWERInfo(CString serial, CString AC1, CString AC2)
	{ m_SerialNumber = serial; m_ApplicationCode1 = AC1, m_ApplicationCode2 = AC2; }
	void PrintText(CDC *pDC, int x, int& y, int cx, int cy, CString title, CString data);
	void SetBold(bool value);
	void SetUnderline(bool value);
	void SetFontSize(int Height);
	void DefaultFont();
	void Line(CDC *pDC, int sx, int sy, int ex, int ey);
	void MyPrepareDC(CDC *pDC);
	void Printing();
	void Draw(CDC* pDC, CPrintInfo* pInfo);
	void DrawForm(CDC *pDC, CRect rect, int Height);

	CRect m_rect;
	CFont m_font;
	CPen m_pen;
//	float m_rate;
	double m_rate;
	long m_MX;
	long m_MY;

	CString m_autosn, m_autoproduct;
	CString m_SerialNumber;
	CString m_ApplicationCode1, m_ApplicationCode2;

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
