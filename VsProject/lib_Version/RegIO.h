// RegIO.h           Registry key class for registry access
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


#ifndef _REGIO_H_
#define _REGIO_H_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class RegKey
{
public:

	//-- by iknow... 2005.6.22 --//
	RegKey();
	void Open(LPCTSTR pszKey, HKEY hkOpenKey = HKEY_CURRENT_USER, BOOL bNoCreate = TRUE);
	RegKey(LPCTSTR pszKey, HKEY hkOpenKey = HKEY_CURRENT_USER, BOOL bNoCreate = TRUE);
	CString GetNextName(BOOL isFirst);

	//-- by iknow... 2006.1.24 --// 바이너리 추가..
	BOOL SetBinary( LPCTSTR pszName, const BYTE* lpData, DWORD dwSize);

	//-- by iknow... 2006.6.2 --// 유니코드 지원 엔코딩방식은 MBCS로 유지..
	BOOL SetEncodeString( LPCTSTR pszName, LPTSTR pszValue, BYTE keyVal);	// 110 이 적당할듯...
	CString GetEncodeString( LPCTSTR pszName, BYTE keyVal);
	//BOOL SetEncodeString( LPCSTR pszName, LPSTR pszValue, char chKey);
	//CString GetEncodeString( LPCSTR pszName, char chKey );
	//////////////////////////////////////////////////////////////////////////

	//RegKey(LPCTSTR pszKey, HKEY hkOpenKey = HKEY_CURRENT_USER, BOOL bNoCreate = FALSE);
	~RegKey();
	
	void Close();
	BOOL SetValue( LPCTSTR pszName, LPCTSTR pszValue );
	BOOL SetValue( LPCTSTR pszName, DWORD dwValue );
	BOOL RemoveValue( LPCTSTR pszName );
	BOOL RemoveKey( BOOL bRemoveEmptyParents = FALSE );
	CString GetString( LPCTSTR pszName ) const;
	DWORD GetDword( LPCTSTR pszName ) const;
	operator HKEY () const { return m_hkOpen; }
	operator CString () const { return m_sKey; }

	CString GetNextKey(BOOL isFirst);

private:
	HKEY m_hkParent;
	HKEY m_hkOpen;

//-- by iknow... 2005.6.22 --//
	DWORD m_NameIndex;
	DWORD m_MaxName;

	CString m_sKey;
//	const CString m_sKey;

	DWORD m_KeyIndex;
	DWORD m_MaxKey;
};

#endif // _REGIO_H_
