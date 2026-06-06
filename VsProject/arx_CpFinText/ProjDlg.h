#if !defined(AFX_PROJDLG_H__73CCFF64_640E_11D2_8A3E_0000C0B28FD8__INCLUDED_)
#define AFX_PROJDLG_H__73CCFF64_640E_11D2_8A3E_0000C0B28FD8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ProjDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CProjDlg dialog

class CProjDlg : public CDialog
{
// Construction
public:
	CProjDlg(CWnd* pParent = NULL);   // standard constructor

	CString m_Project;
	void InitListBox();

// Dialog Data
	//{{AFX_DATA(CProjDlg)
	enum { IDD = IDD_DIALOG1 };
	CStatic		m_CurProj;
	CListBox	m_ListBox;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CProjDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CProjDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeList1();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROJDLG_H__73CCFF64_640E_11D2_8A3E_0000C0B28FD8__INCLUDED_)
