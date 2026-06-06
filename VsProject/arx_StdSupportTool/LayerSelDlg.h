#pragma once


#include "resource.h"
#include "ReportCtrl.h"
#include "Std_LayerDB.h"

// LayerSelDlg dialog

class LayerSelDlg : public CDialog
{
	DECLARE_DYNAMIC(LayerSelDlg)

public:
	LayerSelDlg(int mode = 0, CWnd* pParent = NULL);   // standard constructor
	virtual ~LayerSelDlg();

	CReportCtrl m_SLayListCtrl;
	
	int         m_iExeMode;
	StdLayList  m_stdLayList;
	StdLayList  m_SelLayerList;

	void SetSTListData(CString sGroup1, CString sGroup2, BOOL binit = false);
	BOOL InitStdLayerList();

// Dialog Data
	enum { IDD = IDD_LAYER_SELECT_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnOK();

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnNMDblclkListStlay(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnCbnSelchangeCbBig();
	afx_msg void OnCbnSelchangeCbMid();
};
