#pragma once

#include "resource.h"
#include "ReportCtrl.h"

class LineTypeDlg : public CDialog
{
	DECLARE_DYNAMIC(LineTypeDlg)

public:
	LineTypeDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~LineTypeDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_LINETYPE_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
	
	afx_msg void OnBnClickedBtnLinetype();
	afx_msg void OnLvnItemchangedListLinetype(NMHDR *pNMHDR, LRESULT *pResult);

public:
	CPoint m_post;
	CString m_sPreType;
	CString m_sNewType;

	RgButtonST m_BtnLineType;
	CReportCtrl m_LineTypeList;
	RgStringArray     m_ltypePathList;

public:
	BOOL SetLineTypeListData(BOOL binit = FALSE);
	BOOL linetyperead(CString sPath, RgStringArray& slist);
protected:
	virtual void OnOK();
public:
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};
