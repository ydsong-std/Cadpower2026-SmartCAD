#if !defined(AFX_NSSHELLLISTCTRL_H__8FBBEE1D_E9A0_41E2_B31F_30B5F7EBC983__INCLUDED_)
#define AFX_NSSHELLLISTCTRL_H__8FBBEE1D_E9A0_41E2_B31F_30B5F7EBC983__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// RgShellListCtrl.h : header file
//

#include "RgColorListCtrl.h"
/////////////////////////////////////////////////////////////////////////////
// RgShellListCtrl window

class  RgShellListCtrl : public RgColorListCtrl
{
// Construction
public:
	RgShellListCtrl();

// Attributes
public:
	int			m_DirCount;
	CString		m_spath;

	CStringArray  m_MatchList;	// ".dwg",".dxf"
	void AddMatchType(LPCTSTR stype)
	{
		m_MatchList.Add(stype);
	}

// Operations
public:
	BOOL SetImgList(CImageList& imageList, int type);
	void EnableImgList(int type=-1);
	int	 GetImageIndex(LPCTSTR sfName);
	int  GetFileImageIndex(LPCTSTR sFilePath);
	int  GetFolderSortIndex(LPCTSTR sName);
	int  GetFileSortIndex(LPCTSTR sName);

	void SetListFromPath(LPCTSTR lpsPath);
	void UpdateFromPath(LPCTSTR lpsPath, BOOL bSort=true);
	int	 GetIndexBySort(CString sfName, int start, int end);
	int  AddFolder(CFileFind& finder, BOOL bSort=true);
	int  AddFile(CFileFind& finder, BOOL bSort=true);
	BOOL isMatchType(CString sFilepath);

	virtual void InsertList(int index, CStringArray& slist, BOOL bFolder);
	virtual void DefaultSelet(CFileFind& finder);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(RgShellListCtrl)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~RgShellListCtrl();

	// Generated message map functions
protected:
	//{{AFX_MSG(RgShellListCtrl)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NSSHELLLISTCTRL_H__8FBBEE1D_E9A0_41E2_B31F_30B5F7EBC983__INCLUDED_)
