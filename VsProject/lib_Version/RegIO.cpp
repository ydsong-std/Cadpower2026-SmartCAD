// RegIO.cpp         Registry key class for registry access
//
// Copyright 2001 ManuSoft
// http://www.manusoft.com
//
// This file is provided under license for use with the LTX library.
// Distribution, modification, or use for any purposes other than 
// those specifically allowed by the LTX license agreement are 
// strictly prohibited.
//
// DISCLAIMER: MANUSOFT MAKES NO WARRANTIES, EITHER EXPRESS OR IMPLIED, 
// AS TO THE SUITABILITY OF THIS FILE FOR ANY PARTICULAR PURPOSE. IN NO 
// EVENT SHALL MANUSOFT BE LIABLE FOR DIRECT, INDIRECT, SPECIAL, 
// INCIDENTAL, OR CONSEQUENTIAL DAMAGES, THAT ARE IN ANY WAY RELATED 
// TO USE OF THIS FILE.
/////////////////////////////////////////////////////////////////////////////


#include "StdAfx.h"
#include "RegIO.h"

#define MAX_BUFFER 32767
//////////////////////////////////////////////////////////////////////////

//-- by iknow... 2005.6.22 --//
RegKey::RegKey()
{
	m_sKey = _T("");
	m_hkParent = NULL;
	m_hkOpen = NULL;
}

void RegKey::Open(LPCTSTR pszKey, HKEY hkOpenKey /*= HKEY_CURRENT_USER*/, BOOL bNoCreate /*= FALSE*/)
{
	m_sKey = pszKey;
	m_hkParent = hkOpenKey;

	m_hkOpen = NULL;
	DWORD dwDisposition;
	if( bNoCreate )
	{
		//-- by iknow... 2007.3.13 --// UAC 적용전까지... 처리..
		// 2007.1 x64 Migration
		if( ::RegOpenKeyEx( hkOpenKey, pszKey, 0, KEY_READ/* | KEY_WRITE*/,	&m_hkOpen ) != ERROR_SUCCESS )
			m_hkOpen = NULL;
	}
	else
	{
		if( ::RegCreateKeyEx( hkOpenKey, pszKey, 0, NULL, REG_OPTION_NON_VOLATILE, KEY_READ | KEY_WRITE,
			NULL, &m_hkOpen, &dwDisposition ) != ERROR_SUCCESS )
			m_hkOpen = NULL;
	}
}

//////////////////////////////////////////////////////////////////////////


RegKey::RegKey( LPCTSTR pszKey,	HKEY hkOpenKey /*= HKEY_CURRENT_USER*/, BOOL bNoCreate /*= FALSE*/ )
:	m_sKey( pszKey ), m_hkParent( hkOpenKey )
{
	m_hkOpen = NULL;
	DWORD dwDisposition;
	if( bNoCreate )
	{
		// 2007.1 x64 Migration
		if( ::RegOpenKeyEx( hkOpenKey, pszKey, 0, KEY_READ,	&m_hkOpen ) != ERROR_SUCCESS )
			m_hkOpen = NULL;
	}
	else
	{
		if( ::RegCreateKeyEx( hkOpenKey, pszKey, 0, NULL, REG_OPTION_NON_VOLATILE, KEY_READ | KEY_WRITE,
			NULL, &m_hkOpen, &dwDisposition ) != ERROR_SUCCESS )
			m_hkOpen = NULL;
	}
}

RegKey::~RegKey()
{
	Close();
}

void RegKey::Close()
{
	::RegCloseKey( m_hkOpen );
	m_hkOpen = NULL;
}

