#if !defined(AFX_MAMDITABCTRL_H__156BAD06_35EC_4A3C_B6E6_4AB7FD6F43CB__INCLUDED_)
#define AFX_MAMDITABCTRL_H__156BAD06_35EC_4A3C_B6E6_4AB7FD6F43CB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// maMdiTabCtrl.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// maMdiTabCtrl window

class maMdiTabCtrl : public CTabCtrl
{
// Construction
public:
	maMdiTabCtrl();

// Attributes
public:

// Operations
public:
	void Update();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(maMdiTabCtrl)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~maMdiTabCtrl();

	// Generated message map functions
protected:
//	AcApDocument* m_pDoc;

	//{{AFX_MSG(maMdiTabCtrl)
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnSelchange(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MAMDITABCTRL_H__156BAD06_35EC_4A3C_B6E6_4AB7FD6F43CB__INCLUDED_)
