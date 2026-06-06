#if !defined(AFX_CPDOORELEVDRAWDLG_H__BB282F44_EEBB_11D1_BA29_0040440603B0__INCLUDED_)
#define AFX_CPDOORELEVDRAWDLG_H__BB282F44_EEBB_11D1_BA29_0040440603B0__INCLUDED_

#include "Resource.h"
#include "CpDoorElevDataPage.h"
#include "CpDoorElevTypePage.h"

#include "CpDoorElevDraw.h"
#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// CpDoorElevDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CpDoorElevDlg dialog

class CpDoorElevDlg : public CDialog
{
// Construction
public:
	CpDoorElevDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CpDoorElevDlg();

	CpDoorElevDataPage	m_tabDataPage;
	CpDoorElevTypePage	m_tabTypePage;
	
	void GetDoorInfo(CpDoorElevData& doorData);
private:
	CTabCtrlSSL			m_ctrlTab;

	int					m_nPage;

// Dialog Data
	//{{AFX_DATA(CpDoorElevDlg)
	enum { IDD = IDD_DOD_DLG};
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpDoorElevDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	
	// Generated message map functions
	//{{AFX_MSG(CpDoorElevDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnCancel();	
	virtual void OnOK();
	afx_msg void OnClickDodTab(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPDOORELEVDRAWDLG_H__BB282F44_EEBB_11D1_BA29_0040440603B0__INCLUDED_)
