// Dlg_InputBox1.cpp : implementation file
//

#include "stdafx.h"
#include "Dlg_InputBox1.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dlg_InputBox1 dialog


Dlg_InputBox1::Dlg_InputBox1(CWnd* pParent /*=NULL*/)
	: CDialog(Dlg_InputBox1::IDD, pParent)
{
	//{{AFX_DATA_INIT(Dlg_InputBox1)
	//}}AFX_DATA_INIT
	m_strName=_T("");
	m_strStatic= _T("");
	m_strTitle=_T("");
}


void Dlg_InputBox1::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Dlg_InputBox1)
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Dlg_InputBox1, CDialog)
	//{{AFX_MSG_MAP(Dlg_InputBox1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Dlg_InputBox1 message handlers


BOOL Dlg_InputBox1::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	Init();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void Dlg_InputBox1::OnOK() 
{
	// TODO: Add extra validation here
	GetDlgItem(IDC_EDIT_INPUTBOX)->GetWindowText(m_strName);
	CDialog::OnOK();
}

void Dlg_InputBox1::Init()
{
	SetWindowText(m_strTitle);

	CStatic *pStatic = (CStatic *) GetDlgItem(IDC_STATIC_INPUTBOX);
	if(pStatic){
		pStatic->SetWindowText(m_strStatic);
	}
	UpdateData(FALSE);
}
