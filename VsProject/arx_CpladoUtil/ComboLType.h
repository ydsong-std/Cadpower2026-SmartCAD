/////////////////////////////////////////////////////////////////////////////
//
//	ComboLType.h - interface of class 'CComboLType'
//		- made by lado - 2004/06/02
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_COMBOLTYPE_H__8A204E1D_97B2_423B_B117_A4C4F48C0966__INCLUDED_)
#define AFX_COMBOLTYPE_H__8A204E1D_97B2_423B_B117_A4C4F48C0966__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ComboLType.h : header file
//

#define WM_COMBOLTYPE_SELCHANGE   WM_USER+405

/////////////////////////////////////////////////////////////////////////////
// CComboLType window

class CComboLType : public CComboBox
{
// Construction
public:
	CComboLType();
	virtual ~CComboLType();

// Attributes
public:
	CString GetLTypeName() { return m_strLTypeName; }

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CComboLType)
	//}}AFX_VIRTUAL

// Implementation
public:
	BOOL SetCurrentSelect(int nIndex);
	void Init(CString strCurLType = _T(""));	

	// Generated message map functions
protected:
	CString m_strLTypeName;

	//{{AFX_MSG(CComboLType)
	afx_msg void OnSelchange();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMBOLTYPE_H__8A204E1D_97B2_423B_B117_A4C4F48C0966__INCLUDED_)
