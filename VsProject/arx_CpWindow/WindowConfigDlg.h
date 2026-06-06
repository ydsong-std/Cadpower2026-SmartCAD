#if !defined(AFX_WINDOWCONFIGDLG_H__E7033665_A5A5_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_WINDOWCONFIGDLG_H__E7033665_A5A5_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// WindowConfigDlg.h : header file
//

#include "Resource.h"
//#include "SXButton.h"
//#include "CBBUtton.h"
#include "ComboBoxExt.h"

/////////////////////////////////////////////////////////////////////////////
// CWindowConfigDlg dialog

class CWindowConfigDlg : public CDialog
{
// Construction
public:
	CWindowConfigDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CWindowConfigDlg)
	enum { IDD = IDD_WINDOW_CONFIG_DLG };
	int		m_nSillType;
	int		m_nTrimType;
	UINT	m_GapSpace;
	int		m_finwidth;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWindowConfigDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL			InitSill();
	BOOL			InitFinish();
	BOOL			InitTrim();

	// Generated message map functions
	//{{AFX_MSG(CWindowConfigDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CCBButton		m_SillButton[2];
	CCBButton		m_TrimButton[4];
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WINDOWCONFIGDLG_H__E7033665_A5A5_11D2_8B60_0000C01271EC__INCLUDED_)
