#pragma once

#include "resource.h"
#include "ReportCtrl.h"

#define DWG_CHANGE_MESSAGE WM_USER+1000

class WorkSelectDlg : public CDialog
{
	DECLARE_DYNAMIC(WorkSelectDlg)

public:
	WorkSelectDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~WorkSelectDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_WORK_SELECT };
	
public:
	RgStringArray m_EntityTypeList; //객체 타입 리스트

	CReportCtrl m_SelectListCtrl;   //결과 리스트 컨트롤
	AcDbObjectIdArray m_SelectEntList;   //결과 리스트에 대응되는 Entity 리스트 

	CAcadColorButton m_BtnColor;    //색상버튼
	BOOL m_optReNew;                //갱신옵션
	BOOL m_chkLayer;                //레이어 체크
	BOOL m_chkColor;                //색상 체크 
	BOOL m_chkLinetype;             //선 종류 체크
	BOOL m_chkEntity;               //객체 종류 체크
	BOOL m_chkBlock;                //블록 종류 체크
	BOOL m_chkDimension;            //치수 스타일 체크 
	BOOL m_chkText;                 //문자 스타일 체크 
	BOOL m_chkRevers;               //반전 
	BOOL m_chkSelect;               //결과
	 
	int m_iApplyRg;                 //적용범위 : 0=현재도면, 1=현재 모델/레이아웃, 2=선택된 객체
	int m_iEntity;                  //객체 타입 리스트 index
	int m_iColor;	                //색상 index 
public:
	BOOL load();                    //History load
	BOOL save();                    //History save

	void initOptions();             //선택옵션 초기화
	void initLayer();               //레이어 콤보 초기화  
	void initLineType();            //라인타입 콤보 초기화
	void initObjectType();          //객체 타입 콤보 초기화
	void initBlockType();           //블록 종류 콤보 초기화
	void initDimType();             //치수 스타일 콤보 초기화
	void initTextType();            //문자 스타일 콤보 초기화
	void InitList();                //리스트 컨트롤 헤더 초기화

	void SetSelectList(AcDbObjectIdArray& EntIdArr); //리스트 컨트롤에 객체 추가
	void SetColor(CAcadColorButton& rCButn, int nClr); //색상 버튼 설정
	
	void SelectEntity(AcDbObjectIdArray& SelIDArr); //객체 선택 

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg LRESULT OnDwgChangeMessage(WPARAM wParam=0, LPARAM lParam=0);
	afx_msg void OnNMDblclkListSelect(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedRadRenew1();
	afx_msg void OnBnClickedRadRenew2();
	afx_msg void OnBnClickedBtnRenew();
	afx_msg void OnBnClickedBtnSelect();
	afx_msg void OnBnClickedBtnColor();
	afx_msg void OnBnClickedChkLayer();
	afx_msg void OnBnClickedChkColor();
	afx_msg void OnBnClickedChkLine();
	afx_msg void OnBnClickedChkEntity();
	afx_msg void OnCbnSelchangeCbEntity();
	afx_msg void OnBnClickedChkBlock();
	afx_msg void OnBnClickedChkDim();
	afx_msg void OnBnClickedChkText();
	afx_msg void OnBnClickedChkSelect();
	afx_msg void OnBnClickedBtnOption();
};
