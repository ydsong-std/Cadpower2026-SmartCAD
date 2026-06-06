// CpLayerListDlg.cpp : implementation file
//

#include "stdafx.h"
#include "CpLayerListDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLayerListDlg dialog


CLayerListDlg::CLayerListDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLayerListDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLayerListDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_strText=_T("");	
}


void CLayerListDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLayerListDlg)
	DDX_Control(pDX,IDC_LCC_LAYERLIST,m_listCtrl);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLayerListDlg, CDialog)
	//{{AFX_MSG_MAP(CLayerListDlg)
	ON_BN_CLICKED(IDC_LCC_APPLY, OnLccApply)
	ON_LBN_DBLCLK(IDC_LCC_LAYERLIST, OnDblclkLccLayerlist)
	ON_BN_CLICKED(IDCANCEL2, OnCancel2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLayerListDlg message handlers

BOOL CLayerListDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	CWnd* pWnd=(CWnd*)GetDlgItem(IDC_LCC_TEXT);
	if(pWnd!=NULL) pWnd->SetWindowText(m_strText);

	for(int i=0;i<m_layerList.GetSize();i++){
		m_listCtrl.AddString(m_layerList.GetAt(i));
	}	

	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CLayerListDlg::AddLayerList(CStringArray& layerList)
{
	m_layerList.Append(layerList); 
}


void CLayerListDlg::OnLccApply() 
{
	UpdateData(TRUE);

	CArray<int,int> arrListBoxSel;

	int nCount = m_listCtrl.GetSelCount();
	if(nCount == 0){ 
		AfxMessageBox(_T("선택된 레이어가 없습니다."));	
		return;
	}

	arrListBoxSel.SetSize(nCount);
	m_listCtrl.GetSelItems(nCount, arrListBoxSel.GetData()); 

	m_selLayer.RemoveAll();
	for(int i=0;i<arrListBoxSel.GetSize();i++){
		CString tempStr;

		m_listCtrl.GetText(arrListBoxSel[i],tempStr);
		m_selLayer.Add(tempStr);
	}

	CDialog::OnOK();
	
}

void CLayerListDlg::OnDblclkLccLayerlist() 
{
	m_selLayer.RemoveAll();

	int nIndex = m_listCtrl.GetCurSel();
	if(nIndex>=0){
		CString strLayer;
		m_listCtrl.GetText(nIndex,strLayer);
		m_selLayer.Add(strLayer);
		CDialog::OnOK();
	}
	
}

void CLayerListDlg::OnCancel2() 
{
	CDialog::OnCancel();
	
}
