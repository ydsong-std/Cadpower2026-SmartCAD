// CpDoorElevDlg.cpp : implementation file
//
#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpDoorElevDlg.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

/////////////////////////////////////////////////////////////////////////////
// CpDoorElevDlg dialog

CpDoorElevDlg::CpDoorElevDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpDoorElevDlg::IDD, pParent)
{
}

CpDoorElevDlg::~CpDoorElevDlg()
{
}


void CpDoorElevDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpDoorElevDlg)		
	DDX_Control(pDX, IDC_DOD_TAB, m_ctrlTab);	
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpDoorElevDlg, CDialog)
	//{{AFX_MSG_MAP(CpDoorElevDlg)
	ON_NOTIFY(NM_CLICK, IDC_DOD_TAB, OnClickDodTab)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpDoorElevDlg message handlers

BOOL CpDoorElevDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	// TODO: Add extra initialization here	

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_tabDataPage.Create (IDD_DOD_DATA_PAGE, this);
	m_tabTypePage.Create (IDD_DOD_TYPE_PAGE, this);

	m_ctrlTab.AddSSLPage (_T("설정값"), 0, &m_tabDataPage);	
	m_ctrlTab.AddSSLPage (_T("문유형"), 1, &m_tabTypePage);
	
	m_tabTypePage.m_nType=m_tabDataPage.m_nType;

//ads_printf("\n%d,%d",m_tabDataPage.m_nType,m_tabTypePage.m_nType);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CpDoorElevDlg::OnOK() 
{
	// TODO: Add your control notification handler code here
	CDialog::OnOK();
	m_tabDataPage.UpdateData(TRUE);
	m_tabTypePage.UpdateData(TRUE);
	
	m_tabDataPage.m_nType=m_tabTypePage.m_nType;
	
	m_tabDataPage.RegWrite();
	//xmcPrompt(MSG_EXIT);
	
}

void CpDoorElevDlg::OnCancel() 
{
	// TODO: Add your control notification handler code here
	CDialog::OnCancel();
	//xmcPrompt(MSG_EXIT);
	
}


void CpDoorElevDlg::OnClickDodTab(NMHDR* pNMHDR, LRESULT* pResult) 
{
	int nPage=m_ctrlTab.GetCurSel();
	
	m_tabDataPage.UpdateData(TRUE);
	m_tabTypePage.UpdateData(TRUE);

	CString msg;
	switch(nPage){
	case 0:
		m_tabDataPage.m_nType=m_tabTypePage.m_nType;
		m_tabDataPage.SetDoorType();
		m_tabDataPage.ResetFixMode();
	case 1:
		m_tabTypePage.SetDoorType(FALSE);
		m_tabTypePage.m_nType=m_tabDataPage.m_nType;
		m_tabTypePage.SetDoorType(TRUE);

	}
	
	*pResult = 0;
}

void CpDoorElevDlg::GetDoorInfo(CpDoorElevData& doorData)
{
	doorData.m_nType		= m_tabDataPage.m_nType;	
	doorData.m_dWidth		= m_tabDataPage.m_dWidth;	
	doorData.m_dHeight		= m_tabDataPage.m_dHeight;	
	doorData.m_bBottomDraw	= m_tabDataPage.m_bBottomDraw;
	doorData.m_nDir			= m_tabDataPage.m_nDir;		
	doorData.m_bFixUpper	= m_tabDataPage.m_bFixUpper;
	doorData.m_bFixLeft		= m_tabDataPage.m_bFixLeft;	
	doorData.m_bFixRight	= m_tabDataPage.m_bFixRight;  
	doorData.m_dFixWidth	= m_tabDataPage.m_dFixWidth;
	doorData.m_dFixHeight	= m_tabDataPage.m_dFixHeight;
	doorData.m_bHinge		= m_tabDataPage.m_bHinge;	
	doorData.m_nHingeMode	= m_tabDataPage.m_nHingeMode;
	doorData.m_nHandle		= m_tabDataPage.m_nHandle;	
	doorData.m_dXpos		= m_tabDataPage.m_dXpos;	
	doorData.m_dYpos		= m_tabDataPage.m_dYpos;	
	doorData.m_strDodLayer	= m_tabDataPage.m_strDodLayer;
	doorData.m_nDodColor	= m_tabDataPage.m_nDodColor;	
}
