#pragma once

#include "ListCtrlEX.h"
#include "RgExcelLib.h"

#include "resource.h"
#include "afxcmn.h"
// ImportExcelDlg 대화 상자입니다.

class ImportExcelDlg : public CDialog
{
	DECLARE_DYNAMIC(ImportExcelDlg)

public:
	ImportExcelDlg(int nTab, CListCtrlEx* pStructDataList, CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~ImportExcelDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_EXCEL_IMPORT_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();

	BOOL GetExcelFile();

	BOOL initListCtrl();
	BOOL SetListCtrl();
	BOOL CheckFormat();

public:
	RgExcelLib   m_xlsLib;

	CString      m_FilePath;
	CListCtrlEx	 m_ListCtrl;

	int          m_nTabMode;
	CListCtrlEx* m_pStructDataList;

public:
	afx_msg void OnBnClickedOk();
};
