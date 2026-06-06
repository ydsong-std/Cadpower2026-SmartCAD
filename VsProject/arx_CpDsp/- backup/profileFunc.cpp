#include "stdafx.h"
#include "profileFunc.h"


/////Save////////////////////////////////////////////////////////////////
void _SavePro(LPCTSTR section, LPCTSTR title, int data, LPCTSTR inifile)
{
	TCHAR buffer[256];	// Unicode 2006.05
	_stprintf(buffer, _T("%d"), data);	// Unicode 2006.05
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(LPCTSTR section, LPCTSTR title, double data, LPCTSTR inifile)
{
	TCHAR buffer[256];	// Unicode 2006.05
	_stprintf(buffer, _T("%lf"), data);	// Unicode 2006.05
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(LPCTSTR section, LPCTSTR title, float data, LPCTSTR inifile)
{
	TCHAR buffer[256];	// Unicode 2006.05
	_stprintf(buffer, _T("%lf"), data);	// Unicode 2006.05
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(LPCTSTR section, LPCTSTR title, LPCTSTR buffer, LPCTSTR inifile)
{
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(LPCTSTR section, LPCTSTR title, bool data, LPCTSTR inifile)
{
	TCHAR buffer[256];	// Unicode 2006.05
	_stprintf(buffer, _T("%s"), data ? _T("true") : _T("false"));	// Unicode 2006.05
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(LPCTSTR section, LPCTSTR title, ULONG data, LPCTSTR inifile)
{
	TCHAR buffer[256];	// Unicode 2006.05
	_stprintf(buffer, _T("%ld"), data);	// Unicode 2006.05
	::WritePrivateProfileString(section, title, buffer, inifile);
}

/////////////Load////////////////////////////////////////////////////
void _LoadPro(LPCTSTR section, LPCTSTR title, int& data, int init, LPCTSTR inifile)
{
	TCHAR buffer[256];	// Unicode 2006.05
	memset(buffer, _T('\0'), sizeof(TCHAR));	// Unicode 2006.05
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0])
		data = _ttoi(buffer);	// Unicode 2006.05
	else
		data = init;
}

void _LoadPro(LPCTSTR section, LPCTSTR title, double& data, double init, LPCTSTR inifile)
{
	TCHAR buffer[256];	// Unicode 2006.05
	memset(buffer, _T('\0'), sizeof(TCHAR));	// Unicode 2006.05
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0])
		data = _tstof(buffer);
	else
		data = init;
}

void _LoadPro(LPCTSTR section, LPCTSTR title, float& data, float init, LPCTSTR inifile)
{
	TCHAR buffer[256];	// Unicode 2006.05
	memset(buffer, _T('\0'), sizeof(TCHAR));	// Unicode 2006.05
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0])
		data = (float)_tstof(buffer);	// Unicode 2006.05
	else
		data = init;
}

void _LoadPro(LPCTSTR section, LPCTSTR title, LPTSTR ret, LPCTSTR init, LPCTSTR inifile)
{
	TCHAR buffer[256];	// Unicode 2006.05
	memset(buffer, _T('\0'), sizeof(TCHAR));	// Unicode 2006.05
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0])
		_tcscpy(ret, buffer);	// Unicode 2006.05
	else
		_tcscpy(ret, init);	// Unicode 2006.05
//		ret = init;
}

void _LoadPro(LPCTSTR section, LPCTSTR title, bool& ret, bool init, LPCTSTR inifile)
{
	TCHAR buffer[256];	// Unicode 2006.05
	memset(buffer, _T('\0'), sizeof(TCHAR));	// Unicode 2006.05
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0]) {
		if (!_tcsicmp(buffer, _T("true")))	// Unicode 2006.05
			ret = true;
		else
			ret = false;
	}
	else
		ret = init;
}

void _LoadPro(LPCTSTR section, LPCTSTR title, ULONG& ret, ULONG init, LPCTSTR inifile)
{
	TCHAR buffer[256];	// Unicode 2006.05
	memset(buffer, _T('\0'), sizeof(TCHAR));	// Unicode 2006.05
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0])
		ret = (ULONG)_ttol(buffer);	// Unicode 2006.05
	else
		ret = init;
}