//-- by iknow... 2006.6.1 --// 엔코딩 방법, 및 저장은 MBCS로 유지..
BOOL RegKey::SetEncodeString( LPCTSTR pszName, LPTSTR pszValue, BYTE keyVal)
{
	LPSTR pszMbValue = strdup(CT2A(pszValue));
	int nLen = strlen(pszMbValue);

	if (nLen<1)	return FALSE;
	char szLen[32] = {0};

	itoa(nLen, szLen, 10);
	strcat(pszMbValue, ";");
	strcat(pszMbValue, szLen);		// CADPOWER 2007 미등록 버전;25
	nLen = strlen(pszMbValue);

	for(int i=0 ; i<nLen ; i++)
	{		
		pszMbValue[i] ^= keyVal;
	}
	_tcscpy(pszValue, CA2T(pszMbValue));		// 저장값 리턴...

	//-- by iknow... 2006.6.2 --//
	// 저장시에도 MBCS 유지...
	// 엔코딩된 문자열에.. _tcslen 등 사용을 말아야 함... nLen 중요..
	BOOL bOk = (::RegSetValueExA( *this, CT2A(pszName), 0, REG_BINARY, (BYTE*)pszMbValue, nLen+1 ) == ERROR_SUCCESS);
	free(pszMbValue);

	return bOk;

	//int nLen = _tcslen(pszValue);
	//if (nLen<1)	return FALSE;

	//TCHAR szLen[32] = {0};
	//_itot(nLen, szLen, 10);
	//_tcscat(pszValue, _T(";"));
	//_tcscat(pszValue, szLen);
	//nLen = _tcslen(pszValue);

	//for(int i=0 ; i<nLen ; i++)
	//{		
	//	pszValue[i] ^= chKey;
	//}

	//// 엔코딩된 문자열에.. _tcslen 등 사용을 말아야 함... nLen 중요..
	//return (::RegSetValueEx( *this, pszName, 0, REG_BINARY, (BYTE*)pszValue, nLen+1 ) == ERROR_SUCCESS);
}

//-- by iknow... 2006.6.1 --// 엔코딩 방법, 및 저장은 MBCS로 유지..
CString RegKey::GetEncodeString( LPCTSTR pszName, BYTE keyVal)
{
	DWORD dwType;
	DWORD dwSize = 0;
	if( RegQueryValueExA( *this, CT2A(pszName), 0, &dwType, NULL, &dwSize ) != ERROR_SUCCESS || (dwType != REG_BINARY) )
		return CString(_T(""));

	//-- by iknow... 2006.6.2 --//
	// 저장시에도 MBCS 로 되어 있음.....
	// 엔코딩된 문자열에.. _tcslen 등 사용을 말아야 함... dwSize-1 중요..
	LPSTR pszRet = new char[dwSize];
	LONG lResult = RegQueryValueExA( *this, CT2A(pszName), 0, NULL, (BYTE*)pszRet, &dwSize );

	for(int i=0 ; i<dwSize-1 ; i++)
	{		
		pszRet[i] ^= keyVal;
	}

	CString sReturn(_T(""));
	LPSTR pszPos = strrchr(pszRet, ';');
	int nPos = atoi(pszPos+1);
	if (nPos==(pszPos-pszRet))
	{
		*pszPos = '\0';
		sReturn = CA2T(pszRet);
	}
	delete []pszRet;
	return sReturn;


	//CString sReturn( _T("") );
	//DWORD dwType;
	//DWORD dwSize = 0;
	//if( RegQueryValueEx( *this, pszName, 0, &dwType, NULL, &dwSize ) != ERROR_SUCCESS || (dwType != REG_BINARY) )
	//	return sReturn;

	//LPTSTR pszRet = sReturn.GetBuffer( dwSize );
	//LONG lResult = RegQueryValueEx( *this, pszName, 0, NULL, (BYTE*)pszRet, &dwSize );

	//// 엔코딩된 문자열에.. _tcslen 등 사용을 말아야 함... dwSize-1 중요..
	//for(int i=0 ; i<dwSize-1 ; i++)
	//{		
	//	pszRet[i] ^= chKey;
	//}

	//sReturn.ReleaseBuffer();
	//int nPos = sReturn.ReverseFind(_T(';'));
	//if (nPos!=-1)
	//{
	//	if (_ttoi(sReturn.Mid(nPos+1))==nPos)
	//		return sReturn.Left(nPos);
	//}
	//sReturn.Empty();
	//return sReturn;
}

//-- by iknow... 2006.1.24 --//	바이너리도 되도록...
BOOL RegKey::SetBinary( LPCTSTR pszName, const BYTE* lpData, DWORD dwSize)
{
	return (::RegSetValueEx( *this, pszName, 0, REG_BINARY, lpData, dwSize) == ERROR_SUCCESS);
}

BOOL RegKey::SetValue( LPCTSTR pszName, LPCTSTR pszValue )
{
//-- by iknow... 2006.6.5 --// unicode 버전을 위해..
	return (::RegSetValueEx( *this, pszName, 0, REG_SZ, (BYTE*)pszValue, (_tcslen( pszValue ) + 1) * sizeof(TCHAR) ) == ERROR_SUCCESS);
	//return (::RegSetValueEx( *this, pszName, 0, REG_SZ, (BYTE*)pszValue, _tcslen( pszValue ) + 1 ) == ERROR_SUCCESS);
}

