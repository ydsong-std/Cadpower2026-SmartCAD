#if !defined(AFX_DOORCONFIGDLG_H__0FFA8822_A4A2_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_DOORCONFIGDLG_H__0FFA8822_A4A2_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DoorConfigDlg.h : header file
//

#include "Resource.h"
//#include "SXButton.h"
//#include "CBButton.h"	//-- by iknow... 2006.5.15 --//

/////////////////////////////////////////////////////////////////////////////
// CDoorConfigDlg dialog

class CDoorConfigDlg : public CDialog
{
// Construction
public:
	CDoorConfigDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDoorConfigDlg)
	enum { IDD = IDD_DOOR_CONFIG_DLG };
	int		m_nFrame;
	int		m_nFrameType;
	int		m_nSill;
	int		m_nTrimType;
	UINT	m_GapSize;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDoorConfigDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL			InitImage();
	BOOL			InitFrame();
	BOOL			InitSill();
	BOOL			InitFinish();
	BOOL			InitTrim();
	void			SetFrame();

	// Generated message map functions
	//{{AFX_MSG(CDoorConfigDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeDoorFinishWidth();
	virtual void OnOK();
	afx_msg void OnDoorFrameChange();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CCBButton		m_FrameButton[4];
	CCBButton		m_SillButton[3];
	CCBButton		m_TrimButton[4];
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DOORCONFIGDLG_H__0FFA8822_A4A2_11D2_8B60_0000C01271EC__INCLUDED_)
