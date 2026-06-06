// Registry.cpp: implementation of the CRegistry class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpRegistry.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CRegistry::CRegistry(HKEY hKey)
{
	ASSERT(hKey);

	m_hKey = hKey;
}

CRegistry::~CRegistry()
{
	Close();
}

BOOL CRegistry::Open(HKEY hKey, LPCTSTR lpszPath)
{
	ASSERT(hKey);
	ASSERT(lpszPath);

	m_sPath = lpszPath;

	LONG lResult = RegOpenKeyEx(hKey, lpszPath, NULL, KEY_ALL_ACCESS, &m_hKey);

	if(lResult == ERROR_SUCCESS)
		return TRUE;

	return FALSE;
}

BOOL CRegistry::Open(LPCTSTR lpszPath)
{
	ASSERT(lpszPath);

	m_sPath = lpszPath;

	LONG lResult = RegOpenKeyEx(m_hKey, lpszPath, NULL, KEY_ALL_ACCESS, &m_hKey);

	if(lResult == ERROR_SUCCESS)
		return TRUE;

	return FALSE;
}

void CRegistry::Close()
{
	if (m_hKey)
	{
		RegCloseKey(m_hKey);
		m_hKey = NULL;
	}
}

BOOL CRegistry::VerifyKey(HKEY hKey, LPCTSTR lpszPath)
{
	ASSERT(hKey);
	ASSERT(lpszPath);

	LONG lResult = RegOpenKeyEx(hKey, lpszPath, NULL, KEY_ALL_ACCESS, &m_hKey);

	if(lResult == ERROR_SUCCESS)
		return TRUE;
	
	return FALSE;
}

BOOL CRegistry::VerifyKey(LPCTSTR lpszPath)
{
	ASSERT(lpszPath);

	LONG lResult = RegOpenKeyEx(m_hKey, lpszPath, NULL, KEY_ALL_ACCESS, &m_hKey);
	
	if(lResult == ERROR_SUCCESS)
		return TRUE;
	
	return FALSE;
}

BOOL CRegistry::VerifyValue(LPCTSTR lpszValue)
{
	ASSERT(lpszValue);

	LONG lResult = RegQueryValueEx(m_hKey, lpszValue, NULL, NULL, NULL, NULL);

	if(lResult == ERROR_SUCCESS)
		return TRUE;

	return FALSE;
}

BOOL CRegistry::CreateKey(HKEY hKey, LPCTSTR lpszPath, DWORD dwOptions)
{
	ASSERT(hKey);
	ASSERT(lpszPath);

	DWORD dwDisp = -1;

	LONG lResult = RegCreateKeyEx(hKey, lpszPath, NULL, NULL, dwOptions, KEY_ALL_ACCESS, NULL, &m_hKey, &dwDisp);

	if(lResult == ERROR_SUCCESS)
		return TRUE;

	return FALSE;
}

BOOL CRegistry::DeleteKey(HKEY hKey, LPCTSTR lpszPath)
{
	ASSERT(hKey);
	ASSERT(lpszPath);

	LONG lResult = RegDeleteKey(hKey, lpszPath);

	if(lResult == ERROR_SUCCESS)
		return TRUE;

	return FALSE;
}

BOOL CRegistry::DeleteValue(LPCTSTR lpszValue)
{
	ASSERT(lpszValue);

	LONG lResult = RegDeleteValue(m_hKey, lpszValue);

	if(lResult == ERROR_SUCCESS)
		return TRUE;

	return FALSE;
}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
BOOL CRegistry::WriteString(LPCTSTR lpszKey, LPCTSTR lpszData)
{
	ASSERT(lpszKey);
	ASSERT(lpszData);

//-- by iknow... 2006.6.5 --// unicode 지원
	LONG lResult = RegSetValueEx(m_hKey, lpszKey, NULL, REG_SZ, (const BYTE*) lpszData, (_tcslen(lpszData) + 1) * sizeof(TCHAR));
//	LONG lResult = RegSetValueEx(m_hKey, lpszKey, NULL, REG_SZ, (const BYTE*) lpszData, _tcslen(lpszData) + 1);
//
	if(lResult == ERROR_SUCCESS)
		return TRUE;
	
	return FALSE;
}

