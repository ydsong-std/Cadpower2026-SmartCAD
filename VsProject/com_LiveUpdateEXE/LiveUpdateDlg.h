// LiveUpdateDlg.h : header file
//

#if !defined(AFX_LIVEUPDATEDLG_H__AF70EEE3_9F7A_48A4_B601_5DEFF5D2C75F__INCLUDED_)
#define AFX_LIVEUPDATEDLG_H__AF70EEE3_9F7A_48A4_B601_5DEFF5D2C75F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CLiveUpdateDlg dialog

class CLiveUpdateDlg : public CDialog
{
// Construction
public:
	CLiveUpdateDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CLiveUpdateDlg)
	enum { IDD = IDD_LIVEUPDATE_DIALOG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLiveUpdateDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CLiveUpdateDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LIVEUPDATEDLG_H__AF70EEE3_9F7A_48A4_B601_5DEFF5D2C75F__INCLUDED_)
