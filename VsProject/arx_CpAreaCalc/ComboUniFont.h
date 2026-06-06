#if !defined(AFX_COMBOUNIFONT_H__B18F3603_7882_11D2_8A3E_0000C0B28FD8__INCLUDED_)
#define AFX_COMBOUNIFONT_H__B18F3603_7882_11D2_8A3E_0000C0B28FD8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ComboUniFont.h : header file
//

///////////////////////////////////////////////////////////////////////
//* Dialog.h Header file에 추가.
//*		//{{AFX_MSG(CTestDlg)
//* 	virtual BOOL OnInitDialog();
//* 	//}}AFX_MSG
//* 	afx_msg LRESULT OnUniFontSelChange(WPARAM wParam, LPARAM lParam);
//* 	DECLARE_MESSAGE_MAP()

//* Dialog.cpp file에 추가.
//*		BEGIN_MESSAGE_MAP(CTestDlg, CDialog)
//*			//{{AFX_MSG_MAP(CTestDlg)
//*		    //}}AFX_MSG_MAP
//* 		ON_MESSAGE(WM_COMBOUNIFONT_SELCHANGE, OnUniFontSelChange)
//*		END_MESSAGE_MAP()

//* Dialog.cpp file에 추가.
/*
LRESULT CTestDlg::OnUniFontSelChange(WPARAM wParam, LPARAM lParam) 
{
	CWnd *pCombo = (CWnd *)wParam;
	CString fontname = (char *)lParam;

	if (pCombo->GetDlgCtrlID()  == IDC_COMBO1_UNIFONT) {
		m_ProjectUniFont = fontname;
	}
	else if (pCombo->GetDlgCtrlID()  == IDC_COMBO2_UNIFONT) {
		m_BuildingUniFont = fontname;
	}
	return 0L;
}
*///////////////////////////////////////////////////////////////////

#include "ComboBigFont.h"

#define ID_TRUEFONT 0
#define ID_ACADFONT 1

#define WM_COMBOUNIFONT_SELCHANGE   WM_USER+375

/////////////////////////////////////////////////////////////////////////////
// CComboUniFont window

class CComboUniFont : public CComboBox
{
// Construction
public:
	CComboUniFont();

	void    Init(CString csCurFontName, UINT idComboBigFont, CWnd *pParant);
	CString GetSelFontName() { return m_csCurFontName; };
	int		IsExistFont(CString csFont);

// Attributes
private:
	CComboBigFont* m_pComboBigFont;
	BOOL     m_First;
	CString  m_csCurFontName;
	int      m_idType;
	UINT	 m_idComboBigFont;
	CWnd*	 m_pParant;
	CBitmap* m_pBitmapTrueFont;
	CBitmap* m_pBitmapAcadFont;

// Operations
private:
	void MakeAcadFontList();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CComboUniFont)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual int CompareItem(LPCOMPAREITEMSTRUCT lpCompareItemStruct);
	protected:
	virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CComboUniFont();

	// Generated message map functions
protected:
	//{{AFX_MSG(CComboUniFont)
	afx_msg void OnSelchange();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMBOUNIFONT_H__B18F3603_7882_11D2_8A3E_0000C0B28FD8__INCLUDED_)
