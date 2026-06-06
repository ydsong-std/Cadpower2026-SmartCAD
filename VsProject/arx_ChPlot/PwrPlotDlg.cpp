// PwrPlotDlg.cpp : implementation file
//

#include "stdafx.h"
#include "PwrPlotDlg.h"
//#include "Path.h"
#include "PlotSettingDlg.h"
#include "DwgImage.h"
#include "InputNameDlg.h"
#include "ApplyFuncDlg.h"
#include "DbApplyFunc.h"

//#include "XBrowseForFolder.h"
//#include "SADirRead.h"

#include "DwgViewDlg.h"
#include "ConfigDlg.h"
#include "SimpleLog.h"
#include ".\pwrplotdlg.h"

//////////////////////////////////////////////////////////////////////////

#ifndef WM_ACAD_KEEPFOCUS
#define WM_ACAD_KEEPFOCUS	(WM_ACAD_MFC_BASE + 1)
#endif


CPwrPlotDlg* CPwrPlotDlg::m_pDlg = NULL;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPwrPlotDlg dialog

CPwrPlotDlg::CPwrPlotDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPwrPlotDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CPwrPlotDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32

	//-- by iknow... 2007.3.12 --//
	//m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	m_pImageList = NULL;
	m_pTreeImageList  = NULL;
	m_hBitmap = NULL;		
	m_bInited = FALSE;
	m_nDelta = 240;
}

void CPwrPlotDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPwrPlotDlg)	
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_PP_TREE, m_wndPlotTree);
	DDX_Control(pDX, IDC_PP_FLIST, m_wndFileList);
	DDX_Control(pDX, IDC_PP_THUMBNAIL, m_stThumbnail);
	DDX_Control(pDX, IDC_PP_ADD_PROJECT, m_btnAddPlotFolder);
	DDX_Control(pDX, IDC_PP_ADD_PITEM, m_btnAddPlotItem);
	DDX_Control(pDX, IDC_PP_DEL_TREE, m_btnDelTree);

	DDX_Control(pDX, IDC_BUTTON_ADD_FILE, m_btnAddFile);
	DDX_Control(pDX, IDC_BUTTON_ADD_FOLDER, m_btnAddFolder);
	DDX_Control(pDX, IDC_BUTTON_ADD_OPENFILE, m_btnAddOpenFile);	

	DDX_Control(pDX, IDC_BUTTON_CHECK_ITEM, m_btnCheckItem);
	DDX_Control(pDX, IDC_BUTTON_UNCHECK_ITEM, m_btnUnCheckItem);
	DDX_Control(pDX, IDC_BUTTON_INVERT, m_btnInvertCheckItem);

	DDX_Control(pDX, IDC_BUTTON_OPEN_SELECT, m_btnOpenSel);
	DDX_Control(pDX, IDC_BUTTON_REM_SEL, m_btnRemSel);

	DDX_Control(pDX, IDC_BUTTON_CLEAR, m_btnClear);
	DDX_Control(pDX, IDC_BUTTON_CMD, m_btnCmd);

	DDX_Control(pDX, IDC_BUTTON_SET_PLOT, m_btnPlotSet);
	DDX_Control(pDX, IDC_BUTTON_PLOT, m_btnPlot);

	DDX_Control(pDX, IDC_BUTTON_SET_PLOTVIEW, m_btnSetView);
	DDX_Control(pDX, IDC_BUTTON_CONFIG, m_btnConfig);
	DDX_Control(pDX, IDC_BUTTON_UP_ITEM, m_btnUp);
	DDX_Control(pDX, IDC_BUTTON_DOWN_ITEM, m_btnDown);
}

BEGIN_MESSAGE_MAP(CPwrPlotDlg, CDialog)
	//{{AFX_MSG_MAP(CPwrPlotDlg)
	//}}AFX_MSG_MAP
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_SIZE()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_SETFOCUS()
	ON_WM_DROPFILES()
	ON_WM_LBUTTONUP()
	ON_WM_GETMINMAXINFO()
	ON_MESSAGE( WM_ACAD_KEEPFOCUS, onAcadKeepFocus)

	ON_COMMAND(ID_ACCELE_CUT, OnCutItems)
	ON_COMMAND(ID_ACCELE_COPY, OnCopyItems)
	ON_COMMAND(ID_ACCELE_PASTE, OnPasteItems)

	ON_COMMAND(ID_MN_ADD_FILE, OnBnClickedButtonAddFile)
	ON_COMMAND(ID_MN_ADD_FOLDER, OnBnClickedButtonAddFolder)
	ON_COMMAND(ID_MN_ADD_OPENFILE, OnBnClickedButtonAddOpenfile)
	ON_COMMAND(ID_MN_CLOSE, OnClose)

	ON_COMMAND(ID_MN_INVERT, OnBnClickedButtonInvert)
	ON_COMMAND(ID_MN_REM_SEL, OnBnClickedButtonRemSel)
	ON_COMMAND(ID_MN_CHECKITEM, OnCheckitem)
	ON_COMMAND(ID_MN_UNCHECKITEM, OnUncheckitem)
	ON_COMMAND(ID_MN_SELALLITEM, OnSelallitem)
	ON_COMMAND(ID_MN_UNSELALLITEM, OnUnselallitem)
	ON_COMMAND(ID_MN_CUT_ITEMS, OnCutItems)
	ON_COMMAND(ID_MN_COPY_ITEMS, OnCopyItems)
	ON_COMMAND(ID_MN_PASTE_ITEMS, OnPasteItems)
	ON_COMMAND(ID_MN_INVERTSEL, OnInvertsel)
	ON_COMMAND(ID_MN_DELITEM, OnDelitem)

	ON_COMMAND(ID_MN_SET_PLOT, OnBnClickedButtonSetPlot)
	ON_COMMAND(ID_MN_PLOT, OnBnClickedButtonPlot)
	ON_COMMAND(ID_MN_SET_PLOTVIEW, OnBnClickedButtonSetPlotview)

	ON_COMMAND(ID_MN_OPENFILE, OnBnClickedButtonOpenSelect)
	ON_COMMAND(ID_MN_CLEAR, OnBnClickedButtonClear)
	ON_COMMAND(ID_MN_CMD, OnBnClickedButtonCmd)

	ON_COMMAND(ID_MN_DELFILTER, OnMnDelfilter)
	ON_COMMAND(ID_MN_DELGHOST, OnMnDelghost)
	ON_COMMAND(ID_MN_DELGROUP, OnMnDelgroup)
	ON_COMMAND(ID_MN_PURGE, OnMnPurge)
	ON_COMMAND(ID_MN_INITUCS, OnMnInitucs)

	ON_COMMAND(ID_MN_CONFIG, OnBnClickedButtonConfig)
	ON_COMMAND(ID_MN_AUTHO, OnMnAutho)

	ON_COMMAND(ID_MN_DELFILTER, OnMnDelfilter)
	ON_COMMAND(ID_MN_DELGHOST, OnMnDelghost)
	ON_COMMAND(ID_MN_DELGROUP, OnMnDelgroup)
	ON_COMMAND(ID_MN_PURGE, OnMnPurge)
	ON_COMMAND(ID_MN_INITUCS, OnMnInitucs)

	ON_COMMAND(ID_MN_ADD_PROJECT, OnPpAddProject)
	ON_COMMAND(ID_MN_ADD_PITEM, OnPpAddPitem)
	ON_COMMAND(ID_MN_RENAME, OnRename)
	ON_COMMAND(ID_MN_DELETE, OnPpDelTree)

	ON_COMMAND(ID_MN_HELP, OnMnHelp)
	ON_COMMAND(ID_MN_ABOUT, OnMnAbout)
	ON_COMMAND(ID_MN_SENDMAIL, OnMnSendmail)
	ON_COMMAND(ID_MN_HOMEPAGE, OnMnHomepage)
	ON_COMMAND(ID_MN_ASPAGE, OnMnAspage)
	ON_COMMAND(ID_MN_TEL, OnMnHomepage)		//-- by iknow... 2007.3.12 --//

	ON_COMMAND(ID_ADD_FOLDER, OnAddFolder)
	ON_COMMAND(ID_ADD_PSET, OnAddPset)
	ON_COMMAND(ID_RENAME, OnRename)
	ON_COMMAND(ID_DELETE, OnDelete)

	ON_COMMAND(ID_OPENFILE, OnOpenfile)
	ON_COMMAND(ID_DELITEM, OnDelitem)
	ON_COMMAND(ID_CHECKITEM, OnCheckitem)
	ON_COMMAND(ID_UNCHECKITEM, OnUncheckitem)
	ON_COMMAND(ID_SELALLITEM, OnSelallitem)
	ON_COMMAND(ID_UNSELALLITEM, OnUnselallitem)
	ON_COMMAND(ID_CUT_ITEMS, OnCutItems)
	ON_COMMAND(ID_COPY_ITEMS, OnCopyItems)
	ON_COMMAND(ID_PASTE_ITEMS, OnPasteItems)
	ON_COMMAND(ID_INVERTSEL, OnInvertsel)

	ON_BN_CLICKED(IDC_PP_ADD_PROJECT, OnPpAddProject)
	ON_BN_CLICKED(IDC_PP_ADD_PITEM, OnPpAddPitem)
	ON_BN_CLICKED(IDC_PP_DEL_TREE, OnPpDelTree)

	ON_BN_CLICKED(IDC_BUTTON_ADD_FILE, OnBnClickedButtonAddFile)
	ON_BN_CLICKED(IDC_BUTTON_ADD_FOLDER, OnBnClickedButtonAddFolder)
	ON_BN_CLICKED(IDC_BUTTON_ADD_OPENFILE, OnBnClickedButtonAddOpenfile)

	ON_BN_CLICKED(IDC_BUTTON_INVERT, OnBnClickedButtonInvert)
	ON_BN_CLICKED(IDC_BUTTON_REM_SEL, OnBnClickedButtonRemSel)

	ON_BN_CLICKED(IDC_BUTTON_CHECK_ITEM, OnBnClickedButtonCheckItem)
	ON_BN_CLICKED(IDC_BUTTON_UNCHECK_ITEM, OnBnClickedButtonUncheckItem)

	ON_BN_CLICKED(IDC_BUTTON_SET_PLOT, OnBnClickedButtonSetPlot)
	ON_BN_CLICKED(IDC_BUTTON_PLOT, OnBnClickedButtonPlot)
	ON_BN_CLICKED(IDC_BUTTON_SET_PLOTVIEW, OnBnClickedButtonSetPlotview)

	ON_BN_CLICKED(IDC_BUTTON_OPEN_SELECT, OnBnClickedButtonOpenSelect)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR, OnBnClickedButtonClear)
	ON_BN_CLICKED(IDC_BUTTON_CMD, OnBnClickedButtonCmd)
	ON_BN_CLICKED(IDC_BUTTON_CONFIG, OnBnClickedButtonConfig)

	ON_STN_DBLCLK(IDC_PP_THUMBNAIL, OnStnDblclickPpThumbnail)
	ON_STN_CLICKED(IDC_PP_THUMBNAIL, OnStnClickedPpThumbnail)

	ON_NOTIFY(NM_RCLICK, IDC_PP_TREE, OnRclickPpTree)
	ON_NOTIFY(NM_DBLCLK, IDC_PP_FLIST, OnDblclkPpFlist)
	ON_NOTIFY(NM_CLICK, IDC_PP_FLIST, OnClickPpFlist)
	ON_NOTIFY(NM_RCLICK, IDC_PP_FLIST, OnNMRclickPpFlist)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_PP_FLIST, OnItemchangedPpFlist)

	ON_NOTIFY(TVN_BEGINDRAG, IDC_PP_TREE, OnTvnBegindragPpTree)
	ON_NOTIFY(TVN_SELCHANGING, IDC_PP_TREE, OnTvnSelchangingPpTree)
	ON_NOTIFY(TVN_BEGINLABELEDIT, IDC_PP_TREE, OnBeginlabeleditPpTree)
	ON_NOTIFY(TVN_ENDLABELEDIT, IDC_PP_TREE, OnEndlabeleditPpTree)
	ON_NOTIFY(TVN_SELCHANGED, IDC_PP_TREE, OnSelchangedPpTree)	
	ON_BN_CLICKED(IDC_BUTTON_UP_ITEM, OnBnClickedButtonUpItem)
	ON_BN_CLICKED(IDC_BUTTON_DOWN_ITEM, OnBnClickedButtonDownItem)
	END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////

