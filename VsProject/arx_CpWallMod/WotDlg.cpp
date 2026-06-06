// WotDlg.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "WotDlg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "profileFunc.h"
//#include "CpVersion.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWotDlg dialog


CWotDlg::CWotDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWotDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWotDlg)
	m_chkThreshold = FALSE;
	m_chkWallDist = FALSE;
	m_walldist = 0.0;
	m_width = 0.0;
	//}}AFX_DATA_INIT
}


void CWotDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWotDlg)
	DDX_Check(pDX, IDC_THRESHOLD_CHECK, m_chkThreshold);
	DDX_Check(pDX, IDC_WALLDIST_CHECK, m_chkWallDist);
	DDX_Text(pDX, IDC_WALLDIST, m_walldist);
	DDX_Text(pDX, IDC_WIDTH, m_width);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWotDlg, CDialog)
	//{{AFX_MSG_MAP(CWotDlg)
	ON_BN_CLICKED(IDC_THRESHOLD_CHECK, OnThresholdCheck)
	ON_BN_CLICKED(IDC_WALLDIST_CHECK, OnWalldistCheck)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWotDlg message handlers

BOOL CWotDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.


	LoadProfile();
	UpdateData(false);
	UpdateStatus();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CWotDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(true);
	SaveProfile();
	CDialog::OnOK();
}

void CWotDlg::OnThresholdCheck() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	UpdateStatus();
}

void CWotDlg::OnWalldistCheck() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	UpdateStatus();
}

void CWotDlg::UpdateStatus()
{
	GetDlgItem(IDC_WALLDIST)->EnableWindow(m_chkWallDist);
	GetDlgItem(IDC_STATIC_WOT1)->ShowWindow(!m_chkThreshold ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_STATIC_WOT2)->ShowWindow(m_chkThreshold ? SW_SHOW : SW_HIDE);
}

void CWotDlg::SaveProfile()
{
	TCHAR section[50] = _T("_WALL OPEN TRIM_"); 
	//CString inifile;
	//CPReg cpReg;
	//inifile = cpReg.Location();
	//if (inifile.Right(1) != "\\") inifile += "\\";
	//inifile += "Info\\Wall.info";
	CString inifile = acpxDataLocation(8) + _T("\\Wall.info"); // modified by lado  

	_SavePro(section, _T("bTHRESHOLD"), m_chkThreshold, inifile);  
	_SavePro(section, _T("bWALL"), m_chkWallDist, inifile);  
	_SavePro(section, _T("WALLDIST"), m_walldist, inifile);  
	_SavePro(section, _T("WIDTH"), m_width, inifile);  
}

void CWotDlg::LoadProfile()
{
	TCHAR section[50] = _T("_WALL OPEN TRIM_");  
	//CString inifile;
	//CPReg cpReg;
	//inifile = cpReg.Location();
	//if (inifile.Right(1) != "\\") inifile += "\\";
	//inifile += "Info\\Wall.info";
	CString inifile = acpxDataLocation(8) + _T("\\Wall.info"); // modified by lado  

	_LoadPro(section, _T("bTHRESHOLD"), m_chkThreshold, m_chkThreshold, inifile);  
	_LoadPro(section, _T("bWALL"), m_chkWallDist, m_chkWallDist, inifile);  
	_LoadPro(section, _T("WALLDIST"), m_walldist, m_walldist, inifile);  
	_LoadPro(section, _T("WIDTH"), m_width, m_width, inifile);  
}
