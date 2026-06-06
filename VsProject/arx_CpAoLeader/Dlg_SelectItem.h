#if !defined(AFX_DLG_SELECTITEM_H__51506B76_6301_410B_8EBE_70A59D86EE4E__INCLUDED_)
#define AFX_DLG_SELECTITEM_H__51506B76_6301_410B_8EBE_70A59D86EE4E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Dlg_SelectItem.h : header file
//

#include "stdafx.h"
//#include "SymbolTableCombo.h"
#include "resource.h"


/////////////////////////////////////////////////////////////////////////////
// Dlg_SelectItem dialog

class Dlg_SelectItem : public CDialog
{
// Construction
public:
	Dlg_SelectItem(CWnd* pParent = NULL);   // standard constructor

	CString getName()					{ return m_strName; }
	void Init();
	void setName(CStringArray& Items, LPCTSTR Item);
	void setTitle(LPCTSTR lpTitle)		{ m_strTitle = lpTitle; }
	void setStatic(LPCTSTR lpLabel)		{ m_strStatic = lpLabel; }

	CString	m_strName;
	CString m_strStatic;
	CString m_strTitle;
	CStringArray m_ItemArray;

// Dialog Data
	//{{AFX_DATA(Dlg_SelectItem)
	enum { IDD = IDD_DIALOG_SELECTITEM };
	//}}AFX_DATA
	SymbolTableCombo	m_ItemCombo;
//	CComboBox			m_ItemCombo;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Dlg_SelectItem)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(Dlg_SelectItem)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLG_SELECTITEM_H__51506B76_6301_410B_8EBE_70A59D86EE4E__INCLUDED_)
