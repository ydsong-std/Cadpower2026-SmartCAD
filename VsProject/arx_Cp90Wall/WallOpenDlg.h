#if !defined(AFX_WALLOPENDLG_H__1AF4FF21_AC5F_11D2_8B60_CC8C6DA2FDC8__INCLUDED_)
#define AFX_WALLOPENDLG_H__1AF4FF21_AC5F_11D2_8B60_CC8C6DA2FDC8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// WallOpenDlg.h : header file
//

#include "Resource.h"
//#include "CBButton.h"

/////////////////////////////////////////////////////////////////////////////
// CWallOpenDlg dialog

class CWallOpenDlg : public CDialog
{
// Construction
public:
	CWallOpenDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CWallOpenDlg)
	enum { IDD = IDD_WALLOPEN_DLG };
	CCBButton	m_Image;
	int		m_nMethod;
	BOOL	m_bSill;
	int		m_nTrimType;
	//}}AFX_DATA
	double	m_dTrimWidth; // added by lado

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWallOpenDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL			InitImage();
	BOOL			InitSetting();
	BOOL			InitTrimType();

	// Generated message map functions
	//{{AFX_MSG(CWallOpenDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeWallopenWidth();
	afx_msg void OnWallopenMethod1();
	afx_msg void OnWallopenMethod2();
	afx_msg void OnChangeWallopenDist();
	afx_msg void OnWallopenSill();
	virtual void OnOK();
	//}}AFX_MSG
	afx_msg void OnWallopenTrimtype(); // added by lado
	DECLARE_MESSAGE_MAP()

private:	
	CCBButton			m_TrimButton[4];
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WALLOPENDLG_H__1AF4FF21_AC5F_11D2_8B60_CC8C6DA2FDC8__INCLUDED_)
