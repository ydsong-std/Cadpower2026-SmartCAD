#if !defined(AFX_BUBBLEDLG_H__66C7A8E2_CD7E_11D2_BD6D_004845807D0F__INCLUDED_)
#define AFX_BUBBLEDLG_H__66C7A8E2_CD7E_11D2_BD6D_004845807D0F__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// BubbleDlg.h : header file
//#include "cbbutton.h"
#include "resource.h"


/////////////////////////////////////////////////////////////////////////////
// CBubbleDlg dialog

class CBubbleDlg : public CDialog
{
// Construction
public:
	void LoadProfile();
	void SaveProfile();
	CBubbleDlg(CWnd* pParent = NULL);   // standard constructor
	void Init_Style();

	//CCBButton m_preview;
	CString m_textstyle;
// Dialog Data
	//{{AFX_DATA(CBubbleDlg)
	enum { IDD = IDD_BUBBLE_DLG };
	CComboBox	m_txtcombo;
	double	m_symdia;
	double	m_symlen;
	double	m_symtxtheight;
	BOOL	m_poschk;
	double	m_pos;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBubbleDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CBubbleDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BUBBLEDLG_H__66C7A8E2_CD7E_11D2_BD6D_004845807D0F__INCLUDED_)
