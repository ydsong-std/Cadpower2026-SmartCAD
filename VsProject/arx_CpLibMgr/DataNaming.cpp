/////////////////////////////////////////////////////////////////////////////
//
//	DataNaming.cpp - implementation of the 'CDataNaming' class.
//		- made by lado - 2003/05/14
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "DataNaming.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CDataNaming::CDataNaming(LPCTSTR lpszINIFile)
{
	if (lpszINIFile) SetINIFile(lpszINIFile);
	else m_szINIFile[0] = _T('\0');
}

CDataNaming::~CDataNaming()
{

}

BOOL CDataNaming::ResetData()
{
	m_mapView.RemoveAll();
	m_mapDetail.RemoveAll();
	m_mapClass1.RemoveAll();
	m_mapClass2.RemoveAll();

	return TRUE;
}

BOOL CDataNaming::ReadData()
{
	if (!m_szINIFile[0]) return FALSE;

	ResetData();

	if (!ReadCategory(_T("View"), m_mapView)) return FALSE;
	if (!ReadCategory(_T("Detail"), m_mapDetail)) return FALSE;
	if (!ReadCategory(_T("Class1"), m_mapClass1)) return FALSE;
	if (!ReadCategory(_T("Class2"), m_mapClass2)) return FALSE;

	return TRUE;
}

BOOL CDataNaming::ExtractKeyAndValue(LPCTSTR lpszSource, CString& key, CString& value)
{
	if (!lpszSource) return FALSE;

	LPTSTR lpszTemp = _tcsdup(lpszSource);
	LPTSTR pos = _tcstok(lpszTemp, _T("="));
	if (!pos) { free(lpszTemp); return FALSE; }

	key = pos;
	pos = _tcstok(NULL, _T("="));
	if (!pos) { free(lpszTemp); return FALSE; }
	value = pos;

	free(lpszTemp);

	return TRUE;
}


//-- by iknow... 2006.6.15 --// unicode 지원
BOOL CDataNaming::ReadCategory(LPCTSTR lpszSection, CMapStringToString& map)
{
	//-- by iknow... 2006.6.15 --//
	DWORD nSize = SHRT_MAX;	// SHRT_MAX	32767... win98 최대치..
	LPTSTR pBuf = new TCHAR[nSize];
	DWORD ret = ::GetPrivateProfileSection(lpszSection, pBuf, nSize, m_szINIFile);
	//DWORD nSize = 0, ret = 0;
	//LPTSTR pBuf = NULL;// = new TCHAR[10];
	//while (1) {
	//	nSize += 16;
	//	pBuf = new TCHAR[nSize];
	//	ret = ::GetPrivateProfileSection(lpszSection, pBuf, nSize, m_szINIFile);
	//	if (ret == 0) break;
	//	if (nSize == ret + 2) delete [] pBuf;
	//	else break;
	//}
	if (ret == 0) 
	{ 
		if (pBuf) 
			delete [] pBuf; 
		return FALSE; 
	}

	LPTSTR pTemp = pBuf;
	while (pTemp[0]) 
	{
		CString key, value;
		if (ExtractKeyAndValue(pTemp, key, value))
			map.SetAt(key, value);
		pTemp += _tcslen(pTemp) + 1; //-- by iknow... 2006.6.13 --// 글자수 기준이라... sizeof(char)
	}

	if (pBuf) delete [] pBuf;

	if (map.IsEmpty()) return FALSE;
	return TRUE;
}

