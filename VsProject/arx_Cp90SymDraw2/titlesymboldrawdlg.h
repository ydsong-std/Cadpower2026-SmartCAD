#if !defined(AFX_TITLESYMBOLDRAWDLG_H__946CEDC1_D86C_11D2_9096_0060B0B5648C__INCLUDED_)
#define AFX_TITLESYMBOLDRAWDLG_H__946CEDC1_D86C_11D2_9096_0060B0B5648C__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// titlesymboldrawdlg.h : header file
//

#include "Resource.h"
//#include "CBButton.h"
//#include "ColorBtn.h"

/////////////////////////////////////////////////////////////////////////////
// CTitleSymbolDrawDlg dialog

class CTitleSymbolDrawDlg : public CDialog
{
// Construction
public:
	CTitleSymbolDrawDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTitleSymbolDrawDlg)
	enum { IDD = IDD_TITLE_SYMBOL_DRAW_DLG };
	int		m_nType;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTitleSymbolDrawDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL						InitImage();
	BOOL						InitTextStyle();
	BOOL						InitOption();
	BOOL						InitLayerColor();
	BOOL						InitData();

	// Generated message map functions
	//{{AFX_MSG(CTitleSymbolDrawDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeTitStyleList();
	afx_msg void OnChangeTitTextHeight();
	afx_msg void OnChangeTitCircleDiameter();
	afx_msg void OnChangeTitDrawingCode();
	afx_msg void OnChangeTitDrawingNum();
	afx_msg void OnChangeTitDrawingName();
	afx_msg void OnSelchangeTitSymbolLayer();
	afx_msg void OnTitSymbolColor();
	afx_msg void OnSelchangeTitTextLayer();
	afx_msg void OnTitTextColor();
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

#endif // !defined(AFX_TITLESYMBOLDRAWDLG_H__946CEDC1_D86C_11D2_9096_0060B0B5648C__INCLUDED_)
