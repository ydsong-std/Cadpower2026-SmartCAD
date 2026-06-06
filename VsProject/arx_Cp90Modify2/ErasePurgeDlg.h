#if !defined(AFX_ERASEPURGEDLG_H__1AF4FF22_AC5F_11D2_8B60_CC8C6DA2FDC8__INCLUDED_)
#define AFX_ERASEPURGEDLG_H__1AF4FF22_AC5F_11D2_8B60_CC8C6DA2FDC8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ErasePurgeDlg.h : header file
//


#include "Resource.h"

/////////////////////////////////////////////////////////////////////////////
// CErasePurgeDlg dialog

class CErasePurgeDlg : public CDialog
{
// Construction
public:
	CErasePurgeDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CErasePurgeDlg)
	enum { IDD = IDD_ERASE_PURGE_DLG };
	int		m_nOption;
	int		m_nSelect;
	BOOL	m_bTotalSelect;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CErasePurgeDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	rxSortedStrList	m_selItems;

protected:
	BOOL			InitList();

	// Generated message map functions
	//{{AFX_MSG(CErasePurgeDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnErasePurgeAll();
	virtual void OnOK();
	afx_msg void OnErasePurgeLayer();
	afx_msg void OnErasePurgeBlock();
	afx_msg void OnErasePurgeLinetype();
	afx_msg void OnErasePurgeTextstyle();
	afx_msg void OnErasePurgeColor();
	afx_msg void OnErasePurgeDimstyle();
	afx_msg void OnEraseOption();
	afx_msg void OnPurgeOption();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ERASEPURGEDLG_H__1AF4FF22_AC5F_11D2_8B60_CC8C6DA2FDC8__INCLUDED_)
