#if !defined(AFX_DOORPLANDLG_H__0FFA8821_A4A2_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_DOORPLANDLG_H__0FFA8821_A4A2_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DoorPlanDlg.h : header file
//

#include "Resource.h"
//#include "SXButton.h"
//#include "CBButton.h"	//-- by iknow... 2006.5.15 --//
#include "ComboBoxExt.h"

//void DoorPlanProc(void);

/*Adesk::Boolean
startDoorPlanDlg(void);
Adesk::Boolean
endDoorPlanDlg(void);*/

//extern void dod_main_draw();

/////////////////////////////////////////////////////////////////////////////
// CDoorPlanDlg dialog

class CDoorPlanDlg : public CDialog
{
// Construction
public:
	CDoorPlanDlg(CWnd* pParent = NULL);   // standard constructor
	//BOOL				Create(CWnd* pParent = NULL);

	CCBButton m_bmpDoorKind;
// Dialog Data
	//{{AFX_DATA(CDoorPlanDlg)
	enum { IDD = IDD_DOOR_PLAN_DLG };
	CComboBox	m_ctrlDoorPos;
	CComboBoxExt	m_DoorMargin;
	CComboBoxExt	m_FrameWidth;
	CComboBoxExt	m_DoorSize;
	CCBButton	m_DoorType;
	BOOL	m_CheckPoint;
	double	m_WallDist;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDoorPlanDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL				InitDoorType(BOOL _SET);
	BOOL				InitDoorSize();
	BOOL				InitDoorSill();
	BOOL				InitDoorPosition();
	BOOL				InitDoorMethod();
	BOOL				InitDoorFrame();
	BOOL				InitWallDist();
	
	BOOL                InitDatumPoint();

	BOOL				CheckString(CString& szTemp);

	// Generated message map functions
	//{{AFX_MSG(CDoorPlanDlg)
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL OnInitDialog();
	afx_msg void OnDoorTypeSelect();
	afx_msg void OnDoorSetting();
	afx_msg void OnDoorLayer();
	afx_msg void OnSelchangeDoorSillSelect();
	afx_msg void OnSelchangeDoorMargin();
	afx_msg void OnSelchangeDoorMethod();
	afx_msg void OnDoorFrameCheck();
	afx_msg void OnSelchangeDoorFrameWidth();
	afx_msg void OnSelchangeDoorMarginValue();
	afx_msg void OnChangeDoorWalldist();
	afx_msg void OnKillfocusDoorFrameWidth();
	afx_msg void OnKillfocusDoorSize();
	afx_msg void OnKillfocusDoorMarginValue();
	afx_msg void OnCheckPoint();
	afx_msg void OnDoorKind();

	afx_msg void OnSelchangeDoorDatumPoint();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DOORPLANDLG_H__0FFA8821_A4A2_11D2_8B60_0000C01271EC__INCLUDED_)
