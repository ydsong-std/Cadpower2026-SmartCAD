#if !defined(AFX_MESSAGEDLG_H__38665667_95E4_11D4_88EC_004845807D0F__INCLUDED_)
#define AFX_MESSAGEDLG_H__38665667_95E4_11D4_88EC_004845807D0F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MessageDlg.h : header file
#include "resource.h"
#include "Label.h"

/////////////////////////////////////////////////////////////////////////////
// CMessageDlg dialog

class CMessageDlg : public CDialog
{
// Construction
public:
	CMessageDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMessageDlg();

	BOOL InitBmp();

// Dialog Data
	//{{AFX_DATA(CMessageDlg)
	enum { IDD = IDD_MESSAGE };
	CLabel	m_scText2;
	CLabel	m_scText1;
	//}}AFX_DATA

	HBITMAP m_hBmpUp;
	HBITMAP m_hBmpLogo;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMessageDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMessageDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MESSAGEDLG_H__38665667_95E4_11D4_88EC_004845807D0F__INCLUDED_)
