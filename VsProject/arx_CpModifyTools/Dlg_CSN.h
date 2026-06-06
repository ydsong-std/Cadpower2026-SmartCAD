#if !defined(AFX_DLG_CSN_H__24296E60_C4BE_41E2_B9A6_1C605FA728ED__INCLUDED_)
#define AFX_DLG_CSN_H__24296E60_C4BE_41E2_B9A6_1C605FA728ED__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Dlg_CSN.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// Dlg_CSN dialog
#include "resource.h"
#include "ListCtrlEx.h"
#include "maEraseList.h"


class Dlg_CSN : public CDialog
{
// Construction
public:
	maEraseList m_pList;	// added by iknow
	POSITION m_selectPos;
	POSITION GetSelectPos();
	void InitMatListHeader();
	void InitMatList();


	Dlg_CSN(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(Dlg_CSN)
	enum { IDD = IDD_CSN };
	CListCtrlEx	m_ctrlEraseList;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Dlg_CSN)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(Dlg_CSN)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLG_CSN_H__24296E60_C4BE_41E2_B9A6_1C605FA728ED__INCLUDED_)
