#pragma once
#include "resource.h"
#include "afxwin.h"
#include "reportctrl.h"

# define MSG_SELCHANGE WM_USER + 1986

class CLegalPaletteDlg : public CDialog
{
	DECLARE_DYNAMIC(CLegalPaletteDlg)

public:
	CLegalPaletteDlg(CWnd* pParent = NULL);
	virtual ~CLegalPaletteDlg();

	enum { IDD = IDD_LEGAL_PALETTE_DLG };

	enum SELECTION_STAT 
	{
		kNone,
		kSingle,
		kMultiple,
		kError
	};

private:
	void           ShowLegalMenu();
	void           ClearStdList();
	void           ClearLegalityList();
	void           AddList(CReportCtrl* pCtrl, CString newItem);
	void           LoadStdList();
	void           LoadLegalityList();
	void           InitContol();
	void           InitGridCtrl();
	void           ResizeControls();
	void           ResizeColumns();
	bool           ExecuteCommand(CString cmdText);
	bool           ExecuteStdDraw(int nIndex);
	bool           ExecuteLegalityDraw(int nIndex);
	int            GetStdCurSel();
	int            GetLegalityCurSel();
	void           UpdatePaletteAtt();
	SELECTION_STAT GetSelectionStat();
	void           UpdateAtt();
	
	int      m_drawMode;
	
protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnTools();
	afx_msg void OnMenuStdManage();
	afx_msg void OnStdlayerChange();
	afx_msg void OnStdcheck();
	afx_msg void OnStdmake();
	afx_msg void OnEntlayerChange();
	afx_msg void OnCurlayerChange();
	afx_msg void OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnNMDblclkListStd(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg LRESULT OnSelChangeMessage(WPARAM wParam=0, LPARAM lParam=0);
	afx_msg void OnNMClickListStd(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMClickListLegality(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBtnRemove();
	afx_msg void OnNMDblclkListLegality(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBtnCheck();
	afx_msg void OnBnClickedBtnInspect();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	CButton m_btn_tools;
	CButton m_btn_remove;
	CButton m_btn_check;
	CButton m_btn_inspect;
	CReportCtrl m_report_std;
	CReportCtrl m_report_legality;
	CGridCtrl m_gridCtrl;
};
