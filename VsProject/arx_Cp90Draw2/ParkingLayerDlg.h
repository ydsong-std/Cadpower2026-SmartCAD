#if !defined(AFX_PARKINGLAYERDLG_H__5800CD81_A3C8_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_PARKINGLAYERDLG_H__5800CD81_A3C8_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ParkingLayerDlg.h : header file
//

#include "Resource.h"
//#include "colorbtn.h"
//#include "SXButton.h"
//#include "cbbutton.h"	//-- by iknow... 2006.5.15 --//

/////////////////////////////////////////////////////////////////////////////
// CParkingLayerDlg dialog

class CParkingLayerDlg : public CDialog
{
// Construction
public:
	CParkingLayerDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CParkingLayerDlg)
	enum { IDD = IDD_PARKING_LAYER_DLG };
	//CSXButton	m_ParkingLayerImage;
	CCBButton	m_ParkingLayerImage;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CParkingLayerDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CParkingLayerDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeParkingParLayer();
	afx_msg void OnParkingParColor();
	afx_msg void OnSelchangeParkingTxtLayer();
	afx_msg void OnParkingTxtColor();
	afx_msg void OnSelchangeParkingSymLayer();
	afx_msg void OnParkingSymColor();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CButtonColor		m_ParColor;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	CButtonColor		m_TxtColor;
	CButtonColor		m_SymColor;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PARKINGLAYERDLG_H__5800CD81_A3C8_11D2_8B60_0000C01271EC__INCLUDED_)
