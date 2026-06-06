#pragma once

#include "ReportCtrl.h"
#include "Std_LayerDB.h"

#include "resource.h"
#include "afxwin.h"
#include "afxcmn.h"

class LayerManDlg : public CDialog
{
	DECLARE_DYNAMIC(LayerManDlg)

public:
	LayerManDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~LayerManDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_LAYER_MGR_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();

	afx_msg void OnNMDblclkListStlay(NMHDR *pNMHDR, LRESULT *pResult);

	afx_msg void OnBnClickedBtnEdit();
	afx_msg void OnBnClickedBtnAdd();
	afx_msg void OnBnClickedBtnInsert();
	afx_msg void OnBnClickedBtnDel();
	afx_msg void OnCbnSelchangeCbBig();
	afx_msg void OnCbnSelchangeCbMid();

public:
	RgButtonST m_BtnEdit;
	RgButtonST m_BtnAdd;
	RgButtonST m_BtnInsert;
	RgButtonST m_BtnDel;

	CReportCtrl m_SLayListCtrl;
	
	CString    m_mapPath;
	StdLayList  m_stdLayList;

	void SetSTListData(CString sGroup1, CString sGroup2, BOOL binit = false);
	BOOL InitStdLayerList();
	
protected:
	virtual void OnOK();
};
