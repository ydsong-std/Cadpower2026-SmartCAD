// ApNewColorDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ApNewColorDlg.h"
#include "ApAcadColorDlg.h"

// CApNewColorDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CApNewColorDlg, CDialog)
CApNewColorDlg::CApNewColorDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CApNewColorDlg::IDD, pParent)
{
	m_nColor=RGB(255,0,0);
	m_bMultiMode=FALSE;
	m_nMode = 0;
}

CApNewColorDlg::~CApNewColorDlg()
{
}

void CApNewColorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX,IDC_AP_NTEXT, m_strText);
}


BEGIN_MESSAGE_MAP(CApNewColorDlg, CDialog)
	ON_BN_CLICKED(IDC_AP_USCOLOR, OnBnClickedApScolor)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


// CApNewColorDlg 메시지 처리기입니다.

BOOL CApNewColorDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	m_btnColor.SubclassDlgItem(IDC_AP_USCOLOR, this);
	m_btnColor.SetColor(m_nColor);
	
	CWnd* pWnd=GetDlgItem(IDC_AP_NTEXT);
	if(pWnd!=NULL){
		if(m_bMultiMode) pWnd->EnableWindow(FALSE);
		else			 pWnd->EnableWindow(TRUE);
	}
	
	if(m_nMode ==0) SetWindowText(_T("새 색상 추가"));	
	else			SetWindowText(_T("색상 수정"));	

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CApNewColorDlg::OnBnClickedApScolor()
{
	/*
	AcCmColor col;
	col.setRGB(GetRValue(m_nColor),GetGValue(m_nColor),GetBValue(m_nColor));

	if(acedSetColorDialogTrueColor(col,FALSE,col)){
		if(col.isByACI()) m_nColor=acedGetRGB((int)col.colorIndex());		
		else              m_nColor=RGB(col.red(),col.green(),col.blue());
		
		m_btnColor.SetColor(m_nColor);				
	}
	*/

	ApAcadColorDlg dlg;	
	//dlg.SetColor(m_nColor);

	if(dlg.DoModal()==IDOK){
		m_nColor = dlg.GetColor();
		m_btnColor.SetColor(m_nColor);		
	}
}

void CApNewColorDlg::OnBnClickedOk()
{
	UpdateData(TRUE);

	m_strText.TrimLeft();
	if(m_strText.GetLength()==0){
		AfxMessageBox(_T("용도를 입력하지 않았습니다."));	
		return;
	}
	OnOK();
}
