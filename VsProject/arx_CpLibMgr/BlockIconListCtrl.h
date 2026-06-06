/////////////////////////////////////////////////////////////////////////////
//
//	BlockIconListCtrl.h - interface of class 'BlockIconListCtrl'
//		- made by lado - 2002/08/20
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_BLOCKICONLISTCTRL_H__E24F7174_1DEC_46AB_8222_07AD4EB97A31__INCLUDED_)
#define AFX_BLOCKICONLISTCTRL_H__E24F7174_1DEC_46AB_8222_07AD4EB97A31__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// BlockIconListCtrl.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CBlockIconListCtrl window

class CBlockIconListCtrl : public CListCtrl
{
// Construction
public:
	CBlockIconListCtrl();

// Attributes
public:
	BOOL CountMode() { return m_bCountMode; }
	void EnableCount(BOOL bCountMode = TRUE) { m_bCountMode = bCountMode; }

// Operations
public:
	void Init(AcDbDatabase *pDB);
	void UpdateList();

	CString GetBlockName(int nIndex);
	AcDbObjectId GetBlockId(int nIndex);
	int FindItemWithBlockId(const AcDbObjectId& idBlock);
//	void SetDatabase(AcDbDatabase *pDB) { m_pDB = pDB; }
//	AcDbDatabase* GetDatabase() { return m_pDB; }

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBlockIconListCtrl)
	//}}AFX_VIRTUAL
	BOOL DeleteAllItems();

// Implementation
public:
	virtual ~CBlockIconListCtrl();

	// Generated message map functions
protected:
	Acad::ErrorStatus extractPreview(const AcDbBlockTableRecord* pBTR);
	Acad::ErrorStatus countBlockRef(const AcDbObjectId& idBlkDef, int& nCount1, int& nCount2);

	BOOL GetCellRect(int iRow, int iCol, int nArea, CRect &rect); // for R16..

	CImageList m_imgList;
	AcDbDatabase *m_pDB;

	BOOL m_bCountMode;

	//{{AFX_MSG(CBlockIconListCtrl)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	afx_msg void OnCustomDraw(NMHDR* pNMHDR, LRESULT* pResult); // for R16..

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BLOCKICONLISTCTRL_H__E24F7174_1DEC_46AB_8222_07AD4EB97A31__INCLUDED_)
