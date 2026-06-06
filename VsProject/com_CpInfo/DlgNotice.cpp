// DlgNotice.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CpInfo.h"
#include "DlgNotice.h"
#include ".\dlgnotice.h"


// DlgNotice 대화 상자입니다.

IMPLEMENT_DYNAMIC(DlgNotice, CDialog)
DlgNotice::DlgNotice(CWnd* pParent /*=NULL*/)
	: CDialog(DlgNotice::IDD, pParent)
{
}

DlgNotice::~DlgNotice()
{
}

void DlgNotice::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DOWN_LINK1, m_link1);
	DDX_Control(pDX, IDC_DOWN_LINK2, m_link2);
}


BEGIN_MESSAGE_MAP(DlgNotice, CDialog)
	ON_STN_CLICKED(IDC_DOWN_LINK1, &DlgNotice::OnStnClickedDownLink1)
END_MESSAGE_MAP()


// DlgNotice 메시지 처리기입니다.

BOOL DlgNotice::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_link1.SetURL(_T("http://www.cadpoint.co.kr/down/cp_autho.hwp")); 
	m_link2.SetURL(_T("http://www.cadpoint.co.kr/down/cp_autho.doc")); 

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void DlgNotice::OnStnClickedDownLink1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}
