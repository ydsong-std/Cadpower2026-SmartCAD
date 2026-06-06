// CpSelectBlockDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "CpSelectBlockDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpSelectBlockDlg dialog


CpSelectBlockDlg::CpSelectBlockDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpSelectBlockDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpSelectBlockDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_strBlockName = _T("");  
}


void CpSelectBlockDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpSelectBlockDlg)
	DDX_Control(pDX,IDC_CP_BLOCKLIST, m_blockList);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpSelectBlockDlg, CDialog)
	//{{AFX_MSG_MAP(CpSelectBlockDlg)
	ON_NOTIFY(NM_DBLCLK, IDC_CP_BLOCKLIST, OnDblclkCpBlocklist)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpSelectBlockDlg message handlers

BOOL CpSelectBlockDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	
	m_blockList.Init(acdbCurDwg());
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CpSelectBlockDlg::OnDblclkCpBlocklist(NMHDR* pNMHDR, LRESULT* pResult) 
{	
	OnOK();

	*pResult = 0;
}

void CpSelectBlockDlg::OnOK() 
{
	int index = m_blockList.GetNextItem( -1, LVNI_SELECTED);
	if (index==-1)	return;

	m_strBlockName = m_blockList.GetBlockName(index);
	
	CDialog::OnOK();
}
