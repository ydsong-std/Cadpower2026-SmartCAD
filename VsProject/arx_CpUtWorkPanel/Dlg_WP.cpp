// Dlg_WP.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "Dlg_WP.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dlg_WP dialog


Dlg_WP::Dlg_WP(CWnd* pParent /*=NULL*/)
	: CDialog(Dlg_WP::IDD, pParent)
{
	//{{AFX_DATA_INIT(Dlg_WP)
	m_btest = -1;
	//}}AFX_DATA_INIT
}


void Dlg_WP::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Dlg_WP)
	DDX_Radio(pDX, IDC_RADIO1, m_btest);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Dlg_WP, CDialog)
	//{{AFX_MSG_MAP(Dlg_WP)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Dlg_WP message handlers

BOOL Dlg_WP::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

bool Dlg_WP::Init_MainFrame()
{
	CRect rect(0,0,400,200);
	m_pMainFrm.Create(NULL, _T("mania"),WS_CHILD | WS_VISIBLE, rect,this, NULL);   
	return true;
}

void Dlg_WP::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
/*    BOOL b = m_pMainFrm->DestroyWindow();
    if(b)
        m_pMainFrm = NULL;	
*/
}
