#if !defined(AFX_ELEVATIONSYMBOLDRAWDLG_H__92610501_DB89_11D2_9096_0060B0B5648C__INCLUDED_)
#define AFX_ELEVATIONSYMBOLDRAWDLG_H__92610501_DB89_11D2_9096_0060B0B5648C__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ElevationSymbolDrawDlg.h : header file
//

#include "Resource.h"
//#include "CBButton.h"
//#include "ColorBtn.h"

/////////////////////////////////////////////////////////////////////////////
// CElevationSymbolDrawDlg dialog

class CElevationSymbolDrawDlg : public CDialog
{
// Construction
public:
	CElevationSymbolDrawDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CElevationSymbolDrawDlg)
	enum { IDD = IDD_ELEVATION_SYMBOL_DRAW_DLG };
	int		m_nType;
	BOOL	m_bFill;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CElevationSymbolDrawDlg)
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
	//{{AFX_MSG(CElevationSymbolDrawDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeEsdDiameter();
	afx_msg void OnChangeEsdTextHeight();
	afx_msg void OnSelchangeEsdTextStyle();
	afx_msg void OnSelchangeEsdSymLayer();
	afx_msg void OnEsdSymColor();
	afx_msg void OnSelchangeEsdTxtLayer();
	afx_msg void OnEsdTxtColor();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CCBButton				 m_Type[4];
	CButtonColor			m_SymColor;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	CButtonColor			m_TxtColor;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ELEVATIONSYMBOLDRAWDLG_H__92610501_DB89_11D2_9096_0060B0B5648C__INCLUDED_)
