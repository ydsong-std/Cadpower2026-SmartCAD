
#include "stdafx.h"

//*****************************************************************************

static BOOL GetAcadLocationFolder (TCHAR* Folder);	
static BOOL GetAcadCurVerKeyName (TCHAR* KeyName);	
static BOOL IsExistFile (const TCHAR* FileName);	

//*****************************************************************************
BOOL GetSystemPlotters (int& PlotterId, CString& PlotterName)
{
	TCHAR path[_MAX_PATH], section[80], value[80];	

	if (!GetAcadLocationFolder(path)) return FALSE;
	_tcscat(path, _T("\\"));	
	_tcscat(path, _T("acad14.cfg"));	
	if (!IsExistFile(path)) return FALSE;

	int id = GetPrivateProfileInt(_T("SmartCAD"), _T("PlottersConfigured"), 0, path);	
	if (id == 0) return FALSE;

	PlotterId = id;
	_stprintf(section, _T("PlotDriver#%d"), id);	
	GetPrivateProfileString(section, _T("PlotterId"), _T("ERROR"), value, sizeof(value), path);	
	if (_tcscmp(value, _T("ERROR")) != 0) PlotterName = value;	
	else PlotterName = _T("");	

	return TRUE;

}
//*****************************************************************************
BOOL GetPlotterPens (const int ColorNo, int& PenNo, double& PenWidth)
{
	TCHAR path[_MAX_PATH], section[80], key[40], value[40];	

	if (!GetAcadLocationFolder(path)) return FALSE;

	_tcscat(path, _T("\\"));	
	_tcscat(path, _T("acad14.cfg"));	
	if (!IsExistFile(path)) return FALSE;

	CString PlotterName;
	int PlotterId;
	if (!GetSystemPlotters(PlotterId, PlotterName)) return FALSE;

	_stprintf(section, _T("Plotter#%d/Device/PenTable"), PlotterId);	
	_stprintf(key, _T("Color%d"), ColorNo);	
	PenNo = GetPrivateProfileInt(section, key, 0, path);

	_stprintf(section, _T("Plotter#%d/Device/WidthTable"), PlotterId);	
	_stprintf(key, _T("Color%d"), ColorNo);	
	GetPrivateProfileString(section, key, _T("ERROR"), value, sizeof(value), path);	
	if (_tcscmp(value, _T("ERROR")) != 0) {	
		PenWidth = (double)_tstof(value) * 25.4;
	}
	else PenWidth = 0.0;

	return TRUE;

}

//*********************************************************************
static BOOL GetAcadLocationFolder (TCHAR* Folder)
{
	HKEY hKey;
	TCHAR KeyName[250], sName[250], sValue[250];
	DWORD i, MaxNo, ValueLen, NameLen;
	int check;

	if (!GetAcadCurVerKeyName(KeyName)) return FALSE;

	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, KeyName, 0, 
		KEY_READ, &hKey) != ERROR_SUCCESS) {
		return FALSE;
	}
	RegQueryInfoKey(hKey, NULL, 0, 0, NULL, NULL, NULL,
		&MaxNo, NULL, NULL, NULL, NULL);
	check = FALSE;
	i = 0;

	while (MaxNo > i) {
//-- by iknow... 2006.5.15 --//	unicode 예외...
		NameLen = sizeof(NameLen);
		ValueLen = sizeof(ValueLen);
		RegEnumValue(hKey, i, sName, &NameLen, NULL, NULL, (LPBYTE)sValue, &ValueLen);
		if (_tcscmp(sName, _T("AcadLocation")) == 0) {	
			_tcscpy(Folder, sValue); //C:\Programe Files\AutoCad R14	
			check = TRUE;
			break;
		}
		//NameLen = ValueLen = 250;
		//RegEnumValue(hKey, i, sName, &NameLen, NULL, NULL, (unsigned char *)sValue, &ValueLen);
		//if (_tcscmp(sName, _T("AcadLocation")) == 0) {	
		//	_tcscpy(Folder, sValue); //C:\Programe Files\AutoCad R14	
		//	check = TRUE;
		//	break;
		//}
//
		i++;
	}
	RegCloseKey(hKey);

	return(check);

}
//*********************************************************************
static BOOL GetAcadCurVerKeyName (TCHAR* KeyName)	
{
	HKEY hKey;
	TCHAR sName[250], sValue[250];	
	TCHAR CurVer[250];	
	DWORD i, MaxNo, ValueLen, NameLen;

	_tcscpy(KeyName,	_T("Software\\Autodesk\\AutoCAD"));	
	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, KeyName, 0, 
		KEY_READ, &hKey) != ERROR_SUCCESS) {
		return FALSE;
	}
	RegQueryInfoKey(hKey, NULL, 0, 0, NULL, NULL, NULL,
		&MaxNo, NULL, NULL, NULL, NULL);
