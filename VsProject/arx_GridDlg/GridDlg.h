#if !defined(AFX_GRIDDLG_H__0B0C30A3_5454_11D2_8DD1_0000C05171EC__INCLUDED_)
#define AFX_GRIDDLG_H__0B0C30A3_5454_11D2_8DD1_0000C05171EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// GridDlg.h : header file
//

//#include "ColorBtn.h"

/////////////////////////////////////////////////////////////////////////////
// CGridDlg dialog

class CGridDlg : public CDialog
{
// Construction
public:
	void LoadProfile();
	void SaveProfile();
	CGridDlg(CWnd* pParent = NULL);   // standard constructor

	//SECWellButton m_colorBtn1;
	//SECWellButton m_colorBtn2;

	CButtonColor	m_colorBtn1;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	CButtonColor	m_colorBtn2;
	COLORREF m_color1, m_color2;
// Dialog Data
	//{{AFX_DATA(CGridDlg)
	enum { IDD = IDD_GRID_DLG };
	CComboBox	m_divideCombo;
	double	m_space;
	int		m_divide;
	int		m_drawmethod;
	int		m_count;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGridDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CGridDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnDrawRadio1();
	afx_msg void OnDrawRadio2();
	afx_msg void OnDrawRadio3();
	afx_msg void OnSelchangeDivideCombo();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedColorWell1();
	afx_msg void OnBnClickedColorWell2();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_GRIDDLG_H__0B0C30A3_5454_11D2_8DD1_0000C05171EC__INCLUDED_)
