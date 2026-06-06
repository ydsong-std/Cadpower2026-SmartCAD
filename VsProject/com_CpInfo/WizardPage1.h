// WizardPage1.h : header file
//

#include "resource.h"

#ifndef __WIZARDPAGE1_H__
#define __WIZARDPAGE1_H__

/////////////////////////////////////////////////////////////////////////////
// CWizardPage1 dialog

class CWizardPage1 : public CPropertyPage
{
	DECLARE_DYNAMIC(CWizardPage1)

// Construction
public:
	CWizardPage1();
	~CWizardPage1();

	enum { IDD = IDD_PROPPAGE1 };

// Dialog Data
	//{{AFX_DATA(CWizardPage1)
	CString	m_strDisplay1;
	CString	m_strDisplay2;
	CString	m_strDisplay3;
	CString	m_strDisplay4;

	int		m_nRadio1;
	//}}AFX_DATA

	BOOL m_bAllowRunnig;

// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CWizardPage1)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CWizardPage1)
	afx_msg void OnRadio1();
	afx_msg void OnRadio2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

#endif // __WIZARDPAGE1_H__
