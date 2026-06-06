#if !defined(AFX_SCALECHECKER_H__D05D96C2_462E_11D2_8DD1_0000C05171EC__INCLUDED_)
#define AFX_SCALECHECKER_H__D05D96C2_462E_11D2_8DD1_0000C05171EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ScaleChecker.h : header file
//#include "cbbutton.h"
//

/////////////////////////////////////////////////////////////////////////////
// CScaleChecker dialog

class CScaleChecker : public CDialog
{
// Construction
public:
	void AutoScale();
	void InvalidatePreview();
	void InvalidateID(int nID);
	CRect GetPaperRect();
	void DrawRect();
	void DisplayLine();
	void CalcRect();
	CScaleChecker(CWnd* pParent = NULL);   // standard constructor
	int m_paperindex;
	int m_papercount;
	CRect m_paperRect;
	CRect m_buildingRect;
	CCBButton m_listbtn, m_tip;

// Dialog Data
	//{{AFX_DATA(CScaleChecker)
	enum { IDD = IDD_SCALECHECKER };
	int		m_hsize;
	int		m_vsize;
	int		m_scale;
	int		m_paperdirection;
	int		m_paperset;
	int		m_usrhsize;
	int		m_usrvsize;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CScaleChecker)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CScaleChecker)
	virtual void OnOK();
	afx_msg void OnPaint();
	afx_msg void OnSelchangePageCombo();
	virtual BOOL OnInitDialog();
	afx_msg void OnScaleListB();
	afx_msg void OnPick();
	afx_msg void OnPaperDirR1();
	afx_msg void OnPaperDirR2();
	afx_msg void OnPaperSetR1();
	afx_msg void OnPaperSetR2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SCALECHECKER_H__D05D96C2_462E_11D2_8DD1_0000C05171EC__INCLUDED_)
