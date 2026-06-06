#if !defined(AFX_BLOCKMGRDLG_H__EB528CE0_F3C9_4B82_81DE_1E40049B3590__INCLUDED_)
#define AFX_BLOCKMGRDLG_H__EB528CE0_F3C9_4B82_81DE_1E40049B3590__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// BlockMgrDlg.h : header file
//

#include "BlockIconListCtrl.h"
//#include "CBButton.h"
//#include "ComboStyle.h"
#include "ComboLayer.h"
//#include "AcadColorButton.h"

#include "DropTarget.h"

/////////////////////////////////////////////////////////////////////////////
// CBlockMgrDlg dialog

class CBlockMgrDlg : public CDialog
{
// Construction
public:
	CBlockMgrDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CBlockMgrDlg();

	void ClearData();
	void OnRadioCommon();
	void ShowCtrlOnTab(int nTab);
	void SetColorText();
	void SetColorLine();
	COleDataSource* generateDataSource(const CString& blockname);

// Dialog Data
	//{{AFX_DATA(CBlockMgrDlg)
	enum { IDD = IDD_DIALOG_MAIN };
	CAcadColorButton	m_bcLineColor;
	CComboLayer	m_cbLineLayer;
	CAcadColorButton	m_bcTextColor;
	CComboStyle	m_cbTextStyle;
	CComboLayer	m_cbTextLayer;
	CBlockIconListCtrl	m_lcBlock;
	CString	m_strRPLFrom;
	CString	m_strRPLTo;
	int		m_nSelCnt;
	int		m_rSelFlag;
	CString	m_strChgTo;
	int		m_nListOption;
	BOOL	m_bNested;
	double	m_dTextHeight;
	//}}AFX_DATA

	CCBButton m_bcSelAll;
	CCBButton m_bcSelExcept;
	CCBButton m_bcUnselAll;
	CCBButton m_bcIconView;
	CCBButton m_bcListView;
	CCBButton m_bcRPLToEx;
	CCBButton m_bcChgToEx;

	AcDbObjectIdArray m_idArrRPLFrom;
	AcDbObjectId m_idRPLTo;
	CString m_strRPLToPath;
	CString m_strRPLToBlock;
	AcDbObjectIdArray m_idArrChgFrom;
	AcDbObjectId m_idChgTo;
	CString m_strChgToPath;
	CString m_strChgToBlock;

	CString m_strOpenPath;

	// 타이틀 관련 변수를 따로 두면 좋겠지만...
	AcDbObjectId m_idTextStyle;
	CString m_strTextLayer;
	int m_nTextColor;
	CString m_strLineLayer;
	int m_nLineColor;

//	CDummyDropTarget m_DummyDropTarget; // 동일 대화상자 내에서 drag&drop을 구현할 경우 사용하도록 한다.

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBlockMgrDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL GetConfigData();
	BOOL SetConfigData();

	BOOL m_bIgnoreChg; // for a better operation of ListCtrl..

	// Generated message map functions
	//{{AFX_MSG(CBlockMgrDlg)
	virtual void OnCancel();
	virtual BOOL OnInitDialog();
	afx_msg void OnButtonPurge();
	afx_msg void OnButtonImport();
	afx_msg void OnButtonDelete();
	afx_msg void OnButtonPickfrom();
	afx_msg void OnButtonPickto();
	afx_msg void OnButtonReplace();
	afx_msg void OnButtonSelBR();
	afx_msg void OnButtonPick3();
	afx_msg void OnButtonChange();
	afx_msg void OnRadioListAttr1();
	afx_msg void OnRadioListAttr2();
	afx_msg void OnButtonRefresh();
	afx_msg void OnItemchangedListBlock(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRadioRplFrom();
	afx_msg void OnRadioRplTo();
	afx_msg void OnRadioChgTo();
	afx_msg void OnButtonInsert();
	afx_msg void OnSelchangeTabUtil(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnButtonPicktoex();
	afx_msg void OnButtonPick3ex();
	afx_msg void OnButtonColorText();
	afx_msg void OnButtonDrawTable();
	afx_msg void OnButtonSelAll();
	afx_msg void OnButtonUnselAll();
	afx_msg void OnButtonSelExcept();
	afx_msg void OnBegindragListBlock(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnButtonColorLine();
	//}}AFX_MSG
	afx_msg inline LRESULT onAcadKeepFocus(UINT_PTR, LONG_PTR) { return TRUE; } 	//-- by iknow... 2007.5.3 --//	x64 Migration
	afx_msg LRESULT OnStyleSelChanged(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BLOCKMGRDLG_H__EB528CE0_F3C9_4B82_81DE_1E40049B3590__INCLUDED_)
