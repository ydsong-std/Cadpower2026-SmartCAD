#if !defined(AFX_DIRECTRENAMEDLG_H__C4436CD2_8C06_4462_B9EB_E5AD8256283C__INCLUDED_)
#define AFX_DIRECTRENAMEDLG_H__C4436CD2_8C06_4462_B9EB_E5AD8256283C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DirectRenameDlg.h : header file
//
#include "resource.h"
/////////////////////////////////////////////////////////////////////////////
// DirectRenameDlg dialog

class DirectRenameDlg : public CDialog
{
// Construction
public:
	DirectRenameDlg(CWnd* pParent = NULL);   // standard constructor
	
	void	SetNames(CString strName){ m_strNames = strName;};
	void	GetLineStr(CStringArray& strArr);
	void	SetReportMode(){ m_nMode = 1;};
// Dialog Data
	//{{AFX_DATA(DirectRenameDlg)
	enum { IDD = IDD_DIALOG1 };
	CEdit	m_editNames;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DirectRenameDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	int				m_nMode;

	CString			m_strNames;
	CStringArray	m_strArr;
	

	// Generated message map functions
	//{{AFX_MSG(DirectRenameDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIRECTRENAMEDLG_H__C4436CD2_8C06_4462_B9EB_E5AD8256283C__INCLUDED_)
