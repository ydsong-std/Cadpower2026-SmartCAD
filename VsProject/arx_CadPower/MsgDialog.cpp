// CTDialog.cpp : implementation file
//

#include "stdafx.h"
#include "MsgDialog.h"


CMsgDialog* CMsgDialog::m_pDlg = NULL;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTDialog dialog

//afx_msg LRESULT CMsgDialog::onAcadKeepFocus(UINT_PTR, LONG_PTR)
//{
//	return TRUE;
//}

BOOL CMsgDialog::StartDlg()
{
	BOOL bOk = TRUE;
	if(!m_pDlg)
	{
		CAcModuleResourceOverride over;
		m_pDlg = new CMsgDialog(acedGetAcadFrame());
		bOk = m_pDlg->Create(IDD);
	}
	m_pDlg->ShowWindow(SW_SHOW);

	return bOk;
}

BOOL CMsgDialog::EndDlg()
{
	if (!m_pDlg)
		return TRUE;
	BOOL bOk = m_pDlg->DestroyWindow();
	if (m_pDlg)
		m_pDlg = NULL;
	return bOk;
}


CMsgDialog::CMsgDialog(CWnd* pParent /*=NULL*/)
	: CDialog(CMsgDialog::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTDialog)
	//}}AFX_DATA_INIT
}

void CMsgDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMsgDialog)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CMsgDialog, CDialog)
	//{{AFX_MSG_MAP(CMsgDialog)
	ON_MESSAGE( WM_ACAD_KEEPFOCUS, onAcadKeepFocus)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMsgDialog message handlers


BOOL CMsgDialog::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  Add extra initialization here

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	CString strText;
	strText.Format(_T("%s 제품 구성중..."), acpxProductName());
	SetWindowText(strText);

	strText.Format(_T("%s 에서의 최초 실행을 위해 제품을 구성하고 있습니다."), AcInfoProductName());
	GetDlgItem(IDC_STATIC_1)->SetWindowText(strText);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CMsgDialog::OnCancel() 
{
	// TODO: Add extra cleanup here
	ShowWindow(SW_HIDE);

	CDialog::OnCancel();
}
