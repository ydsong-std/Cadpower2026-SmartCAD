#if !defined(AFX_COLUMNLAYERDLG_H__F2461718_C269_11D2_9096_0060B0B5648C__INCLUDED_)
#define AFX_COLUMNLAYERDLG_H__F2461718_C269_11D2_9096_0060B0B5648C__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ColumnLayerDlg.h : header file
//

#include "resource.h"
//#include "colorbtn.h"
#include "sxbutton.h"

/////////////////////////////////////////////////////////////////////////////
// CColumnLayerDlg dialog
//#include "cbbutton.h"	//-- by iknow... 2006.5.15 --//

class CColumnLayerDlg : public CDialog
{
// Construction
public:
	CColumnLayerDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CColumnLayerDlg)
	enum { IDD = IDD_COLUMN_LAYERCOLOR };
	CCBButton m_LayerImage;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColumnLayerDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL					InitImage();
	BOOL					InitColLayer();
	BOOL					InitColColor();
	BOOL					InitFinLayer();
	BOOL					InitFinColor();
	BOOL					InitStlLayer();
	BOOL					InitStlColor();
	BOOL					InitHatLayer();
	BOOL					InitHatColor();

	void						SetColColor();
	void						SetFinColor();
	void						SetStlColor();
	void						SetHatColor();

	// Generated message map functions
	//{{AFX_MSG(CColumnLayerDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeColumnColLayer();
	afx_msg void OnSelchangeColumnFinLayer();
	afx_msg void OnSelchangeColumnStlLayer();
	afx_msg void OnSelchangeColumnHatLayer();
	afx_msg void OnColumnColColor();
	afx_msg void OnColumnFinColor();
	afx_msg void OnColumnStlColor();
	afx_msg void OnColumnHatColor();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CButtonColor		m_ColColor;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	CButtonColor		m_FinColor;
	CButtonColor		m_StlColor;
	CButtonColor		m_HatColor;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COLUMNLAYERDLG_H__F2461718_C269_11D2_9096_0060B0B5648C__INCLUDED_)
