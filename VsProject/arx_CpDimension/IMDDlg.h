//Inside Measurement Dimension(안목치수)
#if !defined(AFX_IMDDLG_H__B2F2E566_F17B_11D2_BD6D_004845807D0F__INCLUDED_)
#define AFX_IMDDLG_H__B2F2E566_F17B_11D2_BD6D_004845807D0F__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// IMDDlg.h : header file
#include <afxcoll.h>
#include "listctrlex.h"
//#include "colorbtn.h"
#include "resource.h"

/////////////////////////////////////////////////////////////////////////////
// CIMDDlg dialog

class CIMDDlg : public CDialog
{
// Construction
public:
	void LoadProfile();
	void SaveProfile();
	CIMDDlg(CWnd* pParent = NULL);   // standard constructor
	~CIMDDlg();

	void SetColorBtn();
	COLORREF GetRGBColor(int acadcolor, CString LAYER);

	int m_color;
	CButtonColor m_colorbtn;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
// Dialog Data
	//{{AFX_DATA(CIMDDlg)
	enum { IDD = IDD_MODULE_DIM_CALC_DLG };
	double	m_A;
	double	m_B;
	CString	m_colorstr;
	BOOL	m_chk;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CIMDDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CIMDDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnColor();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_IMDDLG_H__B2F2E566_F17B_11D2_BD6D_004845807D0F__INCLUDED_)
