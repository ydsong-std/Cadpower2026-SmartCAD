#if !defined(AFX_APERTUREDLG_H__4274D54C_BBC7_4CEB_961E_4D82DF04C953__INCLUDED_)
#define AFX_APERTUREDLG_H__4274D54C_BBC7_4CEB_961E_4D82DF04C953__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ApertureDlg.h : header file
//

//#include "CBButton.h"

/////////////////////////////////////////////////////////////////////////////
// CApertureDlg dialog

class CApertureDlg : public CDialog
{
// Construction
public:
	CApertureDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CApertureDlg)
	enum { IDD = IDD_APERTURE_DLG };
	CSliderCtrl	m_scPickbox;
	CSliderCtrl	m_scAperture;
	CCBButton	m_bcPickbox;
	CCBButton	m_bcAperture;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CApertureDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CApertureDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_APERTUREDLG_H__4274D54C_BBC7_4CEB_961E_4D82DF04C953__INCLUDED_)
