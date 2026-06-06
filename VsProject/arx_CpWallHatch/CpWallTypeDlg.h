#if !defined(AFX_CpWallTypeDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
#define AFX_CpWallTypeDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpWallTypeDlg.h : header file
//

#include "resource.h"

/////////////////////////////////////////////////////////////////////////////
// CpWallTypeDlg dialog

class CpWallTypeDlg : public CDialog
{
// Construction
public:
	CpWallTypeDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CpWallTypeDlg();
	

	CString		m_strWallType;

// Dialog Data
	//{{AFX_DATA(CpWallTypeDlg)
	enum { IDD = IDD_WHD_WTYPE_DLG };
	
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpWallTypeDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

	

// Implementation
protected:	
	
	// Generated message map functions
	//{{AFX_MSG(CpWallTypeDlg)
	virtual BOOL OnInitDialog();	
	virtual void OnOK();		
	
	//}}AFX_MSG
	
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CpWallTypeDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
