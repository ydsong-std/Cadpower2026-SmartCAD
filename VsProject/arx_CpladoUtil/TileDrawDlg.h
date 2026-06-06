#if !defined(AFX_TILEDRAWDLG_H__5F6D68D9_6F07_47BB_8903_FB617C76B31D__INCLUDED_)
#define AFX_TILEDRAWDLG_H__5F6D68D9_6F07_47BB_8903_FB617C76B31D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TileDrawDlg.h : header file
//

#include "EditEx.h"
//#include "AcadColorButton.h"
#include "ComboLayer.h"

/////////////////////////////////////////////////////////////////////////////
// CTileDrawDlg dialog

class CTileDrawDlg : public CDialog
{
// Construction
public:
	CTileDrawDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTileDrawDlg)
	enum { IDD = IDD_TILEDRAW_DLG };
	CAcadColorButton2	m_bcColorT;
	CAcadColorButton2	m_bcColorB;
	CComboLayer	m_cbLayerT;
	CComboLayer	m_cbLayerB;
	CEditEx	m_ecVertGap;
	CEditEx	m_ecHorzGap;
	BOOL	m_bBoundary;
	BOOL	m_bCenAlign;
	//}}AFX_DATA

	double m_dHorzGap, m_dVertGap;
	CString m_strLayerT, m_strLayerB;
	int m_nColorT, m_nColorB;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTileDrawDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HBITMAP m_hBmp;

	// Generated message map functions
	//{{AFX_MSG(CTileDrawDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnCheckOption();
	virtual void OnOK();
	afx_msg void OnButtonHelp();
	//}}AFX_MSG
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TILEDRAWDLG_H__5F6D68D9_6F07_47BB_8903_FB617C76B31D__INCLUDED_)
