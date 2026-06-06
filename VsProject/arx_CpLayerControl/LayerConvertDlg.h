#if !defined(AFX_LAYERCONVERTDLG_H__D25DC162_5F92_11D3_BD6D_004845807D0F__INCLUDED_)
#define AFX_LAYERCONVERTDLG_H__D25DC162_5F92_11D3_BD6D_004845807D0F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LayerConvertDlg.h : header file
#include "GfxListCtrl.h"
//#include "DoubleLinkList.hpp"
#include "ListCtrlEx.h"
//#include "BmpButton.h"	//-- by iknow... 2006.5.15 --//
#include "tlayer.h"
//

/////////////////////////////////////////////////////////////////////////////
// CLayerConvertDlg dialog

class CLayerConvertDlg : public CPropertyPage
{
	DECLARE_DYNCREATE(CLayerConvertDlg)

// Construction
public:
	void LoadInfo();
	void SaveInfo();
	void InitCurLayerList();
	void InitLayerList();
	void InitListCtrl();
	void InitLayerCombo();
	void InitBmpBtn();
	void GetTextCallback(int iIndex, int iSubItem, long lCode, CString& cs);


	CLayerConvertDlg();
	~CLayerConvertDlg();

	CBmpButton m_bmpbtn[3];
	CString m_curLayer;
	tDoubleLinkList<tLAYER> m_layerlist;

	BOOL m_Convert;
// Dialog Data
	//{{AFX_DATA(CLayerConvertDlg)
	enum { IDD = IDD_LAYER_CONVERT };
	CListCtrlEx	m_curlayerctrl;
	CGfxListCtrl	m_layerlistctrl;
	CComboBox	m_comboctrl;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CLayerConvertDlg)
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
	//{{AFX_MSG(CLayerConvertDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnGetdispinfoList1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnButtonBack();
	afx_msg void OnButtonClear();
	afx_msg void OnButtonSend();
	afx_msg void OnConvert();
	afx_msg void OnSelchangeLayercombo();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LAYERCONVERTDLG_H__D25DC162_5F92_11D3_BD6D_004845807D0F__INCLUDED_)
