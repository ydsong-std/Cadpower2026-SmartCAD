#if !defined(AFX_COMBOCLASS1_H__CBB71783_CE5F_46CB_B696_B373296FF941__INCLUDED_)
#define AFX_COMBOCLASS1_H__CBB71783_CE5F_46CB_B696_B373296FF941__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ComboClass1.h : header file
//

#define WM_COMBOCLASS1_SELCHANGE   WM_USER+401

/////////////////////////////////////////////////////////////////////////////
// CComboClass1 window

class CComboClass1 : public CComboBox
{
// Construction
public:
	CComboClass1();

// Attributes
public:
	CString m_strINIPath;

// Operations
public:
	void Init();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CComboClass1)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CComboClass1();

	// Generated message map functions
protected:
	//{{AFX_MSG(CComboClass1)
	afx_msg void OnSelchange();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMBOCLASS1_H__CBB71783_CE5F_46CB_B696_B373296FF941__INCLUDED_)
