#if !defined(AFX_INPUTNAMEDLG_H__5DF4953E_EF83_4769_8A84_430778867213__INCLUDED_)
#define AFX_INPUTNAMEDLG_H__5DF4953E_EF83_4769_8A84_430778867213__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// InputNameDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CInputNameDlg dialog

class CInputNameDlg : public CDialog
{
// Construction
public:
	CInputNameDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CInputNameDlg)
	enum { IDD = IDD_INPUT_DLG };
	CString	m_strName;
	CString	m_strTitle;
	//}}AFX_DATA

	void		SetMode(int nMode){ m_nMode = nMode;};
	CString		GetName(){ return m_strName;};
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInputNameDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	int		m_nMode;
	// Generated message map functions
	//{{AFX_MSG(CInputNameDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INPUTNAMEDLG_H__5DF4953E_EF83_4769_8A84_430778867213__INCLUDED_)
