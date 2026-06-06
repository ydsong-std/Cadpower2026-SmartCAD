#if !defined(AFX_COLUMNELEVDLG_H__534F52C5_2563_4C2D_9952_1D4FC97569F2__INCLUDED_)
#define AFX_COLUMNELEVDLG_H__534F52C5_2563_4C2D_9952_1D4FC97569F2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ColumnElevDlg.h : header file
//

#include "EditEx.h"

/////////////////////////////////////////////////////////////////////////////
// CColumnElevDlg dialog

class CColumnElevDlg : public CDialog
{
// Construction
public:
	CColumnElevDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CColumnElevDlg)
	enum { IDD = IDD_COLUMNELEV_DLG };
	CEditEx	m_ecRadius;
	CEditEx	m_ecAngleI;
	CEditEx	m_ecAngleB;
	CEditEx	m_ecAngleA;
	BOOL	m_bBorder;
	//}}AFX_DATA

	double m_dRadius;
	double m_dAngleI, m_dAngleA, m_dAngleB;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColumnElevDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CColumnElevDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnButtonHelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COLUMNELEVDLG_H__534F52C5_2563_4C2D_9952_1D4FC97569F2__INCLUDED_)
