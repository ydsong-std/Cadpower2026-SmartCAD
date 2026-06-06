// SystemInfoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "CpUserInfo.h"
#include "SystemInfoDlg.h"

//#include "os.h"
#include "CpRegSys.h"
#include "CpRegUser.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSystemInfoDlg dialog


CSystemInfoDlg::CSystemInfoDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSystemInfoDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSystemInfoDlg)
	m_brand = _T("");
	m_cpu = _T("");
	m_email = _T("");
	m_graphic_card = _T("");
	m_hangul = _T("");
	m_internet = -1;
	m_server = -1;
	m_os = _T("");
	m_plotter = _T("");
	m_printer = _T("");
	m_ram = _T("");
	//}}AFX_DATA_INIT
}


void CSystemInfoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSystemInfoDlg)
	DDX_Text(pDX, IDC_BRAND, m_brand);
	DDX_Text(pDX, IDC_CPU, m_cpu);
	DDX_Text(pDX, IDC_EMAIL, m_email);
	DDX_Text(pDX, IDC_GRAPHIC_CARD, m_graphic_card);
	DDX_Text(pDX, IDC_HANGUL, m_hangul);
	DDX_Radio(pDX, IDC_IT_USE, m_internet);
	DDX_Radio(pDX, IDC_NET_SERVER, m_server);
	DDX_Text(pDX, IDC_OS, m_os);
	DDX_Text(pDX, IDC_PLOTTER, m_plotter);
	DDX_Text(pDX, IDC_PRINTER, m_printer);
	DDX_Text(pDX, IDC_RAM, m_ram);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSystemInfoDlg, CDialog)
	//{{AFX_MSG_MAP(CSystemInfoDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSystemInfoDlg message handlers

BOOL CSystemInfoDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	/*switch (GetProcessorType()) {
	case PROCESSOR_INTEL_386 : m_cpu = _T("386"); break;
	case PROCESSOR_INTEL_486 : m_cpu = _T("486"); break;
	case PROCESSOR_INTEL_PENTIUM : m_cpu = _T("PENTIUM"); break;
	}*/
//	CpUserInfo CUI;
	CpRegSys CUI;
	if (CUI.IsOpened())
		CUI.Get(m_cpu, m_os, m_graphic_card, m_ram, m_brand, m_plotter, 
			m_printer, m_internet, m_server, m_email, m_hangul);
	m_internet = (m_internet == 0) ? 1 : 0;
	m_server = (m_server == 0) ? 1 : 0;
/*
	if (IsWin95()) m_os = _T("Windows 95");
	else if (IsWin98()) m_os = _T("Windows 98");
	else if (IsWinNT()) m_os = _T("Windows NT 4.0");
	else if (IsWin2000()) m_os = _T("Windows 2000");
*/
	m_os = GetOsVersion(); // modified by lado

	m_ram.Format(_T("%ldMb"), GetTotalMemory());

	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CSystemInfoDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	m_internet = (m_internet == 0) ? 1 : 0;
	m_server = (m_server == 0) ? 1 : 0;

//	CpUserInfo CUI;
	CpRegSys CUI;

	CUI.Set(m_cpu, m_os, m_graphic_card, m_ram, m_brand, m_plotter, 
		m_printer, m_internet, m_server, m_email, m_hangul);
	CUI.Save();

	CDialog::OnOK();
}
