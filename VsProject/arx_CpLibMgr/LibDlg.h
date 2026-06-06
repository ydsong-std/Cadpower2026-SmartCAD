#if !defined(AFX_LIBDLG_H__180799C1_82C2_4149_A076_E6054511EC25__INCLUDED_)
#define AFX_LIBDLG_H__180799C1_82C2_4149_A076_E6054511EC25__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LibDlg.h : header file
//

//#include "AcadColorButton.h"	//-- by iknow... 2006.5.15 --//
//#include "Tree.h"
//#include "DirTreeCtrl.h"
#include "ShellTree/ShellTreeCtrl.h"
#include "PathDisplay.h"
#include "ImageListCtrl.h"
#include "BlockIconListCtrl.h"
#include "DataNaming.h"

struct LAYERLIST {
	CString Name;
	int ByLayer;
	int ByBlock;
};

/////////////////////////////////////////////////////////////////////////////
// CLibDlg dialog

class CLibDlg : public CDialog
{
// Construction
public:
	CLibDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CLibDlg)
	enum { IDD = IDD_DIALOG_LIBMGR };
	//CDirTreeCtrl	m_tcDirectory;
	CShellTreeCtrl	m_tcDirectory;
	CListCtrl	m_lcXRecord;
	CBlockIconListCtrl	m_lcBlock;
	CComboBox	m_cbLayer;
	CAcadColorButton	m_bcColor;
	BOOL    m_bSpec;
	BOOL	m_bDirect;
	BOOL	m_bIntoWall;
	int		m_nView;
	int		m_nDetail;
	CString	m_strLayer;
	double	m_dAngle;
	double  m_dSpecX;
	double  m_dSpecY;
	double	m_dScaleX;
	double	m_dScaleY;
	CString	m_strToName;
	BOOL	m_bRelPoint;
	int		m_nTitleMode; // 도면 title view mode (0 : filename, 1 : detail)
	CString	m_strRelPoint;
	int		m_nListMode;
	//}}AFX_DATA
	bool			m_bLibMode;	//-- by iknow... 2003.09.01 --//
	
	double  m_OrgSizeX;
	double  m_OrgSizeY;
	CPathDisplay	m_ecPath;
	CImageListCtrl	m_ImgListCtrl;

	BOOL m_bFormDlg; // Form dialog인지 아닌지..
	CString m_strWorkPath;
	int m_nSelIndex; // 안쓴다. 쓸데가 없거덩...
	CString m_strSelFileName;
	int m_nColorIndex;
	CString m_strSelBlockName;
	WALLOPENDATA m_WallOpenData; // 벽체 내 삽입에 필요한 data.
	CString m_strINIPath;
	CString m_strCode;


	BOOL m_bScaleBatch;
	BOOL m_bRatioBatch;


protected:
	CDataNaming m_dataNaming;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLibDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void DWGSearch();
	BOOL LoadFileInfo(CString FileName);
	void SetColor();
	void GetLayerColor(int & byLayer, int & byBlock);
	BOOL ParceTrailingZero(CString& strNumber);
	CString GetTitleName(CString filename);
	CString GenName(CString FileName);
	BOOL PutWallOpenData();
	BOOL GetConfigData();
	BOOL SetConfigData();

	void InitView();
	void InitDetail();

	// Generated message map functions
	//{{AFX_MSG(CLibDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangedTreeDir(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangeComboView();
	afx_msg void OnSelchangeComboDetail();
	afx_msg void OnSelchangeComboLayer();
	afx_msg void OnButtonColor();
	virtual void OnOK();
	afx_msg void OnItemchangedListBlock(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnCheckIntowall();
	afx_msg void OnSelchangeComboTitlemode();
	afx_msg void OnRadioListmode();
	afx_msg void OnCheckSpec();
	afx_msg void OnCheckDirect();
	afx_msg void OnCheckRelpoint();
	//}}AFX_MSG
//	afx_msg LRESULT OnTreeSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedCheckRatioBatch();
	afx_msg void OnBnClickedCheckScaleBatch();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LIBDLG_H__180799C1_82C2_4149_A076_E6054511EC25__INCLUDED_)