afx_msg LRESULT CPwrPlotDlg::onAcadKeepFocus(WPARAM wParam,LPARAM lParam)
{
	return TRUE;
}

BOOL CPwrPlotDlg::StartDlg()
{
	BOOL bOk = TRUE;
	if(m_pDlg){
		EndDlg();
	}

	CAcModuleResourceOverride UseThis;	//-- by iknow... 2005.11.4 --//
	m_pDlg = new CPwrPlotDlg(acedGetAcadFrame());
	bOk = m_pDlg->Create(IDD);
	
	m_pDlg->ShowWindow(SW_SHOWDEFAULT);		// 최소화시 복원을 위해..	//SW_SHOW

	return bOk;
}

BOOL CPwrPlotDlg::EndDlg()
{
	if (!m_pDlg)
		return TRUE;

	BOOL bOk = m_pDlg->DestroyWindow();
	if (m_pDlg)
	{
		delete m_pDlg;
		m_pDlg = NULL;
	}
	return bOk;
}

void CPwrPlotDlg::OnClose() 
{
	if(m_SizeType != SIZE_MINIMIZED)
	{
		CString strIni = acpxDataLocation(8) + _T("\\") + INI_FILE_NAME;  // Unicode 2006.05	
		int nCount = m_wndFileList.GetColumnCount();
		for (int i=0;i<nCount;i++)
		{
			TCHAR szTag[8] = {0};  // Unicode 2006.05	
			_itot(i, szTag, 10);  // Unicode 2006.05	
			_SavePro(_T("COLUMNWIDTH"), szTag, m_wndFileList.GetColumnWidth(i), strIni);  // Unicode 2006.05	
		}

		CRect rect;
		GetWindowRect(&rect);
		GetParent()->ScreenToClient(rect);
		_SavePro(_T("WNDPOS"), _T("left"), rect.left, strIni);  // Unicode 2006.05	
		_SavePro(_T("WNDPOS"), _T("top"), rect.top, strIni);  // Unicode 2006.05	
		_SavePro(_T("WNDPOS"), _T("right"), rect.right, strIni);  // Unicode 2006.05	
		_SavePro(_T("WNDPOS"), _T("bottom"), rect.bottom, strIni);  // Unicode 2006.05	
	}

	SaveCurrentList();

	ShowWindow(SW_HIDE);	//-- by iknow... 2005.9.20 --//	
//	CDialog::OnClose();
}

/////////////////////////////////////////////////////////////////////////////
// CPwrPlotDlg message handlers

