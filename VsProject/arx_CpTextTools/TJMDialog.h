#if !defined(AFX_TJMDIALOG_H__91996429_DF89_4259_AC68_77F112163948__INCLUDED_)
#define AFX_TJMDIALOG_H__91996429_DF89_4259_AC68_77F112163948__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TJMDialog.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// TJMDialog dialog

class TJMDialog : public CDialog
{
// Construction
public:
	TJMDialog(CWnd* pParent = NULL);   // standard constructor
//	int getFunc()	{ return m_nFunc; }
	int getAlign()	{ return m_nAlign; }

// Dialog Data
	//{{AFX_DATA(TJMDialog)
	enum { IDD = IDD_DIALOG_TJM };
	int		m_nAlign;
	//}}AFX_DATA
//	int		m_nFunc;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(TJMDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(TJMDialog)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TJMDIALOG_H__91996429_DF89_4259_AC68_77F112163948__INCLUDED_)
