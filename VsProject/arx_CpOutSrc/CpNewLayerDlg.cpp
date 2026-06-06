// CpNewLayerDlg.cpp : implementation file
//

#include "stdafx.h"
#include "CpNewLayerDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CNewLayerDlg dialog


CNewLayerDlg::CNewLayerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CNewLayerDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNewLayerDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_nColor=7;
	m_strLayer=_T("");	
}	


void CNewLayerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNewLayerDlg)
	DDX_Control(pDX, IDC_LJD_COLOR,	 m_bcColor);
	DDX_Text(pDX,IDC_LJD_LNAME,m_strLayer);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNewLayerDlg, CDialog)
	//{{AFX_MSG_MAP(CNewLayerDlg)
	ON_BN_CLICKED(IDC_LJD_COLOR, OnLjdColor)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNewLayerDlg message handlers

BOOL CNewLayerDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();	

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_bcColor.SetWindowText(AcadColorText(m_nColor, TRUE));
	m_bcColor.SetBkColor(AcadRgb(m_nColor));	
	
	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CNewLayerDlg::AddLayerList(CStringArray& layerList)
{
	m_layerList.RemoveAll();
	m_layerList.Append(layerList); 
}

void CNewLayerDlg::OnLjdColor() 
{
	int color = m_nColor;
	if (!acedSetColorDialog(color, true, color)) return;

	m_nColor = color;
	m_bcColor.SetWindowText(AcadColorText(m_nColor, TRUE));
	m_bcColor.SetBkColor(AcadRgb(m_nColor));	
	
}

void CNewLayerDlg::OnOK() 
{
	UpdateData(TRUE);
	
	m_strLayer.TrimLeft();
	m_strLayer.TrimRight();

	if(m_strLayer.GetLength()==0){
		AfxMessageBox(_T("레이어명을 입력하세요"));	
		return;
	}

	for(int i=0;i<m_layerList.GetSize();i++){
		if(m_strLayer.CompareNoCase(m_layerList.GetAt(i))==0){
			AfxMessageBox(_T("이미 같은 이름의 레이어가 있습니다."));	
			return ;		
		}
	}

	
	CDialog::OnOK();
}
