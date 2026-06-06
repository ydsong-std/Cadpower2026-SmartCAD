// CpRegSys.cpp: implementation of the CpRegSys class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CpUserInfo.h"
#include "CpRegSys.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

const TCHAR CpRegSys::m_szDefaultReg[] = _T("SOFTWARE\\NCP Global\\SystemInfo");

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpRegSys::CpRegSys()
{
	m_hKey = HKEY_LOCAL_MACHINE;

	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(m_szDefaultReg, m_hKey, TRUE);
	if (HKEY(rKey)) {
		m_cpu = rKey.GetString(_T("CPU"));
		m_ram = rKey.GetString(_T("MEMORY"));
		m_os = rKey.GetString(_T("Operating System"));
		m_card = rKey.GetString(_T("Graphic Card"));
		m_plotter = rKey.GetString(_T("Plotter"));
		m_printer = rKey.GetString(_T("Printer"));
		m_internet = (int)rKey.GetDword(_T("Internet"));
		m_server = (int)rKey.GetDword(_T("Server"));
		m_email = rKey.GetString(_T("E-Mail"));
		m_brand = rKey.GetString(_T("Brand"));
		m_hangul = rKey.GetString(_T("한글"));

		rKey.Close();
		m_bOpen = TRUE;
	} else {
		m_internet = 0;
		m_server = 0;
		m_bOpen = FALSE;
	}
}

CpRegSys::~CpRegSys()
{

}

BOOL CpRegSys::Save()
{
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(m_szDefaultReg, m_hKey, FALSE);
	if (HKEY(rKey)) {
		rKey.SetValue(_T("CPU"), m_cpu);
		rKey.SetValue(_T("MEMORY"), m_ram);
		rKey.SetValue(_T("Operating System"), m_os);
		rKey.SetValue(_T("Graphic Card"), m_card);
		rKey.SetValue(_T("Plotter"), m_plotter);
		rKey.SetValue(_T("Printer"), m_printer);
		rKey.SetValue(_T("Internet"), (DWORD)m_internet);
		rKey.SetValue(_T("Server"), (DWORD)m_server);
		rKey.SetValue(_T("E-Mail"), m_email);
		rKey.SetValue(_T("Brand"), m_brand);
		rKey.SetValue(_T("한글"), m_hangul);

		rKey.Close();
	}
	else return FALSE;

	return TRUE;
}