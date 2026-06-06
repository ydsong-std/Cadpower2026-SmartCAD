#if !defined(AFX_SITEDRAWDLG_H__BDEB6541_AEB5_11D2_8B60_CDEC330E6EEF__INCLUDED_)
#define AFX_SITEDRAWDLG_H__BDEB6541_AEB5_11D2_8B60_CDEC330E6EEF__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// SiteDrawDlg.h : header file
//

#include "Resource.h"
//#include "cbbutton.h"	//-- by iknow... 2006.5.15 --//

#define CROUND(a)    ((a>0)? floor(a+0.5): ceil(a-0.5))

//-- by iknow... 2006.5.9 --//
#define CROUNDN(a,n) (ROUND(a*pow((double)10,n))/pow((double)10,n))
//#define CROUNDN(a,n) (CROUND(a*pow(10,n))/pow(10,n))



#define PTM(py)  ( 3.305778512*py )
#define MTP(m2)  ( 0.302500605*m2 )
#define MTJ(m)   ( 3.300330033*m  )
#define JTM(j)   ( 0.303*j )

extern void
SiteDrawRun(void);

/////////////////////////////////////////////////////////////////////////////
// CSiteDrawDlg dialog

class CSiteDrawDlg : public CDialog
{
// Construction
public:
	CSiteDrawDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSiteDrawDlg)
	enum { IDD = IDD_SITE_DRAW_DLG };
	int		m_nMethod;
	int		m_nTable;
	BOOL	m_bRevision;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSiteDrawDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL				InitMethod();
	BOOL				InitTableType();
	BOOL				InitOption();
	BOOL				InitUnit();
	BOOL				InitTextStyle();
	BOOL				InitPrecision();

	// Generated message map functions
	//{{AFX_MSG(CSiteDrawDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSiteRevision();
	afx_msg void OnChangeSiteAreaM2();
	afx_msg void OnSiteM2();
	afx_msg void OnSitePyung();
	afx_msg void OnSelchangeSiteTextStyle();
	afx_msg void OnChangeSiteTextHeight();
	afx_msg void OnChangeSitePrecision();
	afx_msg void OnSiteLayercolor();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:	
	CCBButton			m_SelectButton[2];
	CCBButton			m_TableButton[2];
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SITEDRAWDLG_H__BDEB6541_AEB5_11D2_8B60_CDEC330E6EEF__INCLUDED_)
