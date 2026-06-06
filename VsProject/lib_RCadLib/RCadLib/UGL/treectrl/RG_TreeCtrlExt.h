#if !defined(__RG_TREECTRL_H__)
#define __RG_TREECTRL_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// NsTreeCtrlExt.h : header file

/////////////////////////////////////////////////////////////////////////////
// NsTreeCtrlExt window

class  RgTreeCtrlExt : public CTreeCtrl
{
// Construction
public:
	RgTreeCtrlExt();

// Attributes
public:

// Operations
public:
	HTREEITEM	makeTree(LPCTSTR pszPost, LPCTSTR pszText, int image, int selimage, BOOL child=false);
	HTREEITEM	makeTree(TV_INSERTSTRUCT &tvInsert, LPCTSTR pszPost, LPCTSTR pszText, int image, int selimage, BOOL child=false);
	HTREEITEM	GetIndexItem(LPCTSTR pszPost, int ilen=-1);
	int			GetPath(HTREEITEM hitem, CString &sPath, TCHAR split=_T('\\'));
	CString		GetPath(LPCTSTR pszPost);
	CString		GetName(LPCTSTR pszPost);
	void		GetPosition(HTREEITEM hitem, CString &sPost);
	int			GetChildItemCount(HTREEITEM hitem);
	HTREEITEM	GetChildItemFrom(HTREEITEM hitem, LPCTSTR sName);
	HTREEITEM	GetFirstBrother(HTREEITEM hitem);
	int			GetBrotherIndex(HTREEITEM hitem);
	HTREEITEM	GetBrotherItem(HTREEITEM hitem, int index);
	HTREEITEM	GetRootBrother(HTREEITEM hitem);
	HTREEITEM	GetItemFromPath(CString sPath);
	CString		GetItemIndexFromPath(CString sPath);

	HTREEITEM	SelectParentItem(HTREEITEM hitem);
	HTREEITEM	SelectIndexItem(LPCTSTR pszPost);
	HTREEITEM	SelectPathItem(CString sPath, BOOL bExpand=true, BOOL bSelect=true);
	void		EnsureVisibleChildItem(HTREEITEM hitem);
	void		MakeChildrenState(HTREEITEM hitem);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(RgTreeCtrlExt)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~RgTreeCtrlExt();

	// Generated message map functions
protected:
	//{{AFX_MSG(RgTreeCtrlExt)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TREECTRLEXT_H__ACF181C3_55E4_11D4_8EFA_BB75A9738D70__INCLUDED_)
