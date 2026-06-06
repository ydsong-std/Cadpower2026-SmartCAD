#if !defined(AFX_LAYEREDITDLG_H__D25DC163_5F92_11D3_BD6D_004845807D0F__INCLUDED_)
#define AFX_LAYEREDITDLG_H__D25DC163_5F92_11D3_BD6D_004845807D0F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LayerEditDlg.h : header file
#include "GfxListCtrl.h" 
//#include "DoubleLinkList.hpp"
#include "tLayer.h"
//#include "BmpButton.h"	//-- by iknow... 2006.5.15 --//
//

/////////////////////////////////////////////////////////////////////////////
// CLayerEditDlg dialog

class CLayerEditDlg : public CPropertyPage
{
	DECLARE_DYNCREATE(CLayerEditDlg)

// Construction
public:
	void InitLineType();
	void InitLayerList();
	void InitListCtrl();
	void GetTextCallback(int iIndex, int iSubItem, long lCode, CString& cs);
	void SaveLayer();
	void InitLayerCombo();
	CLayerEditDlg();
	~CLayerEditDlg();

	CString m_curLayer;
	tDoubleLinkList<tLAYER> m_layerlist;
	tDoubleLinkList<tLINETYPE> m_linetypelist;
	BOOL m_Edited;
// Dialog Data
	//{{AFX_DATA(CLayerEditDlg)
	enum { IDD = IDD_LAYER_SET };
	CBmpButton	m_dellayer;
	CBmpButton	m_newlayer;
	CGfxListCtrl	m_layerlistctrl;
	CComboBox	m_comboctrl;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CLayerEditDlg)
	public:
	virtual void OnOK();
	virtual BOOL OnSetActive();
	virtual BOOL OnKillActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CLayerEditDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnGetdispinfoLayerlist(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangeLayername();
	afx_msg void OnDblclkLayerlist(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnCurlayer();
	afx_msg void OnMakelayer();
	afx_msg void OnNewlayer();
	afx_msg void OnDellayer();
	afx_msg void OnButtonSave();
	//}}AFX_MSG
	afx_msg LRESULT OnListExNotify(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnEndlabeleditList(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LAYEREDITDLG_H__D25DC163_5F92_11D3_BD6D_004845807D0F__INCLUDED_)
