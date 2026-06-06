/////////////////////////////////////////////////////////////////////////////
//
//	ComboStyle.h - interface of class 'CComboStyle'
//		- made by lado - 2002/10/07
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_COMBOSTYLE_H__C32CFA37_3E37_4511_96DE_98927C6496AA__INCLUDED_)
#define AFX_COMBOSTYLE_H__C32CFA37_3E37_4511_96DE_98927C6496AA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ComboStyle.h : header file
//

#define WM_COMBOSTYLE_SELCHANGE   WM_USER+401

/////////////////////////////////////////////////////////////////////////////
// CComboStyle window

class CComboStyle : public CComboBox
{
// Construction
public:
	CComboStyle();

// Attributes
public:
	CString GetStyleName() { return m_strStyleName; }
	double GetHeight() { return m_dHeight; }

// Operations
public:
	void Init(AcDbObjectId styleId = AcDbObjectId::kNull);
	BOOL SetCurrentSelect(AcDbObjectId styleId);
	BOOL SetCurrentSelect(int nIndex);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CComboStyle)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CComboStyle();

	// Generated message map functions
protected:
	CString m_strStyleName;
	double m_dHeight;

	//{{AFX_MSG(CComboStyle)
	afx_msg void OnSelchange();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMBOSTYLE_H__C32CFA37_3E37_4511_96DE_98927C6496AA__INCLUDED_)
