#if !defined(AFX_PARKINGSETTINGDLG_H__5800CD82_A3C8_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_PARKINGSETTINGDLG_H__5800CD82_A3C8_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ParkingSettingDlg.h : header file
//

#include "Resource.h"
//#include "SXButton.h"
//#include "cbbutton.h"	//-- by iknow... 2006.5.15 --//
#include "ListCtrlEx.h"



#define	PAD_DATA_FILE_HEADER	"//CADPOWER v9.0 Parking Data File.\n"

/////////////////////////////////////////////////////////////////////////////
// CParkingSettingDlg dialog

class CParkingSettingDlg : public CDialog
{
// Construction
public:
	CParkingSettingDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CParkingSettingDlg)
	enum { IDD = IDD_PARKING_SETTING_DLG };
	CListCtrlEx	m_ParkingList;
	//CSXButton	m_ParkingSettingImage;
	CCBButton	m_ParkingSettingImage;
	int		m_nPattern;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CParkingSettingDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	int					m_nPos;

	int					getPos() const
	{ return m_nPos; }
	void				setPos(const int nPos)
	{ m_nPos = nPos; }

protected:
	BOOL				InitColumnList();
	BOOL				InitParkingList();
	BOOL				InitParkingStyle();

	void				DataParsing(CString info, 
									CString& szPattern, CString& szName, 
									CString& szWidth, CString& szHeight,
									CString& szStopperLength, 
									CString& szStopperWidth, 
									CString& szStopperOffset);

	// Generated message map functions
	//{{AFX_MSG(CParkingSettingDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnParkingAdd();
	afx_msg void OnParkingDel();
	afx_msg void OnItemchangingParkingList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEndlabeleditParkingList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnParkingSettingOk();
	virtual void OnOK();
	afx_msg void OnParkingPattern();
	afx_msg void OnRadio2();
	afx_msg void OnChangeParkingCirdia();
	afx_msg void OnSelchangeParkingStyleList();
	afx_msg void OnChangeParkingTextHeight();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PARKINGSETTINGDLG_H__5800CD82_A3C8_11D2_8B60_0000C01271EC__INCLUDED_)
