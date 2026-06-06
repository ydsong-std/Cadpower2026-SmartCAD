// UpdateFuncDlg.cpp : implementation file
//

#include "stdafx.h"
#include "UpdateFunc.h"
#include "UpdateFuncDlg.h"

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
// CUpdateFuncDlg dialog

CUpdateFuncDlg::CUpdateFuncDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CUpdateFuncDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CUpdateFuncDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_nFreq = 7;
	m_bActive = TRUE;

	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CUpdateFuncDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CUpdateFuncDlg)
	DDX_Text(pDX, IDC_EDT_FREQ, m_nFreq);
	DDV_MinMaxUInt(pDX, m_nFreq, 0, 30);
	DDX_Check(pDX, IDC_CHK_ACTIVE, m_bActive);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CUpdateFuncDlg, CDialog)
	//{{AFX_MSG_MAP(CUpdateFuncDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CUpdateFuncDlg message handlers

BOOL CUpdateFuncDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	
	// TODO: Add extra initialization here

	LoadProfile();
	UpdateData(FALSE);

	// 제품명 표시
	GetDlgItem(IDC_EDIT)->SetWindowText(acpxProductName());	//-- by iknow... 2006.4.27 --//
	
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CUpdateFuncDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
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

void CUpdateFuncDlg::OnPaint() 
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
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CUpdateFuncDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CUpdateFuncDlg::LoadProfile()
{
	CString strIni = acpxDataLocation() + _T("\\") + UPDATE_CFG_FILE;
	_LoadPro(_T("CONFIG"), _T("Activation"), (bool&)m_bActive, TRUE, strIni); // 2007.1 x64 Migration
	_LoadPro(_T("CONFIG"), _T("Freqency"), (int &)m_nFreq, 7, strIni);  // 2007.1 x64 Migration
}

void CUpdateFuncDlg::SaveProfile()
{
	CString strIni = acpxDataLocation() + _T("\\") + UPDATE_CFG_FILE;
	_SavePro(_T("CONFIG"), _T("Activation"), (bool)m_bActive, strIni);  // 2007.1 x64 Migration
	_SavePro(_T("CONFIG"), _T("Freqency"), (int)m_nFreq, strIni);	// 2007.1 x64 Migration
}

void CUpdateFuncDlg::OnOK()
{
	UpdateData(TRUE);
	SaveProfile();

	CDialog::OnOK();
}

