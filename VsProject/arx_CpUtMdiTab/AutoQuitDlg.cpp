// AutoQuitDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "AutoQuitDlg.h"
#include ".\autoquitdlg.h"


// CAutoQuitDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CAutoQuitDlg, CDialog)
CAutoQuitDlg::CAutoQuitDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAutoQuitDlg::IDD, pParent)
{
	m_bUseAutoQuit = FALSE;
	m_nTime = 30;
	m_nUse = 0;

	ReadProfile();
}

CAutoQuitDlg::~CAutoQuitDlg()
{
}

void CAutoQuitDlg::ReadProfile()
{
//-- by iknow... 2007.5.4 --// ini 로 수정..
	CString strSec = _T("CpAutoQuit");
	CString strIni = acpxDataLocation(8) + _T("\\") + _T("CPCFG.info");
	_LoadPro(strSec, _T("nTime"), m_nTime, 30, strIni);
	_LoadPro(strSec, _T("nMode"), m_nUse, 0, strIni);
	_LoadPro(strSec, _T("bUseAutoQuit"), m_bUseAutoQuit, 0, strIni);
	//m_nTime = ::GetProfileInt(_T("CpAutoQuit"), _T("nTime"),30);
	//m_nUse = ::GetProfileInt(_T("CpAutoQuit"), _T("nMode"),0);
	//int nTemp = ::GetProfileInt(_T("CpAutoQuit"), _T("bUseAutoQuit"),0);	
	//if(nTemp ==1) m_bUseAutoQuit = TRUE;
	//else	m_bUseAutoQuit = FALSE;

}

void CAutoQuitDlg::WriteProfile()
{
//-- by iknow... 2007.5.4 --// ini 로 수정..
	CString strSec = _T("CpAutoQuit");
	CString strIni = acpxDataLocation(8) + _T("\\") + _T("CPCFG.info");
	_SavePro(strSec, _T("nTime"), m_nTime, strIni);
	_SavePro(strSec, _T("nMode"), m_nUse, strIni);
	_SavePro(strSec, _T("bUseAutoQuit"), m_bUseAutoQuit, strIni);
	//TCHAR buf[8];
	//_stprintf(buf, _T("%d"), m_nTime);
	//::WriteProfileString(_T("CpAutoQuit"), _T("nTime"), buf);
	//_stprintf(buf, _T("%d"), m_nUse);
	//::WriteProfileString(_T("CpAutoQuit"), _T("nMode"), buf);
	//_stprintf(buf, _T("%d"), m_bUseAutoQuit);
	//::WriteProfileString(_T("CpAutoQuit"), _T("bUseAutoQuit"), buf);
}

void CAutoQuitDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Check(pDX,IDC_USE_AUTOQUIT,m_bUseAutoQuit);
	DDX_Control(pDX,IDC_QTIME, m_editTime);
	DDX_Control(pDX,IDC_TIME_SPIN,m_ctrlSpin);
	DDX_Control(pDX,IDC_ONE_USE,m_btnOneUse);
	DDX_Control(pDX,IDC_CONT_USE,m_btnConUse);
}


BEGIN_MESSAGE_MAP(CAutoQuitDlg, CDialog)
	ON_BN_CLICKED(IDC_USE_AUTOQUIT, OnBnClickedUseAutoquit)
	ON_BN_CLICKED(IDC_ONE_USE, OnBnClickedOneUse)
	ON_BN_CLICKED(IDC_CONT_USE, OnBnClickedContUse)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


// CAutoQuitDlg 메시지 처리기입니다.

BOOL CAutoQuitDlg::OnInitDialog()
{
	CDialog::OnInitDialog();	

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	m_ctrlSpin.SetRange(0,999);			//-- by iknow... 2007.5.4 --//
	m_ctrlSpin.SetBuddy(&m_editTime);
	m_ctrlSpin.SetPos(m_nTime);

	InitSetting();
	InitRadioButton();

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CAutoQuitDlg::OnBnClickedUseAutoquit()
{
	InitSetting();	
}

void CAutoQuitDlg::InitSetting()
{
	UpdateData(TRUE);

	CWnd* pWnd1 = GetDlgItem(IDC_QTIME);
	CWnd* pWnd2 = GetDlgItem(IDC_TIME_SPIN);
	CWnd* pWnd3 = GetDlgItem(IDC_ONE_USE);
	CWnd* pWnd4 = GetDlgItem(IDC_CONT_USE);

	if(pWnd1==NULL || pWnd2==NULL || pWnd3==NULL || pWnd4 ==NULL) return;

	if(m_bUseAutoQuit){
		pWnd1->EnableWindow(TRUE);
		pWnd2->EnableWindow(TRUE);
		pWnd3->EnableWindow(TRUE);
		pWnd4->EnableWindow(TRUE);		
	}
	else{
		pWnd1->EnableWindow(FALSE);
		pWnd2->EnableWindow(FALSE);
		pWnd3->EnableWindow(FALSE);
		pWnd4->EnableWindow(FALSE);
	}
}

void CAutoQuitDlg::InitRadioButton()
{
	if(m_nUse==0)
	{
		m_btnOneUse.SetCheck(BST_CHECKED);
		m_btnConUse.SetCheck(BST_UNCHECKED);

	}
	else
	{
		m_btnOneUse.SetCheck(BST_UNCHECKED);
		m_btnConUse.SetCheck(BST_CHECKED);
	}
}
void CAutoQuitDlg::OnBnClickedOneUse()
{
	m_nUse = 0;
	InitRadioButton();
}

void CAutoQuitDlg::OnBnClickedContUse()
{
	m_nUse = 1;
	InitRadioButton();
}

void CAutoQuitDlg::OnBnClickedOk()
{
	UpdateData(TRUE);

	m_nTime = m_ctrlSpin.GetPos();

	WriteProfile();
	OnOK();
}
