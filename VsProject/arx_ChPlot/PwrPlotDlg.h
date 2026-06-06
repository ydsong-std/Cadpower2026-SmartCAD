// PwrPlotDlg.h : header file
//

#if !defined(AFX_PWRPLOTDLG_H__F53C7D7B_8228_409A_B1AA_546ABCE401E2__INCLUDED_)
#define AFX_PWRPLOTDLG_H__F53C7D7B_8228_409A_B1AA_546ABCE401E2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "ReportCtrl.h"
#include "SplitterControl.h"
#include "ImageButton.h"
#include "PlotData.h"
#include "CmdSetDlg.h"
#include "stdarx.h"



/////////////////////////////////////////////////////////////////////////////
// CPwrPlotDlg dialog

class CPwrPlotDlg : public CDialog
{
// Construction
public:
	CPwrPlotDlg(CWnd* pParent = NULL);	// standard constructor

	static BOOL StartDlg();
	static BOOL EndDlg();
	static CPwrPlotDlg* GetPtr()	{ return m_pDlg; }

// Dialog Data
	//{{AFX_DATA(CPwrPlotDlg)
	enum { IDD = IDD_PWRPLOT_DLG };
	//}}AFX_DATA
//	CButtonST	m_btnAddCmd;

	CButtonST	m_btnAddPlotFolder, m_btnAddPlotItem, m_btnDelTree;
	CButtonST	m_btnAddFile, m_btnAddFolder, m_btnAddOpenFile;
	CButtonST	m_btnCheckItem, m_btnUnCheckItem, m_btnInvertCheckItem;
	CButtonST	m_btnRemSel, m_btnOpenSel;	//m_btnRemAll
	CButtonST	m_btnPlotSet, m_btnPlot;
	CButtonST	m_btnSetView;
	CButtonST	m_btnClear, m_btnCmd;
	CButtonST	m_btnViewMan;
	CButtonST	m_btnConfig;
	CButtonST	m_btnUp, m_btnDown;
	
	CStatic		m_stThumbnail;
	CTreeCtrl	m_wndPlotTree;
	CReportCtrl	m_wndFileList;
	CSplitterControl m_vSplitBar;	

	HACCEL		m_hAccelTable;

	UINT        m_SizeType;
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPwrPlotDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	static CPwrPlotDlg* m_pDlg;

	CPlotDatabase	m_database;

	CPlotItemList	m_BufItemList;	// 복사, 붙여넣기용...	
	HICON			m_hIcon;
	CStringArray	m_idList;
	CImageList*		m_pImageList;
	CImageList*		m_pTreeImageList;
	BOOL			m_bEditLabel;
	CString			m_strCurFile;

	HBITMAP			m_hBitmap;
	BOOL			m_bInited;
	int				m_nDelta;

	void		InitColumn();
	void		InitTree();
	void		InitFileList();
	void		ResizeContol();
	void		MovePosition(int nId,int x1,int y1,int x2,int y2);
	HICON		GetExtIcon(CString szExt);
	int			FindIconID(CString szID);
	int			AddExtIcon(CString szExt);
	int			AddIcon(HICON hIcon, CString szID);
	HICON		GetDllExeIcon(CString szExeDll = _T("shell32.dll"), int iIconIndex = 0);  // Unicode 2006.05	
	CString		GetFileExtension(CString strFile);
	void		AddNewFile(CString strFileName, int nItem=0);

	void		ShowThumbnail(CString strFileName);
	void		CreateSplitBar(UINT nID,CSplitterControl* pSplitBar);
	HTREEITEM	ExpandBranch( HTREEITEM hti );

	BOOL		CheckZeroDocStates();
	int			UpDateFileList(PLOTITEM* pItem, int nIndex, BOOL bSaveToItemList);
	void		LoadCurrentList();
	void		SaveCurrentList();

	void		ShowPlotItemList(CPlotItemList& itemList);


	
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	// Generated message map functions
	//{{AFX_MSG(CPwrPlotDlg)
	//}}AFX_MSG
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDestroy();
	afx_msg void OnDblclkPpFlist(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnClickPpFlist(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnItemchangedPpFlist(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnGetMinMaxInfo(MINMAXINFO FAR* lpMMI);
	afx_msg void OnPpAddProject();
	afx_msg void OnPpAddPitem();
	afx_msg void OnPpDelTree();
	afx_msg void OnRclickPpTree(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnAddFolder();
	afx_msg void OnAddPset();
	afx_msg void OnRename();
	afx_msg void OnDelete();
	afx_msg void OnBeginlabeleditPpTree(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEndlabeleditPpTree(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangedPpTree(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnClose();
	afx_msg LRESULT onAcadKeepFocus(WPARAM wParam,LPARAM lParam);
	DECLARE_MESSAGE_MAP()
	virtual void PostNcDestroy();
public:
	virtual BOOL DestroyWindow();
	afx_msg void OnBnClickedButtonOpenSelect();
	afx_msg void OnBnClickedButtonAddFile();
	afx_msg void OnBnClickedButtonAddFolder();
	afx_msg void OnBnClickedButtonRemSel();
	afx_msg void OnBnClickedButtonSetPlot();
	afx_msg void OnBnClickedButtonPlot();
	afx_msg void OnBnClickedButtonCmd();
	afx_msg void OnBnClickedButtonClear();
	afx_msg void OnStnDblclickPpThumbnail();
	afx_msg void OnStnClickedPpThumbnail();
	afx_msg void OnTvnSelchangingPpTree(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRclickPpFlist(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnCheckitem();
	afx_msg void OnUncheckitem();
	afx_msg void OnOpenfile();
	afx_msg void OnDelitem();
	afx_msg void OnSelallitem();
	afx_msg void OnInvertsel();
	afx_msg void OnBnClickedButtonCheckItem();
	afx_msg void OnBnClickedButtonUncheckItem();
	afx_msg void OnBnClickedButtonConfig();
	afx_msg void OnUnselallitem();
	afx_msg void OnBnClickedButtonInvert();
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnTvnBegindragPpTree(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnCopyItems();
	afx_msg void OnPasteItems();
	afx_msg void OnCutItems();
	afx_msg void OnDropFiles(HDROP hDropInfo);
	afx_msg void OnBnClickedButtonSetPlotview();
	afx_msg void OnMnAutho();
	afx_msg void OnMnHelp();
	afx_msg void OnMnAbout();
	afx_msg void OnMnSendmail();
	afx_msg void OnMnHomepage();
	afx_msg void OnMnAspage();
	afx_msg void OnMnDelfilter()	{ PpDeleteFilter(); }
	afx_msg void OnMnDelghost()		{ PpDeleteGhost(); }
	afx_msg void OnMnDelgroup()		{ PpDeleteGroup(); }
	afx_msg void OnMnPurge()		{ PpPurge(); }
	afx_msg void OnMnInitucs()		{ PpInitUcs(); }
	afx_msg void OnBnClickedButtonAddOpenfile();
	afx_msg void OnBnClickedButtonUpItem();
	afx_msg void OnBnClickedButtonDownItem();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PWRPLOTDLG_H__F53C7D7B_8228_409A_B1AA_546ABCE401E2__INCLUDED_)
