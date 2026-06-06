// CompareDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "CpMetaData.h"
#include "CompareDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CpMetaData input;

/////////////////////////////////////////////////////////////////////////////
// CCompareDlg dialog


CCompareDlg::CCompareDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCompareDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCompareDlg)
	m_strSource = _T("");
	m_strTarget = _T("");
	m_dDIntRad = 0.0;
	m_dDExtRad = 0.0;
	m_dDTextSize = 0.0;
	m_strDLayer = _T("");
	m_strLogFile = _T("");
	m_strMarkFile = _T("");
	m_dSelTol = 0.0;
	m_dTolerance = 0.0;
	//}}AFX_DATA_INIT
}


void CCompareDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCompareDlg)
	DDX_Text(pDX, IDC_EDIT_SOURCE, m_strSource);
	DDX_Text(pDX, IDC_EDIT_TARGET, m_strTarget);
	DDX_Text(pDX, IDC_EDIT_DONUTIN, m_dDIntRad);
	DDX_Text(pDX, IDC_EDIT_DONUTOUT, m_dDExtRad);
	DDX_Text(pDX, IDC_EDIT_DONUTTEXT, m_dDTextSize);
	DDX_Text(pDX, IDC_EDIT_DONUTLAYER, m_strDLayer);
	DDX_Text(pDX, IDC_EDIT_LOGFILE, m_strLogFile);
	DDX_Text(pDX, IDC_EDIT_MARKFILE, m_strMarkFile);
	DDX_Text(pDX, IDC_EDIT_SELTOL, m_dSelTol);
	DDX_Text(pDX, IDC_EDIT_TOLERANCE, m_dTolerance);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCompareDlg, CDialog)
	//{{AFX_MSG_MAP(CCompareDlg)
	ON_BN_CLICKED(IDC_BUTTON_BROWSE1, OnButtonBrowse1)
	ON_BN_CLICKED(IDC_BUTTON_BROWSE2, OnButtonBrowse2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCompareDlg message handlers

BOOL CCompareDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	input.ReadData();
//	input.ReadLTData();

	GetFromMeta();
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CCompareDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData();

	if (m_strSource.IsEmpty() || m_strTarget.IsEmpty()) {
		AfxMessageBox(_T("유효하지 않은 경로 또는 파일명입니다."));	
		return;
	}

	//input.m_nType = m_nType;
	input.m_nType = 0; // fix...
	input.m_strSource = m_strSource;
	input.m_strTarget = m_strTarget;

	PutToMeta();
	input.WriteData();

	CDialog::OnOK();
}

void CCompareDlg::OnButtonBrowse1() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	CFileDialog dialog(TRUE, _T("dwg"), m_strSource, OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,	
		_T("SmartCAD Drawing File (*.dwg)|*.dwg| All files (*.*)|*.*|"));	
	dialog.m_ofn.lpstrTitle = _T("기준 도면 선택");	
	if (dialog.DoModal()!=IDOK) return;

	m_strSource = dialog.GetPathName();

	UpdateData(FALSE);
}

void CCompareDlg::OnButtonBrowse2() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	CFileDialog dialog(TRUE, _T("dwg"), m_strSource, OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,	
		_T("SmartCAD Drawing File (*.dwg)|*.dwg| All files (*.*)|*.*|"));	
	dialog.m_ofn.lpstrTitle = _T("대상 도면 선택");	
	if (dialog.DoModal()!=IDOK) return;

	m_strTarget = dialog.GetPathName();

	UpdateData(FALSE);
}

BOOL CCompareDlg::GetFromMeta()
{
	m_strLogFile = input.m_strLogFile;
	m_strMarkFile = input.m_strMarkFile;
//	m_strFinalLog = input.m_strFinalLog;
	m_dTolerance = input.m_dTolerance;
	m_dSelTol = input.m_dSelTol;
	m_strDLayer = input.m_strDLayer;
	m_dDIntRad = input.m_dDIntRad;
	m_dDExtRad = input.m_dDExtRad;
	m_dDTextSize = input.m_dDTextSize;
//	m_nMSCount = input.m_nMSCount;
//	m_nPSCount = input.m_nPSCount;
//	m_bUnits = input.m_bUnits;
//	m_bDimVar = input.m_bDimVar;
//	m_nElimLevel = input.m_nElimLevel - 1;

	return TRUE;
}

BOOL CCompareDlg::PutToMeta()
{
	input.m_strLogFile = m_strLogFile;
	input.m_strMarkFile = m_strMarkFile;
//	input.m_strFinalLog = m_strFinalLog;
	input.m_dTolerance = m_dTolerance;
	input.m_dSelTol = m_dSelTol;
	input.m_strDLayer = m_strDLayer;
	input.m_dDIntRad = m_dDIntRad;
	input.m_dDExtRad = m_dDExtRad;
	input.m_dDTextSize = m_dDTextSize;
//	input.m_nMSCount = m_nMSCount;
//	input.m_nPSCount = m_nPSCount;
//	input.m_bUnits = m_bUnits;
//	input.m_bDimVar = m_bDimVar;
//	input.m_nElimLevel = m_nElimLevel + 1;

	return TRUE;
}
