#if !defined(AFX_DLG_INPUTBOX1_H__0DCE72C3_8AAC_419D_98ED_07900F329F16__INCLUDED_)
#define AFX_DLG_INPUTBOX1_H__0DCE72C3_8AAC_419D_98ED_07900F329F16__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Dlg_InputBox1.h : header file
//

#include "resource.h"


/////////////////////////////////////////////////////////////////////////////
// Dlg_InputBox1 dialog

class Dlg_InputBox1 : public CDialog
{
// Construction
public:
	Dlg_InputBox1(CWnd* pParent = NULL);   // standard constructor

	void Init();
	CString getName()					{ return m_strName; }
	void setName(LPCTSTR lpName)		{ m_strName = lpName; }
	void setTitle(LPCTSTR lpTitle)		{ m_strTitle = lpTitle; }
	void setStatic(LPCTSTR lpLabel)		{ m_strStatic = lpLabel; }

private:
	CString	m_strName;
	CString m_strStatic;
	CString m_strTitle;


// Dialog Data
	//{{AFX_DATA(Dlg_InputBox1)
	enum { IDD = IDD_DIALOG_INPUTBOX };
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Dlg_InputBox1)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(Dlg_InputBox1)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLG_INPUTBOX1_H__0DCE72C3_8AAC_419D_98ED_07900F329F16__INCLUDED_)
