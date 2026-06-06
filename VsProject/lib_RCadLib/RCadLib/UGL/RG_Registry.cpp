#include "stdafx.h"
//#include "RG_Registry.h"


//------------------------------------------------------------------------------
//   Registry의 값을 얻는다.
//        : rg_GetRegValue(HKEY_CLASSES_ROOT, "uniCAD.Document\\CLSID", "", sget);
//

BOOL rg_GetRegValue(HKEY hRoot, LPCTSTR sPost, LPCTSTR sName, CString& sValue)
{
	HKEY hKey;
	DWORD dwType;
	DWORD dwSize = 250;
	TCHAR  sbuf[250] = {0};

	//--- sPost의 Key를 찾는다.
	if (RegOpenKeyEx(hRoot, (LPTSTR)sPost, 0, KEY_QUERY_VALUE, &hKey)!= ERROR_SUCCESS)
		return false;
	//--- sName의 값을 얻는다.
	if (RegQueryValueEx (hKey, (LPTSTR)sName, NULL,	&dwType, (BYTE *)sbuf, &dwSize)!=ERROR_SUCCESS)
		return false;
	RegCloseKey(hKey);

	sValue = sbuf;
	return true;
}

//------------------------------------------------------------------------------
//   Registry의 값을 설정한다.
//        : rg_SetRegValue(HKEY_CLASSES_ROOT, "uniCAD.Document\\CLSID", "", "aaaaa");
//

BOOL rg_SetRegValue(HKEY hRoot, LPCTSTR sPost, LPCTSTR sName, LPCTSTR sValue)
{
	HKEY hKey;
	DWORD dw;
	DWORD dwSize = 250;

	//--- sPost의 Key를 찾는다.
	if (RegCreateKeyEx (hRoot, (LPTSTR)sPost, 0L, NULL,
						REG_OPTION_VOLATILE, KEY_ALL_ACCESS, NULL, &hKey, &dw)!= ERROR_SUCCESS)
		return false;
	//--- sName에 sValue를 셋팅한다.
	if (RegSetValueEx (hKey, sName, 0L, REG_SZ, (CONST BYTE*)sValue, _tcslen(sValue) + 1)!= ERROR_SUCCESS)
		return false;
	RegCloseKey(hKey);

	return true;
}

//-------------------------------------------------------------------------------
//  Registry의 값을 삭제한다.
//

BOOL rg_DeleteRegValue(HKEY hRoot, LPCTSTR sPost, LPCTSTR sName)
{
	HKEY hKey;

	//--- sPost의 Key를 찾는다.
	if (RegOpenKeyEx(hRoot, (LPTSTR)sPost, 0, KEY_QUERY_VALUE, &hKey)!= ERROR_SUCCESS)
		return false;

	RegDeleteValue(hKey, sName);
	RegCloseKey(hKey);

	return true;
}

//-------------------------------------------------------------------------------
//  Registry의 값을 삭제한다.
//

void rg_DeleteRegKey(HKEY hRoot, LPCTSTR sPost)
{
	RegDeleteKey(hRoot, sPost);
}


BOOL rg_CreateRegKey(HKEY hRoot, LPCTSTR sPost)
{
	HKEY hKey;
	if (RegCreateKeyEx(hRoot, sPost, 0, NULL, 
						REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &hKey, NULL) == ERROR_SUCCESS)
	{
		RegCloseKey(hKey);
		return true;
	}
	return false;
}

//--------------------------------------------------------------------------------
//  지정하는 Registry의 키의 순차적 리스트를 구한다.
//

BOOL rg_GetRegEnumKey(HKEY hRoot, LPCTSTR sPost, RgStringArray& slist)
{
	HKEY hKey;
	long lSuccess = RegOpenKeyEx(hRoot, sPost, 0, KEY_QUERY_VALUE, &hKey);
	if (lSuccess!=ERROR_SUCCESS)
		return false;

	DWORD iValue = 0;
	TCHAR KeyName[50] = {0};

	while(TRUE){
	    lSuccess = RegEnumKey (hKey, iValue++, KeyName, MAX_PATH);
		if (lSuccess != (DWORD)ERROR_SUCCESS)
			break;
		slist.Append(KeyName);
		}
	return true;
}



BOOL rg_GetRegEnumValue(HKEY hRoot, LPCTSTR sPost, RgStringArray& svalList, RgStringArray& sdataList)
{
	HKEY hKey;
	TCHAR szValue[50] = {0}, szData[256] = {0};

	if (RegOpenKeyEx(hRoot, sPost, 0, KEY_QUERY_VALUE, &hKey)!=ERROR_SUCCESS)
		return false;

	DWORD iValue = 0;
	DWORD dwType, cchValue, cbData;
	DWORD dwSize = MAX_PATH;

	for(int index=0; TRUE; index++){
	    cchValue = sizeof(szValue);
	    cbData = sizeof(szData);

	    if (RegEnumValue(hKey, iValue++, szValue, &cchValue, NULL,
							   &dwType, (LPBYTE)szData, &cbData)==ERROR_NO_MORE_ITEMS)
			break;
		if (szValue[0]=='\0')
			continue;
		svalList.Append(szValue);
		sdataList.Append(szData);
		}
	RegCloseKey(hKey);

	return true;
}