//-- by iknow... 2006.5.23 --//
	memset(CurVer, 0, sizeof(CurVer));
	//strset(CurVer, _T('\0'));
//
	i = 0;
	while (MaxNo > i) {
//-- by iknow... 2006.5.15 --//	unicode 예외..
		NameLen = sizeof(NameLen);
		ValueLen = sizeof(ValueLen);
		RegEnumValue(hKey, i, sName, &NameLen, NULL, NULL, (LPBYTE)sValue, &ValueLen);
		if (_tcsicmp(sName, _T("CurVer")) == 0) {	
			_tcscpy(CurVer, sValue); //R14.0	
			break;
		}
		//NameLen = ValueLen = 250;
		//RegEnumValue(hKey, i, sName, &NameLen, NULL, NULL, (unsigned char *)sValue, &ValueLen);
		//if (_tcsicmp(sName, _T("CurVer")) == 0) {	
		//	_tcscpy(CurVer, sValue); //R14.0	
		//	break;
		//}
//
		i++;
	}
	RegCloseKey(hKey);

	_tcscat(KeyName, _T("\\"));	
	_tcscat(KeyName, CurVer);	

	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, KeyName, 0, 
		KEY_READ, &hKey) != ERROR_SUCCESS) {
		return FALSE;
	}
	RegQueryInfoKey(hKey, NULL, 0, 0, NULL, NULL, NULL,
		&MaxNo, NULL, NULL, NULL, NULL);
//-- by iknow... 2006.5.23 --//
	memset(CurVer, 0, sizeof(CurVer));
	//strset(CurVer, _T('\0'));
//
	i = 0;
	while (MaxNo > i) {
//-- by iknow... 2006.5.15 --//
		NameLen = sizeof(NameLen);
		ValueLen = sizeof(ValueLen);
		RegEnumValue(hKey, i, sName, &NameLen, NULL, NULL, (LPBYTE)sValue, &ValueLen);
		if (_tcsicmp(sName, _T("CurVer")) == 0) {	
			_tcscpy(CurVer, sValue); //ACAD-2450722:41433640	
			break;
		}
		//NameLen = ValueLen = 250;
		//RegEnumValue(hKey, i, sName, &NameLen, NULL, NULL, (unsigned char *)sValue, &ValueLen);
		//if (_tcsicmp(sName, _T("CurVer")) == 0) {	
		//	_tcscpy(CurVer, sValue); //ACAD-2450722:41433640	
		//	break;
		//}
//
		i++;
	}
	RegCloseKey(hKey);

	_tcscat(KeyName, _T("\\"));	
	_tcscat(KeyName, CurVer);	

	return TRUE;

}
//*************************************************************************
static BOOL IsExistFile (const TCHAR* FileName)	
{
	WIN32_FIND_DATA ff;
	HANDLE hfile;
	hfile = FindFirstFile(FileName, &ff);
	if (hfile == INVALID_HANDLE_VALUE) {
		FindClose(hfile);
		return FALSE;
	}
	FindClose(hfile);
	return TRUE;

}
//*****************************************************************************
