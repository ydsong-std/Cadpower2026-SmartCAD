#if !defined(AFX_LAYERSETUPCHANGEDLG_H__BE7CD944_93AF_11D4_9FE4_004845807D0F__INCLUDED_)
#define AFX_LAYERSETUPCHANGEDLG_H__BE7CD944_93AF_11D4_9FE4_004845807D0F__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// LayerSetupChangeDlg.h : header file
//#include "bmpButton.h"	//-- by iknow... 2006.5.15 --//
#include "listctrlex.h"
#include "dbid.h"
#include "dbmain.h"
//

/////////////////////////////////////////////////////////////////////////////
// CLayerSetupChangeDlg dialog

class CLayerSetupChangeDlg : public CPropertyPage
{
	DECLARE_DYNCREATE(CLayerSetupChangeDlg)
// Construction
public:
	AcDbObjectId GetLinetypeId(CString linetype);
	void ChangeLayer(AcDbObjectId objId, CString layer, int Color, CString linetype);
	void CreateLayer(CString layer, int Color, CString linetype);
	void InitLayerList();
	void InitLayerCombo();
	CLayerSetupChangeDlg();   // standard constructor
	~CLayerSetupChangeDlg();

	CString m_curLayer;
	CBmpButton m_bmpbtn[2];
	CBmpButton m_ToolTip[6];
	CImageList m_StateImageList;
// Dialog Data
	//{{AFX_DATA(CLayerSetupChangeDlg)
	enum { IDD = IDD_CUR_DWG_LAYER_SET };
	CComboBox	m_comboctrl;
	CListCtrlEx	m_listctrl;
	int		m_source;
	int		m_worktype;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLayerSetupChangeDlg)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CLayerSetupChangeDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnLayerApply();
	afx_msg void OnSelAll();
	afx_msg void OnUnselAll();
	afx_msg void OnSelchangeLayername();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LAYERSETUPCHANGEDLG_H__BE7CD944_93AF_11D4_9FE4_004845807D0F__INCLUDED_)
