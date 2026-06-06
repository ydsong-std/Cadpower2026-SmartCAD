#ifndef __CPUSERINFO_H_20000619
#define __CPUSERINFO_H_20000619

#include "Key.h"

class CpUserInfo {
public:
	CpUserInfo();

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
	void Set(CString cpu=_T(""), CString os = _T(""), CString card=_T(""), 
		CString ram=_T(""), CString brand=_T(""), 
		CString plotter=_T(""), CString printer=_T(""), BOOL internet=1, 
		BOOL server=1, CString email = _T(""), CString hangul=_T("")) {
		m_os = os; m_brand = brand; m_hangul = hangul;
		m_cpu = cpu; m_card = card; m_ram = ram; 
		m_plotter = plotter; m_printer = printer; m_internet = internet;
		m_server = server; m_email = email;
	}

	void Save();

//	CKey m_KEY;
	HKEY m_hKey;
	CString m_DefaultReg; //Default Registry Path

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

#endif