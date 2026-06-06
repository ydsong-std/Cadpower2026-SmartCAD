#if !defined(AFX_LAYERCONTROLDLG_H__D25DC161_5F92_11D3_BD6D_004845807D0F__INCLUDED_)
#define AFX_LAYERCONTROLDLG_H__D25DC161_5F92_11D3_BD6D_004845807D0F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LayerControlDlg.h : header file
//Page////////////////////////
#include "layerconvertdlg.h"
#include "layereditdlg.h"
#include "layersetupChangedlg.h"
//

/////////////////////////////////////////////////////////////////////////////
// CLayerControlDlg

class CLayerControlDlg : public CPropertySheet
{
	DECLARE_DYNAMIC(CLayerControlDlg)

// Construction
public:
	CLayerControlDlg(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CLayerControlDlg(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

	CLayerConvertDlg m_page1;
	CLayerEditDlg	m_page2;
	CLayerSetupChangeDlg m_page3;

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLayerControlDlg)
	public:
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CLayerControlDlg();

	// Generated message map functions
protected:
	//{{AFX_MSG(CLayerControlDlg)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LAYERCONTROLDLG_H__D25DC161_5F92_11D3_BD6D_004845807D0F__INCLUDED_)
