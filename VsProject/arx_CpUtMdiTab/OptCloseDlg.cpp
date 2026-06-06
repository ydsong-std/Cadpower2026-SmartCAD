// OptCloseDlg.cpp : implementation file
//		- by lado - 2004/05/06
//

#include "stdafx.h"
#include "stdarx.h"
#include "resource.h"
#include "OptCloseDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COptCloseDlg dialog


COptCloseDlg::COptCloseDlg(CWnd* pParent /*=NULL*/)
	: CDialog(COptCloseDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(COptCloseDlg)
	m_bOptQuit = FALSE;
	m_nOptSave = 0;
	m_bOptExcCur = FALSE;
	//}}AFX_DATA_INIT
}


void COptCloseDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptCloseDlg)
	DDX_Check(pDX, IDC_CHECK_OPT_QUIT_ACAD, m_bOptQuit);
	DDX_Radio(pDX, IDC_RADIO_OPT_SAVE1, m_nOptSave);
	DDX_Check(pDX, IDC_CHECK_OPT_EXCEPT_CURDWG, m_bOptExcCur);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COptCloseDlg, CDialog)
	//{{AFX_MSG_MAP(COptCloseDlg)
	ON_BN_CLICKED(IDC_CHECK_OPT_EXCEPT_CURDWG, OnCheckOptExceptCurdwg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// COptCloseDlg message handlers

BOOL COptCloseDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// TODO: Add extra initialization here
	OnCheckOptExceptCurdwg();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void COptCloseDlg::OnCheckOptExceptCurdwg() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	if (m_bOptExcCur) {
		m_bOptQuit = FALSE;
		GetDlgItem(IDC_CHECK_OPT_QUIT_ACAD)->EnableWindow(FALSE);
	}
	else {
		//m_bOptQuit = TRUE;
		GetDlgItem(IDC_CHECK_OPT_QUIT_ACAD)->EnableWindow(TRUE);
	}

	UpdateData(FALSE);
}
