#if !defined(AFX_CpAreaCutDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
#define AFX_CpAreaCutDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpAreaCutDlg.h : header file
//

#include "resource.h"
/////////////////////////////////////////////////////////////////////////////
// CpAreaCutDlg dialog

class CpAreaCutDlg : public CDialog
{
// Construction
public:
	CpAreaCutDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CpAreaCutDlg();

	int				m_nType;
	int				m_nSide;
	int				m_nAction;

// Dialog Data
	//{{AFX_DATA(CpAreaCutDlg)
	enum { IDD = IDD_ACT_DLG };
	
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpAreaCutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:	

	CSlideButton	m_btnType1;
	CSlideButton	m_btnType2;
	CSlideButton	m_btnType3;

	CString			m_strRegPath;

	void			RegRead();
	void			RegWrite();
	
	BOOL			InitImage();		
	

	// Generated message map functions
	//{{AFX_MSG(CpAreaCutDlg)
	virtual BOOL OnInitDialog();	
	virtual void OnOK();	
	afx_msg void OnChangeType(UINT nID);
	afx_msg void OnChangeSide(UINT nID);
	afx_msg void OnChangeAction(UINT nID);
	//}}AFX_MSG
	
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CpAreaCutDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
