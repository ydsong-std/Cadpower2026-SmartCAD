#if !defined(AFX_IMAGELISTDLG_H__71BC407A_3749_4A6A_94AF_4EF8880587D2__INCLUDED_)
#define AFX_IMAGELISTDLG_H__71BC407A_3749_4A6A_94AF_4EF8880587D2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ImageListDlg.h : header file
//

#include "resource.h"

/////////////////////////////////////////////////////////////////////////////
// CImageListDlg dialog

class CImageListDlg : public CDialog
{
// Construction
public:
	CImageListDlg(CWnd* pParent = NULL);   // standard constructor

	CString ImageToAttach();
	CString ImageToDetach(int index);
	int CountDetachList();
//	BOOL InitList();

// Dialog Data
	//{{AFX_DATA(CImageListDlg)
	enum { IDD = IDD_DIALOG_IMAGELIST };
	CListCtrl	m_lcList;
	//}}AFX_DATA
	
	BOOL bIsAttach;

protected:
	CString m_strImg2Attach;
	CStringArray m_arrImg2Detach;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CImageListDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CImageListDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnAttach();
	afx_msg void OnDetach();
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_IMAGELISTDLG_H__71BC407A_3749_4A6A_94AF_4EF8880587D2__INCLUDED_)
