#if !defined(AFX_STAIRPLANDLG_H__DFC2CD21_A6DB_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_STAIRPLANDLG_H__DFC2CD21_A6DB_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// StairPlanDlg.h : header file
//

#include "Resource.h"
//#include "SXButton.h"
//#include "cbbutton.h"	//-- by iknow... 2006.5.15 --//

void
StairPlanProc(void);

extern void 
st_main_draw();

/////////////////////////////////////////////////////////////////////////////
// CStairPlanDlg dialog

class CStairPlanDlg : public CDialog
{
// Construction
public:
	CStairPlanDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CStairPlanDlg)
	enum { IDD = IDD_STAIR_PLAN_DLG };
	//CSXButton	m_StairType;
	CCBButton	m_StairType;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStairPlanDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL			InitStairType();
	BOOL			InitDirection();
	BOOL			InitLandingWidth();
	BOOL			InitGapSize();
	BOOL			InitTreadWidth();
	BOOL			InitTreadNumber();

	void			SetEnableWindow();
	void			SetNonSlip();

	// Generated message map functions
	//{{AFX_MSG(CStairPlanDlg)
	virtual void OnOK();
	virtual void OnCancel();
	//afx_msg void OnClose();
	//afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	virtual BOOL OnInitDialog();
	afx_msg void OnStairTypeSelect();
	afx_msg void OnStartSetting();
	afx_msg void OnStairLayer();
	afx_msg void OnStairUndo();
	afx_msg void OnStairHelp();
	afx_msg void OnStairDn();
	afx_msg void OnStairUp();
	afx_msg void OnChangeStairLandingWidth();
	afx_msg void OnChangeStairGapWidth();
	afx_msg void OnChangeStairTreadNumber();
	afx_msg void OnChangeStairTreadWidth();
	//afx_msg void OnStairStart();
	//}}AFX_MSG
	//afx_msg LONG onAcadKeepFocus(UINT, LONG);

	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STAIRPLANDLG_H__DFC2CD21_A6DB_11D2_8B60_0000C01271EC__INCLUDED_)
