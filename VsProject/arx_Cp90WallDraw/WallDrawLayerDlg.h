#if !defined(AFX_WALLDRAWLAYERDLG_H__2E7D65A1_9A8A_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_WALLDRAWLAYERDLG_H__2E7D65A1_9A8A_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// WallDrawLayerDlg.h : header file
//

#include "Resource.h"
#include "CBButton.h"
//#include "ColorBtn.h"
//#include "CbButton.h"
//#include "SxButton.h"
/////////////////////////////////////////////////////////////////////////////
// CWallDrawLayerDlg dialog

class CWallDrawLayerDlg : public CDialog
{
// Construction
public:
	CWallDrawLayerDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CWallDrawLayerDlg)
	enum { IDD = IDD_WALL_LAYER_DLG };
	//CSXButton	m_WallLayer;
	CCBButton	m_WallLayer;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWallDrawLayerDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CWallDrawLayerDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeWallColLayer();
	afx_msg void OnSelchangeWallFinLayer();
	afx_msg void OnSelchangeWallWalLayer();
	afx_msg void OnWallColColor();
	afx_msg void OnWallFinColor();
	afx_msg void OnWallWalColor();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CButtonColor		m_ColColor;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	CButtonColor		m_FinColor;
	CButtonColor		m_WalColor;
public:
	afx_msg void OnBnClickedOk();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WALLDRAWLAYERDLG_H__2E7D65A1_9A8A_11D2_8B60_0000C01271EC__INCLUDED_)
