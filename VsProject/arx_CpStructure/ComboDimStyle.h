/////////////////////////////////////////////////////////////////////////////
//
//	ComboDimStyle.h - interface of class 'CComboDimStyle'
//		- made by lado - 2002/10/07
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_COMBODIMSTYLE_H__5CE56C6F_C156_4438_9498_8301BCF067BE__INCLUDED_)
#define AFX_COMBODIMSTYLE_H__5CE56C6F_C156_4438_9498_8301BCF067BE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ComboDimStyle.h : header file
//

#define WM_COMBODIMSTYLE_SELCHANGE   WM_USER+410

/////////////////////////////////////////////////////////////////////////////
// CComboDimStyle window

class CComboDimStyle : public CComboBox
{
// Construction
public:
	CComboDimStyle();

// Attributes
public:
	CString GetStyleName() { return m_strStyleName; }

// Operations
public:
	void Init(AcDbObjectId styleId = AcDbObjectId::kNull);
	BOOL SetCurrentSelect(AcDbObjectId styleId);
	BOOL SetCurrentSelect(int nIndex);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CComboDimStyle)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CComboDimStyle();

	// Generated message map functions
protected:
	CString m_strStyleName;

	//{{AFX_MSG(CComboDimStyle)
	afx_msg void OnSelchange();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMBODIMSTYLE_H__5CE56C6F_C156_4438_9498_8301BCF067BE__INCLUDED_)
