// WizardPage1.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "WizardPage1.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif


IMPLEMENT_DYNAMIC(CWizardPage1, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// CWizardPage1 property page

CWizardPage1::CWizardPage1() : CPropertyPage(CWizardPage1::IDD)
{
	//{{AFX_DATA_INIT(CWizardPage1)
	m_strDisplay1 = _T("");
	m_strDisplay2 = _T("");
	m_strDisplay3 = _T("");
	m_strDisplay4 = _T("");

	m_nRadio1 = 0;
	//}}AFX_DATA_INIT
	m_psp.dwFlags |= PSP_HIDEHEADER;
	m_psp.dwFlags &= ~PSP_HASHELP;

	m_bAllowRunnig = FALSE;
}

CWizardPage1::~CWizardPage1()
{
}

void CWizardPage1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWizardPage1)
	DDX_Text(pDX, IDC_MSG_DISPLAY_1, m_strDisplay1);
	DDX_Text(pDX, IDC_MSG_DISPLAY_2, m_strDisplay2);
	DDX_Text(pDX, IDC_MSG_DISPLAY_3, m_strDisplay3);
	DDX_Text(pDX, IDC_MSG_DISPLAY_4, m_strDisplay4);
	DDX_Radio(pDX, IDC_RADIO1, m_nRadio1);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWizardPage1, CPropertyPage)
	//{{AFX_MSG_MAP(CWizardPage1)
	ON_BN_CLICKED(IDC_RADIO1, OnRadio1)
	ON_BN_CLICKED(IDC_RADIO2, OnRadio2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



BOOL CWizardPage1::OnSetActive() 
{
	// TODO: Add your specialized code here and/or call the base class

	// 올바른 권한코드가 남아 있을경우 확인후 진행
	// 


	CPropertySheet* pSheet = (CPropertySheet*)GetParent();
	ASSERT_KINDOF(CPropertySheet, pSheet);
	pSheet->SetWizardButtons(PSWIZB_NEXT);

	CString strProduct, strCap;						// 제목 표시줄 설정
	strProduct=acpxProductName();		//-- by iknow... 2007.3.12 --// 문자열 처리 제외..
	strCap = STRING_PROPSHT_CAPTION;
	pSheet->SetTitle(strProduct + _T(" ") + strCap);


	CString str1 = strProduct + _T(" 권한 부여");
	GetDlgItem(IDC_RADIO1)->SetWindowText(str1);
	CString str2 = strProduct + _T(" 실행 하기");
	GetDlgItem(IDC_RADIO2)->SetWindowText(str2);


	GetDlgItem(IDC_RADIO2)->EnableWindow(m_bAllowRunnig);
	
	return CPropertyPage::OnSetActive();
}

void CWizardPage1::OnRadio1() 
{
	// TODO: Add your control notification handler code here
	CPropertySheet* pSheet = (CPropertySheet*)GetParent();
	ASSERT_KINDOF(CPropertySheet, pSheet);
	pSheet->SetWizardButtons(PSWIZB_NEXT);
}

void CWizardPage1::OnRadio2() 
{
	// TODO: Add your control notification handler code here
	CPropertySheet* pSheet = (CPropertySheet*)GetParent();
	ASSERT_KINDOF(CPropertySheet, pSheet);
	pSheet->SetWizardButtons(PSWIZB_FINISH);
}
