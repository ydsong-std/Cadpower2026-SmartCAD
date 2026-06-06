// made by lado

#include "StdAfx.h"
#include "CpRegVar.h"


#define STRING_CPCOVAR_TAG	_T("CpVariable")




CString GetVariableRegKey(CString strSubPath)
{
	CString strKey = acpxProductKey() + _T("\\") + STRING_CPCOVAR_TAG;
	if ( !strSubPath.IsEmpty() )
		strKey += strSubPath;
	return strKey;
}

BOOL GetVariable(CString strName, CString strSubPath, DWORD& value)
{
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(GetVariableRegKey(strSubPath), HKEY_CURRENT_USER, TRUE);
	if (!HKEY(rKey))	return FALSE;
	value = rKey.GetDword(strName);	
	if (~0==value)
	{
		return FALSE;
	}
	return TRUE;
}

BOOL SetVariable(CString strName, CString strSubPath, DWORD value)
{
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(GetVariableRegKey(strSubPath), HKEY_CURRENT_USER, FALSE);
	if (!HKEY(rKey))	return FALSE;
	return rKey.SetValue(strName, value);	
}

BOOL GetVariable(CString strName, CString strSubPath, CString& value)
{
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(GetVariableRegKey(strSubPath), HKEY_CURRENT_USER, TRUE);
	if (!HKEY(rKey))	return FALSE;
	value = rKey.GetString(strName);
	if (value.IsEmpty())
		return FALSE;
	return TRUE;
}

BOOL SetVariable(CString strName, CString strSubPath, CString value)
{
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(GetVariableRegKey(strSubPath), HKEY_CURRENT_USER, FALSE);
	if (!HKEY(rKey))	return FALSE;
	return rKey.SetValue(strName, value);	
}

BOOL GetVariable(CString strName, CString strSubPath, double& value)
{
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(GetVariableRegKey(strSubPath), HKEY_CURRENT_USER, TRUE);
	if (!HKEY(rKey))	return FALSE;

	CString strBuf = rKey.GetString(strName);
	if (strBuf.IsEmpty())
		return FALSE;

	LPTSTR lpszTmp = strBuf.GetBuffer(0);
	if ( lpszTmp[0]!=_T('#') )	return FALSE;
	value = _tstof( &lpszTmp[1] );
	strBuf.ReleaseBuffer();
	return TRUE;
}

BOOL SetVariable(CString strName, CString strSubPath, double value)
{
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey(GetVariableRegKey(strSubPath), HKEY_CURRENT_USER, FALSE);
	if (!HKEY(rKey))	return FALSE;

	CString strBuf;
	strBuf.Format(_T("#%.16g"), value);
	return rKey.SetValue(strName, strBuf);	
}