BOOL CPwrPlotDlg::PreTranslateMessage(MSG* pMsg) 
{
	if (m_hAccelTable != NULL) 
		if (TranslateAccelerator(m_hWnd, m_hAccelTable, pMsg)) 
			return TRUE;

	if (pMsg->message == WM_KEYDOWN)
	{
		if ((GetKeyState(VK_CONTROL) & 0x8000))
		{
			if (pMsg->wParam == _T('A'))  // Unicode 2006.05	
			{				
				m_wndFileList.SetFocus();
				int nIndex = m_wndFileList.GetNextItem(-1, LVNI_ALL);
				while (nIndex != -1)
				{
					m_wndFileList.SetItemStates(nIndex, RC_ITEM_SELECTED);
					nIndex = m_wndFileList.GetNextItem(nIndex, LVNI_ALL);
				}
				return TRUE;
			}
		}
		if(GetFocus()->GetSafeHwnd()==m_wndPlotTree.GetSafeHwnd())
		{
			if (pMsg->wParam == VK_F2)
			{
				PostMessage(WM_COMMAND, ID_RENAME);
				return TRUE;
			}
			if (pMsg->wParam == VK_DELETE)
			{
				PostMessage(WM_COMMAND, ID_DELETE);
				return TRUE;
			}
		}
		else if(GetFocus()->GetSafeHwnd()==m_wndFileList.GetSafeHwnd())
		{
			if (pMsg->wParam == VK_DELETE)
			{
				PostMessage(WM_COMMAND, ID_DELITEM);
				return TRUE;
			}
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}


BOOL CPwrPlotDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	//-- by iknow... 2005.8.8 --//
	//SetWindowText(acpxProductName());

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog

	//-- by iknow... 2007.3.12 --//
	SET_ICON_ARX_APP	
	//SetIcon(m_hIcon, TRUE);			// Set big icon
	//SetIcon(m_hIcon, FALSE);		// Set small icon
	
	InitTree();

	m_hAccelTable = ::LoadAccelerators(_hdllInstance, MAKEINTRESOURCE(IDR_ACCELERATOR)); 


//	트리버튼...
	m_btnAddPlotFolder.SetBitmaps(IDB_NEW_FOLDER,RGB(255,0,255));		
	m_btnAddPlotFolder.DrawBorder(TRUE);	
	m_btnAddPlotFolder.DrawTransparent();
	m_btnAddPlotFolder.SetTooltipText(_T("그룹 추가"));		//-- by iknow... 2007.3.12 --//
	
	m_btnAddPlotItem.SetBitmaps(IDB_NEW_PSET,RGB(255,0,255));	
	m_btnAddPlotItem.SetFlat(TRUE);
	m_btnAddPlotItem.DrawTransparent();
	m_btnAddPlotItem.SetTooltipText(_T("플롯목록 추가"));  // Unicode 2006.05	
	
	m_btnDelTree.SetBitmaps(IDB_DEL_TREE,RGB(255, 0, 255));	
	m_btnDelTree.SetFlat(TRUE);
	m_btnDelTree.DrawTransparent();
	m_btnDelTree.SetTooltipText(_T("삭제"));  // Unicode 2006.05	

//  리스트기능 버튼...
	m_btnAddFile.SetIcon(IDI_DWG,16,16);
	m_btnAddFile.SetFlat(TRUE);
	m_btnAddFile.DrawTransparent();
	m_btnAddFile.SetTooltipText(_T("파일 선택하여 추가"));  // Unicode 2006.05	

	m_btnAddFolder.SetIcon(IDI_DWGS,16,16);
	m_btnAddFolder.SetFlat(TRUE);
	m_btnAddFolder.DrawTransparent();
	m_btnAddFolder.SetTooltipText(_T("폴더 선택하여 추가"));  // Unicode 2006.05	

	m_btnAddOpenFile.SetIcon(IDI_OPENEDDWG,16,16);
	m_btnAddOpenFile.SetFlat(TRUE);
	m_btnAddOpenFile.DrawTransparent();
	m_btnAddOpenFile.SetTooltipText(_T("열린 파일 추가"));	// Unicode 2006.05	

	//m_btnCheckItem.SetBitmaps(IDB_SELECT, RGB(255, 0, 0));	
	//m_btnCheckItem.SetFlat(TRUE);
	//m_btnCheckItem.DrawTransparent();
	//m_btnCheckItem.SetTooltipText("선택");

	//m_btnUnCheckItem.SetBitmaps(IDB_UNSELECT, RGB(255, 0, 0));	
	//m_btnUnCheckItem.SetFlat(TRUE);
	//m_btnUnCheckItem.DrawTransparent();
	//m_btnUnCheckItem.SetTooltipText("선택 해제");
	
	m_btnInvertCheckItem.SetIcon(IDI_INVERT,16,16);	
	m_btnInvertCheckItem.SetFlat(TRUE);
	m_btnInvertCheckItem.DrawTransparent();
	m_btnInvertCheckItem.SetTooltipText(_T("반전 선택"));  // Unicode 2006.05	

	m_btnRemSel.SetBitmaps(IDB_DEL_ITEM, RGB(255, 0, 255));	
	m_btnRemSel.SetFlat(TRUE);
	m_btnRemSel.DrawTransparent();
	m_btnRemSel.SetTooltipText(_T("선택항목 제거"));  // Unicode 2006.05	

	m_btnPlotSet.SetIcon(IDI_SETPLOT,16,16);
	m_btnPlotSet.SetFlat(TRUE);
	m_btnPlotSet.DrawTransparent();
	m_btnPlotSet.SetTooltipText(_T("플롯 옵션 설정"));  // Unicode 2006.05	

	m_btnPlot.SetBitmaps(IDB_PLOT, RGB(0,0,0));	
	m_btnPlot.SetFlat(TRUE);
	m_btnPlot.DrawTransparent();
	m_btnPlot.SetTooltipText(_T("플롯"));  // Unicode 2006.05	

	m_btnSetView.SetIcon(IDI_SET_VIEW, 16, 16);
	m_btnSetView.SetFlat(TRUE);
	m_btnSetView.DrawTransparent();
	m_btnSetView.SetTooltipText(_T("플롯전용 뷰 설정"));  // Unicode 2006.05	

	m_btnOpenSel.SetIcon(IDI_OPEN_SEL,16,16);
	m_btnOpenSel.SetFlat(TRUE);
	m_btnOpenSel.DrawTransparent();
	m_btnOpenSel.SetTooltipText(_T("도면 열기"));  // Unicode 2006.05	

	m_btnClear.SetIcon(IDI_BACkGROUND, 16, 16);
	m_btnClear.SetFlat(TRUE);
	m_btnClear.DrawTransparent();
	m_btnClear.SetTooltipText(_T("배경 실행 유틸리티"));  // Unicode 2006.05	

	m_btnCmd.SetBitmaps(IDB_CMD_ITEM, RGB(0,0,0));	
	m_btnCmd.SetFlat(TRUE);
	m_btnCmd.DrawTransparent(); 
	m_btnCmd.SetTooltipText(_T("사용자 명령 실행 유틸리티"));  // Unicode 2006.05	

	m_btnConfig.SetIcon(IDI_ICON_CONFIG, 16, 16);
	m_btnConfig.SetFlat(TRUE);
	m_btnConfig.DrawTransparent();
	m_btnConfig.SetTooltipText(_T("환경 설정"));  // Unicode 2006.05	
	
	m_btnUp.SetIcon(IDI_UP, 16, 16);
	m_btnUp.SetFlat(TRUE);
	m_btnUp.DrawTransparent();
	m_btnUp.SetTooltipText(_T("위로 이동"));  // Unicode 2006.05	

	m_btnDown.SetIcon(IDI_DOWN, 16, 16);
	m_btnDown.SetFlat(TRUE);
	m_btnDown.DrawTransparent();
	m_btnDown.SetTooltipText(_T("위로 이동"));  // Unicode 2006.05	

	ResizeContol();

	CreateSplitBar(IDC_PP_SPLITBAR, &m_vSplitBar);	
		
	InitFileList();	

	m_bInited = TRUE;

	return TRUE;  // return TRUE  unless you set the focus to a control
}


void CPwrPlotDlg::CreateSplitBar(UINT nID,CSplitterControl* pSplitBar)
{
	CRect rc;
	CWnd* pWnd;

	pWnd = GetDlgItem(IDC_PP_SPLITBAR);
	pWnd->GetWindowRect(rc);
	ScreenToClient(rc);
	m_vSplitBar.Create(WS_CHILD | WS_VISIBLE, rc, this, IDC_PP_SPLITBAR);
	m_vSplitBar.SetRange(50,50, -1);
}


void CPwrPlotDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAcModuleResourceOverride UseThis;	//-- by iknow... 2005.11.4 --//
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CPwrPlotDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);

	}
	else
	{
	//	m_stThumbnail.LoadDwgBitmap("c:\\temp\\hh.dwg",FALSE);
		
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CPwrPlotDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CPwrPlotDlg::InitTree()
{
	m_pTreeImageList = new CImageList();

	m_pTreeImageList->Create(16,16,ILC_COLOR16,50,50);
	m_pTreeImageList->SetBkColor(RGB(255,255,255));
	
	HBITMAP hBmp1 = LoadBitmap(_hdllInstance ,MAKEINTRESOURCE(IDB_ROOT));

	m_pTreeImageList->Add(CBitmap::FromHandle(hBmp1),RGB(255,0,255));

	m_pTreeImageList->Add(AfxGetApp()->LoadIcon(IDI_CLOSE_FOLDER));	
	m_pTreeImageList->Add(AfxGetApp()->LoadIcon(IDI_OPEN_FOLDER));
	
	HBITMAP hBmp2 = LoadBitmap(_hdllInstance ,MAKEINTRESOURCE(IDB_PLOT_ITEM));
	m_pTreeImageList->Add(CBitmap::FromHandle(hBmp2),RGB(255,0,255));

	//HBITMAP hBmp3 = LoadBitmap(AfxGetApp()->m_hInstance ,MAKEINTRESOURCE(IDB_CMD_ITEM));
	//m_pTreeImageList->Add(CBitmap::FromHandle(hBmp3),RGB(255,0,255));


	m_wndPlotTree.SetImageList(m_pTreeImageList, TVSIL_NORMAL);

	HTREEITEM hRoot = m_wndPlotTree.InsertItem(_T("내 출력 목록"), 0, 0);	  // Unicode 2006.05	

	m_wndPlotTree.SetItemState (hRoot, TVIS_BOLD, TVIS_BOLD);


	 // plot..	
	BOOL bOk = m_database.Load(acpxDataLocation() + _T("\\"), _T("default.xml"));  // Unicode 2006.05	
	m_database.ShowData(&m_wndPlotTree);
	HTREEITEM hLast = ExpandBranch(hRoot);

	if (!bOk && hLast)
		m_wndPlotTree.Select(hLast, TVGN_CARET);	//-- by iknow... 2005.9.7 --//	
}

void CPwrPlotDlg::InitFileList()
{
	m_pImageList = new CImageList();
	
	m_pImageList->Create(16, 16, ILC_MASK | ILC_COLORDDB, 1, 1000);
	m_pImageList->SetBkColor(ILD_TRANSPARENT);

	AddIcon(GetDllExeIcon(), _T("*"));  // Unicode 2006.05	

	m_wndFileList.SetImageList(m_pImageList);

	m_wndFileList.SetGridLines(TRUE);

	//-- by iknow... 2005.9.12 --//	
	m_wndFileList.SetCheckboxeStyle(RC_CHKBOX_NORMAL);

	InitColumn();
}

void CPwrPlotDlg::InitColumn()
{
	// 컬럼 간격 불러오기...
	m_wndFileList.DeleteAllColumns();	

	m_wndFileList.InsertColumn(0, _T("파일"), LVCFMT_LEFT, 100, 0);
	m_wndFileList.InsertColumn(1, _T("경로"), LVCFMT_LEFT, 50, 0);

	m_wndFileList.InsertColumn(2, _T("장치"), LVCFMT_LEFT, 50, 0);
	m_wndFileList.InsertColumn(3, _T("용지"), LVCFMT_LEFT, 50, 0);

	m_wndFileList.InsertColumn(4, _T("영역"), LVCFMT_LEFT, 50, 0);	// 도면폼... + 탐지..

	m_wndFileList.InsertColumn(5, _T("맞춤"), LVCFMT_RIGHT, 40, 0);	
	m_wndFileList.InsertColumn(6, _T("축척"), LVCFMT_LEFT, 40, 0);
	m_wndFileList.InsertColumn(7, _T("LWS"), LVCFMT_LEFT, 40, 0);

	m_wndFileList.InsertColumn(8, _T("유형"), LVCFMT_LEFT, 50, 0);

	m_wndFileList.InsertColumn(9, _T("중심"), LVCFMT_LEFT, 40, 0);
	m_wndFileList.InsertColumn(10, _T("X."), LVCFMT_LEFT, 30, 0);
	m_wndFileList.InsertColumn(11, _T("Y."), LVCFMT_LEFT, 30, 0);

	m_wndFileList.InsertColumn(12, _T("회전"), LVCFMT_LEFT, 30, 0);

	m_wndFileList.InsertColumn(13, _T("매수"), LVCFMT_RIGHT, 30, 0);

	m_wndFileList.InsertColumn(14, _T(""), LVCFMT_LEFT, 0, 0);
	m_wndFileList.InsertColumn(15, _T(""), LVCFMT_LEFT, 0, 0);


	static int ColDefWidth[] = 
	{
		100, 
			50, 
			50, 
			50, 
			50, 
			40, 
			40, 
			40, 
			50, 
			40, 
			30, 
			30, 
			30, 
			30, 
			0,
			0,
	};
	CString strIni = acpxDataLocation(8) + _T("\\") + INI_FILE_NAME;  // Unicode 2006.05	
	int nCount = m_wndFileList.GetColumnCount();
	for (int i=0;i<nCount;i++)
	{
		TCHAR szTag[8] = {0};  // Unicode 2006.05	
		_itot(i, szTag, 10);  // Unicode 2006.05	
		int nWidth = 0;
		_LoadPro(_T("COLUMNWIDTH"), szTag, nWidth, ColDefWidth[i], strIni);  // Unicode 2006.05	
		m_wndFileList.SetColumnWidth(i, nWidth);
	}

	CRect rect;
	_LoadPro(_T("WNDPOS"), _T("left"), (int&)rect.left, 0, strIni);  // Unicode 2006.05	
	_LoadPro(_T("WNDPOS"), _T("top"), (int&)rect.top, 0, strIni);  // Unicode 2006.05	
	_LoadPro(_T("WNDPOS"), _T("right"), (int&)rect.right, 900, strIni);  // Unicode 2006.05	
	_LoadPro(_T("WNDPOS"), _T("bottom"), (int&)rect.bottom, 500, strIni);  // Unicode 2006.05	

	GetParent()->ClientToScreen(rect);
	MoveWindow(rect, TRUE);
}

LRESULT CPwrPlotDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if (message == WM_NOTIFY)
	{
		if (wParam == IDC_PP_SPLITBAR) 
		{	
			SPC_NMHDR* pHdr = (SPC_NMHDR*) lParam;

			CSplitterControl::ChangeWidth(&m_wndPlotTree, pHdr->delta);
			CSplitterControl::ChangeWidth(&m_stThumbnail, pHdr->delta);
			CSplitterControl::ChangeWidth(&m_wndFileList, -pHdr->delta, CW_RIGHTALIGN);
			
			m_nDelta += pHdr->delta;

			ResizeContol();
			Invalidate(FALSE);
		}			
	}	
	return CDialog::DefWindowProc(message, wParam, lParam);
}


