#if !defined(AFX_DLG_LIU_H1__D0F41488_C0BD_4B46_B637_9F0A030AC51E__INCLUDED_)
#define AFX_DLG_LIU_H1__D0F41488_C0BD_4B46_B637_9F0A030AC51E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Dlg_LIU.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// Dlg_LIU dialog
#include "resource.h"

class Dlg_LIU : public CDialog
{
// Construction
public:
	Dlg_LIU(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(Dlg_LIU)
	enum { IDD = IDD_LIU };
	//}}AFX_DATA

//-- by iknow... 2004.10.08 --//
	CString m_High, m_Left, m_Low, m_NewHigh;
	CString	m_NewLeft, m_NewLow, m_NewRight, m_Right;
//	double	m_dHigh;
//	double	m_dLeft;
//	double	m_dLow;
//	double	m_dNewHigh;
//	double	m_dNewLeft;
//	double	m_dNewLow;
//	double	m_dNewRight;
//	double	m_dRight;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Dlg_LIU)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(Dlg_LIU)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnButtonPick();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLG_LIU_H__D0F41488_C0BD_4B46_B637_9F0A030AC51E__INCLUDED_)
