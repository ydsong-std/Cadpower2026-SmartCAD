#if !defined(AFX_APACADCOLORDLG_H__B5635E72_8EBA_4593_94C9_F43494AEF042__INCLUDED_)
#define AFX_APACADCOLORDLG_H__B5635E72_8EBA_4593_94C9_F43494AEF042__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ApAcadColorDlg.h : header file
//

#include "resource.h"
//#include "ApTabCtrl.h"	//-- by iknow... 2006.6.9 --// Common의 TabCtrlSS.h 로 통합..
#include "ApColorDialogDlg.h"
#include "SelectColorDlg.h"

/////////////////////////////////////////////////////////////////////////////
// ApAcadColorDlg dialog

class ApAcadColorDlg : public CDialog
{
// Construction
public:
	ApAcadColorDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(ApAcadColorDlg)
	enum { IDD = IDD_AP_COLORDLG };
	//}}AFX_DATA

	COLORREF SetColor(COLORREF color){ m_color = color;};
	COLORREF GetColor(){ return m_color;};
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(ApAcadColorDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

	

// Implementation
protected:
	CTabCtrlSSL			m_tabCtrl;
	CGTColorDialogDlg	m_trueColorPage;
	CSelectColorDlg		m_indexColorPage;
	
	COLORREF			m_color;
	// Generated message map functions
	//{{AFX_MSG(ApAcadColorDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_APACADCOLORDLG_H__B5635E72_8EBA_4593_94C9_F43494AEF042__INCLUDED_)
