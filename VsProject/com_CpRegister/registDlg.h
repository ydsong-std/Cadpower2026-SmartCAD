// registDlg.h : header file
//

#include "resource.h"


#if !defined(AFX_REGISTDLG_H__31F6E24B_EC8A_48F2_8EA7_348BD90FEAF3__INCLUDED_)
#define AFX_REGISTDLG_H__31F6E24B_EC8A_48F2_8EA7_348BD90FEAF3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CRegistDlg dialog

class CRegistDlg : public CDialog
{
// Construction
public:
	CRegistDlg(CWnd* pParent = NULL);	// standard constructor

	void	InitListCtrl(CXListCtrl& list);
	void	LoadListData(CXListCtrl& list);

	CStringArray m_ArrInfo;
	CStringArray m_ArrExcept;

// Dialog Data
	//{{AFX_DATA(CRegistDlg)
	enum { IDD = IDD_REGIST_DIALOG };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRegistDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CRegistDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	virtual void OnOK();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CXListCtrl m_List;
	afx_msg void OnBnClickedButtonApply();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_REGISTDLG_H__31F6E24B_EC8A_48F2_8EA7_348BD90FEAF3__INCLUDED_)
