#if !defined(AFX_COMBOBIGFONT_H__C891B4E1_7981_11D2_8A3E_0000C0B28FD8__INCLUDED_)
#define AFX_COMBOBIGFONT_H__C891B4E1_7981_11D2_8A3E_0000C0B28FD8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ComboBigFont.h : header file
//

////////////////////////////////////////////////////////////////////////
//* Dialog.h Header file에 추가.
//*		//{{AFX_MSG(CTestDlg)
//* 	virtual BOOL OnInitDialog();
//* 	//}}AFX_MSG
//* 	afx_msg LRESULT OnBigFontSelChange(WPARAM wParam, LPARAM lParam);
//* 	DECLARE_MESSAGE_MAP()

//* Dialog.c file에 추가.
//*		BEGIN_MESSAGE_MAP(CTestDlg, CDialog)
//*			//{{AFX_MSG_MAP(CTestDlg)
//*		    //}}AFX_MSG_MAP
//* 		ON_MESSAGE(WM_COMBOBIGFONT_SELCHANGE, OnBigFontSelChange)
//*		END_MESSAGE_MAP()

//* Dialog.c file에 추가.
/*
LRESULT CTestDlg::OnBigFontSelChange(WPARAM wParam, LPARAM lParam) 
{
	CWnd *pCombo = (CWnd *)wParam;
	CString fontname = (char *)lParam;

	if (pCombo->GetDlgCtrlID()  == IDC_COMBO1_BIGFONT) {
		m_ProjectUniFont = fontname;
	}
	else if (pCombo->GetDlgCtrlID()  == IDC_COMBO2_BIGFONT) {
		m_BuildingUniFont = fontname;
	}
	return 0L;
}
*////////////////////////////////////////////////////////////////////////



#define WM_COMBOBIGFONT_SELCHANGE   WM_USER+376


/////////////////////////////////////////////////////////////////////////////
// CComboBigFont window

class CComboBigFont : public CComboBox
{
// Construction
public:
	CComboBigFont();

	void    Init(CString csCurFontName, CWnd *pParant);
	CString GetSelFontName() { return m_csCurFontName; };
	int		IsExistFont(CString csFont);

	CString  m_csCurFontName;

// Attributes
private:
	CWnd*    m_pParant;
	CBitmap* m_pBitmapAcadFont;

// Operations
private:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CComboBigFont)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	protected:
	virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CComboBigFont();

	// Generated message map functions
protected:
	//{{AFX_MSG(CComboBigFont)
	afx_msg void OnSelchange();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMBOBIGFONT_H__C891B4E1_7981_11D2_8A3E_0000C0B28FD8__INCLUDED_)
