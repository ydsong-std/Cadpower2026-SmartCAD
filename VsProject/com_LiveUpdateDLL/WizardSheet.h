// WizardSheet.h : header file
//
// This class defines custom modal property sheet 
// CWizardSheet.
 
#ifndef __WIZARDSHEET_H__
#define __WIZARDSHEET_H__

#include "WizardPage1.h"

/////////////////////////////////////////////////////////////////////////////
// CWizardSheet

class CWizardSheet : public CPropertySheetEx
{
	DECLARE_DYNAMIC(CWizardSheet)

// Construction
public:
	CWizardSheet(CWnd* pWndParent = NULL);
	CWizardSheet(UINT nIDCaption, CWnd* pParentWnd = NULL,
				UINT iSelectPage = 0, HBITMAP hbmWatermark = NULL,
				HPALETTE hpalWatermark = NULL, HBITMAP hbmHeader = NULL);
	CWizardSheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL,
				UINT iSelectPage = 0, HBITMAP hbmWatermark = NULL,
				HPALETTE hpalWatermark = NULL, HBITMAP hbmHeader = NULL);

// Attributes
public:
	CWizardPage1 m_Page1;
	CWizardPage2 m_Page2;
	CWizardPage3 m_Page3;
//	CWizardPage4 m_Page4;

	ULONG	m_ulDownMax;	// 다운 받을 용량..
	UINT	m_nCurrent;		// 현재분
	UINT	m_nAccum;		// 누적분...

	CString m_strURL;
	CString m_strPatch;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWizardSheet)
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetDialog(LPCTSTR lpszURL, LPCTSTR lpszPatch);
	UINT ThreadFunc(LPVOID pParam);

	virtual ~CWizardSheet();

// Generated message map functions
protected:
	HICON m_hIcon;

	//{{AFX_MSG(CWizardSheet)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

#endif	// __WIZARDSHEET_H__
