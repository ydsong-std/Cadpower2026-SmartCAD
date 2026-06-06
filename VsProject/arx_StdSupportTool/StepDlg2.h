#pragma once

#include "resource.h"
#include "afxcmn.h"
#include "afxtempl.h"

#include "ReportCtrl.h"
#include "Std_LayerDB.h"
#include "afxwin.h"

class StepDlg2 : public CDialog
{
	DECLARE_DYNAMIC(StepDlg2)

public:
	StepDlg2(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~StepDlg2();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_STEP_DLG2 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnLvnBegindragListSlay(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnBegindragListClay(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnBnClickedBtnMapload();
	afx_msg void OnBnClickedBtnMapsave();
	afx_msg void OnBnClickedBtnSelrelease();
	afx_msg void OnBnClickedBtnAllrelease();
	afx_msg void OnBnClickedBtnMove();
	afx_msg void OnNMClickListSlay(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMClickListClay(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnPaint();

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	
public:
	CReportCtrl m_S_ListCtrl;
	CReportCtrl m_C_ListCtrl;
	RgButtonST m_BtnBasket;

	CWnd*             m_pParent;
	StdLayList        m_stdLayList;
	StdLayList        m_pSelLayList;
	RgStringArray     m_DwgPathList;
	
	void initData();
	BOOL SetCurListData(BOOL binit = false);
	void SetSelListData(BOOL binit = false);
	void ReleaseSelectedList(CListCtrl* pDragList, BOOL bAll = false);
	
	void GetLayerMapList(MapLayList* pLayMapList);
	//ListCtrl From ListCtrl Drag
	CReportCtrl*  m_pDragList;	//Which ListCtrl we are dragging FROM
	CReportCtrl*  m_pDropList;	//Which ListCtrl we are dropping ON
	CImageList* m_pDragImage;
	BOOL		m_bDragging;	//T during a drag operation
	int			m_nDragIndex;	//Index of selected item in the List we are dragging FROM
	int			m_nDropIndex;	//Index at which to drop item in the List we are dropping ON
	CWnd*		m_pDropWnd;		//Pointer to window we are dropping on (will be cast to CListCtrl* type)
	
	void DropItemOnListFromList(CListCtrl* pDragList, CListCtrl* pDropList);

};
