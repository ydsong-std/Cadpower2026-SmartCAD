#if !defined(AFX_RUBBLESYMBOLDLG_H__D50559D6_3A3B_444A_A096_0262FD6DFAAF__INCLUDED_)
#define AFX_RUBBLESYMBOLDLG_H__D50559D6_3A3B_444A_A096_0262FD6DFAAF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// RubbleSymbolDlg.h : header file
//

//#include "AcadColorButton.h"
#include "ComboLayer.h"
#include "EditEx.h"

/////////////////////////////////////////////////////////////////////////////
// CRubbleSymbolDlg dialog

class CRubbleSymbolDlg : public CDialog
{
// Construction
public:
	CRubbleSymbolDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CRubbleSymbolDlg)
	enum { IDD = IDD_RUBBLESYMBOL_DLG };
	CEditEx	m_ecGap;
	CAcadColorButton2	m_bcColor;
	CComboLayer	m_cbLayer;
	int		m_nType;
	int		m_nAngle;
	//}}AFX_DATA

	CString m_strLayer;
	int m_nColor;
	double m_dGap;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRubbleSymbolDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HBITMAP m_hBmpTypeA, m_hBmpTypeB;

	// Generated message map functions
	//{{AFX_MSG(CRubbleSymbolDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnButtonHelp();
	//}}AFX_MSG
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_RUBBLESYMBOLDLG_H__D50559D6_3A3B_444A_A096_0262FD6DFAAF__INCLUDED_)
