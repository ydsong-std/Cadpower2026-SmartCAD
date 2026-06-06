// ConfigDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ConfigDlg.h"

//#include "XBrowseForFolder.h"


// ConfigDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(ConfigDlg, CDialog)
ConfigDlg::ConfigDlg(CWnd* pParent /*=NULL*/)
	: CDialog(ConfigDlg::IDD, pParent)
	, m_bPlotDef(FALSE)
	, m_bBkgDef(FALSE)
	, m_bCmdDef(FALSE)
	, m_nPlotOut(0)
	, m_nBkgOut(0)
	, m_nCmdOut(0)
	, m_strPlotName(_T(""))
	, m_strBkgName(_T(""))
	, m_strCmdName(_T(""))
	, m_strPlotDir(_T(""))
	, m_strBkgDir(_T(""))
	, m_strCmdDir(_T(""))
{
}

ConfigDlg::~ConfigDlg()
{
}

void ConfigDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Check(pDX, IDC_CHECK_CFG_PLOT, m_bPlotDef);
	DDX_Check(pDX, IDC_CHECK_CFG_BKG, m_bBkgDef);
	DDX_Check(pDX, IDC_CHECK_CFG_CMD, m_bCmdDef);
	DDX_Radio(pDX, IDC_RADIO_CFG_PLOT1, m_nPlotOut);
	DDX_Radio(pDX, IDC_RADIO_CFG_BKG1, m_nBkgOut);
	DDX_Radio(pDX, IDC_RADIO_CFG_CMD1, m_nCmdOut);
	DDX_Text(pDX, IDC_EDIT_CFG_PLOT1, m_strPlotName);
	DDX_Text(pDX, IDC_EDIT_CFG_BKG1, m_strBkgName);
	DDX_Text(pDX, IDC_EDIT_CFG_CMD1, m_strCmdName);
	DDX_Text(pDX, IDC_EDIT_CFG_PLOT2, m_strPlotDir);
	DDX_Text(pDX, IDC_EDIT_CFG_BKG2, m_strBkgDir);
	DDX_Text(pDX, IDC_EDIT_CFG_CMD2, m_strCmdDir);
}


BEGIN_MESSAGE_MAP(ConfigDlg, CDialog)
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_CHECK_CFG_PLOT, UpdateDialog)
	ON_BN_CLICKED(IDC_CHECK_CFG_BKG, UpdateDialog)
	ON_BN_CLICKED(IDC_CHECK_CFG_CMD, UpdateDialog)
	ON_BN_CLICKED(IDC_RADIO_CFG_PLOT1, UpdateDialog)
	ON_BN_CLICKED(IDC_RADIO_CFG_PLOT2, UpdateDialog)
	ON_BN_CLICKED(IDC_RADIO_CFG_PLOT3, UpdateDialog)
	ON_BN_CLICKED(IDC_RADIO_CFG_BKG1, UpdateDialog)
	ON_BN_CLICKED(IDC_RADIO_CFG_BKG2, UpdateDialog)
	ON_BN_CLICKED(IDC_RADIO_CFG_BKG3, UpdateDialog)
	ON_BN_CLICKED(IDC_RADIO_CFG_CMD1, UpdateDialog)
	ON_BN_CLICKED(IDC_RADIO_CFG_CMD2, UpdateDialog)
	ON_BN_CLICKED(IDC_RADIO_CFG_CMD3, UpdateDialog)
	ON_BN_CLICKED(IDC_BUTTON_PLOT, OnBnClickedButtonPlot)
	ON_BN_CLICKED(IDC_BUTTON_BKG, OnBnClickedButtonBkg)
	ON_BN_CLICKED(IDC_BUTTON_CMD, OnBnClickedButtonCmd)
END_MESSAGE_MAP()


// ConfigDlg 메시지 처리기입니다.

BOOL ConfigDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.11.1 --// 아이콘 추가.

	LoadProfile();

	UpdateDialog();
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void ConfigDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CDialog::OnClose();
}

void ConfigDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SaveProfile();
	OnOK();
}

