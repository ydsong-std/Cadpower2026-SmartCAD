#if !defined(AFX_WINDOWLAYERDLG_H__E7033666_A5A5_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_WINDOWLAYERDLG_H__E7033666_A5A5_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// WindowLayerDlg.h : header file
//

#include "resource.h"
//#include "SXButton.h"
//#include "Cbbutton.h"
//#include "ColorBtn.h"

/////////////////////////////////////////////////////////////////////////////
// CWindowLayerDlg dialog

class CWindowLayerDlg : public CDialog
{
// Construction
public:
	CWindowLayerDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CWindowLayerDlg)
	enum { IDD = IDD_WINDOW_LAYER_DLG };
	//CSXButton	m_LayerImage;
	CCBButton	m_LayerImage;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWindowLayerDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL			InitImage();
	BOOL			InitWindowLayer();
	BOOL			InitWindowColor();
	BOOL			InitFrameColor();
	BOOL			InitSillColor();

	void				SetWindowColor();
	void				SetFrameColor();
	void				SetSillColor();

	// Generated message map functions
	//{{AFX_MSG(CWindowLayerDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeWindowLayer();
	afx_msg void OnWindowColor();
	afx_msg void OnFrameColor();
	afx_msg void OnSillColor();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CButtonColor		m_WindowColor;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	CButtonColor		m_FrameColor;
	CButtonColor		m_SillColor;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WINDOWLAYERDLG_H__E7033666_A5A5_11D2_8B60_0000C01271EC__INCLUDED_)
