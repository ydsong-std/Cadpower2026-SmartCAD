#if !defined(AFX_DOORTYPEDLG_H__0FFA8824_A4A2_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_DOORTYPEDLG_H__0FFA8824_A4A2_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DoorTypeDlg.h : header file
//

#include "Resource.h"
//#include "CBButton.h"	//-- by iknow... 2006.5.15 --//

/////////////////////////////////////////////////////////////////////////////
// CDoorTypeDlg dialog

class CDoorTypeDlg : public CDialog
{
// Construction
public:
	CDoorTypeDlg(CWnd* pParent = NULL);   // standard constructor

	BOOL InitDoorType();
// Dialog Data
	//{{AFX_DATA(CDoorTypeDlg)
	enum { IDD = IDD_DOOR_TYPE_DLG };
	CCBButton	m_DoorType12;
	CCBButton	m_DoorType11;
	CCBButton	m_DoorType10;
	CCBButton	m_DoorType9;
	CCBButton	m_DoorType8;
	CCBButton	m_DoorType7;
	CCBButton	m_DoorType6;
	CCBButton	m_DoorType5;
	CCBButton	m_DoorType4;
	CCBButton	m_DoorType3;
	CCBButton	m_DoorType2;
	CCBButton	m_DoorType1;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDoorTypeDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CDoorTypeDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDoorType1();
	afx_msg void OnDoorType2();
	afx_msg void OnDoorType3();
	afx_msg void OnDoorType4();
	afx_msg void OnDoorType5();
	afx_msg void OnDoorType6();
	afx_msg void OnDoorType7();
	afx_msg void OnDoorType8();
	afx_msg void OnDoorType9();
	afx_msg void OnDoorType10();
	afx_msg void OnDoorType11();
	afx_msg void OnDoorType12();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DOORTYPEDLG_H__0FFA8824_A4A2_11D2_8B60_0000C01271EC__INCLUDED_)
