#if !defined(AFX_SNAPUCSDLG_H__E69A61E2_5266_4152_ADFF_9BE10ADCF1D3__INCLUDED_)
#define AFX_SNAPUCSDLG_H__E69A61E2_5266_4152_ADFF_9BE10ADCF1D3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SnapUCSDlg.h : header file
//

#include "SXButton.h"

/////////////////////////////////////////////////////////////////////////////
// CSnapUCSDlg dialog

class CSnapUCSDlg : public CDialog
{
// Construction
public:
	CSnapUCSDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSnapUCSDlg)
	enum { IDD = IDD_SNAPUCS_DLG };
	CSXButton	m_bcTwoPt;
	CSXButton	m_bcReset;
	CSXButton	m_bcEntity;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSnapUCSDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSnapUCSDlg)
	virtual BOOL OnInitDialog();
//	virtual void OnOK();
	afx_msg void OnButton0();
	afx_msg void OnButton1();
	afx_msg void OnButton2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SNAPUCSDLG_H__E69A61E2_5266_4152_ADFF_9BE10ADCF1D3__INCLUDED_)
