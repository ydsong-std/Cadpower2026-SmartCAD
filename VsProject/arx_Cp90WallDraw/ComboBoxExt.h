#if !defined(AFX_COMBOBOXEXT_H__A3D45182_51EF_11D2_865F_0000C061C6E2__INCLUDED_)
#define AFX_COMBOBOXEXT_H__A3D45182_51EF_11D2_865F_0000C061C6E2__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ComboBoxExt.h : header file
//

#include "ComboEdit.h"
/////////////////////////////////////////////////////////////////////////////
// CComboBoxEx window

class CComboBoxExt : public CComboBox
{
// Construction
public:
	CComboBoxExt();

// Attributes
public:
	CComboEdit	m_xEdit;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CComboBoxExt)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CComboBoxExt();

	BOOL m_bAutoComplete;

	// Generated message map functions
protected:
	//{{AFX_MSG(CComboBoxExt)
	afx_msg void OnEditupdate();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMBOBOXEXT_H__A3D45182_51EF_11D2_865F_0000C061C6E2__INCLUDED_)
