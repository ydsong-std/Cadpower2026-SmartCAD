//////////////////////////////////////////////////////////////
//
// 'Cp90Calc' Project
//
// 
//	2002/02/08  by iknow
//
//
// Release 1 :
// Release 2 :
// ...

#if !defined(AFX_CPCALCDLG_H__BF72673E_44F1_422F_AB2A_E9EE70CD0382__INCLUDED_)
#define AFX_CPCALCDLG_H__BF72673E_44F1_422F_AB2A_E9EE70CD0382__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// CPcalcDlg.h : header file
//

#include "stdafx.h"
#include "resource.h"
//#include "adui.h"


/////////////////////////////////////////////////////////////////////////////
// CCpCalcDlg dialog

#ifndef WM_ACAD_KEEPFOCUS
#define WM_ACAD_KEEPFOCUS       (1001)
#endif


class CCpCalcDlg : public CDialog
{
// Construction
public:	
	void setDecimalVal();
	bool focusAtEdit();
	void OnBack();

	void saveCaretPos();
	void restoreCaretPos();

	BOOL calcFormula();
	void replaceOrSend(TCHAR ch);
	void simulateClick(UINT id);
	void sendChar(TCHAR ch);
	void setFocusAtFormula();

	void replaceString(CString& string, TCHAR c_old, TCHAR c_new);
	bool stringHasChar(CString& string, TCHAR ch);
	void caretMove2End();
	bool addstring(CString& strItem);	//-- by iknow... 2004.03.02 --//
	int  LoadTxtStyle(CString& txtstyle);
	void LoadProfile();
	void SaveProfile();
	CCpCalcDlg(CWnd* pParent = NULL);   // standard constructor

	CString	m_txtstyle;
	
	CPoint point;

// Dialog Data
	//{{AFX_DATA(CCpCalcDlg)
	enum { IDD = IDD_CALC_MAINDLG };
	CComboBox	cmb_txtstyle;
	CSpinButtonCtrl	m_spinCtrl;
	int		m_edt_decimal;   
	double	m_txtheight;
	BOOL    m_chk_comma;
	BOOL	m_chk_style;	
	CString	m_formula;
	CString	m_result;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCpCalcDlg)
	public:

	virtual BOOL PreTranslateMessage(MSG* pMsg);

//	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
//	virtual BOOL Create( CWnd* pParent );

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	virtual void PostNcDestroy( );
	// Generated message map functions
	//{{AFX_MSG(CCpCalcDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPlus();
	afx_msg void OnMinus();
	afx_msg void OnTime();
	afx_msg void OnDivide();	
	afx_msg void OnEqual();
	afx_msg void OnOpen();
	afx_msg void OnClose();
	afx_msg void OnClear();
	afx_msg void OnOk();
	virtual void OnCancel();
	afx_msg void OnTextSelect();
	afx_msg void OnTextOut();
	afx_msg void OnChkStyle();
	afx_msg inline LRESULT onAcadKeepFocus(UINT_PTR, LONG_PTR) { return TRUE; } 	//-- by iknow... 2007.5.3 --//	x64 Migration
	afx_msg void OnChkComma();
	afx_msg void OnChangeEdtFormula();
	afx_msg void OnSelchangeCmbTxtstyle();
	afx_msg void OnChangeEdtTxtheight();
	afx_msg void OnDeltaposSpinDecimal(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnKillfocusEdtFormula();
	afx_msg void OnSetfocusEdtFormula();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

extern CCpCalcDlg* _dlg;

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPCALCDLG_H__BF72673E_44F1_422F_AB2A_E9EE70CD0382__INCLUDED_)
