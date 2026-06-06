#pragma once

#include "ReportCtrl.h"
#include "Std_LayerDB.h"

#include "Resource.h"
#include "afxwin.h"
#include "afxcmn.h"
//#include "c:\program files\microsoft visual studio 8\vc\atlmfc\include\afxcmn.h"

class StandardInspectionDlg : public CDialog
{
	DECLARE_DYNAMIC(StandardInspectionDlg)

public:
	StandardInspectionDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~StandardInspectionDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_STANDARD_INSPECTION_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual void OnOK();

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
	
	afx_msg void OnBnClickedOpt1();
	afx_msg void OnBnClickedOpt2();
	afx_msg void OnBnClickedOpt3();
	afx_msg void OnBnClickedBtnFile();

public:
	CReportCtrl			  m_DwgListCtrl;
	RgButtonST			  m_BtnFile;
	BOOL			      m_FileOpt;
	CString               m_FilePath;
	
	BOOL                  m_chkLayer;
	BOOL                  m_chkSymbol;

	StdInspectList        m_InspectBlockList;
	StdInspectList        m_InspectLayerList;

	RgProgressWnd*  m_pWndProgress;
	void StartProgressWnd(int total, CString title, CString message);
	void SetProgressMessage(CString message);
	void EndProgressWnd();

	void SetChangeOption(int iOpt);
	void SetDWGListData(BOOL binit = false);
	void SetFindDwgFile(CString sPath, RgStringArray* sDwgList);

	BOOL Inspection();
	BOOL InspectionDataBase(AcDbDatabase* pDataBase, CString sDwgName, RgFileCtrl& file);
	BOOL InspectionBlockTable(AcDbDatabase* pDataBase, CString sDwgName, RgFileCtrl& file);
	BOOL InspectionLayerTable(AcDbDatabase* pDataBase, CString sDwgName, RgFileCtrl& file);
	BOOL InspectionEntity(AcDbBlockTableRecord* pBTR, CString sDwgName, RgFileCtrl& file);

	BOOL InspectionLayer(CString sLayer);
	BOOL InspectionSymbol(CString sBlock);

};
