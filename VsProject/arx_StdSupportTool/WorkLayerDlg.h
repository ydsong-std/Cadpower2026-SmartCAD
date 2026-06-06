#pragma once

#include "resource.h"
#include "Std_LayerDB.h"
#include "SplitterControl.h"

#define DWG_CHANGE_MESSAGE WM_USER+1000


void sdtRefreshDisplay();

class WorkLayerDlg : public CDialog
{
	DECLARE_DYNAMIC(WorkLayerDlg)

public:
	WorkLayerDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~WorkLayerDlg();
	
// Dialog Data
	enum { IDD = IDD_WORK_LAYER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	StdLayList m_DBList; //표준 레이어 리스트 

public:
	RgTreeCtrlExt m_TreeCtrl; //레이어 그룹 트리
	CGridCtrl	  m_GridCtrl; //그룹별 레이어 리스트 
	RgButtonST    m_BtnCur;   //현재 레이어 설정 버튼
	RgButtonST    m_BtnOff;   //끄기 레이어 설정 버튼
	RgButtonST    m_BtnFre;   //동결 레이어 설정 버튼 
	RgButtonST    m_BtnLoc;   //잠금 레이어 설정 버튼
	
	CSplitterControl m_hSplitBar;
	int				m_nDelta;

	CImageList    m_TreeImageList; //레이어 그룹 트리 이미지 리스트
	CImageList    m_GridImageList; //그룹별 레이어 리스트의 이미지 리스트

	void SetTreeCtrl();       //트리 컨트롤 설정               
	void initGridCtrl();      //레이어 리스트 초기화
	void SetGridCtrl(CString sTreePath); //해당 그룹의 레이어 리스트 설정

	BOOL ModifyLayerMessage(const AcDbObject* dbObj);//현재 레이어 정보가 변경 되었을때 메시지

	// 레이어 리스트 정보 설정
	BOOL SetLayerName(int row, CString sName, BOOL isDB = true);//레이어 이름
	BOOL SetLayerCurrent(int row, BOOL isDB = true);            //레이어 현재 상태
	BOOL SetLayerOn(int row, CString sOn, BOOL isDB = true);    //레이어 켜기 상태
	BOOL SetLayerFreeze(int row, CString sFreeze, BOOL isDB = true);//레이어 동결 상태
	BOOL SetLayerLock(int row, CString sLock, BOOL isDB = true);//레이어 잠금 상태
	BOOL SetLayerColor(int row, CString sColor, BOOL isDB = true);//레이어 색상 
	BOOL SetLayerColor(int row, AcCmColor AcCol, BOOL isDB = true);//레이어 색상
	BOOL SetLayerLinetype(int row, CString sLinetype, RgStringArray ltypePathList, BOOL isDB = true);//레이어 라인타입
	BOOL SetLayerLineWeight(int row, CString sLineWeight, BOOL isDB = true);//레이어 라인 두께
	BOOL SetLayerDoc(int row, CString sDoc, BOOL isDB = true);//기타 
	
	// 레이어 리스트 열 삽입, 추가
	BOOL SetRow(CString sName, RgStringArray pDataList, BOOL bStd=false);
	BOOL GridAddRow(AcDbLayerTableRecord* pDb);
	
	void ReSize();

public:
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg LRESULT OnDwgChangeMessage(WPARAM wParam=0, LPARAM lParam=0);
	afx_msg void OnTvnSelchangedTreeGroup(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnGridDblClick(NMHDR *pNotifyStruct, LRESULT* pResult); 
	afx_msg void OnBnClickedBtnCur();
	afx_msg void OnBnClickedBtnOff();
	afx_msg void OnBnClickedBtnFreeze();
	afx_msg void OnBnClickedBtnLock();
	afx_msg void OnBnClickedBtnMod();
	afx_msg void OnBnClickedBtnAdd();
	afx_msg void OnBnClickedBtnDel();
protected:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
};
