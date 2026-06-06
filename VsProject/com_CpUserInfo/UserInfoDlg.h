#if !defined(AFX_USERINFODLG_H__029DCF43_77E4_4E1E_8393_E69858C130FB__INCLUDED_)
#define AFX_USERINFODLG_H__029DCF43_77E4_4E1E_8393_E69858C130FB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// UserInfoDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CUserInfoDlg dialog

class CUserInfoDlg : public CDialog
{
// Construction
public:
	CUserInfoDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CUserInfoDlg)
	enum { IDD = IDD_USERINFO_DLG };
	CString	m_cadpower_sn;
	CString	m_company;
	CString	m_dealer;
	CString	m_application_code1;
	CString	m_application_code2;
	CString	m_dealer_phone;
	CString	m_company_user;
	CString	m_company_address;
	CString	m_company_phone;
	CString	m_company_fax;
	//}}AFX_DATA
	CString m_autocad_name;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CUserInfoDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CUserInfoDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnUserHardwareInfo();
	afx_msg void OnPrint();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_USERINFODLG_H__029DCF43_77E4_4E1E_8393_E69858C130FB__INCLUDED_)
