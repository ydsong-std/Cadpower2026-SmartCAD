#if !defined(AFX_COLUMNSETDLG_H__F2461717_C269_11D2_9096_0060B0B5648C__INCLUDED_)
#define AFX_COLUMNSETDLG_H__F2461717_C269_11D2_9096_0060B0B5648C__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ColumnSetDlg.h : header file
//

#include "resource.h"
#include "listctrlex.h"
//#include "cbbutton.h"	//-- by iknow... 2006.5.15 --//



#define	COD_DATA_FILE_HEADER	"//CADPOWER v9.0 Steel Data File.\n"


/////////////////////////////////////////////////////////////////////////////
// CColumnSetDlg dialog

class CColumnSetDlg : public CDialog
{
// Construction
public:
	int AddItem(CString H, CString W, CString T1, CString T2, bool focus);
	CColumnSetDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CColumnSetDlg)
	enum { IDD = IDD_COLUMN_SETTING };
	CListCtrlEx	m_StlList;
	CCBButton	m_StlImage;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColumnSetDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL						InitImage();
	BOOL						InitColumnHeader();
	BOOL						InitList();

	void							DataParsing(CString info, CString& szHeight, CString& szWidth, CString& szWeb, CString& szFlange);

	// Generated message map functions
	//{{AFX_MSG(CColumnSetDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnEndlabeleditColumnStllist(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnColumnAppend();
	afx_msg void OnColumnDelete();
	virtual void OnOK();
	afx_msg void OnItemchangingColumnStllist(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COLUMNSETDLG_H__F2461717_C269_11D2_9096_0060B0B5648C__INCLUDED_)
