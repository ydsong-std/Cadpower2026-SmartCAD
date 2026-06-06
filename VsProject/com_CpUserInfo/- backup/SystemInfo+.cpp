// SystemInfo.cpp : implementation file
//

#include "stdafx.h"
#include "cpinfo.h"
#include "SystemInfo.h"
#include "os.h"
#include "cpUserInfo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSystemInfo dialog


CSystemInfo::CSystemInfo(CWnd* pParent /*=NULL*/)
	: CDialog(CSystemInfo::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSystemInfo)
	m_cpu = _T("");
	m_email = _T("");
	m_graphic_card = _T("");
	m_hangul = _T("");
	m_internet = 1;
	m_server = 1;
	m_os = _T("");
	m_plotter = _T("");
	m_printer = _T("");
	m_ram = _T("");
	m_brand = _T("");
	//}}AFX_DATA_INIT
}


void CSystemInfo::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSystemInfo)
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
	DDX_Text(pDX, IDC_BRAND, m_brand);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSystemInfo, CDialog)
	//{{AFX_MSG_MAP(CSystemInfo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSystemInfo message handlers

BOOL CSystemInfo::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	/*switch (GetProcessorType()) {
	case PROCESSOR_INTEL_386 : m_cpu = _T("386"); break;
	case PROCESSOR_INTEL_486 : m_cpu = _T("486"); break;
	case PROCESSOR_INTEL_PENTIUM : m_cpu = _T("PENTIUM"); break;
	}*/
	CpUserInfo CUI;
	CUI.Get(m_cpu, m_os, m_graphic_card, m_ram, m_brand, m_plotter, 
		m_printer, m_internet, m_server, m_email, m_hangul);
	if (IsWin95()) m_os = _T("Windows 95");
	else if (IsWin98()) m_os = _T("Windows 98");
	else if (IsWinNT()) m_os = _T("Windows NT 4.0");
	else if (IsWin2000()) m_os = _T("Windows 2000");

	m_ram.Format(_T("%ldMb"), GetTotalMemory()); // Unicode 2006.05

	UpdateData(false);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CSystemInfo::OnOK() 
{
	UpdateData(true);

	CpUserInfo CUI;

	CUI.Set(m_cpu, m_os, m_graphic_card, m_ram, m_brand, m_plotter, 
		m_printer, m_internet, m_server, m_email, m_hangul);
	CUI.Save();
	
	CDialog::OnOK();
}
