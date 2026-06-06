// CpWallTypeDlg.cpp : implementation file
//

#include "stdafx.h"		//-- by iknow... 2004.01.28 --//
#include "CpWallTypeDlg.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpWallTypeDlg dialog


CpWallTypeDlg::CpWallTypeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpWallTypeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpWallTypeDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_strWallType=_T(""); 

}

CpWallTypeDlg::~CpWallTypeDlg()
{
}


void CpWallTypeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpWallTypeDlg)
	DDX_Text(pDX,IDC_WHD_WNAME,m_strWallType);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpWallTypeDlg, CDialog)
	//{{AFX_MSG_MAP(CpWallTypeDlg)
	
	//}}AFX_MSG_MAP

END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpWallTypeDlg message handlers



BOOL CpWallTypeDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();	

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	UpdateData(FALSE);	
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}




void CpWallTypeDlg::OnOK() 
{
	UpdateData(TRUE);
	
	m_strWallType.TrimLeft();
	m_strWallType.TrimRight();

	CDialog::OnOK();
}
	
