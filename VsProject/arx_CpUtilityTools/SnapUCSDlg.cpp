// SnapUCSDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "SnapUCSDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSnapUCSDlg dialog


CSnapUCSDlg::CSnapUCSDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSnapUCSDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSnapUCSDlg)
	//}}AFX_DATA_INIT
}


void CSnapUCSDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSnapUCSDlg)
	DDX_Control(pDX, IDC_BUTTON0, m_bcTwoPt);
	DDX_Control(pDX, IDC_BUTTON2, m_bcReset);
	DDX_Control(pDX, IDC_BUTTON1, m_bcEntity);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSnapUCSDlg, CDialog)
	//{{AFX_MSG_MAP(CSnapUCSDlg)
	ON_BN_CLICKED(IDC_BUTTON0, OnButton0)
	ON_BN_CLICKED(IDC_BUTTON1, OnButton1)
	ON_BN_CLICKED(IDC_BUTTON2, OnButton2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSnapUCSDlg message handlers

BOOL CSnapUCSDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	m_bcTwoPt.SetIcon(IDI_ICON1, 48, 48);
	m_bcTwoPt.SetImagePos(CPoint(SXBUTTON_CENTER, 5));
	m_bcTwoPt.SetTextPos(CPoint(SXBUTTON_CENTER, 55));
	m_bcEntity.SetIcon(IDI_ICON2, 48, 48);
	m_bcEntity.SetImagePos(CPoint(SXBUTTON_CENTER, 5));
	m_bcEntity.SetTextPos(CPoint(SXBUTTON_CENTER, 55));
	m_bcReset.SetIcon(IDI_ICON3, 48, 48);
	m_bcReset.SetImagePos(CPoint(SXBUTTON_CENTER, 5));
	m_bcReset.SetTextPos(CPoint(SXBUTTON_CENTER, 55));

	CheckRadioButton(IDC_SNAPRADIO, IDC_UCSRADIO, IDC_SNAPRADIO);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


// modify by iknow...	OnOK->OnButton0 개명.

/*
void CSnapUCSDlg::OnOK() 
{
	// TODO: Add extra validation here
	int radio = GetCheckedRadioButton(IDC_SNAPRADIO, IDC_UCSRADIO);
	if(radio==IDC_SNAPRADIO)
		EndDialog(11);
	else if(radio==IDC_UCSRADIO) EndDialog(12);
	else {AfxMessageBox("옵션을 선택하십시요."); return;}

	CDialog::OnOK();
}
*/

void CSnapUCSDlg::OnButton0() 
{
	// TODO: Add your control notification handler code here
	int radio = GetCheckedRadioButton(IDC_SNAPRADIO, IDC_UCSRADIO);
	if(radio==IDC_SNAPRADIO)
		EndDialog(11);
	else if(radio==IDC_UCSRADIO) EndDialog(12);
	else {AfxMessageBox(_T("옵션을 선택하십시요.")); return;}  

//	CDialog::OnOK();
}

void CSnapUCSDlg::OnButton1() 
{
	// TODO: Add your control notification handler code here
	int radio = GetCheckedRadioButton(IDC_SNAPRADIO, IDC_UCSRADIO);
	if(radio==IDC_SNAPRADIO)
		EndDialog(21);
	else if(radio==IDC_UCSRADIO) EndDialog(22);
	else {AfxMessageBox(_T("옵션을 선택하십시요.")); return;}  

//	CDialog::OnOK();
}

void CSnapUCSDlg::OnButton2() 
{
	// TODO: Add your control notification handler code here
	int radio = GetCheckedRadioButton(IDC_SNAPRADIO, IDC_UCSRADIO);
	if(radio==IDC_SNAPRADIO)
		EndDialog(31);
	else if(radio==IDC_UCSRADIO) EndDialog(32);
	else {AfxMessageBox(_T("옵션을 선택하십시요.")); return;}  

//	CDialog::OnOK();
}

