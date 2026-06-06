#if !defined(AFX_GROUNDSYMBOLDLG_H__924AB90E_19E9_48C4_82E4_7990987CFC51__INCLUDED_)
#define AFX_GROUNDSYMBOLDLG_H__924AB90E_19E9_48C4_82E4_7990987CFC51__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// GroundSymbolDlg.h : header file
//

//#include "AcadColorButton.h"
#include "ComboLayer.h"
#include "EditEx.h"

/////////////////////////////////////////////////////////////////////////////
// CGroundSymbolDlg dialog

class CGroundSymbolDlg : public CDialog
{
// Construction
public:
	CGroundSymbolDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CGroundSymbolDlg)
	enum { IDD = IDD_GROUNDSYMBOL_DLG };
	CEditEx	m_ecGap;
	CAcadColorButton2	m_bcColor;
	CComboLayer	m_cbLayer;
	int		m_nAngle;
	//}}AFX_DATA

	CString m_strLayer;
	int m_nColor;
	double m_dGap;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGroundSymbolDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HBITMAP m_hBmp;

	// Generated message map functions
	//{{AFX_MSG(CGroundSymbolDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnButtonHelp();
	afx_msg void OnRadioOption();
	//}}AFX_MSG
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_GROUNDSYMBOLDLG_H__924AB90E_19E9_48C4_82E4_7990987CFC51__INCLUDED_)
