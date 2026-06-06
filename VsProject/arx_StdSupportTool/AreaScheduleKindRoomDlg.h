#pragma once


#include "resource.h"
#include "ToolsMan.h"

class AreaScheduleKindRoomDlg : public CDialog
{
	DECLARE_DYNAMIC(AreaScheduleKindRoomDlg)

public:
	AreaScheduleKindRoomDlg(UpdData* pData, CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~AreaScheduleKindRoomDlg();

	void InitAreaList();
	void LoadAreaList();
	void SaveAreaList();
	void LoadRoomNameList();
	void SaveRoomNameList();
	void InitTextStyle();
	void InitLayer();

	void SetData();
	BOOL GetData(BOOL bMsg);

	void TypeChange(BOOL bType);

// 대화 상자 데이터입니다.
	enum { IDD = IDD_AREA_SCHDULE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_AcList;
	CComboBox m_RoomNameCombo;
	CComboBox m_TextStyleCombo;
	CComboBox m_TLayerCombo;
	CComboBox m_SLayerCombo;

	BOOL m_Type;
	CString m_AS_Name;
	CString m_AS_Area1;
	CString m_AS_Area2;
	CString m_SN_Name;
	CString m_TSize;
	CString m_TPCS;
	CString m_SSizeW;
	CString m_SSizeH;

	CBitmap m_TypeImg;

	UpdData* m_pData;

public:
	virtual BOOL OnInitDialog();	
	afx_msg void OnNMClickAcList(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBtnAcAdd();
	afx_msg void OnBnClickedBtnAcMod();
	afx_msg void OnBnClickedBtnAcDel();
	afx_msg void OnBnClickedBtnAcGet();
	afx_msg void OnCbnSelchangeCbSnName();
	afx_msg void OnBnClickedBtnSnAdd();
	afx_msg void OnBnClickedBtnSnMod();
	afx_msg void OnBnClickedBtnSnDel();
	afx_msg void OnDeltaposSpinTsize(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpinSsizeW(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpinSsizeH(NMHDR *pNMHDR, LRESULT *pResult);	
	afx_msg void OnDeltaposSpinTpcs(NMHDR *pNMHDR, LRESULT *pResult);

public:
	afx_msg void OnBnClickedRadType1();
	afx_msg void OnBnClickedRadType2();
	afx_msg void OnBnClickedOk();
};
