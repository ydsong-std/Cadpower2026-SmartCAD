#if !defined(AFX_COLUMNELEV2DLG_H__83B775D7_AA22_48BC_B808_BE26CD64A82A__INCLUDED_)
#define AFX_COLUMNELEV2DLG_H__83B775D7_AA22_48BC_B808_BE26CD64A82A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ColumnElev2Dlg.h : header file
//

#include "EditEx.h"

/////////////////////////////////////////////////////////////////////////////
// CColumnElev2Dlg dialog

class CColumnElev2Dlg : public CDialog
{
// Construction
public:
	CColumnElev2Dlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CColumnElev2Dlg)
	enum { IDD = IDD_COLUMNELEV2_DLG };
	CEditEx	m_ecInitValue;
	CEditEx	m_ecIncValue;
	int		m_nType;
	BOOL	m_bBorder;
	//}}AFX_DATA

	double m_dInitValue, m_dIncValue;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColumnElev2Dlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HBITMAP m_hBmpTypeA, m_hBmpTypeB, m_hBmpTypeC;

	// Generated message map functions
	//{{AFX_MSG(CColumnElev2Dlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnButtonHelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COLUMNELEV2DLG_H__83B775D7_AA22_48BC_B808_BE26CD64A82A__INCLUDED_)
