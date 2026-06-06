#if !defined(AFX_OPTCLOSEDLG_H__F320F0DE_957F_4FA6_BC7A_A1E58F5378D7__INCLUDED_)
#define AFX_OPTCLOSEDLG_H__F320F0DE_957F_4FA6_BC7A_A1E58F5378D7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// OptCloseDlg.h : header file
//		- by lado - 2004/05/06
//

/////////////////////////////////////////////////////////////////////////////
// COptCloseDlg dialog

class COptCloseDlg : public CDialog
{
// Construction
public:
	COptCloseDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(COptCloseDlg)
	enum { IDD = IDD_CLOSE_OPTION_DLG };
	BOOL	m_bOptQuit;
	int		m_nOptSave;
	BOOL	m_bOptExcCur;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(COptCloseDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(COptCloseDlg)
	afx_msg void OnCheckOptExceptCurdwg();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_OPTCLOSEDLG_H__F320F0DE_957F_4FA6_BC7A_A1E58F5378D7__INCLUDED_)
