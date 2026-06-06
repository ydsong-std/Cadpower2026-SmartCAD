// ColumnElevDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "stdarx.h"
#include "resource.h"
#include "ColumnElevDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



/////////////////////////////////////////////////////////////////////////////
// CColumnElevDlg dialog


CColumnElevDlg::CColumnElevDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CColumnElevDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CColumnElevDlg)
	m_bBorder = FALSE;
	//}}AFX_DATA_INIT

	DWORD dwType = CEditEx::FT_DIGIT | CEditEx::FT_OTHER;
	m_ecRadius.SetFilterType(dwType);
	m_ecRadius.SetOtherFilter(_T("."));
	m_ecAngleI.SetFilterType(dwType);
	m_ecAngleI.SetOtherFilter(_T("."));
	m_ecAngleB.SetFilterType(dwType);
	m_ecAngleB.SetOtherFilter(_T("."));
	m_ecAngleA.SetFilterType(dwType);
	m_ecAngleA.SetOtherFilter(_T("."));
}


void CColumnElevDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CColumnElevDlg)
	DDX_Control(pDX, IDC_EDIT_RADIUS, m_ecRadius);
	DDX_Control(pDX, IDC_EDIT_ANGLE_I, m_ecAngleI);
	DDX_Control(pDX, IDC_EDIT_ANGLE_B, m_ecAngleB);
	DDX_Control(pDX, IDC_EDIT_ANGLE_A, m_ecAngleA);
	DDX_Check(pDX, IDC_CHECK_BORDER, m_bBorder);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CColumnElevDlg, CDialog)
	//{{AFX_MSG_MAP(CColumnElevDlg)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnButtonHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CColumnElevDlg message handlers

BOOL CColumnElevDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// TODO: Add extra initialization here
	TCHAR buf[64];	
	ads_rtos(m_dRadius, -1, -1, buf);
	m_ecRadius.SetWindowText(buf);
	ads_angtos(m_dAngleI, -1, -1, buf);
	m_ecAngleI.SetWindowText(buf);
	ads_angtos(m_dAngleA, -1, -1, buf);
	m_ecAngleA.SetWindowText(buf);
	ads_angtos(m_dAngleB, -1, -1, buf);
	m_ecAngleB.SetWindowText(buf);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CColumnElevDlg::OnOK() 
{
	// TODO: Add extra validation here
	CString strTemp;
	m_ecRadius.GetWindowText(strTemp);
	ads_distof(strTemp, -1, &m_dRadius);
	m_ecAngleI.GetWindowText(strTemp);
	ads_angtof(strTemp, -1, &m_dAngleI);
	m_ecAngleA.GetWindowText(strTemp);
	ads_angtof(strTemp, -1, &m_dAngleA);
	m_ecAngleB.GetWindowText(strTemp);
	ads_angtof(strTemp, -1, &m_dAngleB);

	CDialog::OnOK();
}

void CColumnElevDlg::OnButtonHelp() 
{
	// TODO: Add your control notification handler code here
//	AfxMessageBox("Help!!"); // 적절히 불러주자..
}
