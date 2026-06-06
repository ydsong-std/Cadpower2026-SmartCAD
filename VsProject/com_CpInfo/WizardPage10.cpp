// WizardPage10.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CpInfo.h"
#include "WizardPage10.h"
#include ".\wizardpage10.h"

// CWizardPage10 대화 상자입니다.


IMPLEMENT_DYNAMIC(CWizardPage10, CPropertyPage)
CWizardPage10::CWizardPage10()
	: CPropertyPage(CWizardPage10::IDD)
	, m_nRadio1(0)
{
	m_psp.dwFlags |= PSP_DEFAULT;
	m_psp.dwFlags |= PSP_USEHEADERTITLE;	//-- by iknow... 2005.5.21 --//
	m_psp.dwFlags |= PSP_USEHEADERSUBTITLE;
	m_psp.dwFlags &= ~PSP_HASHELP;

	m_psp.pszHeaderTitle = STRING_HEADER_BOLD;
	m_psp.pszHeaderSubTitle = STRING_HEADER_SUB;
}

CWizardPage10::~CWizardPage10()
{
}

void CWizardPage10::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_RADIO1, m_nRadio1);
}


BEGIN_MESSAGE_MAP(CWizardPage10, CPropertyPage)
	ON_BN_CLICKED(IDC_RADIO1, OnBnClickedRadio1)
	ON_BN_CLICKED(IDC_RADIO2, OnBnClickedRadio2)
	ON_BN_CLICKED(IDC_RADIO3, OnBnClickedRadio3)
END_MESSAGE_MAP()


// CWizardPage10 메시지 처리기입니다.

BOOL CWizardPage10::OnSetActive()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	OnBnClickedRadio1();

	CPropertySheet* pSheet = (CPropertySheet*)GetParent();
	ASSERT_KINDOF(CPropertySheet, pSheet);
	pSheet->SetWizardButtons(PSWIZB_BACK | PSWIZB_NEXT);

	return CPropertyPage::OnSetActive();
}

LRESULT CWizardPage10::OnWizardNext()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	return CPropertyPage::OnWizardNext();
}

void CWizardPage10::OnBnClickedRadio1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);

	CString msg;
	switch(m_nRadio1)
	{
	case 0:
		msg.Format(_T("\r\n  인터넷을 통하여 권한코드를 발급 받습니다.\
				   \r\n\r\n  사용자의 PC가 인터넷 사용이 가능한 상태이어야 합니다.\
				   \r\n\r\n  일련번호 및 설치PC가 같은 경우, 이전 발급된 코드를 확인할수 있습니다."));
		break;
	case 1:
		msg.Format(_T("\r\n  팩스를 사용하여 권한코드를 발급 받습니다.\
				   \r\n\r\n  신청서를 작성하여 팩스(02-587-1803)로 보내주시면,\
				   \r\n\r\n  접수 및 전화 확인후 권한코드를 발급하여 드립니다."));
		break;
	case 2:
		msg.Format(_T("\r\n  사용자 PC가 바뀌어 권한코드를 재발급 받습니다.\
                   \r\n\r\n  재발급 신청 양식을 작성하여 팩스(02-587-1803)로 보내주시면,\
				   \r\n\r\n  접수 및 전화 확인후 권한코드를 재 발급하여 드립니다."));
		break;
	default:
		break;
	}

	GetDlgItem(IDC_EDIT1)->SetWindowText(msg);
}

void CWizardPage10::OnBnClickedRadio2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	OnBnClickedRadio1();
}

void CWizardPage10::OnBnClickedRadio3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	OnBnClickedRadio1();
}
