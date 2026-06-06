#if !defined(AFX_DOORLAYERDLG_H__0FFA8823_A4A2_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_DOORLAYERDLG_H__0FFA8823_A4A2_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DoorLayerDlg.h : header file
//

#include "Resource.h"
//#include "SXButton.h"
//#include "CBButton.h"	//-- by iknow... 2006.5.15 --//
//#include "ColorBtn.h"

/////////////////////////////////////////////////////////////////////////////
// CDoorLayerDlg dialog

class CDoorLayerDlg : public CDialog
{
// Construction
public:
	CDoorLayerDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDoorLayerDlg)
	enum { IDD = IDD_DOOR_LAYER_DLG };
	//CSXButton	m_LayerImage;
	CCBButton	m_LayerImage;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDoorLayerDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL				InitImage();
	BOOL				InitDoorLayer();
	BOOL				InitDoorColor();
	BOOL				InitFrameColor();
	BOOL				InitSillColor();

	void				SetDoorColor();
	void				SetFrameColor();
	void				SetSillColor();

	// Generated message map functions
	//{{AFX_MSG(CDoorLayerDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeDoorLayer();
	afx_msg void OnDoorColor();
	afx_msg void OnFrameColor();
	afx_msg void OnSillColor();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CButtonColor		m_DoorColor;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	CButtonColor		m_FrameColor;
	CButtonColor		m_SillColor;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DOORLAYERDLG_H__0FFA8823_A4A2_11D2_8B60_0000C01271EC__INCLUDED_)
