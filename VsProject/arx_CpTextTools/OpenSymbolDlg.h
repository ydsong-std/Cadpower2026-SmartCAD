#if !defined(AFX_OPENSYMBOLDLG_H__7D003B02_1EA2_11D5_ABB9_0060B0B5648C__INCLUDED_)
#define AFX_OPENSYMBOLDLG_H__7D003B02_1EA2_11D5_ABB9_0060B0B5648C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// OpenSymbolDlg.h : header file
//

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadColor.h"
//#include "extDxfLib.h"
//#include "AcadColorButton.h"

/////////////////////////////////////////////////////////////////////////////
// COpenSymbolDlg dialog

class COpenSymbolDlg : public CDialog
{
// Construction
public:
	void PutComboText();
	void InitComboText();
	void SaveVariable();
	void LoadVariable();
	void GetSymLayerColor(int & byLayer, int & byBlock);
	void GetTextLayerColor(int & byLayer, int & byBlock);
	void SetColor();
	COpenSymbolDlg(CWnd* pParent = NULL);   // standard constructor

	UINT m_TextColorIndex;
	UINT m_SymColorIndex;
// Dialog Data
	//{{AFX_DATA(COpenSymbolDlg)
	enum { IDD = IDD_OPENSYMBOL };
	CComboBox	m_cbTextStyle;
	CAcadColorButton	m_bnTextColor;
	CAcadColorButton	m_bnSymColor;
	CComboBox	m_cbTextLayer;
	CSpinButtonCtrl	m_sbSymNum;
	CComboBox	m_cbSymLayer;
	int	m_nSymNum;
	double	m_dSymSize;
	CString	m_sSymText;
	double	m_dTextSize;
	CString	m_sSymLayer;
	CString	m_sTextLayer;
	CString	m_sTextStyle;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(COpenSymbolDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(COpenSymbolDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSymbolColor();
	afx_msg void OnTextColor();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnSelchangeSymbolLayer();
	afx_msg void OnSelchangeTextLayer();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_OPENSYMBOLDLG_H__7D003B02_1EA2_11D5_ABB9_0060B0B5648C__INCLUDED_)
