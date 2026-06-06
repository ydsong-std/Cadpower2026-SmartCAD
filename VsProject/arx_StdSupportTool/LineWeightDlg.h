#pragma once

#include "resource.h"
#include "ReportCtrl.h"

class LineWeightDlg : public CDialog
{
	DECLARE_DYNAMIC(LineWeightDlg)

public:
	LineWeightDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~LineWeightDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_LINEWEIGHT_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	CPoint m_post;
	CString m_sPreWeight;
	CString m_sNewWeight;

	CReportCtrl m_LineWeightList;
public:
	virtual BOOL OnInitDialog();
	BOOL SetLineWeightListData(BOOL binit = FALSE);
public:
	afx_msg void OnLvnItemchangedListLineweight(NMHDR *pNMHDR, LRESULT *pResult);
protected:
	virtual void OnOK();
};
