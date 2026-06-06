#if !defined(AFX_DATAMGRDLG_H__2ECF1DDF_DECC_49A4_9754_F480E350EE50__INCLUDED_)
#define AFX_DATAMGRDLG_H__2ECF1DDF_DECC_49A4_9754_F480E350EE50__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DataMgrDlg.h : header file
//

#include "PathDisplay.h"
#include "DataTreeCtrl.h"
//#include "BmpButton.h"		

/////////////////////////////////////////////////////////////////////////////
// CDataMgrDlg dialog

class CDataMgrDlg : public CDialog
{
// Construction
public:
	CDataMgrDlg(CWnd* pParent = NULL);   // standard constructor

	BOOL CopyData(BOOL bIsLeft, const AcDbObjectIdArray& idArr);

// Dialog Data
	//{{AFX_DATA(CDataMgrDlg)
	enum { IDD = IDD_DIALOG_DATAMGR };
	CDataTreeCtrl	m_tcData2;
	CDataTreeCtrl	m_tcData1;
	CString	m_strDetail1;
	CString	m_strDetail2;
	//}}AFX_DATA

	CPathDisplay m_ecPath1, m_ecPath2;
//-- by iknow... 2007.4.24 --//
	CButtonST m_bcDel1, m_bcDel2;
	//CBmpButton m_bcDel1, m_bcDel2;
	BOOL m_bRegen;

	static TCHAR szPath[_MAX_PATH];	

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDataMgrDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDataMgrDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnButtonBrowser1();
	afx_msg void OnButtonBrowser2();
	afx_msg void OnButtonCurrent1();
	afx_msg void OnButtonCurrent2();
	afx_msg void OnButton1to2();
	afx_msg void OnButton2to1();
	afx_msg void OnButtonDel1();
	afx_msg void OnButtonDel2();
	virtual void OnCancel();
	//}}AFX_MSG
	afx_msg LRESULT OnDataTreeSelChange(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DATAMGRDLG_H__2ECF1DDF_DECC_49A4_9754_F480E350EE50__INCLUDED_)
