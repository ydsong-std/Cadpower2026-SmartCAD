//-----------------------------------------------------------------------------
#ifndef ARX__CPUITABCONFIG_H__20021001_162554
#define ARX__CPUITABCONFIG_H__20021001_162554

//-----------------------------------------------------------------------------
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "ListCtrlEX.h"

//-----------------------------------------------------------------------------
class CCpUiTabConfig : public CAcUiTabChildDialog {
	DECLARE_DYNAMIC (CCpUiTabConfig)

public:
	CCpUiTabConfig (CWnd *pParent =NULL, HINSTANCE hDialogResource =NULL) ;

	virtual void OnTabActivation (BOOL bActivate) ;
	virtual BOOL OnTabChanging () ;
	virtual void OnMainDialogOK () ;
	virtual void OnInitDialogFinish () ;

	BOOL InitCombo(int nCtrlID, CString strExts);
	BOOL InitComboMenu(int nCtrlID);
	BOOL GetListData();
	BOOL PutListData();
	BOOL Retrieve();
	BOOL Save();

public:
	//{{AFX_DATA(CCpUiTabConfig)
	enum { IDD = IDD_TAB_CONFIG1 };
	CListCtrlEx	m_lcSysVar;
	int		m_nStartMode;
	CString	m_strPaper;
	BOOL	m_bMenuLoad;
	double	m_dScale;
	CString	m_strLayerF;
	CString	m_strLineTypeF;
	CString	m_strTextStyleF;
	CString	m_strDimStyleF;
	BOOL	m_bWorkPanel;
	int		m_nPrecision;
	int		m_nUnits;
	CString	m_strLibPath;
	CString	m_strHatchPatF;
	int		m_nFormOption;
	BOOL	m_bMDITab;
	CString	m_strMenuName;
	BOOL	m_bFormLoad;
	CString	m_strFormName;
	BOOL	m_bShowAttDlg;	//-- by iknow... 2003.09.03 --//
	BOOL    m_bAlways;      //-- by ryu... 2008.03.18 --//
	//}}AFX_DATA

	//{{AFX_VIRTUAL(CCpUiTabConfig)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

protected:
	CString m_strCurProfile;
	static const TCHAR m_szINIFile[];  
	CStringList m_lstDelItem;

	//{{AFX_MSG(CCpUiTabConfig)
	afx_msg void OnButtonAddsysvar();
	afx_msg void OnButtonDelsysvar();
	afx_msg void OnEndlabeleditListSysvar(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnButtonFormex();
	afx_msg void OnButtonLibex();
	afx_msg void OnButtonCheckAlways();

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
} ;

//////////////////////////////////////////////////////////////////////////////
//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif //----- ARX__CPUITABCONFIG_H__20021001_162554