BOOL RegKey::SetValue( LPCTSTR pszName, DWORD dwValue )
{
	return (::RegSetValueEx( *this, pszName, 0, REG_DWORD, (BYTE*)&dwValue, sizeof(DWORD) ) == ERROR_SUCCESS);
}

BOOL RegKey::RemoveValue( LPCTSTR pszName )
{
	return (::RegDeleteValue( *this, pszName ) == ERROR_SUCCESS);
}

CString RegKey::GetString( LPCTSTR pszName ) const
{
	CString sReturn( _T("") );
	DWORD dwType;
	DWORD dwSize = 0;
	if( RegQueryValueEx( *this, pszName, 0, &dwType, NULL, &dwSize ) != ERROR_SUCCESS ||
			(dwType != REG_SZ && dwType != REG_EXPAND_SZ) )
		return sReturn;
	LONG lResult = RegQueryValueEx( *this, pszName, 0, NULL, (BYTE*)sReturn.GetBuffer( dwSize ), &dwSize );
	sReturn.ReleaseBuffer();
	if( lResult == ERROR_SUCCESS && dwType == REG_EXPAND_SZ )
	{
		CString sSource = sReturn;
		DWORD dwBytes = ::ExpandEnvironmentStrings( (LPCTSTR)sSource, sReturn.GetBuffer( MAX_PATH ), MAX_PATH );
		sReturn.ReleaseBuffer();
		if( dwBytes > MAX_PATH ) //Plan B
		{
			dwBytes = ::ExpandEnvironmentStrings( (LPCTSTR)sSource, sReturn.GetBuffer( MAX_BUFFER ), MAX_BUFFER );
			sReturn.ReleaseBuffer();
			if( dwBytes <= 0 ) return CString( _T("") );
		}
	}
	return sReturn;
}

DWORD RegKey::GetDword( LPCTSTR pszName ) const
{
	DWORD dwReturn = 0;
	DWORD dwType;
	DWORD dwSize = sizeof(DWORD);
	if( RegQueryValueEx( *this, pszName, 0, &dwType, (BYTE*)&dwReturn, &dwSize ) != ERROR_SUCCESS 
		|| dwType != REG_DWORD ) return ~0;
	return dwReturn;
}

CString RegKey::GetNextKey(BOOL isFirst)
{
	CString sReturn( _T("") );
	TCHAR sName[_MAX_PATH+1] = {0};

	if (isFirst) {
		m_KeyIndex = 0;

		::RegQueryInfoKey( *this, NULL, 0, 0, &m_MaxKey, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
		if (m_MaxKey == 0) return sReturn;
	}
	else {
		m_KeyIndex++;
		if (m_KeyIndex >= m_MaxKey) return sReturn;
	}

	FILETIME temp;
	DWORD count = _MAX_PATH+1;
	::RegEnumKeyEx( *this, m_KeyIndex, sName, &count, NULL, NULL, NULL, &temp);

	if (_tcslen(sName) > 0) sReturn =  sName;	// x64...

	return sReturn;
}


//////////////////////////////////////////////////////////////////////////

//-- by iknow... 2005.6.22 --//
CString RegKey::GetNextName(BOOL isFirst)
{
	CString sReturn( _T("") );
	TCHAR sName[_MAX_PATH+1] = {0};

	if (isFirst) {
		m_NameIndex = 0;
		::RegQueryInfoKey( *this, NULL, 0, 0, NULL, NULL, NULL, &m_MaxName, NULL, NULL, NULL, NULL);
		if (m_MaxName == 0) return sReturn;
	}
	else {
		m_NameIndex++;
		if (m_NameIndex >= m_MaxName) return sReturn;
	}

//	FILETIME temp;
	DWORD count = _MAX_PATH+1;
//-- by iknow... 2005.6.22 --//
	::RegEnumValue( *this, m_NameIndex, sName, &count, NULL, NULL, NULL, NULL);
//	::RegEnumKeyEx( *this, m_KeyIndex, sName, &count, NULL, NULL, NULL, &temp);

	if (_tcslen(sName) > 0) sReturn =  sName;	// x64...

	return sReturn;
}


