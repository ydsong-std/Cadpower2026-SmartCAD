// Dlg_LIU.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "Dlg_LIU.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dlg_LIU dialog


Dlg_LIU::Dlg_LIU(CWnd* pParent /*=NULL*/)
	: CDialog(Dlg_LIU::IDD, pParent)
{
	//{{AFX_DATA_INIT(Dlg_LIU)
	m_High = _T("");
	m_Left = _T("");
	m_Low = _T("");
	m_NewHigh = _T("");
	m_NewLeft = _T("");
	m_NewLow = _T("");
	m_NewRight = _T("");
	m_Right = _T("");
	//}}AFX_DATA_INIT
}


void Dlg_LIU::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Dlg_LIU)
	DDX_Text(pDX, IDC_HIGH, m_High);
	DDX_Text(pDX, IDC_LEFT, m_Left);
	DDX_Text(pDX, IDC_LOW, m_Low);
	DDX_Text(pDX, IDC_NEW_HIGH, m_NewHigh);
	DDX_Text(pDX, IDC_NEW_LEFT, m_NewLeft);
	DDX_Text(pDX, IDC_NEW_LOW, m_NewLow);
	DDX_Text(pDX, IDC_NEW_RIGHT, m_NewRight);
	DDX_Text(pDX, IDC_RIGHT, m_Right);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Dlg_LIU, CDialog)
	//{{AFX_MSG_MAP(Dlg_LIU)
	ON_BN_CLICKED(IDC_BUTTON_PICK, OnButtonPick)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Dlg_LIU message handlers

BOOL Dlg_LIU::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void Dlg_LIU::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData();
	CDialog::OnOK();
}

void Dlg_LIU::OnButtonPick()
{
	// TODO: Add your control notification handler code here
	EndDialog(IDC_BUTTON_PICK);
}
