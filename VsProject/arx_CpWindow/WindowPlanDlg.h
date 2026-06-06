#if !defined(AFX_WINDOWPLANDLG_H__E7033663_A5A5_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_WINDOWPLANDLG_H__E7033663_A5A5_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// WindowPlanDlg.h : header file
//

#include "Resource.h"
#include "ComboBoxExt.h"
//#include "SXButton.h"
//#include "Cbbutton.h"

#define WOT_AUTOPICK	1
#define WOT_BASEPOINT	2
#define WOT_TRIMTYPE1	1
#define WOT_TRIMTYPE2	2
#define WOT_TRIMTYPE3	3
#define WOT_TRIMTYPE4	4


void WindowPlanProc(void);

extern int WidMainDraw();

/////////////////////////////////////////////////////////////////////////////
// CWindowPlanDlg dialog

class CWindowPlanDlg : public CDialog
{
// Construction
public:
	CWindowPlanDlg(CWnd* pParent = NULL);   // standard constructor

	CCBButton m_bmpWinKind;
// Dialog Data
	//{{AFX_DATA(CWindowPlanDlg)
	enum { IDD = IDD_WINDOW_PLAN_DLG };
	CButton	m_WFChkBtn;
	CButton	m_SFChkBtn;
	CComboBoxExt	m_SteelFrame;
	CComboBoxExt	m_WoodFrame;
	CComboBoxExt	m_WindowMargin;
	CComboBoxExt	m_WindowSize;
	CCBButton	m_WindowType;
	BOOL	m_CheckPoint;
	BOOL	m_SteelFrameChk;
	BOOL	m_WoodFrameChk;
	int		m_slide1;
	int		m_slide2;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWindowPlanDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL			InitWindowType();
	BOOL			InitWindowSize();
	BOOL			InitWindowSill();
	BOOL			InitWindowSide();
	BOOL			InitWindowMargin();
	BOOL			InitDrawMethod();
	BOOL			InitWindowFrame();
	BOOL			InitWallDist();

	BOOL			InitDatumPointType();

	void			SetEnableWindow(BOOL _C);

	BOOL			CheckString(CString& szTemp);

	// Generated message map functions
	//{{AFX_MSG(CWindowPlanDlg)
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL OnInitDialog();
	afx_msg void OnWindowTypeSelect();
	afx_msg void OnWindowSetting();
	afx_msg void OnWindowLayer();
	afx_msg void OnSelchangeWindowSize();
	afx_msg void OnSelchangeWindowSillSelect();
	afx_msg void OnSelchangeWindowMarginSelect();
	afx_msg void OnSelchangeWindowMethod();
	afx_msg void OnWindowWframeCheck();
	afx_msg void OnSelchangeWindowWframeWidth();
	afx_msg void OnWindowSframeCheck();
	afx_msg void OnSelchangeWindowSframeWidth();
	afx_msg void OnSelchangeWindowMargin();
	afx_msg void OnChangeWindowWalldist();
	afx_msg void OnChangeWindowSlide1();
	afx_msg void OnChangeWindowSlide2();
	afx_msg void OnSelchangeWindowSidetype();
	afx_msg void OnKillfocusWindowMargin();
	afx_msg void OnKillfocusWindowSize();
	afx_msg void OnKillfocusWindowWframeWidth();
	afx_msg void OnKillfocusWindowSframeWidth();
	afx_msg void OnCheckPoint();
	afx_msg void OnWindowKind();

	afx_msg void OnSelchangeDoorDatumPoint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WINDOWPLANDLG_H__E7033663_A5A5_11D2_8B60_0000C01271EC__INCLUDED_)
