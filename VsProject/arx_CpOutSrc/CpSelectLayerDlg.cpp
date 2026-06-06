// CpSelectLayerDlg.cpp : implementation file
//

#include "stdafx.h"
#include "CpSelectLayerDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSelectLayerDlg dialog


CSelectLayerDlg::CSelectLayerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSelectLayerDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSelectLayerDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CSelectLayerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSelectLayerDlg)
	DDX_Control(pDX,IDC_LCC_LAYERLIST,m_listCtrl);
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSelectLayerDlg, CDialog)
	//{{AFX_MSG_MAP(CSelectLayerDlg)
	ON_LBN_DBLCLK(IDC_LCC_LAYERLIST, OnDblclkLccLayerlist)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSelectLayerDlg message handlers

BOOL CSelectLayerDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	for(int i=0;i<m_layerList.GetSize();i++){
		m_listCtrl.AddString(m_layerList.GetAt(i));
	}	
	
	int nIndex=m_listCtrl.FindString(0,m_strLayer);
	if(nIndex>=0) m_listCtrl.SetCurSel(nIndex);

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CSelectLayerDlg::AddLayerList(CStringArray& layerList)
{
	m_layerList.Append(layerList); 
}

void CSelectLayerDlg::OnOK() 
{
	UpdateData(TRUE);

	int nIndex = m_listCtrl.GetCurSel();
	if(nIndex>=0){
		m_listCtrl.GetText(nIndex,m_strLayer);
	}
	else m_strLayer=_T("");	

	CDialog::OnOK();
}

void CSelectLayerDlg::OnDblclkLccLayerlist() 
{
	OnOK();
	
}
