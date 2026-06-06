#pragma once


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include "Resource.h"

/////////////////////////////////////////////////////////////////////////////
// CMsgDialog dialog

class CMsgDialog : public CDialog
{
// Construction
public:
	CMsgDialog(CWnd* pParent = NULL);   // standard constructor

	static BOOL StartDlg();
	static BOOL EndDlg();
	static CMsgDialog* GetPtr()	{ return m_pDlg; }

// Dialog Data
	//{{AFX_DATA(CMsgDialog)
	enum { IDD = IDD_DIALOG_MSG };
	//}}AFX_DATA

private:
	static CMsgDialog* m_pDlg;
	static HHOOK m_hHook;
	static BOOL m_bMouseWithIn;
	static HWND m_hWindow;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMsgDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMsgDialog)
	afx_msg inline LRESULT onAcadKeepFocus(UINT_PTR, LONG_PTR) { return TRUE; } 	//-- by iknow... 2007.5.3 --//	x64 Migration
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
};

