// ApAcadColorDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ApAcadColorDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// ApAcadColorDlg dialog


ApAcadColorDlg::ApAcadColorDlg(CWnd* pParent /*=NULL*/)
	: CDialog(ApAcadColorDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(ApAcadColorDlg)
	//}}AFX_DATA_INIT
}


void ApAcadColorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(ApAcadColorDlg)
	DDX_Control(pDX,IDC_COLOR_TAB,m_tabCtrl);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(ApAcadColorDlg, CDialog)
	//{{AFX_MSG_MAP(ApAcadColorDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// ApAcadColorDlg message handlers

BOOL ApAcadColorDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_indexColorPage.Create(IDD_AP_INDEXCOLOR_DLG,this);
	m_trueColorPage.Create (IDD_AP_COLORDIALOG, this);

	
	m_tabCtrl.AddSSLPage (_T("색인 색상"), 0, &m_indexColorPage);	
	m_tabCtrl.AddSSLPage (_T("트루 컬러"), 1, &m_trueColorPage);	

	// 순서 바꾸지 말것
	m_tabCtrl.ActivateSSLPage(1);		
	m_tabCtrl.ActivateSSLPage(0);

	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void ApAcadColorDlg::OnOK() 
{
	int index = m_tabCtrl.GetCurSel();
	
	if(index ==0) m_color = m_indexColorPage.GetColor();
	else		  m_color = m_trueColorPage.GetColor();

	CDialog::OnOK();
}