//-- by iknow... 2006.6.5 --//	 unicode 지원...
BOOL CRegistry::ReadString(LPCTSTR lpszKey, CString &sData)
{
	sData = _T("");
	DWORD dwType;
	DWORD dwSize = 0;
	if( RegQueryValueEx(m_hKey, lpszKey, 0, &dwType, NULL, &dwSize ) != ERROR_SUCCESS ||
		(dwType != REG_SZ && dwType != REG_EXPAND_SZ) )
		return FALSE;
	LONG lResult = RegQueryValueEx(m_hKey, lpszKey, 0, NULL, (BYTE*)sData.GetBuffer( dwSize ), &dwSize );
	sData.ReleaseBuffer();
	if( lResult == ERROR_SUCCESS && dwType == REG_EXPAND_SZ )
	{
		CString sSource = sData;
		DWORD dwBytes = ::ExpandEnvironmentStrings( (LPCTSTR)sSource, sData.GetBuffer( MAX_PATH ), MAX_PATH );
		sData.ReleaseBuffer();
		if( dwBytes > MAX_PATH ) //Plan B
		{
			dwBytes = ::ExpandEnvironmentStrings( (LPCTSTR)sSource, sData.GetBuffer( dwBytes ), dwBytes );
			sData.ReleaseBuffer();
			if( dwBytes <= 0 ) 
			{
				sData = _T("");
				return FALSE;
			}
		}
	}
	return TRUE;

	//ASSERT(lpszKey);

	//DWORD dwType = -1;
	//DWORD dwSize = -1;

	//LONG lResult = RegQueryValueEx(m_hKey, (LPTSTR)lpszKey, NULL, &dwType, NULL, &dwSize);

	//if(lResult == ERROR_SUCCESS && dwType == REG_SZ)
	//{
	//	TCHAR* pszData = new TCHAR[dwSize];
	//	lResult = RegQueryValueEx(m_hKey, (LPTSTR)lpszKey, NULL, &dwType, pszData, (&dwSize));
	//	if (lResult == ERROR_SUCCESS && dwType == REG_SZ)
	//	{
	//		sData = pszData;
	//		delete pszData;
	//		return TRUE;
	//	}
	//	delete pszData;
	//	return TRUE;
	//}
	//else
	//	return FALSE;
}

BOOL CRegistry::WriteDWORD(LPCTSTR lpszKey, const DWORD &dwData)
{
	ASSERT(lpszKey);
	
	LONG lResult = RegSetValueEx(m_hKey, lpszKey, NULL, REG_DWORD, (const BYTE*) &dwData, sizeof(DWORD));

	if(lResult == ERROR_SUCCESS)
		return TRUE;

	return FALSE;
}

BOOL CRegistry::ReadDWORD(LPCTSTR lpszKey, DWORD &dwData)
{
	ASSERT(lpszKey);

	DWORD dwType = -1;
	DWORD dwSize = sizeof(DWORD);

	LONG lResult = RegQueryValueEx(m_hKey, (LPTSTR) lpszKey, NULL, &dwType, (BYTE*) &dwData, &dwSize);  // Unicode 2006.05

	if(lResult == ERROR_SUCCESS && dwType == REG_DWORD)
		return TRUE;

	return FALSE;
}

BOOL CRegistry::Write(LPCTSTR lpszKey, CWnd *pWnd)
{
	ASSERT(lpszKey);
	ASSERT(pWnd);

	WINDOWPLACEMENT wp;
	wp.length = sizeof(WINDOWPLACEMENT);
	pWnd->GetWindowPlacement(&wp);

	CMemFile file;
	CArchive ar(&file, CArchive::store);

	ar << wp.flags
		 << wp.showCmd
		 << wp.ptMinPosition
		 << wp.ptMaxPosition
		 << wp.rcNormalPosition;
	ar.Close();

	DWORD dwSize = file.GetLength();
	BYTE* pByte = file.Detach();

	LONG lResult = RegSetValueEx(m_hKey, lpszKey, NULL, REG_BINARY, pByte, dwSize);

	if (pByte)
		free(pByte);

	if(lResult == ERROR_SUCCESS)
		return TRUE;
	
	return FALSE;
}

BOOL CRegistry::Read(LPCTSTR lpszKey, CWnd* pWnd)
{
	ASSERT(lpszKey);
	ASSERT(pWnd);

	DWORD dwType;
	DWORD dwSize = sizeof(WINDOWPLACEMENT);
	UCHAR* pszData = new UCHAR[dwSize];

	WINDOWPLACEMENT wp;
	wp.length = dwSize;

	LONG lResult = RegQueryValueEx(m_hKey, lpszKey, NULL, &dwType, (BYTE*) pszData, &dwSize);

	if(lResult == ERROR_SUCCESS && dwType == REG_BINARY)
	{
		CMemFile file(pszData, dwSize);
		CArchive ar(&file, CArchive::load);

		ar >> wp.flags
			 >> wp.showCmd
			 >> wp.ptMinPosition
			 >> wp.ptMaxPosition
			 >> wp.rcNormalPosition;
		ar.Close();

		file.Close();
		
		pWnd->SetWindowPlacement(&wp);

		delete pszData;
		return TRUE;
	}

	delete pszData;
	return FALSE;
}

