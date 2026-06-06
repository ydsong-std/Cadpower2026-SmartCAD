// UpdateFuncDlg.h : header file
//

#if !defined(AFX_UPDATEFUNCDLG_H__B0690210_C805_4D7E_B351_F1C4CA3D8F3F__INCLUDED_)
#define AFX_UPDATEFUNCDLG_H__B0690210_C805_4D7E_B351_F1C4CA3D8F3F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CUpdateFuncDlg dialog

class CUpdateFuncDlg : public CDialog
{
// Construction
public:
	CUpdateFuncDlg(CWnd* pParent = NULL);	// standard constructor

	void LoadProfile();
	void SaveProfile();

// Dialog Data
	//{{AFX_DATA(CUpdateFuncDlg)
	enum { IDD = IDD_UPDATEFUNC_DIALOG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

	CString m_cfgPath;
	UINT	m_nFreq;
	BOOL	m_bActive;

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CUpdateFuncDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CUpdateFuncDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_UPDATEFUNCDLG_H__B0690210_C805_4D7E_B351_F1C4CA3D8F3F__INCLUDED_)
