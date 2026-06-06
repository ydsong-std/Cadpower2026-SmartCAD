#if !defined(AFX_CPSECTDLG_H__BB282F44_EEBB_11D1_BA29_0040440603B0__INCLUDED_)
#define AFX_CPSECTDLG_H__BB282F44_EEBB_11D1_BA29_0040440603B0__INCLUDED_

#include "Resource.h"
#include "CpSectDataPage.h"
#include "CpSectTypePage.h"
#include "CpSectDraw.h"

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// CpSectDlg.h : header file
//


/////////////////////////////////////////////////////////////////////////////
// CpSectDlg dialog

class CpSectDlg : public CDialog
{
// Construction
public:
	CpSectDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CpSectDlg();

	CpSectDataPage	m_tabDataPage;
	CpSectTypePage	m_tabTypePage;

	void GetWindowInfo(CpSectWindowData& winData);	
private:
	CTabCtrlSSL			m_ctrlTab;

	int					m_nPage;

// Dialog Data
	//{{AFX_DATA(CpSectDlg)
	enum { IDD = IDD_DSW_DIALOG};
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpSectDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	
	// Generated message map functions
	//{{AFX_MSG(CpSectDlg)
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
