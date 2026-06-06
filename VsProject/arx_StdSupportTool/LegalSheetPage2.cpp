#include "stdafx.h"
#include "LegalSheetPage2.h"

IMPLEMENT_DYNAMIC(CLegalSheetPage2, CPropertyPage)

CLegalSheetPage2::CLegalSheetPage2(CStdSheetData* pSData)
	: CPropertyPage(CLegalSheetPage2::IDD),
	  m_pSData(pSData)
{
	m_psp.dwFlags &= ~PSP_HASHELP;
}

CLegalSheetPage2::~CLegalSheetPage2()
{
}

void CLegalSheetPage2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CLegalSheetPage2, CPropertyPage)
END_MESSAGE_MAP()

BOOL CLegalSheetPage2::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	LoadDefaultValue();

	return TRUE;
}


BOOL CLegalSheetPage2::OnSetActive()
{
	((CPropertySheet*)GetParent())->SetWizardButtons(PSWIZB_BACK|PSWIZB_FINISH); 
	return CPropertyPage::OnSetActive();
}

void CLegalSheetPage2::LoadDefaultValue()
{
	SetText(IDC_EDT_CHK1,m_pSData->m_chk1);
	SetText(IDC_EDT_CHK2,m_pSData->m_chk2);
	SetText(IDC_EDT_DRAWN,m_pSData->m_drawn);
	SetText(IDC_EDT_CONSULTANT,m_pSData->m_consultant);
	SetText(IDC_EDT_DWGTITLE,m_pSData->m_dwgTitle);
	SetText(IDC_EDT_SCALE,m_pSData->m_scale);
	SetText(IDC_EDT_SHEETNUM,m_pSData->m_sheetNum);
	SetText(IDC_EDT_DWGNUM,m_pSData->m_dwgNum);
}

BOOL CLegalSheetPage2::OnWizardFinish()
{
	m_pSData->m_chk1 = GetChk1();
	m_pSData->m_chk2 = GetChk2();
	m_pSData->m_drawn = GetDrawn();
	m_pSData->m_consultant = GetConsultant();
	m_pSData->m_dwgTitle = GetDWGTitle();
	m_pSData->m_scale = GetScale();
	m_pSData->m_sheetNum = GetSheetNum();
	m_pSData->m_dwgNum = GetDWGNum();

	return CPropertyPage::OnWizardFinish();
}