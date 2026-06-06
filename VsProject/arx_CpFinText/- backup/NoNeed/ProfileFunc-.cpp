#include "stdafx.h"
#include "math.h"
#include "string.h"
#include "profilefunc.h"
/*
CString _GetWinFolder()
{
	CString ret;
	ret.Empty();
	char winfolder[_MAX_PATH];
	if (::GetWindowsDirectory(winfolder, _MAX_PATH))
		ret.Format("%s", winfolder);
	if (ret.Right(1) != "\\") ret += "\\";
	return ret;
}

CString _GetINIDlgFile()
{
	CString inifile;
	
	inifile = _GetWinFolder();
	inifile += "CP90DLG.CFG";
	return inifile;
}

CString _GetDlgInfoFile()
{
	return "CPCFG.INI";
}

CString _GetINIColumnFile()
{
	CString inifile;
	inifile = _GetWinFolder();
	inifile += "CP90COL.CFG";
	return inifile;
}

CString _GetCadpowerFolder()
{
	CString inifile;
	inifile = _GetWinFolder();
	inifile += "CadPower.ini";
	CString path;
	_LoadPro("INSTALL", "PATH", path, "", inifile);
	if (path.Right(1) != "\\") path += "\\";
	return path;
}
*/
/////Save////////////////////////////////////////////////////////////////
void _SavePro(char section[], char title[], int data, CString inifile)
{
	char buffer[256];
	sprintf(buffer, "%d", data);
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(char section[], char title[], double data, CString inifile)
{
	char buffer[256];
	sprintf(buffer, "%lf", data);
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(char section[], char title[], float data, CString inifile)
{
	char buffer[256];
	sprintf(buffer, "%lf", data);
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(char section[], char title[], char *buffer, CString inifile)
{
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(char section[], char title[], CString buffer, CString inifile)
{
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(char section[], char title[], bool data, CString inifile)
{
	char buffer[256];
	sprintf(buffer, "%s", data ? "true" : "false");
	::WritePrivateProfileString(section, title, buffer, inifile);
}

void _SavePro(char section[], char title[], ULONG data, CString inifile)
{
	char buffer[256];
	sprintf(buffer, "%ld", data);
	::WritePrivateProfileString(section, title, buffer, inifile);
}

/////////////Load////////////////////////////////////////////////////
void _LoadPro(char section[], char title[], int& data, int init, CString inifile)
{
	char buffer[256];
	memset(buffer, '\0', sizeof(char));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0]) data = atoi(buffer);
	else data = init;
}

void _LoadPro(char section[], char title[], double& data, double init, CString inifile)
{
	char buffer[256];
	memset(buffer, '\0', sizeof(char));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0]) data = atof(buffer);
	else data = init;
}

void _LoadPro(char section[], char title[], float& data, float init, CString inifile)
{
	char buffer[256];
	memset(buffer, '\0', sizeof(char));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0]) data = (float)atof(buffer);
	else data = init;
}

void _LoadPro(char section[], char title[], char ret[], char init[], CString inifile)
{
	char buffer[256];
	memset(buffer, '\0', sizeof(char));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0]) strcpy(ret, buffer);
	else strcpy(ret, init);
}

void _LoadPro(char section[], char title[], CString& ret, CString init, CString inifile)
{
	char buffer[256];
	memset(buffer, '\0', sizeof(char));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0]) ret.Format("%s", buffer);
	else ret = init;
}

void _LoadPro(char section[], char title[], bool& ret, bool init, CString inifile)
{
	char buffer[256];
	memset(buffer, '\0', sizeof(char));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0]) {
		if (!_stricmp(buffer, "true")) ret = true;
		else ret = false;
	} else ret = init;
}

void _LoadPro(char section[], char title[], ULONG& ret, ULONG init, CString inifile)
{
	char buffer[256];
	memset(buffer, '\0', sizeof(char));
	::GetPrivateProfileString(section, title, NULL, buffer, 255, inifile);
	if (buffer[0]) ret = (ULONG)atol(buffer);
	else ret = init;
}