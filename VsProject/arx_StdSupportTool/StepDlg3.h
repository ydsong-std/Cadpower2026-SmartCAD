#pragma once

#include "resource.h"
#include "afxcmn.h"
#include "afxtempl.h"

#include "ReportCtrl.h"
#include "Std_LayerDB.h"
#include "afxwin.h"

class StepDlg3 : public CDialog
{
	DECLARE_DYNAMIC(StepDlg3)

public:
	StepDlg3(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~StepDlg3();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_STEP_DLG3 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	afx_msg void OnPaint();
	afx_msg void OnNMClickListLinetype(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMClickListClay(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBtnColor();
	afx_msg void OnBnClickedBtnLinetype();
	afx_msg void OnBnClickedBtnAppend();

public:
	CAcadColorButton  m_BtnColor;
	RgButtonST        m_BtnLineType;

	CWnd*             m_pParent;
	StdLayList        m_stdLayList;
	MapLayList		  m_LayMapList;
	RgStringArray     m_DwgPathList;
	
	int               m_iColor;
	
	RgStringArray     m_ltypePathList;

	CReportCtrl		  m_MapListCtrl;
	CReportCtrl       m_LineTypeList;

	void initData();
	BOOL SetMapListData(BOOL binit = false);
	BOOL SetLineTypeListData(BOOL binit = false);
	void SetColor(CAcadColorButton& rCButn, int nClr);
	BOOL linetyperead(CString sPath, RgStringArray& slist);

};
