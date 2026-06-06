// MyDebugerDlg.h : header file
//

#if !defined(AFX_MYDEBUGERDLG_H__1314AC8E_E0FB_4718_B792_899D74406467__INCLUDED_)
#define AFX_MYDEBUGERDLG_H__1314AC8E_E0FB_4718_B792_899D74406467__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CMyDebugerDlg dialog

class CMyDebugerDlg : public CDialog
{
// Construction
public:
	CMyDebugerDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CMyDebugerDlg)
	enum { IDD = IDD_MYDEBUGER_DIALOG };
	CString	m_FullName;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMyDebugerDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CMyDebugerDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnButton1();
	afx_msg void OnButton2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButton2();
	afx_msg void OnBnClickedButton3();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MYDEBUGERDLG_H__1314AC8E_E0FB_4718_B792_899D74406467__INCLUDED_)
