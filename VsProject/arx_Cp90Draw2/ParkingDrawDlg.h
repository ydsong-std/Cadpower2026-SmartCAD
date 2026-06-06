#if !defined(AFX_PARKINGDRAWDLG_H__0BE8FCE3_9FD3_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_PARKINGDRAWDLG_H__0BE8FCE3_9FD3_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ParkingDrawDlg.h : header file
//

#include "Resource.h"
//#include "SXButton.h"
//#include "cbbutton.h"	//-- by iknow... 2006.5.15 --//
#include "JComboBox.h"

void
ParkingDrawProc(void);
//Adesk::Boolean
//startParkingDrawDlg(void);
//Adesk::Boolean
//endParkingDrawDlg(void);

/////////////////////////////////////////////////////////////////////////////
// CParkingDrawDlg dialog

class CParkingDrawDlg : public CDialog
{
// Construction
public:
	CParkingDrawDlg(CWnd* pParent = NULL);   // standard constructor
	//BOOL				Create(CWnd* pParent = NULL);

// Dialog Data
	//{{AFX_DATA(CParkingDrawDlg)
	enum { IDD = IDD_PARKING_DLG };
	CSpinButtonCtrl	m_IncSpin;
	CSpinButtonCtrl	m_StartSpin;
	CJComboBox	m_ParkingList;
	//CSXButton	m_ParkingType;
	CCBButton	m_ParkingType;
	int		m_nLocation;
	BOOL	m_bSlash;
	BOOL	m_bText;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CParkingDrawDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL				InitParkingType();
	BOOL				InitParkingList();
	BOOL				InitParkingSlash();
	BOOL				InitParkignStartNum();
	BOOL				InitParkingIncrease();
	BOOL				InitParkingAngle();
	BOOL				InitParkingJustify();
	BOOL				InitParkingNumText();

	void				SetParkingList();
	void				DataParsing(CString info, 
									CString& szPattern, CString& szName, 
									CString& szWidth, CString& szHeight,
									CString& szStopperLength, 
									CString& szStopperWidth, 
									CString& szStopperOffset);
	void				SetParkingData(const int nPos);
	void				SetCheckParkingType5();

	// Generated message map functions
	//{{AFX_MSG(CParkingDrawDlg)
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL OnInitDialog();
	afx_msg void OnParkingImage1();
	afx_msg void OnParkingSetting();
	afx_msg void OnParkingLayer();
	afx_msg void OnParkingUndo();
	afx_msg void OnParkingHelp();
	afx_msg void OnSelchangeParkingList();
	afx_msg void OnChangeParkingStartnum();
	afx_msg void OnChangeParkingIncrease();
	afx_msg void OnSelchangeParkingAngle();
	afx_msg void OnSelchangeParkingJustify();
	afx_msg void OnSelchangeParkingNumtext();
	afx_msg void OnParkingText();
	//}}AFX_MSG
	//afx_msg LONG onAcadKeepFocus(UINT, LONG);

	DECLARE_MESSAGE_MAP()		
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PARKINGDRAWDLG_H__0BE8FCE3_9FD3_11D2_8B60_0000C01271EC__INCLUDED_)
