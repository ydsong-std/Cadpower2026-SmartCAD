// CpLayerDivide.cpp : implementation file
//

#include "stdafx.h"
#include "CpLayerDivide.h"
#include "CpNewLayerDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLayerDivideDlg dialog


CLayerDivideDlg::CLayerDivideDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLayerDivideDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLayerDivideDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CLayerDivideDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLayerDivideDlg)
	DDX_Control(pDX,IDC_LJD_LAYER,m_listBox);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLayerDivideDlg, CDialog)
	//{{AFX_MSG_MAP(CLayerDivideDlg)
	ON_LBN_DBLCLK(IDC_LJD_LAYER, OnDblclkLjdLayer)
	ON_BN_CLICKED(IDC_LJD_NEW, OnLjdNew)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLayerDivideDlg message handlers

BOOL CLayerDivideDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_listBox.ResetContent();	

	for(int i=0;i<m_layerList.GetSize();i++){
		m_listBox.AddString(m_layerList.GetAt(i));		
	}
	m_listBox.SetCurSel(0);
	
	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CLayerDivideDlg::AddLayerList(CStringArray& layerList)
{
	m_layerList.RemoveAll();
	m_layerList.Append(layerList); 
}

void CLayerDivideDlg::OnDblclkLjdLayer() 
{
	// TODO: Add your control notification handler code here
	
}

void CLayerDivideDlg::OnLjdNew() 
{
	CNewLayerDlg dlg;
	
	dlg.AddLayerList(m_layerList);
	if(dlg.DoModal()==IDOK){
		CString strLayer=dlg.GetLayer();
		int		nColor=dlg.GetColor();

		m_listBox.AddString(strLayer);
		
		int nIndex=m_listBox.FindString(0,strLayer);
		m_listBox.SetCurSel(nIndex);

		xacCreateLayer(strLayer,nColor);
	}
	
}

void CLayerDivideDlg::OnOK() 
{
	UpdateData(TRUE);
	
	int nIndex=m_listBox.GetCurSel();
	if(nIndex>=0){
		m_listBox.GetText(nIndex,m_strLayer);
		CDialog::OnOK();
	}
	
	CDialog::OnOK();
}