//--------------------------------------------------------------------------------
//  지정하는 Registry의 키의 순차적 리스트를 구한다.
//

BOOL rg_GetRegEnumValue(HKEY hRoot, LPCTSTR sPost, RgStringArray& slist)
{
	HKEY hKey;
	TCHAR szValue[10] = {0}, szData[256] = {0};

	if (RegOpenKeyEx(hRoot, sPost, 0, KEY_QUERY_VALUE, &hKey)!=ERROR_SUCCESS)
		return false;

	DWORD iValue = 0;
	DWORD dwType, cchValue, cbData;
	DWORD dwSize = MAX_PATH;

	for(int index=0; TRUE; index++){
	    cchValue = sizeof(szValue);
	    cbData = sizeof(szData);

	    if (RegEnumValue(hKey, iValue++, szValue, &cchValue, NULL,
							   &dwType, (LPBYTE)szData, &cbData)==ERROR_NO_MORE_ITEMS)
			break;
		if (szValue[0]==_T('\0'))
			continue;
		int ipos = _ttoi(szValue);
		while(true){
			if (slist.Length()>=ipos+1)
				break;
			slist.Append(_T(""));
			}
		slist[ipos]= szData;
		}
	RegCloseKey(hKey);

	return true;
}

//--- 순차적으로 셋팅하는 루틴

BOOL rg_SetRegEnum(HKEY hRoot, LPCTSTR sPost, RgStringArray svalList, RgStringArray sdataList)
{
	HKEY hKey;

	if (RegOpenKeyEx(hRoot, sPost, 0, KEY_QUERY_VALUE, &hKey)!=ERROR_SUCCESS)
		return false;

	{	//--- 기존에 이미 있으면 삭제한다.
	RgStringArray svlist, sdList;
	rg_GetRegEnumValue(hRoot, sPost, svlist, sdList);
	for (int in=0; in<svlist.Length(); in++)
		RegDeleteValue(hKey, svlist[in]);
	}

	CString sName;
	for(int in=0; in<svalList.Length(); in++){
		sName = svalList[in];
		RegSetValueEx (hKey, sName, 0L, REG_SZ, (CONST BYTE*)(LPCTSTR)sdataList[in], _tcslen((LPCTSTR)sdataList[in]) + 1);
		}
	RegCloseKey(hKey);

	return true;
}



//--------------------------------------------------------------------------------
//  지정하는 Registry의 키의 순차적 리스트를 셋팅한다.
//

BOOL rg_SetRegEnum(HKEY hRoot, LPCTSTR sPost, RgStringArray slist)
{
	HKEY hKey;

	if (RegOpenKeyEx(hRoot, sPost, 0, KEY_QUERY_VALUE, &hKey)!=ERROR_SUCCESS)
		return false;

	CString sName;
	for(int in=0; in<slist.Length(); in++){
		sName.Format(_T("%d"), in);
		RegDeleteValue(hKey, sName);
		RegSetValueEx (hKey, sName, 0L, REG_SZ, (CONST BYTE*)(LPCTSTR)slist[in], _tcslen((LPCTSTR)slist[in]) + 1);
		}
	RegCloseKey(hKey);

	return true;
}


//--------------------------------------------------------------------------------
//  지정하는 확장자에 아이콘을 설정한다.
//

void rg_SetIconReg(LPCTSTR sExt, LPCTSTR sDefaultIcon, LPCTSTR ExtName, LPCTSTR Description)
{
	HKEY hRoot = HKEY_CLASSES_ROOT;
	CString sval, spost;

	if (!rg_GetRegValue(hRoot, sExt, _T(""), sval))
		rg_CreateRegKey(hRoot, sExt);					// ".dwg"
	if (sval!=ExtName)
		rg_SetRegValue(hRoot, sExt, _T(""), ExtName);		// "AutoCADFile"

	if (!rg_GetRegValue(hRoot, ExtName, _T(""), sval))
		rg_CreateRegKey(hRoot, ExtName);
	if (sval!=Description)
		rg_SetRegValue(hRoot, ExtName, _T(""), Description);

	spost.Format(_T("%s\\%s"), ExtName, _T("DefaultIcon"));
	if (!rg_GetRegValue(hRoot, spost, _T(""), sval))
		rg_CreateRegKey(hRoot, spost);
	if (sval!=sDefaultIcon)
		rg_SetRegValue(hRoot, spost, _T(""), sDefaultIcon);
}

//--- 확장자에 연결된 실행화일을 얻는다.

BOOL rg_GetCommandReg(LPCTSTR sExt, CString& sExcutable)
{
	HKEY hRoot = HKEY_CLASSES_ROOT;
	CString sval, spost;
	if (!rg_GetRegValue(hRoot, sExt, _T(""), sval))  // ".dwg"
		return false;

	spost.Format(_T("%s\\shell\\open\\command"), sval);
	if (!rg_GetRegValue(hRoot, spost, _T(""), sval))
		return false;

	// "C:\Program Files\AutoCAD R14\acad.exe" "%1"
	if (sval.GetLength() && sval.Left(1)==_T("\""))
		sval = sval.Mid(1);
	int pos = sval.Find(_T('"'));
	if (pos==-1)
		return false;
	sval = sval.Mid(0,pos);
	sExcutable = sval;
	return true;
}


