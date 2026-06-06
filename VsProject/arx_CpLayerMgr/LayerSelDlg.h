#if !defined(AFX_LAYERSELDLG_H__62BCEBC1_E066_11D2_BF28_0000C0B28FD8__INCLUDED_)
#define AFX_LAYERSELDLG_H__62BCEBC1_E066_11D2_BF28_0000C0B28FD8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// LayerSelDlg.h : header file
//

#include "resizingdialog.h"

/////////////////////////////////////////////////////////////////////////////
// CLayerSelDlg dialog

class CLayerSelDlg : public CResizingDialog
{
// Construction
public:
	CLayerSelDlg(CWnd* pParent = NULL);   // standard constructor

	void InitData();
	void SpliteString(CString csString,
					   CString &csTitle,
					   CString &csLayerName, 
					   int &iColor,
					   CString &csLineType);

// Dialog Data
	//{{AFX_DATA(CLayerSelDlg)
	enum { IDD = IDD_DIALOG2 };
	CListBox	m_ListBox;
	//}}AFX_DATA

	CString m_csLayerName;
	int		m_iLayerColor;
	BOOL	m_bMultiSelect;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLayerSelDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CLayerSelDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnDblclkList2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LAYERSELDLG_H__62BCEBC1_E066_11D2_BF28_0000C0B28FD8__INCLUDED_)
