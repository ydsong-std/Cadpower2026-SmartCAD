// ApGradientDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ApGradientDlg.h"
//#include "xImage.h"		//-- by iknow... 2005.7.4 --//
#include "ApCommonVars.h"
//#include "ApRegistry.h"	//-- by iknow... 2006.6.9 --// Common의 Registry.h 로 통합..



// CApGradientDlg 대화 상자입니다.
IMPLEMENT_DYNCREATE(CApGradientDlg, CDialog)

CApGradientDlg::CApGradientDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CApGradientDlg::IDD, pParent)
{	
	m_strRegPath=acpxProductKey()+_T("\\ApGradientImage");	
	RegRead();	
}

CApGradientDlg::~CApGradientDlg()
{
	
}

void CApGradientDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(HKEY_CURRENT_USER, m_strRegPath)){		
		reg.Open(HKEY_CURRENT_USER,m_strRegPath);		
		reg.ReadValue(_T("GradientType"),m_nGradType);	
		reg.ReadValue(_T("Opacity"),	 m_nOpacity);	
		reg.ReadValue(_T("ApplyOpacity"),m_bOpacity);	
		reg.ReadValue(_T("Type"),       m_nCurType);	
	}
	else{		
		reg.CreateKey(HKEY_CURRENT_USER, m_strRegPath);
		m_nGradType=0;
		m_nOpacity=50;
		m_nCurType=1;
		m_bOpacity=FALSE;

		RegWrite();
	}
}


void CApGradientDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(HKEY_CURRENT_USER,m_strRegPath);
	reg.WriteValue(_T("GradientType"),  m_nGradType);	
	reg.WriteValue(_T("Opacity"),	    m_nOpacity);		
	reg.WriteValue(_T("ApplyOpacity"),  m_bOpacity);	
	reg.WriteValue(_T("Type"),          m_nCurType);	
	
}

void CApGradientDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX,IDC_AP_GRAOPACITY,m_nOpacity);
	DDX_Control(pDX,IDC_AP_TAB,m_tabCtrl);
	DDX_Check(pDX,IDC_AP_AOPACITY,m_bOpacity);
	DDX_Control(pDX,IDC_AP_OSCROLLBAR,m_ScrollBar);
	
}

BEGIN_MESSAGE_MAP(CApGradientDlg, CDialog)
	ON_BN_CLICKED(IDC_AP_GRATYPE1, OnTypeButton1)
	ON_BN_CLICKED(IDC_AP_GRATYPE2, OnTypeButton2)
	ON_BN_CLICKED(IDC_AP_GRATYPE3, OnTypeButton3)
	ON_BN_CLICKED(IDC_AP_GRATYPE4, OnTypeButton4)	
	ON_EN_CHANGE(IDC_AP_GRAOPACITY, OnEnChangeOpacity)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_AP_AOPACITY, OnBnClickedApAopacity)
	ON_WM_HSCROLL()
END_MESSAGE_MAP()


BOOL CApGradientDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
#if !defined (_ACR15)
	m_imagePage.Create (IDD_AP_GRADENT1, this);
	m_hatchPage.Create (IDD_AP_GRADENT2, this);

	m_tabCtrl.AddSSLPage (_T("이미지"), 0, &m_imagePage);	
	m_tabCtrl.AddSSLPage (_T("해치"),   1, &m_hatchPage);   
#else
	m_imagePage.Create (IDD_AP_GRADENT1, this);
	m_tabCtrl.AddSSLPage (_T("이미지"), 0, &m_imagePage);	
#endif//_ACR15


	m_tabCtrl.ActivateSSLPage(m_nGradType);

	InitType(m_btnType[0],IDC_AP_GRATYPE1,IDB_AP_GTYPE1);
	InitType(m_btnType[1],IDC_AP_GRATYPE2,IDB_AP_GTYPE2);
	InitType(m_btnType[2],IDC_AP_GRATYPE3,IDB_AP_GTYPE3);
	InitType(m_btnType[3],IDC_AP_GRATYPE4,IDB_AP_GTYPE4);

	m_btnType[m_nCurType].SetCheck(TRUE);
	InitTypeText();
	
	InitOpacity();
	
	m_ScrollBar.SetScrollRange(1,100);
	m_ScrollBar.SetScrollPos(m_nOpacity);

	

	UpdateData(FALSE);

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CApGradientDlg::InitOpacity()
{
	CWnd* pWnd=GetDlgItem(IDC_AP_GRAOPACITY);
	if(m_bOpacity){
		m_ScrollBar.EnableWindow(TRUE);
		pWnd->EnableWindow(TRUE);
	}
	else{
		m_ScrollBar.EnableWindow(FALSE);
		pWnd->EnableWindow(FALSE);
	}
}