int ConfigDlg::LoadProfile(void)
{
	CpCoVariable PlotDef(_T("Config\\bPlotDef"));  // Unicode 2006.05	
	m_bPlotDef = (PlotDef.Type()==CpCoVariable::VTINT)?(BOOL)PlotDef:TRUE;
	CpCoVariable BkgDef(_T("Config\\bBkgDef"));  // Unicode 2006.05	
	m_bBkgDef = (BkgDef.Type()==CpCoVariable::VTINT)?(BOOL)BkgDef:TRUE;
	CpCoVariable CmdDef(_T("Config\\bCmdDef"));  // Unicode 2006.05	
	m_bCmdDef = (CmdDef.Type()==CpCoVariable::VTINT)?(BOOL)CmdDef:TRUE;

	CpCoVariable PlotOut(_T("Config\\nPlotOut"));  // Unicode 2006.05	
	m_nPlotOut = (PlotOut.Type()==CpCoVariable::VTINT)?(int)PlotOut:0;
	CpCoVariable BkgOut(_T("Config\\nBkgOut"));  // Unicode 2006.05	
	m_nBkgOut = (BkgOut.Type()==CpCoVariable::VTINT)?(int)BkgOut:1;
	CpCoVariable CmdOut(_T("Config\\nCmdOut"));  // Unicode 2006.05	
	m_nCmdOut = (CmdOut.Type()==CpCoVariable::VTINT)?(int)CmdOut:1;

	CpCoVariable PlotName(_T("Config\\strPlotName"));  // Unicode 2006.05	
	m_strPlotName = (PlotName.Type()==CpCoVariable::VTSTRING)?(LPCTSTR)PlotName:STRING_PLOT_OUT_PATH;
	CpCoVariable BkgName(_T("Config\\strBkgName"));  // Unicode 2006.05	
	m_strBkgName = (BkgName.Type()==CpCoVariable::VTSTRING)?(LPCTSTR)BkgName:STRING_BKG_OUT_PATH;
	CpCoVariable CmdName(_T("Config\\strCmdName"));  // Unicode 2006.05	
	m_strCmdName = (CmdName.Type()==CpCoVariable::VTSTRING)?(LPCTSTR)CmdName:STRING_CMD_OUT_PATH;

	CString strTemp = acpxDataLocation() + _T("\\Temp");
	CpCoVariable PlotDir(_T("Config\\strPlotDir"));  // Unicode 2006.05	
	m_strPlotDir = (PlotDir.Type()==CpCoVariable::VTSTRING)?(LPCTSTR)PlotDir:strTemp;
	CpCoVariable BkgDir(_T("Config\\strBkgDir"));  // Unicode 2006.05	
	m_strBkgDir = (BkgDir.Type()==CpCoVariable::VTSTRING)?(LPCTSTR)BkgDir:strTemp;
	CpCoVariable CmdDir(_T("Config\\strCmdDir")); // Unicode 2006.05	
	m_strCmdDir = (CmdDir.Type()==CpCoVariable::VTSTRING)?(LPCTSTR)CmdDir:strTemp;

	UpdateData(FALSE);

	return 0;
}

int ConfigDlg::SaveProfile(void)
{
	UpdateData(TRUE);

	CpCoVariable PlotDef(_T("Config\\bPlotDef"));  // Unicode 2006.05	
	PlotDef = m_bPlotDef;
	CpCoVariable BkgDef(_T("Config\\bBkgDef"));  // Unicode 2006.05	
	BkgDef = m_bBkgDef;
	CpCoVariable CmdDef(_T("Config\\bCmdDef"));  // Unicode 2006.05	
	CmdDef = m_bCmdDef;

	CpCoVariable PlotOut(_T("Config\\nPlotOut"));  // Unicode 2006.05	
	PlotOut = m_nPlotOut;
	CpCoVariable BkgOut(_T("Config\\nBkgOut"));  // Unicode 2006.05	
	BkgOut = m_nBkgOut;
	CpCoVariable CmdOut(_T("Config\\nCmdOut"));  // Unicode 2006.05	
	CmdOut = m_nCmdOut;

	CpCoVariable PlotName(_T("Config\\strPlotName"));  // Unicode 2006.05	
	PlotName = m_strPlotName;
	CpCoVariable BkgName(_T("Config\\strBkgName"));  // Unicode 2006.05	
	BkgName = m_strBkgName;
	CpCoVariable CmdName(_T("Config\\strCmdName"));  // Unicode 2006.05	
	CmdName = m_strCmdName;

	CString strTemp = acpxDataLocation() + _T("\\Temp");
	CpCoVariable PlotDir(_T("Config\\strPlotDir"));  // Unicode 2006.05	
	PlotDir = m_strPlotDir;
	CpCoVariable BkgDir(_T("Config\\strBkgDir"));  // Unicode 2006.05	
	BkgDir = m_strBkgDir;
	CpCoVariable CmdDir(_T("Config\\strCmdDir"));  // Unicode 2006.05	
	CmdDir = m_strCmdDir;

	return 0;
}

void ConfigDlg::OnBnClickedButtonPlot()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	TCHAR szFolder[MAX_PATH*2] = {0};
	BOOL bRet = XBrowseForFolder(m_hWnd, m_strPlotDir, szFolder, sizeof(szFolder)/sizeof(TCHAR)-2);
	if (!bRet)		return;
	m_strPlotDir = szFolder;

	UpdateData(FALSE);
}