BOOL CRegistry::Write(LPCTSTR lpszKey, CObject& object)
{
	ASSERT(lpszKey);
	
	CMemFile file;
	CArchive ar(&file, CArchive::store);
	
	object.Serialize(ar);
	ar.Close();
	
	DWORD dwSize = file.GetLength();
	#ifdef _DEBUG
		if (dwSize > 2048)
			TRACE1("CRegistry::Write - Object size = %d (> 2048) better use a file !\n", dwSize);
	#endif
	BYTE* pByte = file.Detach();
	
	LONG lResult = RegSetValueEx(m_hKey, lpszKey, NULL, REG_BINARY, pByte, dwSize);
	
	if (pByte)
		free(pByte);
	
	if(lResult == ERROR_SUCCESS)
		return TRUE;
	
	return FALSE;
}

BOOL CRegistry::Read(LPCTSTR lpszKey, CObject& object)
{
	ASSERT(lpszKey);
	
	DWORD dwType = -1;
	DWORD dwSize = -1;
	UCHAR *pszData = NULL;
	
	LONG lResult = RegQueryValueEx(m_hKey, lpszKey, NULL, &dwType, (BYTE*) pszData, &dwSize);
	
	if (lResult == ERROR_SUCCESS && dwType == REG_BINARY)
		pszData = new UCHAR[dwSize];

	lResult = RegQueryValueEx(m_hKey, lpszKey, NULL, &dwType, (BYTE*) pszData, &dwSize);
	if (lResult == ERROR_SUCCESS && dwType == REG_BINARY)
	{
		CMemFile file(pszData, dwSize);
		CArchive ar(&file, CArchive::load);
		
		object.Serialize(ar);
		ar.Close();
			
		file.Close();
			
		delete pszData;
		return TRUE;
	}

	delete pszData;
	return FALSE;
}

void CRegistry::InitKey(HKEY hKey,LPCTSTR lpszPath)
{
	CRegistry reg;	

	if(!reg.VerifyKey(hKey, lpszPath)){
		reg.CreateKey(hKey, lpszPath);
	}
}

void CRegistry::ReadValue(LPCTSTR lpszKey, CString& sData)
{
	ReadString(lpszKey,sData);
}

void CRegistry::ReadValue(LPCTSTR lpszKey, double& dData)
{
	CString sData;	
	ReadString(lpszKey,sData);
	dData=_tstof((LPCTSTR)sData);	//-- by iknow... 2006.5.25 --//	(char*)(LPCTSTR)sData
}

void CRegistry::ReadValue(LPCTSTR lpszKey, int& nData)
{
	CString sData;	
	ReadString(lpszKey,sData);
	nData=_ttoi((LPCTSTR)sData);	//-- by iknow... 2006.5.25 --//	(char*)(LPCTSTR)sData
}
/*
void CRegistry::ReadValue(CRegistry& reg,LPCTSTR lpszKey, BOOL& bData)
{
	CString sData;	
	reg.ReadString(lpszKey,sData);
	if(atoi((char*)(LPCTSTR)sData)>==1) bData=TRUE;
	else bData=FALSE;
}
*/
void CRegistry::WriteValue(LPCTSTR lpszKey, CString sData)
{
	WriteString(lpszKey,(LPCTSTR)sData);
}

void CRegistry::WriteValue(LPCTSTR lpszKey, double dData)
{
	CString sData;	
	sData.Format(_T("%f"),dData);  // Unicode 2006.05
	WriteString(lpszKey,(LPCTSTR)sData);
	
}

void CRegistry::WriteValue(LPCTSTR lpszKey, int nData)
{
	CString sData;	
	sData.Format(_T("%d"),nData);  // Unicode 2006.05
	WriteString(lpszKey,(LPCTSTR)sData);	
}

/*
void CRegistry::WriteValue(CRegistry& reg,LPCTSTR lpszKey, BOOL bData)
{
	CString sData;	
	if(bData) sData="1";
	else	  sData="0";

	reg.WriteString(lpszKey,(LPCTSTR)sData);
	
}
*/












