#pragma once

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgCT.h : header file
//

#include "resource.h"

#define	MAX_RECENT_TEXT_NUM		20


/////////////////////////////////////////////////////////////////////////////
// DlgCT dialog

class DlgCT : public CDialog
{
// Construction
public:
	DlgCT(CWnd* pParent = NULL);   // standard constructor
	void SetSSname(ads_name& ssname);
	void UpdateProfile(BOOL bGet);

	void ChangeTextEntity();

// Dialog Data
	//{{AFX_DATA(DlgCT)
	enum { IDD = IDD_DIALOG_CT };
	//}}AFX_DATA

	ads_name m_ssname;

	CString m_strTextOld, m_strTextNew;
	CComboBox m_comboTextOld, m_comboTextNew;
	CStringArray m_strArrayOld, m_strArrayNew;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgCT)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgCT)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.
