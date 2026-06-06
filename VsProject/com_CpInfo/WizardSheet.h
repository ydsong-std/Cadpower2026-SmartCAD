// WizardSheet.h : header file
//
// This class defines custom modal property sheet 
// CWizardSheet.
 
#ifndef __WIZARDSHEET_H__
#define __WIZARDSHEET_H__

#include "WizardPage1.h"
#include "WizardPage2.h"
#include "WizardPage10.h"

/////////////////////////////////////////////////////////////////////////////
// CWizardSheet

class CWizardSheet : public CPropertySheet
{
	DECLARE_DYNAMIC(CWizardSheet)

// Construction
public:
	//CWizardSheet(CWnd* pWndParent = NULL);
	CWizardSheet(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CWizardSheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

	CWizardSheet(UINT nIDCaption, CWnd* pParentWnd = NULL,
				UINT iSelectPage = 0, HBITMAP hbmWatermark = NULL,
				HPALETTE hpalWatermark = NULL, HBITMAP hbmHeader = NULL);
	CWizardSheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL,
				UINT iSelectPage = 0, HBITMAP hbmWatermark = NULL,
				HPALETTE hpalWatermark = NULL, HBITMAP hbmHeader = NULL);


	//int	DoModeless();
	//BOOL ContinueModal();



// Attributes
public:
	CWizardPage1 m_Page1;
	CWizardPage2 m_Page2;
	CWizardPage10 m_Page10;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWizardSheet)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CWizardSheet();

// Generated message map functions
protected:
	//{{AFX_MSG(CWizardSheet)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	void Init(void);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

#endif	// __WIZARDSHEET_H__
