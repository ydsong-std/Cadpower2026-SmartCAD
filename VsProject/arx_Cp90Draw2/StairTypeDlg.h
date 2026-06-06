#if !defined(AFX_STAIRTYPEDLG_H__DFC2CD24_A6DB_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_STAIRTYPEDLG_H__DFC2CD24_A6DB_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// StairTypeDlg.h : header file
//

#include "Resource.h"
//#include "cbbutton.h"	//-- by iknow... 2006.5.15 --//

/////////////////////////////////////////////////////////////////////////////
// CStairTypeDlg dialog

class CStairTypeDlg : public CDialog
{
// Construction
public:
	CStairTypeDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CStairTypeDlg)
	enum { IDD = IDD_STAIR_TYPE_DLG };
	CCBButton	m_StairType6;
	CCBButton	m_StairType5;
	CCBButton	m_StairType4;
	CCBButton	m_StairType3;
	CCBButton	m_StairType2;
	CCBButton	m_StairType1;
	int		m_nCategory;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStairTypeDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL			InitStairType();

	void			SetNonSlip();
	void			DeleteObject();

	// Generated message map functions
	//{{AFX_MSG(CStairTypeDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnStairDetailCategory();
	afx_msg void OnStairSimpleCategory();
	afx_msg void OnStairElevCategory();
	afx_msg void OnStairSectCategory();
	afx_msg void OnStairType1();
	afx_msg void OnStairType2();
	afx_msg void OnStairType3();
	afx_msg void OnStairType4();
	afx_msg void OnStairType5();
	afx_msg void OnStairType6();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STAIRTYPEDLG_H__DFC2CD24_A6DB_11D2_8B60_0000C01271EC__INCLUDED_)
