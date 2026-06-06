#if !defined(AFX_STDTREE_H__3DB13972_E128_4108_BB8E_D203D6C352E7__INCLUDED_)
#define AFX_STDTREE_H__3DB13972_E128_4108_BB8E_D203D6C352E7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// StdTree.h : header file
//
#include "stdData.h"
/////////////////////////////////////////////////////////////////////////////
// CStdTree window

class CStdTree : public CTreeCtrl
{
	// Construction
public:

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
	bool PopChar2(char str[], char ret[]);
	CStdTree();

	// Attributes
public:
	stdList	m_list;
	// Operations
public:

	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStdTree)
	//}}AFX_VIRTUAL

	// Implementation
public:
	HTREEITEM Inset_Item(HTREEITEM hParent, stdData &data, int nth=1);
	bool IsContain(HTREEITEM hItem, LPCTSTR lpctName);
	bool IsContain(HTREEITEM hItem, LPCTSTR lpctName, HTREEITEM &hCurItem);
	void UpdateTree();
	void Load(LPCTSTR lpctDPNE);
	virtual ~CStdTree();

	// Generated message map functions
protected:
	//{{AFX_MSG(CStdTree)
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDTREE_H__3DB13972_E128_4108_BB8E_D203D6C352E7__INCLUDED_)
