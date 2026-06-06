#if !defined(AFX_COLUMNTYPEDLG_H__E1EC0E81_C2A2_11D2_BD6D_004845807D0F__INCLUDED_)
#define AFX_COLUMNTYPEDLG_H__E1EC0E81_C2A2_11D2_BD6D_004845807D0F__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ColumnTypeDlg.h : header file
//
#include "resource.h"
//#include "cbbutton.h"	//-- by iknow... 2006.5.15 --//

/////////////////////////////////////////////////////////////////////////////
// CColumnTypeDlg dialog

class CColumnTypeDlg : public CDialog
{
// Construction
public:
	CColumnTypeDlg(CRect rect, CWnd* pParent = NULL);   // standard constructor

	CRect m_rect;
	CCBButton m_typebtn[5];
// Dialog Data
	//{{AFX_DATA(CColumnTypeDlg)
	enum { IDD = IDD_COLUMN_TYPE_DLG };
	int		m_type;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColumnTypeDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CColumnTypeDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COLUMNTYPEDLG_H__E1EC0E81_C2A2_11D2_BD6D_004845807D0F__INCLUDED_)
