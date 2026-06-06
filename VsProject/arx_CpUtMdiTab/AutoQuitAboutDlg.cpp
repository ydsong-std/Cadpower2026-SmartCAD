// AutoQuitAboutDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "AutoQuitAboutDlg.h"
#include ".\autoquitaboutdlg.h"


// CAutoQuitAboutDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CAutoQuitAboutDlg, CDialog)
CAutoQuitAboutDlg::CAutoQuitAboutDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAutoQuitAboutDlg::IDD, pParent)
{
}

CAutoQuitAboutDlg::~CAutoQuitAboutDlg()
{
}

void CAutoQuitAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX,IDC_TIME_INFO, m_strTime);
}


BEGIN_MESSAGE_MAP(CAutoQuitAboutDlg, CDialog)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CAutoQuitAboutDlg 메시지 처리기입니다.

BOOL CAutoQuitAboutDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	m_strTime.Format(_T("%d분"),m_nTime);

	if (!SetTimer(100, 3000 /*start slow*/, NULL))	{

		return -1;
	}

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CAutoQuitAboutDlg::OnTimer(UINT_PTR nIDEvent)
{
	if(nIDEvent==100){
		CDialog::OnCancel();
	}

	CDialog::OnTimer(nIDEvent);
}
