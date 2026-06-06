#if !defined(AFX_SECTIONSYMBOLDRAWDLG_H__280501C1_DB02_11D2_9096_0060B0B5648C__INCLUDED_)
#define AFX_SECTIONSYMBOLDRAWDLG_H__280501C1_DB02_11D2_9096_0060B0B5648C__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// SectionSymbolDrawDlg.h : header file
//

#include "Resource.h"
//#include "CBButton.h"
//#include "ColorBtn.h"

/////////////////////////////////////////////////////////////////////////////
// CSectionSymbolDrawDlg dialog

class CSectionSymbolDrawDlg : public CDialog
{
// Construction
public:
	CSectionSymbolDrawDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSectionSymbolDrawDlg)
	enum { IDD = IDD_SECTION_SYMBOL_DRAW_DLG };
	int		m_nType;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSectionSymbolDrawDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL						InitImage();
	BOOL						InitOption();
	BOOL						InitStyle();
	BOOL						InitLayerColor();

	// Generated message map functions
	//{{AFX_MSG(CSectionSymbolDrawDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeSedNum();
	afx_msg void OnChangeSedCode();
	afx_msg void OnChangeSedNo();
	afx_msg void OnChangeSedTextHeight();
	afx_msg void OnSelchangeSedTextStyle();
	afx_msg void OnSelchangeSedTxtLayer();
	afx_msg void OnSedTxtColor();
	afx_msg void OnSelchangeSedSymLayer();
	afx_msg void OnSedSymColor();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CCBButton				 m_Type[8];
	CButtonColor			m_SymColor;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	CButtonColor			m_TxtColor;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SECTIONSYMBOLDRAWDLG_H__280501C1_DB02_11D2_9096_0060B0B5648C__INCLUDED_)