// from CString::Replace()...
static int ReplaceStr(LPTSTR lpszSource, LPCTSTR lpszOld, LPCTSTR lpszNew)
{
	int nSourceLen = lstrlen(lpszOld);
	if (nSourceLen == 0)
		return 0;
	int nReplacementLen = lstrlen(lpszNew);

	// loop once to figure out the size of the result string
	int nCount = 0;
	LPTSTR lpszStart = lpszSource;
	LPTSTR lpszEnd = lpszSource + lstrlen(lpszSource);
	LPTSTR lpszTarget;
	while (lpszStart < lpszEnd)
	{
		while ((lpszTarget = _tcsstr(lpszStart, lpszOld)) != NULL)
		{
			nCount++;
			lpszStart = lpszTarget + nSourceLen;
		}
		lpszStart += lstrlen(lpszStart) + 1;
	}

	// if any changes were made, make them
	if (nCount > 0)
	{
	//	CopyBeforeWrite();

		// if the buffer is too small, just
		//   allocate a new buffer (slow but sure)
		int nOldLength = lstrlen(lpszSource);
		int nNewLength =  nOldLength + (nReplacementLen-nSourceLen)*nCount;
	//	if (GetData()->nAllocLength < nNewLength || GetData()->nRefs > 1)
	//	{
	//		CStringData* pOldData = GetData();
	//		LPTSTR pstr = m_pchData;
	//		AllocBuffer(nNewLength);
	//		memcpy(m_pchData, pstr, pOldData->nDataLength*sizeof(TCHAR));
	//		CString::Release(pOldData);
	//	}
		// else, we just do it in-place
		lpszStart = lpszSource;
		lpszEnd = lpszSource + lstrlen(lpszSource);

		// loop again to actually do the work
		while (lpszStart < lpszEnd)
		{
			while ( (lpszTarget = _tcsstr(lpszStart, lpszOld)) != NULL)
			{
				int nBalance = nOldLength - (lpszTarget - lpszSource + nSourceLen);
				memmove(lpszTarget + nReplacementLen, lpszTarget + nSourceLen,
					nBalance * sizeof(TCHAR));
				memcpy(lpszTarget, lpszNew, nReplacementLen*sizeof(TCHAR));
				lpszStart = lpszTarget + nReplacementLen;
				lpszStart[nBalance] = _T('\0');
				nOldLength += (nReplacementLen - nSourceLen);
			}
			lpszStart += lstrlen(lpszStart) + 1;
		}
	//	ASSERT(m_pchData[nNewLength] == '\0');
	//	GetData()->nDataLength = nNewLength;
	}

	return nCount;
}

int CDataNaming::Translate2ScanCode(LPTSTR lpszCode, TCHAR key[][16])
{
	if (lpszCode==NULL || ::lstrlen(lpszCode) < 1) return 0;

//	TCHAR key[5][16] = { _T(""), _T(""), _T(""), _T(""), _T("") };
	LPTSTR temp = lpszCode;
	LPTSTR pos1, pos2;
	int nCount=0;
	do {
		pos1 = _tcschr(temp, _T('('));
		pos2 = _tcschr(temp, _T(')'));
		if (pos1 && pos2)
			::lstrcpyn(key[nCount++], pos1, pos2-pos1+2);
		temp = pos2 + 1;
	} while (pos1 || pos2);

	for (int i=0; i<nCount; i++) {
	//	if (::lstrcmpi(key[i], _T("(View)"))==0 ||
	//		::lstrcmpi(key[i], _T("(Detail)"))==0)
	//		ReplaceStr(buf, key[i], _T("%1s"));
	//	else ReplaceStr(buf, key[i], _T("%2s"));
		TCHAR szKey[16];
		::lstrcpy(szKey, &(key[i][1]));
		szKey[::lstrlen(szKey)-1] = _T('\0');
		TCHAR scan[8];
		::GetPrivateProfileString(_T("Scan"), szKey, _T("%1s"), scan, 8, m_szINIFile);
		ReplaceStr(lpszCode, key[i], scan);
	}

	return nCount;
}

BOOL CDataNaming::GetFromFileName(LPCTSTR lpszFileName,
									CString& view,
									CString& detail,
									CString& class1,
									CString& class2,
									CString& _tmain)	
{
	if (lpszFileName==NULL || ::lstrlen(lpszFileName) < 1) return FALSE;

	TCHAR buf[64] = {0};
	::GetPrivateProfileString(_T("FileName"), _T("name"), _T(""), buf, 64, m_szINIFile);
	if (::lstrlen(buf) < 1) return FALSE;

	TCHAR key[5][16] = { _T(""), _T(""), _T(""), _T(""), _T("") };
	int nCount = Translate2ScanCode(buf, key);

	TCHAR data[5][16] = { _T(""), _T(""), _T(""), _T(""), _T("") };
	switch (nCount) {
	case 1:
		_stscanf(lpszFileName, buf, data[0]);
		break;
	case 2:
		_stscanf(lpszFileName, buf, data[0], data[1]);
		break;
	case 3:
		_stscanf(lpszFileName, buf, data[0], data[1], data[2]);
		break;
	case 4:
		_stscanf(lpszFileName, buf, data[0], data[1], data[2], data[3]);
		break;
	case 5:
		_stscanf(lpszFileName, buf, data[0], data[1], data[2], data[3], data[4]);
		break;
	default:
		return FALSE;
	}

	for (int i=0; i<nCount; i++) {
		if (::lstrcmpi(key[i], _T("(View)"))==0) view = data[i];
		else if (::lstrcmpi(key[i], _T("(Detail)"))==0) detail = data[i];
		else if (::lstrcmpi(key[i], _T("(Class1)"))==0) class1 = data[i];
		else if (::lstrcmpi(key[i], _T("(Class2)"))==0) class2 = data[i];
		else if (::lstrcmpi(key[i], _T("(main)"))==0) _tmain = data[i];	
	}

	return TRUE;
}

