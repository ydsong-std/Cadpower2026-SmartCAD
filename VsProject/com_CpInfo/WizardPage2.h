// WizardPage2.h : header file
//

#ifndef __WIZARDPAGE2_H__
#define __WIZARDPAGE2_H__



//#include "RegIO.h"
//#include "CpReg.h"
#include "AuthorizationCode.h"
#include "resource.h"
#include "afxwin.h"

/////////////////////////////////////////////////////////////////////////////
// CWizardPage2 dialog

class CWizardPage2 : public CPropertyPage
{
	DECLARE_DYNAMIC(CWizardPage2)

// Construction
public:
	CWizardPage2();
	~CWizardPage2();

	BOOL CallUserDlg();
	BOOL GetMacAddress(CString& strMacAddress);		//-- by iknow... 2007.4.30 --//
	BOOL GetHardDiskID(CString& strDiskID);
	BOOL GetRegData();
	BOOL PutRegData();

	enum { IDD = IDD_PROPPAGE2 };

// Dialog Data
	//{{AFX_DATA(CWizardPage2)
	CString	m_strSerial;
	CString	m_strAutho;
	CString	m_strApplication;
	CString	m_strApplication1;
	//}}AFX_DATA

	CAuthorizationCode *m_pAC;	
	CString m_strAcKey;		

	CString m_strAutoCADName;
	CString m_strAutoCADSN;
	//int m_nType;

private:

// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CWizardPage2)
	public:
	virtual BOOL OnSetActive();
	virtual BOOL OnWizardFinish();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CWizardPage2)
	afx_msg void OnChangeEditSerial();
	afx_msg void OnChangeEditAutho();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	virtual LRESULT OnWizardNext();
	int GetMethoType(void);
	CEdit m_ctlAC1;
	CEdit m_ctlAC2;
};

#endif // __WIZARDPAGE2_H__
