#if !defined(AFX_COMPAREDLG_H__3FFAD383_33CB_4A46_AB59_6CE0FC0519D0__INCLUDED_)
#define AFX_COMPAREDLG_H__3FFAD383_33CB_4A46_AB59_6CE0FC0519D0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CompareDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCompareDlg dialog

class CCompareDlg : public CDialog
{
// Construction
public:
	CCompareDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CCompareDlg)
	enum { IDD = IDD_DIALOG_COMPARE };
	CString	m_strSource;
	CString	m_strTarget;
	double	m_dDIntRad;
	double	m_dDExtRad;
	double	m_dDTextSize;
	CString	m_strDLayer;
	CString	m_strLogFile;
	CString	m_strMarkFile;
	double	m_dSelTol;
	double	m_dTolerance;
	//}}AFX_DATA

	BOOL PutToMeta();
	BOOL GetFromMeta();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCompareDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CCompareDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnButtonBrowse1();
	afx_msg void OnButtonBrowse2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMPAREDLG_H__3FFAD383_33CB_4A46_AB59_6CE0FC0519D0__INCLUDED_)