//-- by iknow... 2006.6.15 --// unicode 지원...
CString CDataNaming::TranslateCode(LPCTSTR lpszCode)
{
	if (lpszCode==NULL || ::lstrlen(lpszCode) < 1) return CString(_T(""));

	CString strRet;

	TCHAR ScanCode[64] = {0};
	{
		int nCount = ::GetPrivateProfileInt(_T("Folder"), _T("count"), 0, m_szINIFile);
		if (nCount < 1) return CString(_T(""));

		TCHAR path[32];
		TCHAR temp[8];
		for (int i=0; i<nCount; i++) {
			_stprintf(temp, _T("name%d"), i+1);	
			::GetPrivateProfileString(_T("Folder"), temp, _T(""), path, 64, m_szINIFile);
			if (::lstrlen(path) < 1) continue;

			::lstrcat(ScanCode, path);
			::lstrcat(ScanCode, _T("\\"));
		}
		ScanCode[::lstrlen(ScanCode)-1] = _T('\0');
	}

	TCHAR key[4][16] = { _T(""), _T(""), _T(""), _T("") };
	int nCount = Translate2ScanCode(ScanCode, key);

	TCHAR data[4][16] = { _T(""), _T(""), _T(""), _T("") };
	switch (nCount) {
	case 1:
		_stscanf(lpszCode, ScanCode, data[0]);
		break;
	case 2:
		_stscanf(lpszCode, ScanCode, data[0], data[1]);
		break;
	case 3:
		_stscanf(lpszCode, ScanCode, data[0], data[1], data[2]);
		break;
	case 4:
		_stscanf(lpszCode, ScanCode, data[0], data[1], data[2], data[3]);
		break;
	default:
		return strRet;
	}

	TCHAR buf[64];
	::lstrcpy(buf, lpszCode);
	for (int i=0; i<nCount; i++) {
		TCHAR class1[16];
		CString value;
		if (::lstrcmpi(key[i], _T("(View)"))==0) {
			m_mapView.Lookup(data[i], value);
			ReplaceStr(buf, data[i], value);
		}
		else if (::lstrcmpi(key[i], _T("(Detail)"))==0) {
			m_mapDetail.Lookup(data[i], value);
			ReplaceStr(buf, data[i], value);
		}
		else if (::lstrcmpi(key[i], _T("(Class1)"))==0) {
			m_mapClass1.Lookup(data[i], value);
			ReplaceStr(buf, data[i], value);
			::lstrcpy(class1, data[i]);
		}
		else if (::lstrcmpi(key[i], _T("(Class2)"))==0) {
			TCHAR tempKey[16];
			_stprintf(tempKey, _T("%s/%s"), class1, data[i]);	
			m_mapClass2.Lookup(tempKey, value);
			ReplaceStr(buf, data[i], value);
		}
	}

	strRet = buf;

	return strRet;
}

// have trailing backslash...
CString CDataNaming::GenSubPath(LPCTSTR lpszDefaultPath,
								LPCTSTR view,
								LPCTSTR detail,
								LPCTSTR class1,
								LPCTSTR class2)
{
	CString strRet;

	if (lpszDefaultPath && ::lstrlen(lpszDefaultPath) > 0) {
		strRet = lpszDefaultPath;
		if (strRet.Right(1) != _T("\\")) strRet += _T("\\");	
	}

	int nCount = ::GetPrivateProfileInt(_T("Folder"), _T("count"), 0, m_szINIFile);
	if (nCount < 1) return CString(_T(""));

	TCHAR path[32];
	TCHAR key[8];
	for (int i=0; i<nCount; i++) {
		_stprintf(key, _T("name%d"), i+1);	
		::GetPrivateProfileString(_T("Folder"), key, _T(""), path, 64, m_szINIFile);
		if (::lstrlen(path) < 1) continue;

		if (_tcsstr(path, _T("(View)"))) {
			CString value;
			m_mapView.Lookup(view, value);
			ReplaceStr(path, _T("(View)"), value);
		}
		if (_tcsstr(path, _T("(Detail)"))) {
			CString value;
			m_mapDetail.Lookup(detail, value);
			ReplaceStr(path, _T("(Detail)"), value);
		}
		if (_tcsstr(path, _T("(Class1)"))) {
			CString value;
			m_mapClass1.Lookup(class1, value);
			ReplaceStr(path, _T("(Class1)"), value);
		}
		if (_tcsstr(path, _T("(Class2)"))) {
			CString value;
			CString temp;
			temp.Format(_T("%s/%s"), class1, class2);
			m_mapClass2.Lookup(temp, value);
			ReplaceStr(path, _T("(Class2)"), value);
		}

		strRet += path;
		strRet += _T("\\");
	}

	return strRet;
}

