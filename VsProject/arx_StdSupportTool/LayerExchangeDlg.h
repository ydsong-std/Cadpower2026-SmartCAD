#pragma once

#include "resource.h"
#include "afxcmn.h"
#include "afxtempl.h"

#include "ReportCtrl.h"
#include "Std_LayerDB.h"

class LayerExchangeDlg : public CDialog
{
	DECLARE_DYNAMIC(LayerExchangeDlg)

public:
	LayerExchangeDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~LayerExchangeDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_LAYER_EXCHANGE_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual void OnOK();

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	afx_msg void OnTcnSelchangeTabctrl(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnPaint();
public:
	int	m_curSubDlg;
	CTypedPtrArray<CObArray, CDialog*> m_dlgArray;
	CTabCtrl m_TabCtrl;

	StdLayList m_stdLayList;
	StdLayList m_selectLayList;
	RgStringArray m_sDwgPathList;
	MapLayList m_sMapLayList;
	
	RgProgressWnd*  m_pWndProgress;
	void StartProgressWnd(int total, CString title, CString message);
	void SetProgressMessage(CString message);
	void EndProgressWnd();

	BOOL InitStdLayerList();
	BOOL ChangeLayerStart();
	BOOL ChangeDataBaseLayer(AcDbDatabase* pDB, CReportCtrl* pMappingList, RgStringArray& LineTypePathList,
								int bCByLayer, int bLTByLayer, int bLWByLayer);
	BOOL ChangeBlockTableLayer(AcDbBlockTableRecord* pBTR, CReportCtrl* pMappingList, RgStringArray& LineTypePathList, AcDbDatabase* pDB,
								int bCByLayer, int bLTByLayer, int bLWByLayer);
	BOOL ChangeLayer(AcDbDatabase* pDb, CString layname, CString newlayname, CString newcolor, 
		CString newlinetype, CString newlineweight, RgStringArray& LineTypePathList);

};
