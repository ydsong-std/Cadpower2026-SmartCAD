#include "stdafx.h"
#include "cpRegUser.h"

CpUserInfo::CpUserInfo()
{
	m_DefaultReg = _T("SOFTWARE\\COSPEC\\CadPower\\SystemInfo");
	m_hKey = HKEY_CURRENT_USER;

	CString Data;

	if (m_KEY.Open(m_hKey, m_DefaultReg)) {
		m_KEY.GetStringValue(m_cpu, _T("CPU"));
		m_KEY.GetStringValue(m_ram, _T("MEMORY"));
		m_KEY.GetStringValue(m_os, _T("Operating System"));
		m_KEY.GetStringValue(m_card, _T("Graphic Card"));
		m_KEY.GetStringValue(m_plotter, _T("Plotter"));
		m_KEY.GetStringValue(m_printer, _T("Printer"));
		m_KEY.GetStringValue(Data, _T("Internet"));
		if (!Data.Compare(_T("사용"))) m_internet = 0;
		else if (!Data.Compare(_T("미사용"))) m_internet = 1;
		else m_internet = -1;
		Data.IsEmpty();
		m_KEY.GetStringValue(Data, _T("Server"));
		if (!Data.Compare(_T("사용"))) m_server = 0;
		else if (!Data.Compare(_T("미사용"))) m_server = 1;
		else m_server = -1;
		m_KEY.GetStringValue(m_email, _T("E-Mail"));
		m_KEY.GetStringValue(m_brand, _T("Brand"));
		m_KEY.GetStringValue(m_hangul, _T("한글"));
		m_KEY.Close();
	} else {
		m_internet = 1;
		m_server = 1;
	}
}

void CpUserInfo::Save()
{
	CString Data;

	m_KEY.Create(m_hKey, m_DefaultReg);
	if (m_KEY.Open(m_hKey, m_DefaultReg)) {
		m_KEY.SetStringValue(m_cpu, _T("CPU"));
		m_KEY.SetStringValue(m_ram, _T("MEMORY"));
		m_KEY.SetStringValue(m_os, _T("Operating System"));
		m_KEY.SetStringValue(m_card, _T("Graphic Card"));
		m_KEY.SetStringValue(m_plotter, _T("Plotter"));
		m_KEY.SetStringValue(m_printer, _T("Printer"));
		if (m_internet == 1) Data = _T("미사용");
		else if (m_internet == 0) Data = _T("사용");
		else Data.Empty();
		m_KEY.SetStringValue(Data, _T("Internet"));
		if (m_server == 1) Data = _T("미사용");
		else if (m_server == 0) Data = _T("사용");
		else Data.Empty();
		m_KEY.SetStringValue(Data, _T("Server"));
		m_KEY.SetStringValue(m_email, _T("E-Mail"));
		m_KEY.SetStringValue(m_brand, _T("Brand"));
		m_KEY.SetStringValue(m_hangul, _T("한글"));
		m_KEY.Close();
	}
}