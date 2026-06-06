#if !defined(AFX_DWGFILELISTCTRL_H__724C03C4_6AA8_11D2_8A3E_0000C0B28FD8__INCLUDED_)
#define AFX_DWGFILELISTCTRL_H__724C03C4_6AA8_11D2_8A3E_0000C0B28FD8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DwgFileListCtrl.h : header file
//

#include "ListCtrlEx.h"

class CDwgFileItem : public CObject
{
public:
	CDwgFileItem() {};
	int			Type;				//folder=0, file=1
	CString		Fname;				//without file extention
	CString		Folder;				//directory name without filename
	CString		DwgTitle;			//도면명
	CString		Building;			//건물명
	CString		Project;			//공사명
	DWORD		FileSize;			//파일 크기
	FILETIME	ftLastWriteTime;	//최종 수정	일자
};


/////////////////////////////////////////////////////////////////////////////
// CDwgFileListCtrl window

class CDwgFileListCtrl : public CListCtrlEx
{
// Construction
public:
	CDwgFileListCtrl();
	void Initialize(const TCHAR *CurrentDirectory);	
	void SetCurrentDirectory(const TCHAR *CurrentDirectory);	

// Attributes
private:
	CObList		m_DwgList;
	TCHAR		m_CurrentDirectory[_MAX_DIR];	
	CImageList* m_ImageList;

	void MakeDwgFileList();
	void PutListColumnTitle();
	void PutFileList();
	void PutDwgListItem(const int id,
					    CDwgFileItem *pItem, 
					    const int insertMode);
	void ReadDataDwgFileItem(CDwgFileItem*& pItem);

// Operations
public:
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDwgFileListCtrl)
	protected:

	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CDwgFileListCtrl();

	// Generated message map functions
protected:
	//{{AFX_MSG(CDwgFileListCtrl)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DWGFILELISTCTRL_H__724C03C4_6AA8_11D2_8A3E_0000C0B28FD8__INCLUDED_)
