#include "stdafx.h"
#include "LegalSheetPage1.h"

IMPLEMENT_DYNAMIC(CLegalSheetPage1, CPropertyPage)

CLegalSheetPage1::CLegalSheetPage1(CStdSheetData* pSData)
	: CPropertyPage(CLegalSheetPage1::IDD),
	  m_pSData(pSData)
{
	m_psp.dwFlags &= ~PSP_HASHELP;
}

CLegalSheetPage1::~CLegalSheetPage1()
{
}

void CLegalSheetPage1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CLegalSheetPage1, CPropertyPage)
END_MESSAGE_MAP()

BOOL CLegalSheetPage1::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	LoadDefaultValue();

	return TRUE;
}

BOOL CLegalSheetPage1::OnSetActive()
{
	dynamic_cast<CPropertySheet*>(GetParent())->SetWizardButtons(PSWIZB_NEXT); 
	return CPropertyPage::OnSetActive();
}

void CLegalSheetPage1::LoadDefaultValue()
{
	SetText(IDC_EDT_PRJNAME,m_pSData->m_prjName);
	SetText(IDC_EDT_PRJCODE,m_pSData->m_prjCode);
	SetText(IDC_EDT_SUBJECT,m_pSData->m_subject);
	SetText(IDC_EDT_PHASE,m_pSData->m_phase);
	SetText(IDC_EDT_CLIENT,m_pSData->m_client);
	SetText(IDC_EDT_OFFICE,m_pSData->m_office);
	SetText(IDC_EDT_APPCLIENT,m_pSData->m_appClient);
	SetText(IDC_EDT_APPROVED,m_pSData->m_approved);
	SetText(IDC_EDT_APPDATE,m_pSData->m_appDate);
}

LRESULT CLegalSheetPage1::OnWizardNext()
{
	m_pSData->m_prjName = GetPrjName();
	m_pSData->m_prjCode = GetPrjCode();
	m_pSData->m_subject = GetSubject();
	m_pSData->m_phase = GetPhase();
	m_pSData->m_client = GetClient();
	m_pSData->m_office = GetOffice();
	m_pSData->m_appClient = GetAppClient();
	m_pSData->m_approved = GetApproved();
	m_pSData->m_appDate = GetAppDate();

	return CPropertyPage::OnWizardNext();
}