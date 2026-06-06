#if !defined(AFX_WOTDLG_H__E544BED6_C861_4CDF_8F6D_CFE68EB33DAE__INCLUDED_)
#define AFX_WOTDLG_H__E544BED6_C861_4CDF_8F6D_CFE68EB33DAE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WotDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CWotDlg dialog

class CWotDlg : public CDialog
{
// Construction
public:
	CWotDlg(CWnd* pParent = NULL);   // standard constructor

	void LoadProfile();
	void SaveProfile();
	void UpdateStatus();

// Dialog Data
	//{{AFX_DATA(CWotDlg)
	enum { IDD = IDD_WALL_WOT_DLG };
	BOOL	m_chkThreshold;
	BOOL	m_chkWallDist;
	double	m_walldist;
	double	m_width;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWotDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CWotDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnThresholdCheck();
	afx_msg void OnWalldistCheck();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WOTDLG_H__E544BED6_C861_4CDF_8F6D_CFE68EB33DAE__INCLUDED_)