void ConfigDlg::OnBnClickedButtonBkg()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	TCHAR szFolder[MAX_PATH*2] = {0};
	BOOL bRet = XBrowseForFolder(m_hWnd, m_strBkgDir, szFolder, sizeof(szFolder)/sizeof(TCHAR)-2);
	if (!bRet)		return;
	m_strPlotDir = szFolder;

	UpdateData(FALSE);
}

void ConfigDlg::OnBnClickedButtonCmd()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	TCHAR szFolder[MAX_PATH*2] = {0};
	BOOL bRet = XBrowseForFolder(m_hWnd, m_strCmdDir, szFolder, sizeof(szFolder)/sizeof(TCHAR)-2);
	if (!bRet)		return;
	m_strPlotDir = szFolder;

	UpdateData(FALSE);
}

void ConfigDlg::UpdateDialog()
{
	UpdateData(TRUE);

	GetDlgItem(IDC_RADIO_CFG_PLOT1)->EnableWindow(!m_bPlotDef);
	GetDlgItem(IDC_RADIO_CFG_PLOT2)->EnableWindow(!m_bPlotDef);
	GetDlgItem(IDC_RADIO_CFG_PLOT3)->EnableWindow(!m_bPlotDef);
	if(m_bPlotDef)
	{
		m_nPlotOut = 0;
		GetDlgItem(IDC_EDIT_CFG_PLOT1)->EnableWindow(!m_bPlotDef);
		GetDlgItem(IDC_EDIT_CFG_PLOT2)->EnableWindow(!m_bPlotDef);
		GetDlgItem(IDC_BUTTON_PLOT)->EnableWindow(!m_bPlotDef);
	}
	else
	{
		GetDlgItem(IDC_EDIT_CFG_PLOT1)->EnableWindow((m_nPlotOut==1)?TRUE:FALSE);
		GetDlgItem(IDC_EDIT_CFG_PLOT2)->EnableWindow((m_nPlotOut==2)?TRUE:FALSE);
		GetDlgItem(IDC_BUTTON_PLOT)->EnableWindow((m_nPlotOut==2)?TRUE:FALSE);
	}

	GetDlgItem(IDC_RADIO_CFG_BKG1)->EnableWindow(!m_bBkgDef);
	GetDlgItem(IDC_RADIO_CFG_BKG2)->EnableWindow(!m_bBkgDef);
	GetDlgItem(IDC_RADIO_CFG_BKG3)->EnableWindow(!m_bBkgDef);
	if(m_bBkgDef)
	{
		m_nBkgOut = 1;
		m_strBkgName = STRING_BKG_OUT_PATH;
		GetDlgItem(IDC_EDIT_CFG_BKG1)->EnableWindow(!m_bBkgDef);
		GetDlgItem(IDC_EDIT_CFG_BKG2)->EnableWindow(!m_bBkgDef);
		GetDlgItem(IDC_BUTTON_BKG)->EnableWindow(!m_bBkgDef);
	}
	else
	{
		GetDlgItem(IDC_EDIT_CFG_BKG1)->EnableWindow((m_nBkgOut==1)?TRUE:FALSE);
		GetDlgItem(IDC_EDIT_CFG_BKG2)->EnableWindow((m_nBkgOut==2)?TRUE:FALSE);
		GetDlgItem(IDC_BUTTON_BKG)->EnableWindow((m_nBkgOut==2)?TRUE:FALSE);
	}


	GetDlgItem(IDC_RADIO_CFG_CMD1)->EnableWindow(!m_bCmdDef);
	GetDlgItem(IDC_RADIO_CFG_CMD2)->EnableWindow(!m_bCmdDef);
	GetDlgItem(IDC_RADIO_CFG_CMD3)->EnableWindow(!m_bCmdDef);
	if(m_bCmdDef)
	{
		m_nCmdOut = 1;
		m_strCmdName = STRING_CMD_OUT_PATH;
		GetDlgItem(IDC_EDIT_CFG_CMD1)->EnableWindow(!m_bCmdDef);
		GetDlgItem(IDC_EDIT_CFG_CMD2)->EnableWindow(!m_bCmdDef);
		GetDlgItem(IDC_BUTTON_CMD)->EnableWindow(!m_bCmdDef);
	}
	else
	{
		GetDlgItem(IDC_EDIT_CFG_CMD1)->EnableWindow((m_nCmdOut==1)?TRUE:FALSE);
		GetDlgItem(IDC_EDIT_CFG_CMD2)->EnableWindow((m_nCmdOut==2)?TRUE:FALSE);
		GetDlgItem(IDC_BUTTON_CMD)->EnableWindow((m_nCmdOut==2)?TRUE:FALSE);
	}


	UpdateData(FALSE);
}