void CPwrPlotDlg::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	
	m_SizeType = nType;

	ResizeContol();	
}

void CPwrPlotDlg::ResizeContol()
{
	int nTop,nLeftWidth;
	int nThumbSize =  200;
	int cx,cy;

	CRect rect;
	GetClientRect(&rect);

	cx = rect.Width();
	cy = rect.Height();
	nTop = 37;
	nLeftWidth = m_nDelta;

	MovePosition(IDC_PP_TREE,10,nTop,nLeftWidth,cy-nThumbSize-10);

	MovePosition(IDC_PP_FLIST,nLeftWidth+ 3,nTop,cx-10,cy-10);
	MovePosition(IDC_PP_THUMBNAIL,10,cy-nThumbSize,nLeftWidth,cy-10);

	int nPosX1, nPosX2;
	nPosX1 = 10;	
	nPosX2 = 36;
	MovePosition(IDC_PP_ADD_PROJECT, nPosX1, 10, nPosX2, 36);
	MovePosition(IDC_PP_ADD_PITEM, nPosX1+=27, 10, nPosX2+=27, 36);
	MovePosition(IDC_PP_DEL_TREE, nPosX1+=27, 10, nPosX2+=27, 36);

	MovePosition(IDC_PP_SPLITBAR,nLeftWidth,nTop,nLeftWidth+3,cy-10);

	nPosX1 = nLeftWidth+3;
	nPosX2 = nLeftWidth+29;
	MovePosition(IDC_BUTTON_ADD_FILE, nPosX1, 10, nPosX2, 36);
	MovePosition(IDC_BUTTON_ADD_FOLDER, nPosX1+=27, 10, nPosX2+=27, 36);
	MovePosition(IDC_BUTTON_ADD_OPENFILE, nPosX1+=27, 10, nPosX2+=27, 36);
	//nPosX1+=15;
	//nPosX2+=15;
	//MovePosition(IDC_BUTTON_CHECK_ITEM, nPosX1+=27, 10, nPosX2+=27, 36);
	//MovePosition(IDC_BUTTON_UNCHECK_ITEM, nPosX1+=27, 10, nPosX2+=27, 36);
	nPosX1+=15;
	nPosX2+=15;
	MovePosition(IDC_BUTTON_INVERT, nPosX1+=27, 10, nPosX2+=27, 36);
	MovePosition(IDC_BUTTON_REM_SEL, nPosX1+=27, 10, nPosX2+=27, 36);
	nPosX1+=15;
	nPosX2+=15;
	MovePosition(IDC_BUTTON_SET_PLOT, nPosX1+=27, 10, nPosX2+=27, 36);
	MovePosition(IDC_BUTTON_PLOT, nPosX1+=27, 10, nPosX2+=27, 36);
	MovePosition(IDC_BUTTON_SET_PLOTVIEW, nPosX1+=27, 10, nPosX2+=27, 36);
	nPosX1+=15;
	nPosX2+=15;
	MovePosition(IDC_BUTTON_OPEN_SELECT, nPosX1+=27, 10, nPosX2+=27, 36);
	MovePosition(IDC_BUTTON_CLEAR, nPosX1+=27, 10, nPosX2+=27, 36);
	MovePosition(IDC_BUTTON_CMD, nPosX1+=27, 10, nPosX2+=27, 36);
	nPosX1+=15;
	nPosX2+=15;
	MovePosition(IDC_BUTTON_CONFIG, nPosX1+=27, 10, nPosX2+=27, 36);
	nPosX1+=15;
	nPosX2+=15;
	MovePosition(IDC_BUTTON_UP_ITEM, nPosX1+=27, 10, nPosX2+=27, 36);
	MovePosition(IDC_BUTTON_DOWN_ITEM, nPosX1+=27, 10, nPosX2+=27, 36);

	CRect vrect(nLeftWidth,nTop,nLeftWidth+3,cy-10);

	if(m_vSplitBar.GetSafeHwnd()){
		m_vSplitBar.MoveWindow(vrect,TRUE);
		m_vSplitBar.SetRange(50,100,240);
	}

	if(m_strCurFile.GetLength()>0)
		ShowThumbnail(m_strCurFile);

}

void CPwrPlotDlg::MovePosition(int nId,int x1,int y1,int x2,int y2)
{
	CWnd* pWnd=(CWnd*)GetDlgItem(nId);	
	if(pWnd==NULL) return;	
	
	CRect rect(x1,y1,x2,y2);
	pWnd->MoveWindow(rect,TRUE);
}

HICON CPwrPlotDlg::GetDllExeIcon(CString szExeDll, int iIconIndex)
{
	HICON hLarge, hSmall;
	
	ExtractIconEx(szExeDll, iIconIndex, &hLarge, &hSmall, 1);
	return hSmall;
}

HICON CPwrPlotDlg::GetExtIcon(CString szExt)
{
	SHFILEINFO shInfo;
	HICON hIcon;

	memset(&shInfo, 0, sizeof(shInfo));
	
	SHGetFileInfo(szExt,FILE_ATTRIBUTE_NORMAL, &shInfo, sizeof(shInfo), 
		SHGFI_USEFILEATTRIBUTES | SHGFI_DISPLAYNAME | 
		SHGFI_TYPENAME | SHGFI_ICON | SHGFI_SMALLICON);

	if(shInfo.hIcon == NULL)
		hIcon = m_pImageList->ExtractIcon(0);
		// if icon is empty then use the default file icon
	else
		hIcon = shInfo.hIcon;

		
	return hIcon;
}

int CPwrPlotDlg::FindIconID(CString szID)
{
	szID.MakeLower();

	BOOL bFound = FALSE;

	int x;
	for (x = 0; x != m_idList.GetSize(); x++)
		if(m_idList.GetAt(x) == szID) 
		{
			bFound = TRUE;
			break;
		}
		
	if(bFound == FALSE) return -1;

	return x;
}

int CPwrPlotDlg::AddIcon(HICON hIcon, CString szID)
{	
	int index = m_pImageList->Add(hIcon);	

	return m_idList.Add(szID);
}

int CPwrPlotDlg::AddExtIcon(CString szExt)
{
//-- by ryu... 2008.2.22 --// 문제의 소지가 보이지 않아서 다시 활성
	int x = FindIconID(szExt);

	if(x == -1){		
		return AddIcon(GetExtIcon(szExt),szExt);
	}

//-- by iknow... 2005.9.20 --//  리소스 릭 문제로 수정..
//	static int nIcon=0;
//	if (!nIcon)
//		nIcon = m_pImageList->Add(GetExtIcon(szExt));
//	return	nIcon;

	return x;	
}

CString CPwrPlotDlg::GetFileExtension(CString strFile)
{
	int pos = strFile.ReverseFind(_T('.'));  // Unicode 2006.05	
	if(pos<0 || pos==strFile.GetLength()-1) return _T("");  // Unicode 2006.05	

	return strFile.Mid(pos+1,strFile.GetLength()-pos-1);
}

void CPwrPlotDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	if(m_pImageList!=NULL){
		m_pImageList->Detach(); 
		m_pImageList->DeleteImageList();
		delete m_pImageList;	
		m_pImageList = NULL;
	}

	if(m_pTreeImageList!=NULL){
		m_pTreeImageList->Detach(); 
		m_pTreeImageList->DeleteImageList();
		delete m_pTreeImageList;	
		
		m_pTreeImageList = NULL;
	}
	

	if (m_hBitmap) {
 		::DeleteObject(m_hBitmap);
		m_hBitmap = NULL;
	}

	CPlotItemListIter Iter;
	for(Iter = m_BufItemList.begin();Iter != m_BufItemList.end();Iter++ )		delete (*Iter);
	m_BufItemList.clear();	
}

void CPwrPlotDlg::AddNewFile(CString strFileName, int nItem)
{
	CString strExt;
	CPath filePath(strFileName);
	
	strExt = filePath.GetExtension();

	int index = m_wndFileList.InsertItem(nItem, filePath.GetFileName(), AddExtIcon(strExt));

	m_wndFileList.SetCheck(index, TRUE);	// 파일 추가시 기본으로 체크...
	m_wndFileList.SetItemText(index,1,filePath.GetLocation());

	// 파일 추가시 기본값 지정...
	CString strBuf;
	CString strIni = acpxDataLocation(8) + _T("\\") + INI_FILE_NAME;  // Unicode 2006.05	

	_LoadPro(_T("PLOTITEM"), _T("Device"), strBuf, _T(""), strIni);  // Unicode 2006.05	
	m_wndFileList.SetItemText(index, 2, strBuf);

	_LoadPro(_T("PLOTITEM"), _T("Media"), strBuf, _T(""), strIni);  // Unicode 2006.05	
	m_wndFileList.SetItemText(index, 3, strBuf);

	_LoadPro(_T("PLOTITEM"), _T("TypeAll"), strBuf, _T(""), strIni);  // Unicode 2006.05	
	m_wndFileList.SetItemText(index, 4, strBuf);

	_LoadPro(_T("PLOTITEM"), _T("ScaleToFit"), strBuf, BooleanArray[1], strIni);  // Unicode 2006.05	
	m_wndFileList.SetItemText(index, 5, strBuf);

	_LoadPro(_T("PLOTITEM"), _T("Scale"), strBuf, _T(""), strIni);  // Unicode 2006.05	
	m_wndFileList.SetItemText(index, 6, strBuf);

	_LoadPro(_T("PLOTITEM"), _T("LineWeight"), strBuf, BooleanArray[1], strIni);  // Unicode 2006.05	
	m_wndFileList.SetItemText(index, 7, strBuf);

	_LoadPro(_T("PLOTITEM"), _T("CTBSTB"), strBuf, _T(""), strIni);  // Unicode 2006.05	
	m_wndFileList.SetItemText(index, 8, strBuf);

	_LoadPro(_T("PLOTITEM"), _T("Center"), strBuf, BooleanArray[1], strIni);  // Unicode 2006.05	
	m_wndFileList.SetItemText(index, 9, strBuf);

	int nVal;
	_LoadPro(_T("PLOTITEM"), _T("OffsetX"), nVal, 0, strIni);  // Unicode 2006.05	
	m_wndFileList.SetItemText(index, 10, nVal);
	_LoadPro(_T("PLOTITEM"), _T("OffsetXY"), nVal, 0, strIni);  // Unicode 2006.05	
	m_wndFileList.SetItemText(index, 11, nVal);

	_LoadPro(_T("PLOTITEM"), _T("Rotation"), strBuf, PlotRotationArray[0], strIni);  // Unicode 2006.05	
	m_wndFileList.SetItemText(index, 12, strBuf);

	_LoadPro(_T("PLOTITEM"), _T("Copies"), nVal, 1, strIni);  // Unicode 2006.05	
	m_wndFileList.SetItemText(index, 13, nVal);
}


