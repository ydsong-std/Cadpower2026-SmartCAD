#if !defined(AFX_TEXTEDITDLG_H__F27D956B_D4F9_4FD2_81B5_8A16F5B5FEA1__INCLUDED_)
#define AFX_TEXTEDITDLG_H__F27D956B_D4F9_4FD2_81B5_8A16F5B5FEA1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TextEditDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// TextEditDlg dialog

class TextEditDlg : public CDialog
{
// Construction
public:
	TextEditDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(TextEditDlg)
	enum { IDD = IDD_DIALOG_TEXTEDIT };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(TextEditDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(TextEditDlg)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TEXTEDITDLG_H__F27D956B_D4F9_4FD2_81B5_8A16F5B5FEA1__INCLUDED_)
