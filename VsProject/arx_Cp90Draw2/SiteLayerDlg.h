#if !defined(AFX_SITELAYERDLG_H__BDEB6544_AEB5_11D2_8B60_CDEC330E6EEF__INCLUDED_)
#define AFX_SITELAYERDLG_H__BDEB6544_AEB5_11D2_8B60_CDEC330E6EEF__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// SiteLayerDlg.h : header file
//

#include "Resource.h"
//#include "SXButton.h"
//#include "cbbutton.h"	//-- by iknow... 2006.5.15 --//
//#include "colorbtn.h"

/////////////////////////////////////////////////////////////////////////////
// CSiteLayerDlg dialog

class CSiteLayerDlg : public CDialog
{
// Construction
public:
	CSiteLayerDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSiteLayerDlg)
	enum { IDD = IDD_SITE_LAYER_DLG };
	//CSXButton	m_Image;
	CCBButton	m_Image;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSiteLayerDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL				InitImage();
	BOOL				InitSitLayer();
	BOOL				InitSitColor();
	BOOL				InitTexLayer();
	BOOL				InitTexColor();

	// Generated message map functions
	//{{AFX_MSG(CSiteLayerDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeSiteSitLayer();
	afx_msg void OnSelchangeSiteTexLayer();
	afx_msg void OnSiteSitColor();
	afx_msg void OnSiteTexColor();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CButtonColor		m_SitColor;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	CButtonColor		m_TexColor;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SITELAYERDLG_H__BDEB6544_AEB5_11D2_8B60_CDEC330E6EEF__INCLUDED_)
