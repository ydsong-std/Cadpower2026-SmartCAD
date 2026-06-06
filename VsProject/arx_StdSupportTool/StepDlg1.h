#pragma once

#include "resource.h"
#include "afxcmn.h"
#include "afxtempl.h"

#include "ReportCtrl.h"
#include "Std_LayerDB.h"
#include "afxwin.h"

class StepDlg1 : public CDialog
{
	DECLARE_DYNAMIC(StepDlg1)

public:
	StepDlg1(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~StepDlg1();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_STEP_DLG1 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();

public: 
	CReportCtrl			  m_SListCtrl;
	CReportCtrl			  m_DwgListCtrl;
	CReportCtrl		      m_AListCtrl;
	BOOL			      m_FileOpt;
	CString               m_OrgPath;
	CString               m_NewPath;
	CString               m_PlusCode;
	RgButtonST            m_BtnBasket;
	RgButtonST			  m_BtnOrg;
	RgButtonST			  m_BtnNew;

	afx_msg void OnCbnSelchangeCbBig();
	afx_msg void OnCbnSelchangeCbMid();
	afx_msg void OnLvnBegindragListStlay(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnBnClickedBtnOrg();
	afx_msg void OnBnClickedBtnNew();
	afx_msg void OnBnClickedBtnMove();
	afx_msg void OnBnClickedOpt1();
	afx_msg void OnBnClickedOpt2();
	afx_msg void OnBnClickedOpt3();
	afx_msg void OnBnClickedBtnDel();
	afx_msg void OnBnClickedBtnAlldel();
	afx_msg void OnLvnBegindragListAplay(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkListDwg(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnPaint();

	virtual BOOL PreTranslateMessage(MSG* pMsg);

public:

	CWnd*                   m_pParent;
	StdLayList              m_pStdLayList;
	CImageList              m_ImageList;
	CReportCtrl*			m_pDragList;	//Which ListCtrl we are dragging FROM
	CReportCtrl*			m_pDropList;	//Which ListCtrl we are dropping ON

	CImageList*       m_pDragImage;
	BOOL		      m_bDragging;	//T during a drag operation
	int			      m_nDragIndex;	//Index of selected item in the List we are dragging FROM
	int			      m_nDropIndex;	//Index at which to drop item in the List we are dropping ON
	CWnd*		      m_pDropWnd;		//Pointer to window we are dropping on (will be cast to CListCtrl* type)
	
	void initData();
	void SetSTListData(CString sGroup1, CString sGroup2, BOOL binit = false);
	void SetDWGListData(BOOL binit = false);
	void SetALListData(BOOL binit = false);
	void SetChangeOption(int iOpt);
	void SetFindDwgFile(CString sPath, RgStringArray* sDwgList);
	int  GetSelectLayerList(StdLayList* pLayList);
	int  GetDwgPathList(RgStringArray* sDwgPathList);
	
	void DropItemOnListFromList(CListCtrl* pDragList, CListCtrl* pDropList);
	void DeleteSelectedList(CListCtrl* pDragList);
	
};
