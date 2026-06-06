#if !defined(AFX_COMBOCLASS2_H__54897290_4135_4DAA_B28B_8DD68C6FE20F__INCLUDED_)
#define AFX_COMBOCLASS2_H__54897290_4135_4DAA_B28B_8DD68C6FE20F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ComboClass2.h : header file
//

#define WM_COMBOCLASS2_SELCHANGE   WM_USER+402

/////////////////////////////////////////////////////////////////////////////
// CComboClass2 window

class CComboClass2 : public CComboBox
{
// Construction
public:
	CComboClass2();

// Attributes
public:
	CString m_strINIPath;

// Operations
public:
	void Init(TCHAR cTag); 

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CComboClass2)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CComboClass2();

	// Generated message map functions
protected:
	//{{AFX_MSG(CComboClass2)
	afx_msg void OnSelchange();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMBOCLASS2_H__54897290_4135_4DAA_B28B_8DD68C6FE20F__INCLUDED_)