void CPwrPlotDlg::OnDropFiles(HDROP hDropInfo)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CDialog::OnDropFiles(hDropInfo);
}

void CPwrPlotDlg::OnItemchangedPpFlist(NMHDR* pNMHDR, LRESULT* pResult) 
{
	int index = m_wndFileList.GetNextItem( -1, LVNI_SELECTED);
	if (index==-1)	return;

	POSITION pos = m_wndFileList.GetFirstSelectedItemPosition();
	index = m_wndFileList.GetNextSelectedItem(pos);
	CString strTemp = m_wndFileList.GetItemText(index, 1);
	strTemp += m_wndFileList.GetItemText(index, 0);

	ShowThumbnail(strTemp);
	*pResult = 0;
}

void CPwrPlotDlg::OnGetMinMaxInfo(MINMAXINFO FAR* lpMMI) 
{
	if(m_bInited)
	{
		lpMMI->ptMinTrackSize.x = 700;	// 800
		lpMMI->ptMinTrackSize.y = 380;  // 600
	}	
	CDialog::OnGetMinMaxInfo(lpMMI);
}

void CPwrPlotDlg::OnPpAddProject() 
{
	CAcModuleResourceOverride UseThis;	//-- by iknow... 2005.11.4 --//

	CInputNameDlg dlg;
	dlg.SetMode(0);
	if(dlg.DoModal()!=IDOK) return;

	CString strName = dlg.GetName();
	if (strName.IsEmpty())	return;
	CString strTmp(strName);
	strTmp.Remove(_T(' '));  // Unicode 2006.05	
	if (strTmp.IsEmpty())	return;

	int nImage,nSelImage;
	HTREEITEM hItem = m_wndPlotTree.GetSelectedItem();
	if(hItem==NULL) return;	

	m_wndPlotTree.GetItemImage(hItem,nImage,nSelImage);	
	if(nImage==3 || nImage==4) 
		hItem = m_wndPlotTree.GetParentItem(hItem);

	HTREEITEM hNewItem = m_wndPlotTree.InsertItem(strName,1,2,hItem);

	if(hItem==m_wndPlotTree.GetRootItem())	
		m_database.AddNode(NULL,hNewItem,strName,0);
	else
		m_database.AddNode(hItem,hNewItem,strName,0);

	ExpandBranch(hItem);
	
}

void CPwrPlotDlg::OnPpAddPitem() 
{
	CAcModuleResourceOverride UseThis;	//-- by iknow... 2005.11.4 --//

	CInputNameDlg dlg;
	dlg.SetMode(1);
	if(dlg.DoModal()!=IDOK) return;

	CString strName = dlg.GetName();
	if (strName.IsEmpty())	return;
	CString strTmp(strName);
	strTmp.Remove(_T(' '));  // Unicode 2006.05	
	if (strTmp.IsEmpty())	return;

	int nImage,nSelImage;
	HTREEITEM hItem = m_wndPlotTree.GetSelectedItem();
	if(hItem==NULL) return;	

	m_wndPlotTree.GetItemImage(hItem,nImage,nSelImage);	
	if(nImage==3 || nImage==4) hItem = m_wndPlotTree.GetParentItem(hItem);
	HTREEITEM hNewItem = m_wndPlotTree.InsertItem(strName,3,3,hItem);
	
	if(hItem==m_wndPlotTree.GetRootItem())	
		m_database.AddNode(NULL,hNewItem,strName,1);
	else
		m_database.AddNode(hItem,hNewItem,strName,1);

	ExpandBranch(hItem);
	
}

// 맨 마지막 아이템을 리턴 하도록 추가....
HTREEITEM CPwrPlotDlg::ExpandBranch( HTREEITEM hti )
{
	HTREEITEM hLast = hti;	//-- by iknow... 2005.9.7 --//

    if( m_wndPlotTree.ItemHasChildren( hti ) ){
        m_wndPlotTree.Expand( hti, TVE_EXPAND );
        hti = m_wndPlotTree.GetChildItem( hti );
        do{
			hLast = ExpandBranch( hti );
        }while( (hti = m_wndPlotTree.GetNextSiblingItem( hti )) != NULL );
    }
    m_wndPlotTree.EnsureVisible(m_wndPlotTree.GetSelectedItem() );	

	return hti?hti:hLast;
}

void CPwrPlotDlg::OnPpDelTree() 
{
	HTREEITEM hItem = m_wndPlotTree.GetSelectedItem();
	if(hItem==NULL) return;	
	if(m_wndPlotTree.GetRootItem() == hItem) return;

	if(AfxMessageBox(_T("선택한 항목을 삭제하시겠습니까?"),MB_YESNO|MB_ICONQUESTION)==IDYES)  // Unicode 2006.05	
	{	
		m_wndPlotTree.DeleteItem(hItem);
		m_database.DeleteNode(hItem);		
	}
}

void CPwrPlotDlg::OnRclickPpTree(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CPoint p(GetCurrentMessage()->pt);	
	CPoint pt(p);
	
	m_wndPlotTree.ScreenToClient(&pt);
	
	UINT uFlags;
	HTREEITEM hItem = m_wndPlotTree.HitTest(pt, &uFlags);

	if ((hItem != NULL) && (TVHT_ONITEM & uFlags))
	{
		m_wndPlotTree.Select(hItem, TVGN_CARET);		
	}

	CAcModuleResourceOverride UseThis;	//-- by iknow... 2005.11.4 --//
	CMenu menu;
	menu.LoadMenu (IDR_PP_MENU);
	
	CMenu* menu1;
	menu1=menu.GetSubMenu(0);
	menu1->TrackPopupMenu (TPM_RIGHTBUTTON, p.x, p.y, this);
	
	*pResult = 0;
}

void CPwrPlotDlg::OnAddFolder() 
{
	OnPpAddProject();
	
}

void CPwrPlotDlg::OnAddPset() 
{
	OnPpAddPitem();	
}

void CPwrPlotDlg::OnRename() 
{
	HTREEITEM hItem = m_wndPlotTree.GetSelectedItem();
	if(hItem==NULL) return;	

	if(m_wndPlotTree.GetRootItem() == hItem) return;

	m_wndPlotTree.EditLabel(hItem);	
}

void CPwrPlotDlg::OnDelete() 
{
	OnPpDelTree();	
}

void CPwrPlotDlg::OnBeginlabeleditPpTree(NMHDR* pNMHDR, LRESULT* pResult) 
{
	TV_DISPINFO* pTVDispInfo = (TV_DISPINFO*)pNMHDR;
	
	if(m_wndPlotTree.GetRootItem() == pTVDispInfo->item.hItem) return;

	*pResult = 0;
}

void CPwrPlotDlg::OnEndlabeleditPpTree(NMHDR* pNMHDR, LRESULT* pResult) 
{
	TV_DISPINFO* pTVDispInfo = (TV_DISPINFO*)pNMHDR;	

	if(m_wndPlotTree.GetRootItem() == pTVDispInfo->item.hItem) return;
	
	if(pTVDispInfo->item.pszText == NULL) return;
	if(_tcslen(pTVDispInfo->item.pszText) == 0) return;  // Unicode 2006.05	
	 
	m_wndPlotTree.SetItemText(pTVDispInfo->item.hItem, pTVDispInfo->item.pszText);	
	
	m_database.RenameNode(pTVDispInfo->item.hItem,pTVDispInfo->item.pszText);

	*pResult = 0;
}

void CPwrPlotDlg::OnTvnSelchangingPpTree(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMTREEVIEW pNMTreeView = reinterpret_cast<LPNMTREEVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	SaveCurrentList();

	*pResult = 0;
}

void CPwrPlotDlg::OnSelchangedPpTree(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	LoadCurrentList();

	*pResult = 0;
}

void CPwrPlotDlg::PostNcDestroy()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	CDialog::PostNcDestroy();
}

BOOL CPwrPlotDlg::DestroyWindow()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	return CDialog::DestroyWindow();
}

