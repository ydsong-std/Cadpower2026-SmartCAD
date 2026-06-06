#include "stdafx.h"
#include "profileFunc.h"


/////Save////////////////////////////////////////////////////////////////
void _SavePro(LPCTSTR section, LPCTSTR title, int data, LPCTSTR inifile)
{
	TCHAR buffer[256];
	_stprintf(buffer, _T("%d"), data);
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(LPCTSTR section, LPCTSTR title, double data, LPCTSTR inifile)
{
	TCHAR buffer[256];
	_stprintf(buffer, _T("%lf"), data);
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(LPCTSTR section, LPCTSTR title, float data, LPCTSTR inifile)
{
	TCHAR buffer[256];
	_stprintf(buffer, _T("%lf"), data);
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(LPCTSTR section, LPCTSTR title, LPCTSTR buffer, LPCTSTR inifile)
{
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(LPCTSTR section, LPCTSTR title, bool data, LPCTSTR inifile)
{
	TCHAR buffer[256];
	_stprintf(buffer, _T("%s"), data ? _T("true") : _T("false"));
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(LPCTSTR section, LPCTSTR title, ULONG data, LPCTSTR inifile)
{
	TCHAR buffer[256];
	_stprintf(buffer, _T("%ld"), data);
	::WritePrivateProfileString(section, title, buffer, inifile);
}

/////////////Load////////////////////////////////////////////////////
void _LoadPro(LPCTSTR section, LPCTSTR title, int& data, int init, LPCTSTR inifile)
{
	TCHAR buffer[256];
	memset(buffer, _T('\0'), sizeof(TCHAR));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0])
		data = _ttoi(buffer);
	else
		data = init;
}

void _LoadPro(LPCTSTR section, LPCTSTR title, double& data, double init, LPCTSTR inifile)
{
	TCHAR buffer[256];
	memset(buffer, _T('\0'), sizeof(TCHAR));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0])
		data = atof(buffer);
	else
		data = init;
}

void _LoadPro(LPCTSTR section, LPCTSTR title, float& data, float init, LPCTSTR inifile)
{
	TCHAR buffer[256];
	memset(buffer, _T('\0'), sizeof(TCHAR));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0])
		data = (float)atof(buffer);	
	else
		data = init;
}

void _LoadPro(LPCTSTR section, LPCTSTR title, LPTSTR ret, LPCTSTR init, LPCTSTR inifile)
{
	TCHAR buffer[256];
	memset(buffer, _T('\0'), sizeof(TCHAR));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0])
		_tcscpy(ret, buffer);
	else
		_tcscpy(ret, init);
//		ret = init;
}

void _LoadPro(LPCTSTR section, LPCTSTR title, bool& ret, bool init, LPCTSTR inifile)
{
	TCHAR buffer[256];
	memset(buffer, _T('\0'), sizeof(TCHAR));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0]) {
		if (!_tcsicmp(buffer, _T("true")))
			ret = true;
		else
			ret = false;
	}
	else
		ret = init;
}

void _LoadPro(LPCTSTR section, LPCTSTR title, ULONG& ret, ULONG init, LPCTSTR inifile)
{
	TCHAR buffer[256];
	memset(buffer, _T('\0'), sizeof(TCHAR));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0])
		ret = (ULONG)_ttol(buffer);
	else
		ret = init;
}
