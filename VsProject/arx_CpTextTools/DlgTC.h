#pragma once

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgTC.h : header file
//

#include "resource.h"

#define	MAX_RECENT_TEXT_NUM		20


/////////////////////////////////////////////////////////////////////////////
// DlgTC dialog

class DlgTC : public CDialog
{
// Construction
public:
	DlgTC(CWnd* pParent = NULL);   // standard constructor
	void SetSSname(ads_name& ssname);
	void UpdateProfile(BOOL bGet);


	BOOL ShowTargetText();
	void ChangeProc();
	BOOL ChangeTextEntity();

// Dialog Data
	//{{AFX_DATA(DlgTC)
	enum { IDD = IDD_DIALOG_TC };
	//}}AFX_DATA

	CString m_strText;
	CComboBox m_comboText;

	ads_name m_ssname;
	ads_name m_ename, m_enamel;
	long m_lTotal;
	long m_lTarget;

	CStringArray m_strArray;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgTC)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgTC)
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedButtonSel();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.