int CPwrPlotDlg::UpDateFileList(PLOTITEM* pItem, int nIndex, BOOL bSaveToItemList)
{	
	if (bSaveToItemList)	// 목록 정보를 아이템 으로..
	{
		pItem->nItemState = (m_wndFileList.GetItemStates(nIndex) & RC_ITEM_CHECKED)?1:0;

		CString strTmp;	
		strTmp = m_wndFileList.GetItemText(nIndex, 1);
		strTmp += m_wndFileList.GetItemText(nIndex, 0);
		pItem->strFileName = strTmp;

		pItem->strDevice = m_wndFileList.GetItemText(nIndex, 2);

		pItem->strMediaName = m_wndFileList.GetItemText(nIndex, 3);
		pItem->strPlotType = m_wndFileList.GetItemText(nIndex, 4);

		strTmp = m_wndFileList.GetItemText(nIndex, 5);
		pItem->bScaleToFit = (strTmp==BooleanArray[1]);
		pItem->strScale = m_wndFileList.GetItemText(nIndex, 6);

		strTmp = m_wndFileList.GetItemText(nIndex, 7);
		pItem->bLineWeight = (strTmp==BooleanArray[1]);

		pItem->strPlotStyle = m_wndFileList.GetItemText(nIndex, 8);

		strTmp = m_wndFileList.GetItemText(nIndex, 9);
		pItem->bCenter = (strTmp==BooleanArray[1]);
		strTmp = m_wndFileList.GetItemText(nIndex, 10);
		pItem->dOffsetX = _ttoi(strTmp);
		strTmp = m_wndFileList.GetItemText(nIndex, 11);
		pItem->dOffsetY = _ttoi(strTmp);

		strTmp = m_wndFileList.GetItemText(nIndex, 12);
		for (int i=0;;i++)
		{
			if (PlotRotationArray[i]==NULL)	break;
			if (_tcsicmp(PlotRotationArray[i], strTmp)==0)
			{
				pItem->nRotation = i;
			}
		}	

		strTmp = m_wndFileList.GetItemText(nIndex, 13);
		pItem->nCopies = _ttoi(strTmp);
	}
	else	// 아이템 정보를 목록 으로..
	{
		m_wndFileList.SetItemStates(nIndex, (pItem->nItemState==1)?RC_ITEM_CHECKED:RC_ITEM_UNCHECKED);

		CPath filePath(pItem->strFileName);
		m_wndFileList.SetItemText(nIndex,0,filePath.GetFileName());
		m_wndFileList.SetItemText(nIndex,1,filePath.GetLocation());

		m_wndFileList.SetItemText(nIndex, 2, pItem->strDevice);

		m_wndFileList.SetItemText(nIndex, 3, pItem->strMediaName);
		m_wndFileList.SetItemText(nIndex, 4, pItem->strPlotType);

		m_wndFileList.SetItemText(nIndex, 5, BooleanArray[pItem->bScaleToFit]);
		m_wndFileList.SetItemText(nIndex, 6, pItem->strScale);

		m_wndFileList.SetItemText(nIndex, 7, BooleanArray[pItem->bLineWeight]);

		m_wndFileList.SetItemText(nIndex, 8, pItem->strPlotStyle);

		m_wndFileList.SetItemText(nIndex, 9, BooleanArray[pItem->bCenter]);
		m_wndFileList.SetItemText(nIndex, 10, pItem->dOffsetX);
		m_wndFileList.SetItemText(nIndex, 11, pItem->dOffsetY);

		if (0 <= pItem->nRotation && pItem->nRotation <= 3)
			m_wndFileList.SetItemText(nIndex, 12, PlotRotationArray[pItem->nRotation]);

		m_wndFileList.SetItemText(nIndex, 13, pItem->nCopies);
	}

	return 1;
}

BOOL CPwrPlotDlg::CheckZeroDocStates()
{
	AcApDocument* pDoc = NULL;
	if (acDocManager->documentCount()<1)	//-- by iknow... 2006.7.28 --// 문서수로 수정.

	{
		acDocManager->appContextNewDocument(NULL);
		pDoc = acDocManager->curDocument();
		if (!pDoc)
		{
			AfxMessageBox(_T("새파일 만들기 실패!"));
			return FALSE;
		}
	}
	// 진행중 명령으로 방해 받지 않도록.. 취소문자 2번 날리기..
	acDocManager->sendStringToExecute(acDocManager->curDocument(), _T("\x1B\x1B"));
	return TRUE;
}

void CPwrPlotDlg::OnDblclkPpFlist(NMHDR* pNMHDR, LRESULT* pResult) 
{
	if (m_wndFileList.GetItemCount()<1)		return;

	POSITION pos = m_wndFileList.GetFirstSelectedItemPosition();
	if (pos)
	{
		int nIndex = m_wndFileList.GetNextSelectedItem(pos);
		CString strFile = m_wndFileList.GetItemText(nIndex, 1);		
		OpenDwgFile(strFile += m_wndFileList.GetItemText(nIndex, 0));
	}	

	*pResult = 0;
}


void CPwrPlotDlg::OnNMRclickPpFlist(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CPoint p(GetCurrentMessage()->pt);	
	CPoint pt(p);

	m_wndPlotTree.ScreenToClient(&pt);

	CAcModuleResourceOverride UseThis;	//-- by iknow... 2005.11.4 --//
	CMenu menu;
	menu.LoadMenu (IDR_PP_MENU);

	CMenu* menu1;
	menu1=menu.GetSubMenu(1);
	menu1->TrackPopupMenu (TPM_RIGHTBUTTON, p.x, p.y, this);


	*pResult = 0;
}

void CPwrPlotDlg::OnStnDblclickPpThumbnail()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CPwrPlotDlg::OnStnClickedPpThumbnail()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

// 리스트 팝업 메뉴...
void CPwrPlotDlg::OnCheckitem()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	OnBnClickedButtonCheckItem();
}

void CPwrPlotDlg::OnUncheckitem()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	OnBnClickedButtonUncheckItem();
}

void CPwrPlotDlg::OnSelallitem()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	int nIndex = m_wndFileList.GetNextItem(-1, LVNI_ALL);
	while (nIndex != -1)
	{
		m_wndFileList.SetItemStates(nIndex, RC_ITEM_CHECKED);
		nIndex = m_wndFileList.GetNextItem(nIndex, LVNI_ALL);
	}
}

void CPwrPlotDlg::OnUnselallitem()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	int nIndex = m_wndFileList.GetNextItem(-1, LVNI_ALL);
	while (nIndex != -1)
	{
		m_wndFileList.SetItemStates(nIndex, RC_ITEM_UNCHECKED);
		nIndex = m_wndFileList.GetNextItem(nIndex, LVNI_ALL);
	}
}

void CPwrPlotDlg::OnOpenfile()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	POSITION pos = m_wndFileList.GetFirstSelectedItemPosition();
	while (pos)
	{
		int nIndex = m_wndFileList.GetNextSelectedItem(pos);
		CString strFile = m_wndFileList.GetItemText(nIndex, 1);	
		OpenDwgFile(strFile += m_wndFileList.GetItemText(nIndex, 0));
	}
}

void CPwrPlotDlg::OnDelitem()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_wndFileList.SetFocus();
	CUIntArray selArr;
	POSITION pos = m_wndFileList.GetFirstSelectedItemPosition();
	while (pos)
		selArr.Add(m_wndFileList.GetNextSelectedItem(pos));

	int nCount = selArr.GetSize();
	if (nCount>0)
	{
		m_wndFileList.SetRedraw(FALSE);
		for(int nPos=nCount-1;nPos>=0;nPos--)
			m_wndFileList.DeleteItem(selArr.GetAt(nPos));
		m_wndFileList.SetRedraw();

		m_wndFileList.SetFocus();

		SaveCurrentList();
	}
}

void CPwrPlotDlg::OnCutItems()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	OnCopyItems();
	OnDelitem();
}

void CPwrPlotDlg::OnCopyItems()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CPlotItemListIter Iter;
	for(Iter = m_BufItemList.begin();Iter != m_BufItemList.end();Iter++ )		delete (*Iter);
	m_BufItemList.clear();	

	m_wndFileList.SetRedraw(FALSE);
	POSITION pos = m_wndFileList.GetFirstSelectedItemPosition();
	while (pos)
	{
		int nIndex = m_wndFileList.GetNextSelectedItem(pos);
		PLOTITEM* pItem = new PLOTITEM;
		UpDateFileList(pItem, nIndex, TRUE);	
		m_BufItemList.push_back(pItem);
	}
	m_wndFileList.SetRedraw();
}

void CPwrPlotDlg::OnPasteItems()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.

	int nSize = m_BufItemList.size();
	if (nSize<1)	return;

	int nStart = m_wndFileList.GetItemCount();
	POSITION pos = m_wndFileList.GetFirstSelectedItemPosition();
	if (pos)
		nStart = m_wndFileList.GetNextSelectedItem(pos);

	m_wndFileList.SetRedraw(FALSE);
	for(int i=0;i<nSize;i++)
	{
		PLOTITEM* pItem = m_BufItemList[i];

		CString strExt;
		CPath filePath(pItem->strFileName);
		strExt = filePath.GetExtension();

		m_wndFileList.InsertItem(nStart, NULL, AddExtIcon(strExt));  // Unicode 2006.05	
		UpDateFileList(pItem, nStart, FALSE);
		nStart++;
	}
	m_wndFileList.SetRedraw();
}

void CPwrPlotDlg::OnInvertsel()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_wndFileList.InvertItems(RC_INVERT_SELECTION);
	m_wndFileList.SetFocus();
}

void CPwrPlotDlg::OnBnClickedButtonAddFile()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//	UpdateData(TRUE);

	BOOL bOk = FALSE;
	HTREEITEM hItem = m_wndPlotTree.GetSelectedItem();
	if(hItem!=NULL)
	{
		int nImage,nSelImage;
		m_wndPlotTree.GetItemImage(hItem,nImage,nSelImage);	
		if(nImage==3)
			bOk = TRUE;
	}
	if (!bOk)
	{
		AfxMessageBox(_T("좌측 목록에서 추가할 출력 목록을 선택하세요."));  // Unicode 2006.05	
		return;
	}

	CpCoVariable LastDir(_T("MainDlg\\strLastDir"));			// 불러오기..   // Unicode 2006.05	
	CString strLastDir = (LastDir.Type()==CpCoVariable::VTSTRING)?(LPCTSTR)LastDir:_T("C:\\");	


	CFECFileDialog dlgFile(TRUE, NULL, NULL, 
		OFN_ALLOWMULTISELECT | OFN_NODEREFERENCELINKS | OFN_EXPLORER
		//, _T ("AutoCAD DWG 파일(*.dwg)|*.dwg||")) ;
		, _T ("AutoCAD DWG 파일(*.dwg)|*.dwg|AutoCAD DXF 파일(*.dxf)|*.dxf||"), this) ;

	CString sFile;
	dlgFile.m_ofn.lpstrFile = sFile.GetBuffer(1000 * (MAX_PATH+1) + 1);
	dlgFile.m_ofn.nMaxFile = 1000 * (MAX_PATH+1) + 1;

	if(dlgFile.DoModal()!=IDOK)		return;

	LastDir = dlgFile.GetPathName();	// 저장..

	m_wndFileList.SetRedraw(FALSE);

	POSITION pos = dlgFile.GetStartPosition();
	while(pos)
		AddNewFile(dlgFile.GetNextPathName(pos));

	m_wndFileList.SetRedraw(TRUE);
}

