#if !defined(AFX_COORD2TEXTDLG_H__B968DDD3_8077_4797_9E3E_6227F5730852__INCLUDED_)
#define AFX_COORD2TEXTDLG_H__B968DDD3_8077_4797_9E3E_6227F5730852__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Coord2TextDlg.h : header file
//

#include "EditEx.h"
//#include "AcadColorButton.h"
//#include "ComboStyle.h"
#include "ComboLayer.h"

/////////////////////////////////////////////////////////////////////////////
// CCoord2TextDlg dialog

class CCoord2TextDlg : public CDialog
{
// Construction
public:
	CCoord2TextDlg(CWnd* pParent = NULL);   // standard constructor

	BOOL ChangeWindowSize(BOOL bDetail);

// Dialog Data
	//{{AFX_DATA(CCoord2TextDlg)
	enum { IDD = IDD_COORD2TEXT_DLG };
	CComboStyle	m_cbTextStyle;
	CComboLayer	m_cbLayer;
	CAcadColorButton2	m_bcColor;
	CEditEx	m_ecLineGap;
	CEditEx	m_ecTextSize;
	CString	m_strTextFormat;
	BOOL	m_bPosMark;
	CString	m_strTextAlign;
	int		m_nTextPrec;
	//}}AFX_DATA

	static BOOL m_bDetail;

	double	m_dTextSize;
	double	m_dLineGap;
	AcDbObjectId m_idStyle;
	CString m_strLayer;
	int m_nColor;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCoord2TextDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CCoord2TextDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnButtonMoreOpt();
	virtual void OnOK();
	//}}AFX_MSG
	//afx_msg void OnButtonHelp();
	afx_msg LRESULT OnStyleSelChanged(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonInit();
};

bool ExtractJustify(const TCHAR* strJustify, enum AcDb::TextHorzMode &eHorzMode, enum AcDb::TextVertMode &eVertMode);	
bool GenJustify(enum AcDb::TextHorzMode eHorzMode, enum AcDb::TextVertMode eVertMode, TCHAR* strJustify);	

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COORD2TEXTDLG_H__B968DDD3_8077_4797_9E3E_6227F5730852__INCLUDED_)
