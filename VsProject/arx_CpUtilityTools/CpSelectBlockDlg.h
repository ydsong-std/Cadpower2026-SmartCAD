#if !defined(AFX_CPSELECTBLOCKDLG_H__960ECD63_AB53_482D_8A67_B40F1C9E0CD0__INCLUDED_)
#define AFX_CPSELECTBLOCKDLG_H__960ECD63_AB53_482D_8A67_B40F1C9E0CD0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpSelectBlockDlg.h : header file
//

#include "resource.h"
#include "CpBlockIconListCtrl.h"
/////////////////////////////////////////////////////////////////////////////
// CpSelectBlockDlg dialog

class CpSelectBlockDlg : public CDialog
{
// Construction
public:
	CpSelectBlockDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CpSelectBlockDlg)
	enum { IDD = IDD_CP_SELBLOCK };
	
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

	CString	GetBlockName(){ return m_strBlockName;};
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpSelectBlockDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CBlockIconListCtrl	m_blockList;
	CString				m_strBlockName;

	// Generated message map functions
	//{{AFX_MSG(CpSelectBlockDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDblclkCpBlocklist(NMHDR* pNMHDR, LRESULT* pResult);
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPSELECTBLOCKDLG_H__960ECD63_AB53_482D_8A67_B40F1C9E0CD0__INCLUDED_)