void CApGradientDlg::InitType(CImageButton& button,int nId,int nBitmap)
{
	button.SubclassDlgItem(nId, this);
	button.SetImage(nBitmap);
	button.SetSelectType(RGB(255,255,255),2);
}


void CApGradientDlg::OnTypeButton1()
{    
	m_btnType[m_nCurType].SetCheck(FALSE);
	m_btnType[0].SetCheck(TRUE);
	m_nCurType=0;

	CWnd* pWnd=GetDlgItem(IDC_AP_GRATYPETEXT);
	pWnd->SetWindowText(_T("생성방법: 내부점"));	
}

void CApGradientDlg::OnTypeButton2()
{    
	m_btnType[m_nCurType].SetCheck(FALSE);
	m_btnType[1].SetCheck(TRUE);
	m_nCurType=1;

	CWnd* pWnd=GetDlgItem(IDC_AP_GRATYPETEXT);
	pWnd->SetWindowText(_T("생성방법: 사각형"));	
}

void CApGradientDlg::OnTypeButton3()
{    
	m_btnType[m_nCurType].SetCheck(FALSE);
	m_btnType[2].SetCheck(TRUE);
	m_nCurType=2;

	CWnd* pWnd=GetDlgItem(IDC_AP_GRATYPETEXT);
	pWnd->SetWindowText(_T("생성방법: 다각형"));	
}

void CApGradientDlg::OnTypeButton4()
{    
	m_btnType[m_nCurType].SetCheck(FALSE);
	m_btnType[3].SetCheck(TRUE);
	m_nCurType=3;

	CWnd* pWnd=GetDlgItem(IDC_AP_GRATYPETEXT);
	pWnd->SetWindowText(_T("생성방법: 요소선택"));	
}

void CApGradientDlg::InitTypeText()
{
	CWnd* pWnd=GetDlgItem(IDC_AP_GRATYPETEXT);

	switch(m_nCurType){
		case 0: pWnd->SetWindowText(_T("생성방법: 내부점")); break;	
		case 1: pWnd->SetWindowText(_T("생성방법: 사각형")); break;	
		case 2: pWnd->SetWindowText(_T("생성방법: 다각형")); break;	
		case 3: pWnd->SetWindowText(_T("생성방법: 요소선택")); break;	
	}
}



void CApGradientDlg::OnBnClickedOk()
{
	UpdateData(TRUE);
	
	if(m_nOpacity<1 || m_nOpacity>100){
		AfxMessageBox(_T("농도값이 잘못되었습니다."));	
		return;
	}
	
	m_nGradType=m_tabCtrl.GetCurSel();

#if !defined (_ACR15)
	m_imagePage.UpdateData(TRUE);
	m_hatchPage.UpdateData(TRUE);
	m_imagePage.RegWrite(); 
	m_hatchPage.RegWrite();
#else
	m_imagePage.UpdateData(TRUE);
	m_imagePage.RegWrite(); 
#endif//_ACR15

	RegWrite();

	OnOK();
}

void CApGradientDlg::OnBnClickedApAopacity()
{
	UpdateData(TRUE);
	
	InitOpacity();
}

void CApGradientDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: Add your message handler code here and/or call default
	if (nSBCode == SB_ENDSCROLL) return;

	int pos = pScrollBar->GetScrollPos();

	switch (nSBCode)
	{
		case SB_BOTTOM:        pos =  100;    break;
		case SB_LINEDOWN:      pos += 4;      break;
		case SB_LINEUP:        pos -= 4;      break;
		case SB_PAGEDOWN:      pos += 16;     break;
		case SB_PAGEUP:        pos -= 16;     break;
		case SB_THUMBTRACK:    pos =  nPos;   break;
		case SB_THUMBPOSITION: pos =  nPos;   break;
		case SB_TOP:           pos =  1;      break;
	}

	if (pos < 0) pos = 1;
	else if (pos > 100)	pos = 100;
	pScrollBar->SetScrollPos(pos, TRUE);
	
	m_nOpacity=pos;

	UpdateData(FALSE);

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CApGradientDlg::OnEnChangeOpacity()
{
	UpdateData(TRUE);

	if(m_nOpacity<0 || m_nOpacity>100) return;

	m_ScrollBar.SetScrollPos(m_nOpacity, TRUE);	
}