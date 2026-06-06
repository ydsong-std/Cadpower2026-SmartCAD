// GetLayerNameDlg.cpp : implementation file
//

#include "stdafx.h"
#include "GetLayerNameDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGetLayerNameDlg dialog


CGetLayerNameDlg::CGetLayerNameDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CGetLayerNameDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CGetLayerNameDlg)
	m_name = _T("");
	//}}AFX_DATA_INIT
}


void CGetLayerNameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CGetLayerNameDlg)
	DDX_Text(pDX, IDC_NAME, m_name);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CGetLayerNameDlg, CDialog)
	//{{AFX_MSG_MAP(CGetLayerNameDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CGetLayerNameDlg message handlers

void CGetLayerNameDlg::OnOK() 
{
	UpdateData(true);	
	CDialog::OnOK();
}
