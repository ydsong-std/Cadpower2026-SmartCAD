/////////////////////////////////////////////////////////////////////////////
//
//	DataTreeCtrl.cpp - implementation of class 'CDataTreeCtrl'
//		- made by lado - 2003/04/30
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_DATATREECTRL_H__CAAE3EB6_0732_4ABC_977F_74D7CFAF1935__INCLUDED_)
#define AFX_DATATREECTRL_H__CAAE3EB6_0732_4ABC_977F_74D7CFAF1935__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DataTreeCtrl.h : header file
//

#define	WM_DATATREE_SELCHANGE	WM_USER+801

/////////////////////////////////////////////////////////////////////////////
// CDataTreeCtrl window

class CDataTreeCtrl : public CTreeCtrl
{
// Construction
public:
	CDataTreeCtrl();

// Attributes
public:
	enum CheckState {
		NOSTATE = 0
		, UNCHECKED
		, CHECKED
		, CHILD_CHECKED 
	//	, SELF_AND_CHILD_CHECKED
	};
	enum CheckType {
		UNCHECK = 0
		, CHECK
		, TOGGLE
		, REFRESH
	};

// Operations
public:
	BOOL Init(LPCTSTR lpszFile);
	BOOL Update(LPCTSTR lpszFile);

	void InitImageList();
	void TermImageList();
	void InitCatagory();
	void DeleteAllData();
	BOOL GetData(LPCTSTR lpszFile);
	BOOL GetBlockData(AcDbDatabase* pDatabase);
	BOOL GetDimStyleData(AcDbDatabase* pDatabase);
	BOOL GetLayerData(AcDbDatabase* pDatabase);
	BOOL GetLayoutData(AcDbDatabase* pDatabase);
	BOOL GetLinetypeData(AcDbDatabase* pDatabase);
	BOOL GetTextStyleData(AcDbDatabase* pDatabase);
	BOOL GetXrefData(AcDbDatabase* pDatabase);

	HTREEITEM GetHTREEITEM(LPCTSTR lpszText);
	BOOL GetDataIdArray(AcDbObjectIdArray& idArr);
	BOOL GetDataIdArray(LPCTSTR lpszCategory, AcDbObjectIdArray& idArr);
	BOOL CopyData(AcDbDatabase* pTargetDB);
	BOOL DealDuplicate(AcDbObjectIdArray& idArr, const AcDbObjectId& idTable);
	BOOL DealXref(AcDbObjectIdArray& idArr, const AcDbObjectId& idTable);
	HICON GetDataIcon(HTREEITEM hItem);

	AcDbDatabase* GetDB() { return m_pDatabase; }

	CheckState GetCheck(HTREEITEM hItem);
	BOOL SetCheck(HTREEITEM hItem, CheckType nCheck);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDataTreeCtrl)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CDataTreeCtrl();

	// Generated message map functions
protected:
	CImageList m_ilNormal, m_ilState;
	AcDbDatabase* m_pDatabase;

	//{{AFX_MSG(CDataTreeCtrl)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnSelchanged(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DATATREECTRL_H__CAAE3EB6_0732_4ABC_977F_74D7CFAF1935__INCLUDED_)
