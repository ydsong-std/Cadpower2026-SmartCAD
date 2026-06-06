#if !defined(AFX_DLG_BCH_H__D1FDC1C2_18A0_11D5_ADBA_00A024288064__INCLUDED_)
#define AFX_DLG_BCH_H__D1FDC1C2_18A0_11D5_ADBA_00A024288064__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Dlg_BCH.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// Dlg_BCH dialog
#include "ListCtrlEx.h"
#include "resource.h"
class Dlg_BCH : public CDialog
{
// Construction
public:
	void SetBlockNamePtr(CStringArray *psaName);
	bool IsInsertBlock(const CString &blockName);
	CStringArray *m_psaBlock;
	void InitMatListHeader();
	void InitMatList();

	Dlg_BCH(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(Dlg_BCH)
	enum { IDD = IDD_BCH };
	CListCtrlEx	m_ctrlBlockList;
	int		m_nSelOpt;
	CString	m_stNew;
	CString	m_stOld;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Dlg_BCH)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(Dlg_BCH)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnItemchangedChyList(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLG_BCH_H__D1FDC1C2_18A0_11D5_ADBA_00A024288064__INCLUDED_)