CString CDataNaming::GenFileName(LPCTSTR lpszDefaultPath,
								LPCTSTR view,
								LPCTSTR detail,
								LPCTSTR class1,
								LPCTSTR class2,
								LPCTSTR _tmain)	
{
	CString strRet;
	strRet = GenSubPath(lpszDefaultPath, view, detail, class1, class2);

	// filename...
	TCHAR buf[64] = {0};
	::GetPrivateProfileString(_T("FileName"), _T("name"), _T(""), buf, 64, m_szINIFile);
	if (::lstrlen(buf) < 1) return CString(_T(""));

	LPTSTR lpszFile = _tcsdup(buf);

	ReplaceStr(lpszFile, _T("(View)"), view);
	ReplaceStr(lpszFile, _T("(Detail)"), detail);
	ReplaceStr(lpszFile, _T("(Class1)"), class1);
	ReplaceStr(lpszFile, _T("(Class2)"), class2);
	ReplaceStr(lpszFile, _T("(main)"), _tmain);	

	strRet += lpszFile;
	free(lpszFile);
	strRet += _T(".dwg");

	return strRet;
}

CString CDataNaming::GetSearchName(LPCTSTR view,
									LPCTSTR detail,
									LPCTSTR class1,
									LPCTSTR class2,
									LPCTSTR _tmain)	
{
	CString strRet;

	TCHAR buf[64] = {0};
	::GetPrivateProfileString(_T("FileName"), _T("name"), _T(""), buf, 64, m_szINIFile);
	if (::lstrlen(buf) < 1) return CString(_T(""));

	LPTSTR lpszFile = _tcsdup(buf);

	if (view) ReplaceStr(lpszFile, _T("(View)"), view);
	else ReplaceStr(lpszFile, _T("(View)"), _T("*"));

	if (detail) ReplaceStr(lpszFile, _T("(Detail)"), detail);
	else ReplaceStr(lpszFile, _T("(Detail)"), _T("*"));

	if (class1) ReplaceStr(lpszFile, _T("(Class1)"), class1);
	else ReplaceStr(lpszFile, _T("(Class1)"), _T("*"));

	if (class2) ReplaceStr(lpszFile, _T("(Class2)"), class2);
	else ReplaceStr(lpszFile, _T("(Class2)"), _T("*"));

	if (_tmain) ReplaceStr(lpszFile, _T("(main)"), _tmain);	
	else ReplaceStr(lpszFile, _T("(main)"), _T("*"));

	strRet += lpszFile;
	free(lpszFile);

	return strRet;
}

// 0 : none (not opening)
// 1 : door
// 2 : window
// 3 : elevator
int CDataNaming::CheckOpening(LPCTSTR lpszFileName)
{
	CString view, detail, class1, class2, _tmain;	
	if (!GetFromFileName(lpszFileName, view, detail, class1, class2, _tmain))	
		return 0;

	int nCount = ::GetPrivateProfileInt(_T("Opening"), _T("count"), 0, m_szINIFile);
	if (nCount < 1) return 0;

	for (int i=0; i<nCount; i++) {
		TCHAR key[8];
		_stprintf(key, _T("data%d"), i+1);
		TCHAR buf[8] = {0};
		::GetPrivateProfileString(_T("Opening"), key, _T(""), buf, 8, m_szINIFile);

		if (class1.CompareNoCase(buf)==0) return (i+1);
		else {
			CString temp = class1 + _T("/") + class2;
			if (temp.CompareNoCase(buf)==0) return (i+1);
		}
	}

	return 0;
}

CString CDataNaming::GetLayerCode(LPCTSTR lpszFileName)
{
	CString strRet;
	CString view, detail, class1, class2, _tmain;	
	if (!GetFromFileName(lpszFileName, view, detail, class1, class2, _tmain))	
		return strRet;

	CString key = class1 + _T("/") + class2;
	TCHAR buf[8] = {0};
	::GetPrivateProfileString(_T("LayerCode"), key, _T(""), buf, 8, m_szINIFile);

	if (::lstrlen(buf)<1) return strRet;
	else strRet = buf;

	return strRet;
}
