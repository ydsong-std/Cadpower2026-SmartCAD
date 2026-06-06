#if !defined(AFX_CPCONFIGDLG_H__F2CB44B2_6593_4F61_9060_A74B659147DA__INCLUDED_)
#define AFX_CPCONFIGDLG_H__F2CB44B2_6593_4F61_9060_A74B659147DA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpConfigDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CpConfigDlg dialog

class CpConfigDlg : public CDialog
{
// Construction
public:
	BOOL PutToMeta();
	BOOL GetFromMeta();
	CpConfigDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CpConfigDlg)
	enum { IDD = IDD_CONFIG_DLG };
	CString	m_strLogFile;
	CString	m_strMarkFile;
	CString	m_strFinalLog;
	double	m_dTolerance;
	double	m_dSelTol;
	BOOL	m_bUnits;
	BOOL	m_bDimVar;
	int		m_nMSCount;
	int		m_nPSCount;
	int		m_nElimLevel;
	CString	m_strDLayer;
	double	m_dDIntRad;
	double	m_dDExtRad;
	double	m_dDTextSize;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpConfigDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CpConfigDlg)
	afx_msg void OnSaveButton();
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPCONFIGDLG_H__F2CB44B2_6593_4F61_9060_A74B659147DA__INCLUDED_)
