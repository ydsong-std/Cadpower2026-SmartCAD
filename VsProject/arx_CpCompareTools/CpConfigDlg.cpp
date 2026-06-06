// CpConfigDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "CpConfigDlg.h"

#include "CpMetaData.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpConfigDlg dialog


CpConfigDlg::CpConfigDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpConfigDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpConfigDlg)
	m_strLogFile = _T("");
	m_strMarkFile = _T("");
	m_strFinalLog = _T("");
	m_dTolerance = 0.0001;
	m_dSelTol = 1.0;
	m_bUnits = FALSE;
	m_bDimVar = FALSE;
	m_nMSCount = 0;
	m_nPSCount = 0;
	m_nElimLevel = 0;
	m_strDLayer = _T("");
	m_dDIntRad = 0.0;
	m_dDExtRad = 0.0;
	m_dDTextSize = 0.0;
	//}}AFX_DATA_INIT
}


void CpConfigDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpConfigDlg)
	DDX_Text(pDX, IDC_LOGFILE_EDIT, m_strLogFile);
	DDX_Text(pDX, IDC_MARKFILE_EDIT, m_strMarkFile);
	DDX_Text(pDX, IDC_FINALLOG_EDIT, m_strFinalLog);
	DDX_Text(pDX, IDC_TOLERANCE_EDIT, m_dTolerance);
	DDX_Text(pDX, IDC_SELTOL_EDIT, m_dSelTol);
	DDX_Check(pDX, IDC_UNITS_CHECK, m_bUnits);
	DDX_Check(pDX, IDC_DIMVAR_CHECK, m_bDimVar);
	DDX_Text(pDX, IDC_MSCOUNT_EDIT, m_nMSCount);
	DDX_Text(pDX, IDC_PSCOUNT_EDIT, m_nPSCount);
	DDX_CBIndex(pDX, IDC_ELIMLEVEL_COMBO, m_nElimLevel);
	DDX_Text(pDX, IDC_DONUTLAYER_EDIT, m_strDLayer);
	DDX_Text(pDX, IDC_DONUTIN_EDIT, m_dDIntRad);
	DDX_Text(pDX, IDC_DONUTOUT_EDIT, m_dDExtRad);
	DDX_Text(pDX, IDC_DONUTTEXT_EDIT, m_dDTextSize);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpConfigDlg, CDialog)
	//{{AFX_MSG_MAP(CpConfigDlg)
	ON_BN_CLICKED(IDC_SAVE_BUTTON, OnSaveButton)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpConfigDlg message handlers

BOOL CpConfigDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	GetFromMeta();
	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CpConfigDlg::OnSaveButton() 
{
	// TODO: Add your control notification handler code here
	UpdateData();
	PutToMeta();
	input.WriteData();
}

void CpConfigDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData();
	PutToMeta();
	
	CDialog::OnOK();
}

BOOL CpConfigDlg::GetFromMeta()
{
	m_strLogFile = input.m_strLogFile;
	m_strMarkFile = input.m_strMarkFile;
	m_strFinalLog = input.m_strFinalLog;
	m_dTolerance = input.m_dTolerance;
	m_dSelTol = input.m_dSelTol;
	m_strDLayer = input.m_strDLayer;
	m_dDIntRad = input.m_dDIntRad;
	m_dDExtRad = input.m_dDExtRad;
	m_dDTextSize = input.m_dDTextSize;
	m_nMSCount = input.m_nMSCount;
	m_nPSCount = input.m_nPSCount;
	m_bUnits = input.m_bUnits;
	m_bDimVar = input.m_bDimVar;
	m_nElimLevel = input.m_nElimLevel - 1;

	return TRUE;
}

BOOL CpConfigDlg::PutToMeta()
{
	input.m_strLogFile = m_strLogFile;
	input.m_strMarkFile = m_strMarkFile;
	input.m_strFinalLog = m_strFinalLog;
	input.m_dTolerance = m_dTolerance;
	input.m_dSelTol = m_dSelTol;
	input.m_strDLayer = m_strDLayer;
	input.m_dDIntRad = m_dDIntRad;
	input.m_dDExtRad = m_dDExtRad;
	input.m_dDTextSize = m_dDTextSize;
	input.m_nMSCount = m_nMSCount;
	input.m_nPSCount = m_nPSCount;
	input.m_bUnits = m_bUnits;
	input.m_bDimVar = m_bDimVar;
	input.m_nElimLevel = m_nElimLevel + 1;

	return TRUE;
}
