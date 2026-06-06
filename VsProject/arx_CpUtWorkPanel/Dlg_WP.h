#if !defined(AFX_DLG_WP1_H__2168C31D_3136_402C_819B_18F098FF8E50__INCLUDED_)
#define AFX_DLG_WP1_H__2168C31D_3136_402C_819B_18F098FF8E50__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Dlg_WP.h : header file
//
#include "MainFrm.h"
/////////////////////////////////////////////////////////////////////////////
// Dlg_WP dialog

class Dlg_WP : public CDialog
{
// Construction
public:

	bool Init_MainFrame();
	Dlg_WP(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(Dlg_WP)
	enum { IDD = IDD_WP };
	int		m_btest;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Dlg_WP)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
private:
	CMainFrame m_pMainFrm;
// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(Dlg_WP)
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLG_WP_H__2168C31D_3136_402C_819B_18F098FF8E50__INCLUDED_)
