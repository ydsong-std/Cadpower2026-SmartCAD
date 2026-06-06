#pragma once

#include "resource.h"
#include "ReportCtrl.h"

// WorkHistoryDlg dialog

class WorkHistoryDlg : public CDialog
{
	DECLARE_DYNAMIC(WorkHistoryDlg)

public:
	WorkHistoryDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~WorkHistoryDlg();

	CReportCtrl m_WorkListCtrl;
	RgButtonST  m_BtnAdd;
	RgButtonST  m_BtnInsert;
	RgButtonST  m_BtnDel;
	RgButtonST  m_BtnDrop;

	void InitList();
	void ResetList();
	
	bool InsertHistory(CString sFile, int index);

// Dialog Data
	enum { IDD = IDD_WORK_HISTORY };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

public:
	afx_msg void OnSize(UINT nType, int cx, int cy);

	afx_msg void OnBnClickedBtnAdd();
	afx_msg void OnBnClickedBtnInsert();
	afx_msg void OnBnClickedBtnDel();
	afx_msg void OnBnClickedBtnDrop();

	afx_msg void OnNMDblclkListStlay(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownWorkList(NMHDR *pNMHDR, LRESULT *pResult);
};

