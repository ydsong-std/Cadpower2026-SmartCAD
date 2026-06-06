// LayerControlDlg.cpp : implementation file
//

#include "stdafx.h"
#include "LayerControlDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLayerControlDlg

IMPLEMENT_DYNAMIC(CLayerControlDlg, CPropertySheet)

CLayerControlDlg::CLayerControlDlg(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
}

CLayerControlDlg::CLayerControlDlg(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
	AddPage(&m_page1);
	AddPage(&m_page2);
	AddPage(&m_page3);
	m_psh.dwFlags |= PSH_NOAPPLYNOW;
	if (m_psh.dwFlags & PSP_HASHELP)
		m_psh.dwFlags = m_psh.dwFlags & ~PSP_HASHELP;
}

CLayerControlDlg::~CLayerControlDlg()
{
}


BEGIN_MESSAGE_MAP(CLayerControlDlg, CPropertySheet)
	//{{AFX_MSG_MAP(CLayerControlDlg)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLayerControlDlg message handlers

BOOL CLayerControlDlg::OnInitDialog() 
{
	BOOL bResult = CPropertySheet::OnInitDialog();
	
	CRect HR, CR;
	GetDlgItem(IDHELP)->GetWindowRect(HR);
	GetDlgItem(IDCANCEL)->GetWindowRect(CR);
	ScreenToClient(HR);
	ScreenToClient(CR);
	GetDlgItem(IDCANCEL)->MoveWindow(HR);
	GetDlgItem(IDOK)->MoveWindow(CR);
	GetDlgItem(IDHELP)->ShowWindow(SW_HIDE);
	return bResult;
}
