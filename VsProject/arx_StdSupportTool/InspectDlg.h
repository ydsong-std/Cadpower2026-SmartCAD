#pragma once
#include "resource.h"
#include "ReportCtrl.h"
#include "afxwin.h"

typedef struct {
	CString strHandle;		 // 핸들
	CString strLayerName;    // 레이어명
	CString strElementName;  // 도면요소
	bool    bIsClosed;       // 폐곡선 여부
	double  dArea;           // 면적
} INSPECT_DATA;

class CInspectDlg : public CDialog
{
	DECLARE_DYNAMIC(CInspectDlg)

public:
	CInspectDlg(CWnd* pParent = NULL);
	virtual ~CInspectDlg();

	enum { IDD = IDD_INSPECT_DLG };

private:
	void              LoadStdLayersList();
	void              LoadClosedLayersList();
	void              LoadXDATALayerList();
	void              InitContol();
	void              InsertRow(INSPECT_DATA data, bool bIsValid, CString strReason);
	void              Highlight(AcDbEntity* pEnt);
	void              UnHighlightLastObject();
	void              ZoomObject(DWORD dwSelIndex);
	bool              RefreshData();
	bool              CheckValidate(CString layerName);
	bool              GetAllObjectID(LPCTSTR layerName);
	int               XdataCheck(AcDbObjectId objID, CString layerName);
	bool              IsClosedLayer(LPCTSTR layerName);
	bool              IsClosedLine(AcDbPolyline* pPoly);
	
	RgStringArray     m_stdLayerArr;
	RgStringArray     m_closedLayerArr;
	RgStringArray     m_xdataLayerArr;
	AcDbObjectIdArray m_objIDArr;
	AcDbObjectId      m_lastHilightID;

	CReportCtrl       m_report;
	CImageList        m_checkImageList;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnNMDblclkReport(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedBtnZoom();
	afx_msg void OnBnClickedBtnCheck();

	CButton m_btn_zoom;
	CButton m_btn_check;
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnClose();
};
