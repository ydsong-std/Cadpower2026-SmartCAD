#if !defined(AFX_PARKINGTYPEDLG_H__E6757B43_A3B6_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_PARKINGTYPEDLG_H__E6757B43_A3B6_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ParkingTypeDlg.h : header file
//

#include "Resource.h"
//#include "SXButton.h"
//#include "cbbutton.h"	//-- by iknow... 2006.5.15 --//

/////////////////////////////////////////////////////////////////////////////
// CParkingTypeDlg dialog

class CParkingTypeDlg : public CDialog
{
// Construction
public:
	CParkingTypeDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CParkingTypeDlg)
	enum { IDD = IDD_PARKING_TYPE_DLG };
	CCBButton	m_ParkingType5;
	CCBButton	m_ParkingType4;
	CCBButton	m_ParkingType3;
	CCBButton	m_ParkingType2;
	CCBButton	m_ParkingType1;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CParkingTypeDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//int				m_nType;

	// Generated message map functions
	//{{AFX_MSG(CParkingTypeDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnParkingType1();
	afx_msg void OnParkingType2();
	afx_msg void OnParkingType3();
	afx_msg void OnParkingType4();
	afx_msg void OnParkingType5();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PARKINGTYPEDLG_H__E6757B43_A3B6_11D2_8B60_0000C01271EC__INCLUDED_)
