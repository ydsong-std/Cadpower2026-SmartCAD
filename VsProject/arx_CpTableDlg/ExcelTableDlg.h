#if !defined(AFX_EXCELTABLEDLG_H__F0B089CC_27EC_475A_B4A3_DEBCBDF442D4__INCLUDED_)
#define AFX_EXCELTABLEDLG_H__F0B089CC_27EC_475A_B4A3_DEBCBDF442D4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ExcelTableDlg.h : header file
//

#include "SXButton.h"
#include "ComboLayer.h"

//#include "ComboStyle.h"

//#include "AcadColorButton.h"	//-- by iknow... 2006.5.4 --//

#include "EditEx.h"

#include "TableFunc.h"

/////////////////////////////////////////////////////////////////////////////
// CExcelTableDlg dialog

class CExcelTableDlg : public CDialog
{
// Construction
public:
	CExcelTableDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CExcelTableDlg();

	BOOL InitForExcel();
	void SetLineColor();
	void SetTextColor();
	BOOL PutToTable();
	CString Gen2String(VARIANT* pVar);
	long GenHAlign(VARIANT* pAlign);
	long GenVAlign(VARIANT* pAlign);
	BOOL ResetTable();

	void SetExcelVersion(int nVersion) { m_nExcelVersion = nVersion; }
	void SetTable(ladoTable* pTable) { m_pTable = pTable; }

	BOOL LoadProfile();
	BOOL SaveProfile();

// Dialog Data
	//{{AFX_DATA(CExcelTableDlg)
	enum { IDD = IDD_DIALOG_EXCELTABLE };
	CEditEx	m_ecRangeTo;
	CEditEx	m_ecRangeFrom;
	CSXButton	m_bcExcelOpen;
	CComboLayer	m_cbLayer;
	CComboStyle	m_cbTextStyle;
	CAcadColorButton	m_bcTextColor;
	CAcadColorButton	m_bcLineColor;
	BOOL	m_bDrawTitle;
	CString	m_strExcelSource;
	UINT	m_nTitleRow;
	BOOL	m_bSelRange;
	CString	m_strRangeFrom;
	CString	m_strRangeTo;
	double	m_dTextHeight;
	double	m_dHMargin;
	double	m_dVMargin;
	int		m_nSheetIndex;
	//}}AFX_DATA

	int m_nLineColor;
	int m_nTextColor;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CExcelTableDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	ladoTable* m_pTable;
	COleDispatchDriver* m_pDispApp;
	COleDispatchDriver* pDispApp; // for Preview...
//	COleDispatchDriver* m_pDispSheet;
	int m_nExcelVersion; // ¾È¾´´Ù...
//	BOOL m_bExcelOpen;
	CString m_strOldSource;

	// Generated message map functions
	//{{AFX_MSG(CExcelTableDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnButtonExcelbrowse();
	afx_msg void OnButtonExcelopen();
	afx_msg void OnButtonLinecolor();
	afx_msg void OnButtonTextcolor();
	afx_msg void OnCheckRange();
	afx_msg void OnCheckTitle();
	virtual void OnOK();
	virtual void OnCancel();
	//}}AFX_MSG
	afx_msg LRESULT OnStyleSelChanged(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EXCELTABLEDLG_H__F0B089CC_27EC_475A_B4A3_DEBCBDF442D4__INCLUDED_)
