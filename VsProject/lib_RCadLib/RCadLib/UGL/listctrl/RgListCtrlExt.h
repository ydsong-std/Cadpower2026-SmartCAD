#if !defined(AFX_NSLISTCTRLEXT_H__7DE7A970_E843_4B4E_9834_218FDEE289CF__INCLUDED_)
#define AFX_NSLISTCTRLEXT_H__7DE7A970_E843_4B4E_9834_218FDEE289CF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// RgListCtrlExt.h : header file
//

#include "RgImageList.h"
/////////////////////////////////////////////////////////////////////////////
// RgListCtrlExt window

class  RgListCtrlExt : public CListCtrl
{
// Construction
public:
	RgListCtrlExt();

// Attributes
public:
	RgImageList		m_smallImage;
	RgImageList		m_largeImage;

// Operations
public:
	void SetItemSelect(int index)
	{
		SetItemState(index, LVIS_SELECTED|LVIS_FOCUSED,	LVIS_SELECTED|LVIS_FOCUSED);
	}

	int GetSelectedItem()
	{
		return GetNextItem( -1, LVNI_SELECTED);
	}

	void SetItemImage(int index, int image);
	void UpdateItems();

	void SetSelectdItemClear();
	int  GetSelectdItemList(RgIntArray& numlist);
	int  GetSelectdItemList(RgStringArray& sNamelist);
	int	 GetTextItem(LPCTSTR lpstr);
	void GetColumnAtiveSize(int CNT, CString sHead[], CString sFormat[], int size[]);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(RgListCtrlExt)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~RgListCtrlExt();

	// Generated message map functions
protected:
	//{{AFX_MSG(RgListCtrlExt)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NSLISTCTRLEXT_H__7DE7A970_E843_4B4E_9834_218FDEE289CF__INCLUDED_)
