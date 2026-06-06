// made by lado

#include "StdAfx.h"
#include "PMFunc.h"
#include <io.h>

//#define	_UNICODE
#define INIFILE	_T("CpTmp4PM.info")

// get windows environment variable 'TMP'
// no trailing back-slash
CString GetWinTmpPath()
{
	CString strResult;
	TCHAR lpszSystemInfo[_MAX_PATH];
	DWORD dwResult = ::ExpandEnvironmentStrings(_T("%TMP%"), lpszSystemInfo, _MAX_PATH);
	if (dwResult) {
		strResult = lpszSystemInfo;
		if (strResult.Right(1) == _T("\\"))
			strResult = strResult.Left(strResult.GetLength()-1);
	}
	return strResult;
}

BOOL GetPredefPath(CString& strPath)
{
	CString strINIPath;
	strINIPath.Format(_T("%s\\%s"), GetWinTmpPath(), INIFILE);

	if (_taccess(strINIPath, 0) == -1) return FALSE;

	TCHAR buf[_MAX_PATH];
	::GetPrivateProfileString(_T("GENERAL"), _T("FileName"), _T("(none)"), buf, _MAX_PATH, strINIPath);

	if (::lstrcmp(buf, _T("(none)"))==0) return FALSE;
	else {
		strPath = buf;
		return TRUE;
	}
}


//-- by iknow... 2006.6.13 --// not use...
//BOOL GetPredefData(CMapStringToString& map)
//{
//	CString strINIPath;
//	strINIPath.Format(_T("%s\\%s"), GetWinTmpPath(), INIFILE);
//
//	if (_taccess(strINIPath, 0) == -1) return FALSE;
//
//	DWORD nSize = 0, ret = 0;
//	LPTSTR pBuf;// = new TCHAR[10];
//	while (1) {
//		nSize += 16;
//		pBuf = new TCHAR[nSize];
//		ret = ::GetPrivateProfileSection(_T("DWGProps"), pBuf, nSize, strINIPath);
//		if (ret == 0) break;
//		if (nSize == ret + 2) delete [] pBuf;
//		else break;
//	}
//
//	LPTSTR pTemp = pBuf;
//	//while (pTemp[0]) {
//	while (::lstrlen(pTemp) > 0) {
//		CString temp = pTemp;
//		int pos = temp.Find(_T("="));
//		if (pos != -1) {
//			CString key = temp.Left(pos);
//			CString value = temp.Mid(pos+1);
//			map.SetAt(key, value);
//		}
//
//		pTemp += ::lstrlen(pTemp) + sizeof(_T('\0'));
//	}
//	delete [] pBuf;
//
//	return TRUE;
//}

BOOL ClearPredefInfo()
{
	CString strINIPath;
	strINIPath.Format(_T("%s\\%s"), GetWinTmpPath(), INIFILE);

	if (_tremove(strINIPath) == -1) return FALSE;

	return TRUE;
}

#undef	INIFILE
//#undef	_UNICODE