// CpRegUser.h: interface for the CpRegUser class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPREGUSER_H__7E9C0F5D_26A6_4A1D_AD37_A4FF969EAF37__INCLUDED_)
#define AFX_CPREGUSER_H__7E9C0F5D_26A6_4A1D_AD37_A4FF969EAF37__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CpRegUser  
{
public:
	CpRegUser();
	virtual ~CpRegUser();

	BOOL IsOpened() { return m_bOpen; }

	void Get(CString& company,
			CString& companyAddress,
			CString& companyUser,
			CString& companyPhone,
			CString& companyFax,
		//	CString& cardDisplay,
			CString& dealer,
			CString& dealerPhone);
	void Set(CString company = _T(""),
			CString companyAddress = _T(""),
			CString companyUser = _T(""),
			CString companyPhone = _T(""),
			CString companyFax = _T(""),
		//	CString cardDisplay = _T(""),
			CString dealer = _T(""),
			CString dealerPhone = _T(""));

	BOOL save();

private:
	static const TCHAR m_szDefaultReg[];
	HKEY m_hKey;
	BOOL m_bOpen;

	CString m_company;
	CString m_company_address;
	CString m_company_user;
	CString m_company_phone;
	CString m_company_fax;
//	CString m_card_display;
	CString m_dealer;
	CString m_dealer_phone;
};

#endif // !defined(AFX_CPREGUSER_H__7E9C0F5D_26A6_4A1D_AD37_A4FF969EAF37__INCLUDED_)
