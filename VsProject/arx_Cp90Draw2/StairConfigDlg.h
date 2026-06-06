#if !defined(AFX_STAIRCONFIGDLG_H__DFC2CD22_A6DB_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_STAIRCONFIGDLG_H__DFC2CD22_A6DB_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// StairConfigDlg.h : header file
//

#include "Resource.h"
//#include "cbbutton.h"	//-- by iknow... 2006.5.15 --//
//#include "SXButton.h"

/////////////////////////////////////////////////////////////////////////////
// CStairConfigDlg dialog

class CStairConfigDlg : public CDialog
{
// Construction
public:
	CStairConfigDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CStairConfigDlg)
	enum { IDD = IDD_STAIR_CONFIG_DLG };
	//CSXButton	m_ConfigImage;
	CCBButton	m_ConfigImage;
	BOOL	m_bHandRail;
	BOOL	m_bNonSlip;
	int		m_nLanding;
	int		m_nHandRail;
	int		m_nNonSlip;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStairConfigDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL			InitImage();
	BOOL			InitTextStyle();
	BOOL			InitLanding();
	BOOL			InitHandRail();
	BOOL			InitNonSlip();

	void			SetEnableWindow();

	// Generated message map functions
	//{{AFX_MSG(CStairConfigDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnStairTypeSelect();
	afx_msg void OnSelchangeStairTextStyle();
	afx_msg void OnChangeStairTextHeight();
	afx_msg void OnChangeStairSlabThick();
	afx_msg void OnChangeStairFinishThk1();
	afx_msg void OnChangeStairFinishThk2();
	afx_msg void OnStairHandrail();
	afx_msg void OnStairNonslip();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CCBButton			m_LandingButton[4];
	CCBButton			m_HandRailButton[2];
	CCBButton			m_NonSlipButton[2];
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STAIRCONFIGDLG_H__DFC2CD22_A6DB_11D2_8B60_0000C01271EC__INCLUDED_)
