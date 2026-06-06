#if !defined(AFX_LINESYMBOLDRAWDLG_H__AD8A9841_DADB_11D2_9096_0060B0B5648C__INCLUDED_)
#define AFX_LINESYMBOLDRAWDLG_H__AD8A9841_DADB_11D2_9096_0060B0B5648C__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// LineSymbolDrawDlg.h : header file
//

#include "Resource.h"
//#include "CBButton.h"
//#include "ColorBtn.h"

/////////////////////////////////////////////////////////////////////////////
// CLineSymbolDrawDlg dialog

class CLineSymbolDrawDlg : public CDialog
{
// Construction
public:
	CLineSymbolDrawDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CLineSymbolDrawDlg)
	enum { IDD = IDD_LINE_SYMBOL_DRAW_DLG };
	int		m_nType;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLineSymbolDrawDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL						InitImage();
	BOOL						InitDist();
	BOOL						InitLayerColor();

	// Generated message map functions
	//{{AFX_MSG(CLineSymbolDrawDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnLsdImage1();
	afx_msg void OnLsdImage2();
	afx_msg void OnLsdImage3();
	afx_msg void OnLsdImage4();
	afx_msg void OnLsdImage5();
	afx_msg void OnChangeLsdDistA();
	afx_msg void OnChangeLsdDistB();
	afx_msg void OnChangeLsdDistC();
	afx_msg void OnChangeLsdDistD();
	afx_msg void OnSelchangeLsdLayer();
	afx_msg void OnLsdColor();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CCBButton				 m_Type[5];
	CButtonColor			m_SymColor;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LINESYMBOLDRAWDLG_H__AD8A9841_DADB_11D2_9096_0060B0B5648C__INCLUDED_)
