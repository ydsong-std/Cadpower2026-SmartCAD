// CpRegSys.h: interface for the CpRegSys class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPREGSYS_H__0C183D9B_E027_42D3_BDE4_7053A27982FE__INCLUDED_)
#define AFX_CPREGSYS_H__0C183D9B_E027_42D3_BDE4_7053A27982FE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CpRegSys  
{
public:
	CpRegSys();
	virtual ~CpRegSys();

	BOOL IsOpened() { return m_bOpen; }

	void Get(CString& cpu, CString& os, CString& card, CString& ram,
		CString& brand,
		CString& plotter, CString& printer, BOOL& internet, 
		BOOL& server, CString& email, CString& hangul) {
		cpu = m_cpu; card = m_card; ram = m_ram; 
		os = m_os; brand = m_brand;
		plotter = m_plotter; printer = m_printer; internet = m_internet;
		server = m_server; email = m_email;
		hangul = m_hangul;
	}
	void Set(CString cpu=_T(""), CString os=_T(""), CString card=_T(""), 
		CString ram=_T(""), CString brand=_T(""), 
		CString plotter=_T(""), CString printer=_T(""), BOOL internet=TRUE, 
		BOOL server=TRUE, CString email=_T(""), CString hangul=_T("")) {
		m_os = os; m_brand = brand; m_hangul = hangul;
		m_cpu = cpu; m_card = card; m_ram = ram; 
		m_plotter = plotter; m_printer = printer; m_internet = internet;
		m_server = server; m_email = email;
	}

	BOOL Save();

private:
	static const TCHAR m_szDefaultReg[]; //Default Registry Path
	HKEY m_hKey;
	BOOL m_bOpen;

	//attribute
	CString m_brand;
	CString m_cpu;
	CString m_card;
	CString m_os;
	CString m_ram;
	CString m_plotter;
	CString m_printer;
	CString m_hangul;
	BOOL m_internet;
	BOOL m_server;
	CString m_email;
};

#endif // !defined(AFX_CPREGSYS_H__0C183D9B_E027_42D3_BDE4_7053A27982FE__INCLUDED_)
