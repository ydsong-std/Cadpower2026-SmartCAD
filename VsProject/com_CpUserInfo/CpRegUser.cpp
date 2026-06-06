// CpRegUser.cpp: implementation of the CpRegUser class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CpUserInfo.h"
#include "CpRegUser.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

const TCHAR CpRegUser::m_szDefaultReg[] = _T("SOFTWARE\\NCP Global\\UserInfo");

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpRegUser::CpRegUser()
{
	m_hKey = HKEY_CURRENT_USER;

	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(m_szDefaultReg, m_hKey, TRUE);
	if (HKEY(rKey)) {
		m_company = rKey.GetString(_T("Company"));
		m_company_address = rKey.GetString(_T("Company Address"));
		m_company_user = rKey.GetString(_T("Company User"));
		m_company_phone = rKey.GetString(_T("Company Phone"));
		m_company_fax = rKey.GetString(_T("Company Fax"));
	//	m_card_display = rKey.GetString(_T("Card Display"));
		m_dealer = rKey.GetString(_T("Dealer"));
		m_dealer_phone = rKey.GetString(_T("Dealer Phone"));
		rKey.Close();

		m_bOpen = TRUE;
	} else {
		m_bOpen = FALSE;
	}
}

CpRegUser::~CpRegUser()
{

}

BOOL CpRegUser::save()
{
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(m_szDefaultReg, m_hKey, FALSE);
	if (HKEY(rKey)) {
		rKey.SetValue(_T("Company"), m_company);
		rKey.SetValue(_T("Company Address"), m_company_address);
		rKey.SetValue(_T("Company User"), m_company_user);
		rKey.SetValue(_T("Company Phone"), m_company_phone);
		rKey.SetValue(_T("Company Fax"), m_company_fax);
	//	rKey.SetValue(_T("Card Display"), m_card_display);
		rKey.SetValue(_T("Dealer"), m_dealer);
		rKey.SetValue(_T("Dealer Phone"), m_dealer_phone);
		rKey.Close();
	}
	else return FALSE;

	return TRUE;
}

void CpRegUser::Get(CString& company,
					CString& companyAddress,
					CString& companyUser,
					CString& companyPhone,
					CString& companyFax,
				//	CString& cardDisplay,
					CString& dealer,
					CString& dealerPhone)
{
	company = m_company;
	companyAddress = m_company_address;
	companyUser = m_company_user;
	companyPhone = m_company_phone;
	companyFax = m_company_fax;
//	cardDisplay = m_card_display;
	dealer = m_dealer;
	dealerPhone = m_dealer_phone;
}

void CpRegUser::Set(CString company,
					CString companyAddress,
					CString companyUser,
					CString companyPhone,
					CString companyFax,
				//	CString cardDisplay,
					CString dealer,
					CString dealerPhone)
{
	m_company = company;
	m_company_address = companyAddress;
	m_company_user = companyUser;
	m_company_phone = companyPhone;
	m_company_fax = companyFax;
//	m_card_display = cardDisplay;
	m_dealer = dealer;
	m_dealer_phone = dealerPhone;
}
