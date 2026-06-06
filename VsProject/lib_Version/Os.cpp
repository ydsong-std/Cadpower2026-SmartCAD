#include "stdafx.h"
#include "os.h"
/*
UINT GetOsVer(void)
{
	OSVERSIONINFO	VerInfo;
	UINT			nOs;

	VerInfo.dwOSVersionInfoSize = sizeof (OSVERSIONINFO);

	if (GetVersionEx(&VerInfo))		nOs = VerInfo.dwPlatformId;
	else							nOs = VER_PLATFORM_WIN32_WINDOWS;	// In case of Error

	return nOs;
}

BOOL IsWin95()
{
	OSVERSIONINFO VerInfo;

	VerInfo.dwOSVersionInfoSize = sizeof (OSVERSIONINFO);

	if (!GetVersionEx(&VerInfo)) return FALSE;

	BOOL bWin = (VerInfo.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS) 
		&& (VerInfo.dwMinorVersion == 0);

	return bWin;
}

BOOL IsWin98()
{
	OSVERSIONINFO VerInfo;

	VerInfo.dwOSVersionInfoSize = sizeof (OSVERSIONINFO);

	if (!GetVersionEx(&VerInfo)) return FALSE;

	BOOL bWin = (VerInfo.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS) 
		&& (VerInfo.dwMinorVersion > 0);

	return bWin;
}

BOOL IsWinNT() //4.0
{
	OSVERSIONINFO VerInfo;

	VerInfo.dwOSVersionInfoSize = sizeof (OSVERSIONINFO);

	if (!GetVersionEx(&VerInfo)) return FALSE;

	BOOL bWin = (VerInfo.dwPlatformId == VER_PLATFORM_WIN32_NT) 
		&& (VerInfo.dwMajorVersion == 4) && (VerInfo.dwMinorVersion == 0);

	return bWin;
}

BOOL IsWin2000()
{
	OSVERSIONINFO VerInfo;

	VerInfo.dwOSVersionInfoSize = sizeof (OSVERSIONINFO);

	if (!GetVersionEx(&VerInfo)) return FALSE;

	BOOL bWin = (VerInfo.dwPlatformId == VER_PLATFORM_WIN32_NT) 
		&& (VerInfo.dwMajorVersion == 5) && (VerInfo.dwMinorVersion == 0);

	return bWin;
}
*/


//////////////////////////////////////////////////////////////////////////

//-- by iknow... 2007.4.19 --//  NT 이상의 경우.. 

BOOL IsWin32NT()
{
	OSVERSIONINFO VerInfo;
	VerInfo.dwOSVersionInfoSize = sizeof (OSVERSIONINFO);
	if (!GetVersionEx(&VerInfo)) return FALSE;
	return (VerInfo.dwPlatformId == VER_PLATFORM_WIN32_NT);
}

BOOL IsVistaLater()
{
	OSVERSIONINFO VerInfo;
	VerInfo.dwOSVersionInfoSize = sizeof (OSVERSIONINFO);
	if (!GetVersionEx(&VerInfo)) return FALSE;
	return (VerInfo.dwPlatformId == VER_PLATFORM_WIN32_NT && VerInfo.dwMajorVersion >= 6);
}

//////////////////////////////////////////////////////////////////////////

 // blocked by lado
DWORD GetProcessorType()
{
	SYSTEM_INFO SysInfo;

	GetSystemInfo(&SysInfo);

	return SysInfo.dwProcessorType;
}

long GetTotalMemory() //Mb
{
	MEMORYSTATUS stat;
	GlobalMemoryStatus(&stat);
	
	long ram = stat.dwTotalPhys/(1024*1024);
	if (ram % 2) ram++;
	return ram;
	/*
	#define DIV 1024
	m_ramused.Format("%ld%%", stat.dwMemoryLoad);
	long ram = stat.dwTotalPhys/(DIV*DIV);
	if (ram % 2) ram ++;
	m_phys.Format("%ldMb", ram);//stat.dwTotalPhys/(DIV*DIV));
	m_freephys.Format("%ld%sb", stat.dwAvailPhys/DIV, divisor);
	m_page.Format("%ld%sb", stat.dwTotalPageFile/DIV, divisor);
	m_freepage.Format("%ld%sb", stat.dwAvailPageFile/DIV, divisor);
	m_virtual.Format("%lx%sb", stat.dwTotalVirtual/DIV, divisor);
	m_freevirtual.Format("%lx%sb", stat.dwAvailVirtual/DIV, divisor);*/
}