void CPwrPlotDlg::OnBnClickedButtonAddFolder()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	BOOL bOk = FALSE;
	HTREEITEM hItem = m_wndPlotTree.GetSelectedItem();
	if(hItem!=NULL)
	{
		int nImage,nSelImage;
		m_wndPlotTree.GetItemImage(hItem,nImage,nSelImage);	
		if(nImage==3)
			bOk = TRUE;
	}
	if (!bOk)
	{
		AfxMessageBox(_T("좌측 목록에서 추가할 출력 목록을 선택하세요."));  // Unicode 2006.05	
		return;
	}


	CpCoVariable LastDir(_T("MainDlg\\strLastDir"));			// 불러오기..    // Unicode 2006.05	
	CString strLastDir = (LastDir.Type()==CpCoVariable::VTSTRING)?(LPCTSTR)LastDir:_T("C:\\");	

	TCHAR szFolder[MAX_PATH*2] = {0};
	BOOL bRet = XBrowseForFolder(m_hWnd, strLastDir, szFolder, sizeof(szFolder)/sizeof(TCHAR)-2);
	if (!bRet)		return;

	LastDir = szFolder;

	CSADirRead dr;
	dr.GetDirs(szFolder, true);
	dr.GetFiles(_T("*.dwg"));   // Unicode 2006.05
	dr.GetFiles(_T("*.dxf"));   // Unicode 2006.05
	CSADirRead::SAFileVector &files = dr.Files();
	long lSize = files.size();

	m_wndFileList.SetRedraw(FALSE);

	for (CSADirRead::SAFileVector::const_iterator fit = files.begin(); fit!=files.end(); fit++)
		AddNewFile((*fit).m_sName);

	m_wndFileList.SetRedraw(TRUE);

	dr.ClearDirs();
}


void CPwrPlotDlg::OnBnClickedButtonAddOpenfile()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	BOOL bOk = FALSE;
	HTREEITEM hItem = m_wndPlotTree.GetSelectedItem();
	if(hItem!=NULL)
	{
		int nImage,nSelImage;
		m_wndPlotTree.GetItemImage(hItem,nImage,nSelImage);	
		if(nImage==3)
			bOk = TRUE;
	}
	if (!bOk)
	{
		AfxMessageBox(_T("좌측 목록에서 추가할 출력 목록을 선택하세요."));   // Unicode 2006.05	
		return;
	}

	// 현재 열려 있는 도면을 찾아서.. 목록에 추가...
	AcApDocumentIterator* pDocIter = acDocManager->newAcApDocumentIterator();
	for (;!pDocIter->done();pDocIter->step()) 
	{
		AcApDocument* pDoc = pDocIter->document();
		if(pDoc)
		{
			CPath path(pDoc->fileName());
			if (path.ExistFile())
				AddNewFile(pDoc->fileName());
		}
	}
	delete pDocIter;
	return;
}


void CPwrPlotDlg::OnBnClickedButtonRemSel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUIntArray selArr;
	int nIndex = m_wndFileList.GetNextItem(-1, LVNI_ALL);
	while (nIndex != -1)
	{
		if (m_wndFileList.GetItemStates(nIndex) & RC_ITEM_CHECKED)
			selArr.Add(nIndex);
		nIndex = m_wndFileList.GetNextItem(nIndex, LVNI_ALL);
	}

	int nCount = selArr.GetSize();
	if (nCount>0)
	{
		m_wndFileList.SetRedraw(FALSE);
		for(int nPos=nCount-1;nPos>=0;nPos--)
			m_wndFileList.DeleteItem(selArr.GetAt(nPos));
		m_wndFileList.SetRedraw();

		m_wndFileList.SetFocus();

		SaveCurrentList();
	}
}

void CPwrPlotDlg::OnBnClickedButtonCheckItem()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	POSITION pos = m_wndFileList.GetFirstSelectedItemPosition();
	while (pos)
	{
		int nIndex = m_wndFileList.GetNextSelectedItem(pos);
		m_wndFileList.SetItemStates(nIndex, RC_ITEM_CHECKED);
	}

	m_wndFileList.SetFocus();
}

void CPwrPlotDlg::OnBnClickedButtonUncheckItem()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	POSITION pos = m_wndFileList.GetFirstSelectedItemPosition();
	while (pos)
	{
		int nIndex = m_wndFileList.GetNextSelectedItem(pos);
		m_wndFileList.SetItemStates(nIndex, RC_ITEM_UNCHECKED);
	}

	m_wndFileList.SetFocus();
}

void CPwrPlotDlg::OnBnClickedButtonInvert()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_wndFileList.InvertItems(RC_INVERT_CHECKMARK);

	m_wndFileList.SetFocus();
}

// 선택된 아이템 목록을 구해..  설정창에 넣고..
void CPwrPlotDlg::OnBnClickedButtonSetPlot()
{
	if (!CheckZeroDocStates())	return;

	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CPlotItemList itemList;
	int nCount = 0;
	int nIndex = m_wndFileList.GetNextItem(-1, LVNI_ALL);
	while (nIndex != -1)
	{
		if (m_wndFileList.GetItemStates(nIndex) & RC_ITEM_CHECKED)
		{
			PLOTITEM* pItem = new PLOTITEM;
			UpDateFileList(pItem, nIndex, TRUE);		// 메인리스트 값 가져오기.
			itemList.push_back(pItem);
			nCount++;
		}
		nIndex = m_wndFileList.GetNextItem(nIndex, LVNI_ALL);
	}
	if(nCount<1)		//-- by iknow... 2005.10.4 --//	체크 없을경우 메시지..
	{
		AfxMessageBox(_T("선택된 파일이 없습니다.\n파일 추가후 작업을 원하는 파일목록 좌측 선택 상자에 체크 표시 하세요."));   // Unicode 2006.05	
		return;
	}

	CPlotSettingDlg dlg;
	dlg.SetPlotItemList(&itemList);
	CAcModuleResourceOverride UseThis;	//-- by iknow... 2005.11.4 --//
	dlg.DoModal();

	CPlotItemListIter Iter = itemList.begin();
	nIndex = m_wndFileList.GetNextItem(-1, LVNI_ALL);
	while (nIndex != -1)
	{
		if (m_wndFileList.GetItemStates(nIndex) & RC_ITEM_CHECKED)
		{
			if (Iter==itemList.end())		break;
			PLOTITEM* pItem = *Iter;
			UpDateFileList(pItem, nIndex, FALSE);	// 메인리스트 에 표시...
			Iter++;
		}
		nIndex = m_wndFileList.GetNextItem(nIndex, LVNI_ALL);
	}
	if(nCount<1)	return;

	for(Iter = itemList.begin();Iter != itemList.end();Iter++ )		delete (*Iter);
	itemList.clear();

	SaveCurrentList();

	m_wndFileList.SetFocus();
}

void CPwrPlotDlg::OnBnClickedButtonPlot()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (!CheckZeroDocStates())	return;

	CPlotItemList* pItemList = new CPlotItemList;
	int nCount = 0;
	int nIndex = m_wndFileList.GetNextItem(-1, LVNI_ALL);
	while (nIndex != -1)
	{
		if (m_wndFileList.GetItemStates(nIndex) & RC_ITEM_CHECKED)
		{
			PLOTITEM* pItem = new PLOTITEM;
			UpDateFileList(pItem, nIndex, TRUE);	
			pItemList->push_back(pItem);
			nCount++;
		}
		nIndex = m_wndFileList.GetNextItem(nIndex, LVNI_ALL);
	}
	if(nCount<1)		//-- by iknow... 2005.10.4 --//	체크 없을경우 메시지..
	{
		AfxMessageBox(_T("선택된 파일이 없습니다.\n파일 추가후 작업을 원하는 파일목록 좌측 선택 상자에 체크 표시 하세요."));   // Unicode 2006.05	
		return;
	}

	CString msg;
	msg.Format(
_T("%d개 파일에 대한 출력작업을 시작합니다!\
\n\n실제용지 출력 및 다량 출력시에는, 먼저 샘플 출력 및 DWF, JPG 파일로 테스트 출력 바랍니다.\
\n\n출력을 진행하시겠습니까?     "), nCount);
	if (AfxMessageBox(msg, MB_YESNO|MB_ICONQUESTION)!=IDYES)	return;
	
	ShowWindow(SW_HIDE);
	ProcessDlg::StartDlg(pItemList);
}

void CPwrPlotDlg::OnBnClickedButtonSetPlotview()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	ShowWindow(SW_HIDE);

	CAcModuleResourceOverride UseThis;	//-- by iknow... 2005.11.4 --//
	UINT nCtrlID = 0;
	do 
	{
		DwgViewDlg dlg;
		nCtrlID = dlg.DoModal();
	} while(nCtrlID==IDC_BUTTON_VIEW_ADD);

	ShowWindow(SW_SHOW);
}


void CPwrPlotDlg::OnBnClickedButtonOpenSelect()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SET_SIMPLE_LOG(acpxDataLocation()+_T("\\autoplot.log"));   // Unicode 2006.05	
	INIT_SIMPLE_LOG();

	bool bIsFailed = false;
	int nCount = 0;
	int nIndex = m_wndFileList.GetNextItem(-1, LVNI_ALL);
	while (nIndex != -1)
	{
		if (m_wndFileList.GetItemStates(nIndex) & RC_ITEM_CHECKED)
		{
			nCount++;
			CString strFile = m_wndFileList.GetItemText(nIndex, 1);		
			if (!OpenDwgFile(strFile += m_wndFileList.GetItemText(nIndex, 0)))
				bIsFailed = false;
		}
		nIndex = m_wndFileList.GetNextItem(nIndex, LVNI_ALL);
	}
	if(nCount<1)		//-- by iknow... 2005.10.4 --//	체크 없을경우 메시지..
	{
		AfxMessageBox(_T("선택된 파일이 없습니다.\n파일 추가후 작업을 원하는 파일목록 좌측 선택 상자에 체크 표시 하세요."));   // Unicode 2006.05	
		return;
	}

	if (bIsFailed)
		if (AfxMessageBox(_T("실패한 작업이 있습니다. \n\n지금 로그를 확인하시겠습니까?     "), MB_YESNO|MB_ICONQUESTION)==IDYES)   // Unicode 2006.05	
			SHOW_SIMPLE_LOG();
}


