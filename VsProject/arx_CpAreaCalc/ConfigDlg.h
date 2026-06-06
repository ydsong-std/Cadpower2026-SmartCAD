#if !defined(AFX_CONFIGDLG_H__6D215042_CEE8_11D2_9E1C_D9873D64252D__INCLUDED_)
#define AFX_CONFIGDLG_H__6D215042_CEE8_11D2_9E1C_D9873D64252D__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ConfigDlg.h : header file
//

#include "ComboLayer.h"
//#include "ButtonColor.h"
#include "ComboUniFont.h"
#include "ComboBigFont.h"


/////////////////////////////////////////////////////////////////////////////
// CConfigDlg dialog

class CConfigDlg : public CDialog
{
// Construction
public:
	CConfigDlg(CWnd* pParent = NULL);   // standard constructor

	void Initialize();
	void SaveConfigIniValue();
	CString getPiString();

// Dialog Data
	//{{AFX_DATA(CConfigDlg)
	//}}AFX_DATA
	enum { IDD = IDD_DIALOG_CONFIG };
	CComboUniFont	m_ComboUniFont;
	CComboBigFont	m_ComboBigFont;
	CComboLayer		m_ComboLayerBoundary;
	CComboLayer		m_ComboLayerText;
	CComboLayer		m_ComboLayerLine;
	CButtonColor	m_BtnColorBoundary;	
	CButtonColor	m_BtnColorText;		
	CButtonColor	m_BtnColorLine;		
	BOOL	m_bRoundUpArea;
	BOOL	m_bRoundUpCalc;
	BOOL	m_bRoundUpSumArea;
	int		m_iDigitArea;
	int		m_iDigitCalc;
	int		m_iDigitSumArea;
	double	m_dTextHeight;
	double	m_dTextWidth;
	double	m_Pi;

	BOOL	m_bModified;
	int		m_iColorBoundary;
	int		m_iColorLine;
	int		m_iColorText;
	CString	m_sUniFont;
	CString	m_sBigFont;
	CString	m_sLayerBoundary;
	CString	m_sLayerLine;
	CString	m_sLayerText;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CConfigDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CConfigDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnColorLine();
	afx_msg void OnColorText();
	afx_msg void OnColorBoundary();
	afx_msg void OnButtonPi();
	//}}AFX_MSG
	afx_msg LRESULT OnUniFontSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnBigFontSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnLayerSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnColorSelChange(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

extern CConfigDlg  gConfig;

#endif // !defined(AFX_CONFIGDLG_H__6D215042_CEE8_11D2_9E1C_D9873D64252D__INCLUDED_)