// added by lado
CString GetOsVersion()
{
	CString strRet;
	OSVERSIONINFOEX osvi;
	BOOL bOsVersionInfoEx;

	ZeroMemory(&osvi, sizeof(OSVERSIONINFOEX));
	osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);

	bOsVersionInfoEx = ::GetVersionEx((OSVERSIONINFO*)&osvi);
	if (!bOsVersionInfoEx) {
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
		if (!::GetVersionEx((OSVERSIONINFO*)&osvi))
			return strRet;
	}

	switch (osvi.dwPlatformId) {
	case VER_PLATFORM_WIN32_NT:
		if (osvi.dwMajorVersion <= 4)
			strRet = _T("Windows NT");
		if (osvi.dwMajorVersion == 5 && osvi.dwMinorVersion == 0)
			strRet = _T("Windows 2000");
		if (osvi.dwMajorVersion == 5 && osvi.dwMinorVersion == 1)
			strRet = _T("Windows XP");
		if (osvi.dwMajorVersion == 6)
			strRet = _T("Windows Vista");

	/*	if (bOsVersionInfoEx) { // WIN_NT version이 4보다 커야함.
			if (osvi.wProductType == VER_NT_WORKSTATION) {
				if (osvi.wSuiteMask & VER_SUITE_PERSONAL)
					strRet += _T(" Personal");
				else strRet += _T(" Professional");
			}
			else if (osvi.wProductType == VER_NT_SERVER) {
				if (osvi.wSuiteMask & VER_SUITE_DATACENTER)
					strRet += _T(" DataCenter Server");
				else if (osvi.wSuiteMask & VER_SUITE_ENTERPRISE)
					strRet += _T(" Advanced Server");
				else strRet += _T(" Server");
			}
		} else {*/
			HKEY hKey;
			TCHAR szProductType[80]; 
			DWORD dwBufLen;

			::RegOpenKeyEx(HKEY_LOCAL_MACHINE,
				_T("SYSTEM\\CurrentControlSet\\Control\\ProductOptions"),
				0, KEY_QUERY_VALUE, &hKey);
			::RegQueryValueEx(hKey, _T("ProductType"), NULL, NULL,
				(LPBYTE)szProductType, &dwBufLen);
			::RegCloseKey(hKey);

			if (lstrcmpi(_T("WINNT"), szProductType) == 0)
				strRet += _T(" Professional");
			else if (lstrcmpi(_T("LANMANNT"), szProductType) == 0)
				strRet += _T(" Server");
			else if (lstrcmpi(_T("SERVERNT"), szProductType) == 0)
				strRet += _T(" Advanced Server");
	//	}

		break;
	case VER_PLATFORM_WIN32_WINDOWS:
		if (osvi.dwMajorVersion == 4 && osvi.dwMinorVersion == 0) {
			strRet = _T("Windows 95");
			if (osvi.szCSDVersion[1] == _T('C') || osvi.szCSDVersion[1] == _T('B'))
				strRet += _T(" OSR2");
		}
		if (osvi.dwMajorVersion == 4 && osvi.dwMinorVersion == 10) {
			strRet = _T("Windows 98");
			if (osvi.szCSDVersion[1] == _T('A'))
				strRet += _T(" SE");
		}
		if (osvi.dwMajorVersion == 4 && osvi.dwMinorVersion == 90) {
			strRet = _T("Windows Me");
		}

		break;
	case VER_PLATFORM_WIN32s:
		strRet = _T("Win32s");
		break;
	}

	return strRet;
}