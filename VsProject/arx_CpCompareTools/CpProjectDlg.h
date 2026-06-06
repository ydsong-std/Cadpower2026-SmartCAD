#if !defined(AFX_CPPROJECTDLG_H__C42340AF_D601_4FCF_B974_434D7599F9B1__INCLUDED_)
#define AFX_CPPROJECTDLG_H__C42340AF_D601_4FCF_B974_434D7599F9B1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpProjectDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CpProjectDlg dialog
/*
extern struct metadata input;

struct metadata {
	int	m_nType;
	CString	m_strLogfile;
	CString	m_strMarkfile;
	double	m_dTolerance;
	CString	m_strSource;
	CStringArray	m_strTargetArray;
};
*/
class CpProjectDlg : public CDialog
{
// Construction
public:
//	bool StringParce(CString str);
	CpProjectDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CpProjectDlg)
	enum { IDD = IDD_CPPROJECT_DLG };
//	CComboBox	m_cbType;
	int		m_nType;
//	CString	m_strLogfile;
//	CString	m_strMarkfile;
//	double	m_dTolerance;
	CString	m_strSource;
//	CString	m_strTarget;
	CListBox	m_lbTargetList;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpProjectDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CpProjectDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnSourceButton();
	afx_msg void OnTargetButton();
	afx_msg int OnVKeyToItem(UINT nKey, CListBox* pListBox, UINT nIndex);
	afx_msg void OnConfigButton();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPPROJECTDLG_H__C42340AF_D601_4FCF_B974_434D7599F9B1__INCLUDED_)
