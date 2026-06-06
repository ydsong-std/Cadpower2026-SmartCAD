// CpLayerJoinDlg.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "CpLayerJoinDlg.h"
#include "CpNewLayerDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLayerJoinDlg dialog


CLayerJoinDlg::CLayerJoinDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLayerJoinDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLayerJoinDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_bCheck=TRUE;
	m_nMode=0;
}


void CLayerJoinDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLayerJoinDlg)
	DDX_Control(pDX,IDC_LJD_LIST,m_listBox);
	DDX_Control(pDX,IDC_LJD_LAYER,m_comboBox);
	DDX_Check(pDX,IDC_LJD_CHECK,m_bCheck);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLayerJoinDlg, CDialog)
	//{{AFX_MSG_MAP(CLayerJoinDlg)
	ON_BN_CLICKED(IDC_LJD_DEL, OnLjdDel)
	ON_BN_CLICKED(IDC_LJD_ADD, OnLjdAdd)
	ON_BN_CLICKED(IDC_LJD_NEW, OnLjdNew)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLayerJoinDlg message handlers

BOOL CLayerJoinDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_listBox.ResetContent();
	m_comboBox.ResetContent();

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i=0;i<m_joinLayerList.GetSize();i++){
		m_listBox.AddString(m_joinLayerList.GetAt(i));
	}

	for(i=0;i<m_layerList.GetSize();i++){
		m_comboBox.AddString(m_layerList.GetAt(i));		
	}
	m_comboBox.SetCurSel(0);
	
	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CLayerJoinDlg::AddLayerList(CStringArray& layerList)
{
	m_layerList.RemoveAll();
	m_layerList.Append(layerList); 
}

void CLayerJoinDlg::AddJoinLayerList(CStringArray& layerList)
{
	m_joinLayerList.RemoveAll();
	m_joinLayerList.Append(layerList); 
}

void CLayerJoinDlg::OnLjdDel() 
{
	CArray<int,int> arrListBoxSel;
	int nTemp=0;

	int nCount = m_listBox.GetSelCount();
	if(nCount == 0){ 	
		return;
	}

	arrListBoxSel.SetSize(nCount);
	m_listBox.GetSelItems(nCount, arrListBoxSel.GetData()); 
	
	for(int i=0;i<arrListBoxSel.GetSize();i++){
		CString tempStr;
		
		m_listBox.DeleteString(arrListBoxSel[i]-nTemp++);		
	}
	UpdateData(FALSE);
}

void CLayerJoinDlg::OnLjdAdd() 
{	
	UpdateData(TRUE);

	m_nMode=1;

	CDialog::OnOK();
	
}

void CLayerJoinDlg::OnOK() 
{
	UpdateData(TRUE);
	m_nMode=2;

	int nIndex=m_comboBox.GetCurSel();
	if(nIndex>=0){
		m_comboBox.GetLBText(nIndex,m_strLayer);
		CDialog::OnOK();
	}
}

void CLayerJoinDlg::OnLjdNew() 
{
	CNewLayerDlg dlg;
	
	dlg.AddLayerList(m_layerList);
	if(dlg.DoModal()==IDOK){
		CString strLayer=dlg.GetLayer();
		int		nColor=dlg.GetColor();

		m_comboBox.AddString(strLayer);
		
		int nIndex=m_comboBox.FindString(0,strLayer);
		m_comboBox.SetCurSel(nIndex);

		xacCreateLayer(strLayer,nColor);
	}	
}


