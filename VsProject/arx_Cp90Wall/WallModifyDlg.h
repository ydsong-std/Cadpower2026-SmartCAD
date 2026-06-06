#if !defined(AFX_WALLMODIFYDLG_H__7CA21A61_ABBE_11D2_8B60_EE93A13CB8CF__INCLUDED_)
#define AFX_WALLMODIFYDLG_H__7CA21A61_ABBE_11D2_8B60_EE93A13CB8CF__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// WallModifyDlg.h : header file
//

#include "Resource.h"
//#include "CBButton.h"

/////////////////////////////////////////////////////////////////////////////
// CWallModifyDlg dialog

class CWallModifyDlg : public CDialog
{
// Construction
public:
	CWallModifyDlg(CWnd* pParent = NULL);   // standard constructor

	CCBButton m_image[4];
// Dialog Data
	//{{AFX_DATA(CWallModifyDlg)
	enum { IDD = IDD_WALLMOD_DLG };
	int		m_nTrimType;
	BOOL	m_bDiffWall;
	int		m_nMethod;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWallModifyDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL				InitMethod();
	BOOL				InitSetting();
	BOOL				InitTrimType();

	// Generated message map functions
	//{{AFX_MSG(CWallModifyDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeWallmodTrimwidth();
	virtual void OnOK();
	afx_msg void OnWallmodMethod();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:	
	CCBButton			m_TrimButton[4];
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WALLMODIFYDLG_H__7CA21A61_ABBE_11D2_8B60_EE93A13CB8CF__INCLUDED_)