void CPwrPlotDlg::OnBnClickedButtonCmd()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (!CheckZeroDocStates())	return;

	CStringArray fnameArray, cmdArray;
	int nIndex = m_wndFileList.GetNextItem(-1, LVNI_ALL);
	while (nIndex != -1)
	{
		if (m_wndFileList.GetItemStates(nIndex) & RC_ITEM_CHECKED)
			fnameArray.Add(m_wndFileList.GetItemText(nIndex, 1) + m_wndFileList.GetItemText(nIndex, 0));
		nIndex = m_wndFileList.GetNextItem(nIndex, LVNI_ALL);
	}
	if(fnameArray.GetSize()<1)		//-- by iknow... 2005.10.4 --//	체크 없을경우 메시지..
	{
		AfxMessageBox(_T("선택된 파일이 없습니다.\n파일 추가후 작업을 원하는 파일목록 좌측 선택 상자에 체크 표시 하세요."));   // Unicode 2006.05	
		return;
	}

	CAcModuleResourceOverride UseThis;	//-- by iknow... 2005.11.4 --//
	CCmdSetDlg dlg;
	if (dlg.DoModal()!=IDOK)	return;

	dlg.GetCommandArray(fnameArray, cmdArray);	// 파일명에 따른 명령값을 위해 파일이름도 보냄...
	if (cmdArray.GetSize()<1)	return;

	ShowWindow(SW_HIDE);
	ProcessDlg::StartDlg(cmdArray);
}

void CPwrPlotDlg::OnBnClickedButtonClear()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (!CheckZeroDocStates())	return;

	CStringArray fnameArray;
	int nChkVal = 0;
	int nFormat = 0;
	int nIndex = m_wndFileList.GetNextItem(-1, LVNI_ALL);
	while (nIndex != -1)
	{
		if (m_wndFileList.GetItemStates(nIndex) & RC_ITEM_CHECKED)
			fnameArray.Add(m_wndFileList.GetItemText(nIndex, 1) + m_wndFileList.GetItemText(nIndex, 0));
		nIndex = m_wndFileList.GetNextItem(nIndex, LVNI_ALL);
	}
	if(fnameArray.GetSize()<1)		//-- by iknow... 2005.10.4 --//	체크 없을경우 메시지..
	{
		AfxMessageBox(_T("선택된 파일이 없습니다.\n파일 추가후 작업을 원하는 파일목록 좌측 선택 상자에 체크 표시 하세요."));   // Unicode 2006.05	
		return;
	}

	CAcModuleResourceOverride UseThis;	//-- by iknow... 2005.11.4 --//
	ApplyFuncDlg dlg;
	if (dlg.DoModal()!=IDOK)	return;

	dlg.GetDlgData(nChkVal, nFormat);
	if (!nChkVal || !nFormat)	return;

	ShowWindow(SW_HIDE);
	ProcessDlg::StartDlg(fnameArray, nChkVal, nFormat);
}

void CPwrPlotDlg::OnBnClickedButtonConfig()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//runByFunctionAddr(_T("PpConfig"));   // Unicode 2006.05	
	runByFunctionAddr(_T("AtPlotCfg"));   // Unicode 2006.05	
}

void CPwrPlotDlg::OnClickPpFlist(NMHDR* pNMHDR, LRESULT* pResult) 
{
	//int index = m_wndFileList.GetNextItem( -1, LVNI_SELECTED);
	//if (index==-1)	return;

	//POSITION pos = m_wndFileList.GetFirstSelectedItemPosition();
	//index = m_wndFileList.GetNextSelectedItem(pos);
	//CString strTemp = m_wndFileList.GetItemText(index, 1);
	//strTemp += m_wndFileList.GetItemText(index, 0);

	//ShowThumbnail(strTemp);
	*pResult = 0;
}

// 메인 리스트 내용을 지정 노드로........
void CPwrPlotDlg::SaveCurrentList()
{
//-- by iknow... 2006.10.19 --// list lock
	HTREEITEM hItem = m_wndPlotTree.GetSelectedItem();
	if(hItem==NULL) return;	

	m_wndFileList.LockWindowUpdate();

	CPlotItemList ItemList;
	int nIndex = m_wndFileList.GetNextItem(-1, LVNI_ALL);
	while (nIndex != -1)
	{
		PLOTITEM* pItem = new PLOTITEM;
		UpDateFileList(pItem, nIndex, TRUE);	
		ItemList.push_back(pItem);
		nIndex = m_wndFileList.GetNextItem(nIndex, LVNI_ALL);
	}

	m_wndFileList.UnlockWindowUpdate();

	m_database.Save(hItem, ItemList);

	CPlotItemListIter Iter;
	for(Iter = ItemList.begin();Iter != ItemList.end();Iter++ )		delete (*Iter);
	ItemList.clear();
}

// 지정 노드의 내용을 메인 리스트로 불러오기..
void CPwrPlotDlg::LoadCurrentList()
{
	CPlotItemList itemList;
	HTREEITEM hItem = m_wndPlotTree.GetSelectedItem();
	m_database.GetPlotItemList(hItem, itemList);

	m_wndFileList.SetRedraw(FALSE);
	m_wndFileList.DeleteAllItems();

	CPlotItemListIter Iter;
	int nLen = itemList.size();
	for(int i=0;i<nLen;i++)
	{
		PLOTITEM* pItem = itemList[i];
		
		CString strExt;
		CPath filePath(pItem->strFileName);
		strExt = filePath.GetExtension();

		m_wndFileList.InsertItem(i, NULL, AddExtIcon(strExt));   // Unicode 2006.05	
		UpDateFileList(pItem, i, FALSE);	// 메인리스트 에 표시...
	}
	m_wndFileList.SetRedraw();

	for(Iter = itemList.begin();Iter != itemList.end();Iter++ )		delete (*Iter);
	itemList.clear();
}

void CPwrPlotDlg::ShowThumbnail(CString strFileName)
{
	CDwgImage thumb;
	CRect srect,ImageRect; 
	if (m_hBitmap) 
	{
		::DeleteObject(m_hBitmap);
		m_hBitmap = NULL;
	}	
	//	m_vSplitBar.GetClientRect(&srect);

	//ImageRect.SetRect(0,0,srect.Width(),srect.Height());
	((CStatic*)GetDlgItem(IDC_PP_THUMBNAIL))->GetClientRect(&srect);

	if(srect.Width()<180) ImageRect.SetRect(0,0,srect.Width(),srect.Height());
	else				  ImageRect.SetRect(0,0,180,180);

	thumb.LoadDwgBitmap(strFileName, m_hBitmap, ImageRect);
	((CStatic*)GetDlgItem(IDC_PP_THUMBNAIL))->SetBitmap(m_hBitmap);
}


void CPwrPlotDlg::OnSetFocus(CWnd* pOldWnd)
{
	CDialog::OnSetFocus(pOldWnd);
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.

	m_wndFileList.SetFocus();
}

void CPwrPlotDlg::OnTvnBegindragPpTree(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMTREEVIEW pNMTreeView = reinterpret_cast<LPNMTREEVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	ads_printf("\nOnTvnBegindragPpTree");
	*pResult = 0;
}

void CPwrPlotDlg::OnMnAutho()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	runByFunctionAddr(_T("PpAutho"));  // Unicode 2006.05	
}

void CPwrPlotDlg::OnMnHelp()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	runByFunctionAddr(_T("PpHelp"));  // Unicode 2006.05	
}

void CPwrPlotDlg::OnMnAbout()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	runByFunctionAddr(_T("AboutPp"));  // Unicode 2006.05	
} 

void CPwrPlotDlg::OnMnSendmail()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	::ShellExecute(NULL, NULL, _T("mailto:info@cadpoint.co.kr"), NULL, NULL, SW_SHOWNORMAL);  // Unicode 2006.05	
}

void CPwrPlotDlg::OnMnHomepage()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	::ShellExecute(NULL, NULL, _T("http://www.cadpoint.co.kr"), NULL, NULL, SW_SHOWNORMAL);  // Unicode 2006.05	
}

void CPwrPlotDlg::OnMnAspage()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	::ShellExecute(NULL, NULL, _T("http://help.cadpoint.co.kr"), NULL, NULL, SW_SHOWNORMAL);  // Unicode 2006.05	
}

void CPwrPlotDlg::OnBnClickedButtonUpItem()
{
	if(m_wndFileList.GetSelectedCount() > 1){
		AfxMessageBox(_T("이동은 하나의 파일만 가능합니다."));
		return;
	}

	POSITION pos = m_wndFileList.GetFirstSelectedItemPosition();
	if(pos){
		int nItem = m_wndFileList.GetNextSelectedItem(pos);
		if(nItem==0) return;

		m_wndFileList.SetRedraw(FALSE);
		
		CString strTmp;	
		strTmp = m_wndFileList.GetItemText(nItem, 1);
		strTmp += m_wndFileList.GetItemText(nItem, 0);
		m_wndFileList.DeleteItem(nItem);

		AddNewFile(strTmp, nItem-1);
		m_wndFileList.SetItemStates(nItem-1, RC_ITEM_SELECTED);

		m_wndFileList.SetRedraw();
		m_wndFileList.SetFocus();

		SaveCurrentList();
	}
}

void CPwrPlotDlg::OnBnClickedButtonDownItem()
{
	if(m_wndFileList.GetSelectedCount() > 1){
		AfxMessageBox(_T("이동은 하나의 파일만 가능합니다."));
		return;
	}

	POSITION pos = m_wndFileList.GetFirstSelectedItemPosition();
	if(pos){
		int nItem = m_wndFileList.GetNextSelectedItem(pos);
		if(nItem==m_wndFileList.GetItemCount()-1) return;

		m_wndFileList.SetRedraw(FALSE);
		
		CString strTmp;	
		strTmp = m_wndFileList.GetItemText(nItem, 1);
		strTmp += m_wndFileList.GetItemText(nItem, 0);
		m_wndFileList.DeleteItem(nItem);

		AddNewFile(strTmp, nItem+1);
		m_wndFileList.SetItemStates(nItem+1, RC_ITEM_SELECTED);

		m_wndFileList.SetRedraw();
		m_wndFileList.SetFocus();
		
		SaveCurrentList();
	}
}
