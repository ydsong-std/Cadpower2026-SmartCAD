#if !defined(AFX_WINDOWTYPEDLG_H__E7033664_A5A5_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_WINDOWTYPEDLG_H__E7033664_A5A5_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// WindowTypeDlg.h : header file
//

#include "Resource.h"

/////////////////////////////////////////////////////////////////////////////
// CWindowTypeDlg dialog

class CWindowTypeDlg : public CDialog
{
// Construction
public:
	CWindowTypeDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CWindowTypeDlg)
	enum { IDD = IDD_WINDOW_TYPE_DLG };
	CCBButton	m_WindowType9;
	CCBButton	m_WindowType8;
	CCBButton	m_WindowType7;
	CCBButton	m_WindowType6;
	CCBButton	m_WindowType5;
	CCBButton	m_WindowType4;
	CCBButton	m_WindowType3;
	CCBButton	m_WindowType2;
	CCBButton	m_WindowType10;
	CCBButton	m_WindowType1;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWindowTypeDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL InitWindowType();


	// Generated message map functions
	//{{AFX_MSG(CWindowTypeDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnWindowType1();
	afx_msg void OnWindowType2();
	afx_msg void OnWindowType3();
	afx_msg void OnWindowType4();
	afx_msg void OnWindowType5();
	afx_msg void OnWindowType6();
	afx_msg void OnWindowType7();
	afx_msg void OnWindowType8();
	afx_msg void OnWindowType9();
	afx_msg void OnWindowType10();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WINDOWTYPEDLG_H__E7033664_A5A5_11D2_8B60_0000C01271EC__INCLUDED_)
