#if !defined(AFX_DLG_MIDTAB_H__174EE405_487D_4C61_960B_E896DE42C6ED__INCLUDED_)
#define AFX_DLG_MIDTAB_H__174EE405_487D_4C61_960B_E896DE42C6ED__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Dlg_MidTab.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// Dlg_MidTab dialog

class Dlg_MidTab : public CDialog
{
// Construction
public:
	Dlg_MidTab(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(Dlg_MidTab)
	enum { IDD = IDD_DIALOGBAR_UI1 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Dlg_MidTab)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(Dlg_MidTab)
	afx_msg void OnSelchangeTab1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangingTab1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLG_MIDTAB_H__174EE405_487D_4C61_960B_E896DE42C6ED__INCLUDED_)
