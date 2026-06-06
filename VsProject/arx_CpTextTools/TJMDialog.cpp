// TJMDialog.cpp : implementation file
//

#include "stdafx.h"
#include "TJMDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// TJMDialog dialog


TJMDialog::TJMDialog(CWnd* pParent /*=NULL*/)
	: CDialog(TJMDialog::IDD, pParent)
{
	//{{AFX_DATA_INIT(TJMDialog)
	m_nAlign = 3;
	//}}AFX_DATA_INIT
}


void TJMDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(TJMDialog)
	//}}AFX_DATA_MAP
	DDX_Radio(pDX, IDC_RADIO_ALIGN, m_nAlign);
}


BEGIN_MESSAGE_MAP(TJMDialog, CDialog)
	//{{AFX_MSG_MAP(TJMDialog)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// TJMDialog message handlers

BOOL TJMDialog::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void TJMDialog::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	CDialog::OnOK();
}
