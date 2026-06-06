/////////////////////////////////////////////////////////////////////////
// Register.cpp

#include "stdafx.h"
#include "register.h"


/////////////////////////////////////////////////////////////////////////
CRegister::CRegister(CString csSection, HKEY hKey/*=HKEY_CURRENT_USER*/)
{
	m_hKey = hKey;
	m_csSection = csSection;
}

CRegister::~CRegister()
{
}

void CRegister::Init(CString csSection, HKEY hKey/*=HKEY_CURRENT_USER*/)
{
	m_hKey = hKey;
	m_csSection = csSection;
}

BOOL CRegister::SaveKeyInt(CString csSubKey, CString csValueName, int iValue) 
{
	ASSERT(m_hKey != 0);
	ASSERT(m_csSection != 0);
	ASSERT(csValueName != 0);

	CString csProfile;
	csProfile.Format(_T("%s\\%s"), m_csSection, csSubKey);	

	HKEY hSubKey ;
	DWORD dwDisposition ;

	LONG lRet =	RegCreateKeyEx(
		m_hKey,										// handle of an open key 
		csProfile,	// address of subkey name 
		0,											// reserved 
		0,											// address of class string 
		REG_OPTION_NON_VOLATILE,					// special options flag 
		KEY_WRITE,									// desired security access 
		0,						// address of key security structure 
		&hSubKey,				// address of buffer for opened handle  
		&dwDisposition 			// address of disposition value buffer 
	) ;

	if( lRet != ERROR_SUCCESS ) {
		TRACE0("RegCreateKeyEx() failed.\n");
		return FALSE;
	}
	
	DWORD dwValue = (DWORD)iValue;
	
	lRet = RegSetValueEx(
				hSubKey,				// handle of key to set value for
				csValueName,			// address of value to set
				0,						// reserved
				REG_DWORD,				// flag for value type
				(LPBYTE)&dwValue, // address of value data
				sizeof(dwValue)			// size of value data
			);


	RegCloseKey(hSubKey) ;
	RegCloseKey(m_hKey) ;

	if (lRet != ERROR_SUCCESS) {
		TRACE0("RegSetValueEx() failed.\n");
		return FALSE ;
	}

	return TRUE ;

}

BOOL CRegister::SaveKeyDouble(CString csSubKey, CString csValueName, double dValue) 
{
	ASSERT(m_hKey != 0);
	ASSERT(m_csSection != 0);
	ASSERT(csValueName != 0);

	CString csProfile;
	csProfile.Format(_T("%s\\%s"), m_csSection, csSubKey);	

	HKEY hSubKey ;
	DWORD dwDisposition ;

	LONG lRet =	RegCreateKeyEx(
		m_hKey,										// handle of an open key 
		csProfile,	// address of subkey name 
		0,											// reserved 
		0,											// address of class string 
		REG_OPTION_NON_VOLATILE,					// special options flag 
		KEY_WRITE,									// desired security access 
		0,						// address of key security structure 
		&hSubKey,				// address of buffer for opened handle  
		&dwDisposition 			// address of disposition value buffer 
	) ;

	if( lRet != ERROR_SUCCESS ) {
		TRACE0("RegCreateKeyEx() failed.\n");
		return FALSE;
	}
	
	CString csValue;
	csValue.Format(_T("%f"), dValue);	
	TCHAR *pValue = csValue.GetBuffer(csValue.GetLength());	
	
	lRet = RegSetValueEx(
				hSubKey,				// handle of key to set value for
				csValueName,			// address of value to set
				0,						// reserved
				REG_SZ,						// flag for value type
//-- by iknow... 2006.5.11 --//
				(LPBYTE)pValue,	// address of value data	
				(DWORD)(_tcslen(pValue)*sizeof(TCHAR))		// size of value data
				//(unsigned char *)pValue,	
				//(DWORD)_tcslen(pValue)	
//
			);


	RegCloseKey(hSubKey) ;
	RegCloseKey(m_hKey) ;

	if (lRet != ERROR_SUCCESS) {
		TRACE0("RegSetValueEx() failed.\n");
		return FALSE ;
	}

	return TRUE ;

}

BOOL CRegister::SaveKeyStr(CString csSubKey, CString csValueName, CString csValue) 
{
	ASSERT(m_hKey != 0);
	ASSERT(m_csSection != 0);
	ASSERT(csValueName != 0);

	CString csProfile;
	csProfile.Format(_T("%s\\%s"), m_csSection, csSubKey);	

	HKEY hSubKey ;
	DWORD dwDisposition ;

	LONG lRet =	RegCreateKeyEx(
					m_hKey,					// handle of an open key 
					csProfile,			// address of subkey name 
					0,						// reserved 
					0,						// address of class string 
					REG_OPTION_NON_VOLATILE,// special options flag 
					KEY_WRITE,				// desired security access 
					0,						// address of key security structure 
					&hSubKey,				// address of buffer for opened handle  
					&dwDisposition 			// address of disposition value buffer 
				) ;

	if( lRet != ERROR_SUCCESS ) {
		TRACE0("RegCreateKeyEx() failed.\n");
		return FALSE;
	}

	CString cs;
	cs = csValue;
	TCHAR *pValue = csValue.GetBuffer(csValue.GetLength());
	lRet = RegSetValueEx(
				hSubKey,				// handle of key to set value for
				csValueName,			// address of value to set
				0,						// reserved
				REG_SZ,					// flag for value type
//-- by iknow... 2006.5.11 --//
				(LPBYTE)pValue,			// address of value data	
				(DWORD)(_tcslen(pValue)*sizeof(TCHAR))	// size of value data
				//(unsigned char *)pValue, 
				//(DWORD)_tcslen(pValue)
//
			);


	RegCloseKey(hSubKey) ;
	RegCloseKey(m_hKey) ;

	if (lRet != ERROR_SUCCESS) {
		TRACE0("RegSetValueEx() failed.\n");
		return FALSE ;
	}

	return TRUE ;

}
/////////////////////////////////////////

int CRegister::ReadKeyInt(CString csSubKey, CString csValueName, int iDefaultValue) 
{
	ASSERT(m_hKey != 0);
	ASSERT(m_csSection != 0);
	ASSERT(csValueName != 0);

	CString csProfile;
	csProfile.Format(_T("%s\\%s"), m_csSection, csSubKey);	

	HKEY hSubKey ;
	LONG lRet =	RegOpenKeyEx(
						m_hKey,			// key handle at root level
						csProfile,	// path name of child key
						0,				// reserved
						KEY_READ,		// requesting read access
						&hSubKey		// address of key to be returned
					) ;
	
	if( lRet != ERROR_SUCCESS ) {
		TRACE0( "RegOpenKeyEx() failed.\n" ) ;
		return(iDefaultValue);
	}

	DWORD dwMaxValueData;
	DWORD dwType;
	DWORD dwValue;

	lRet =	RegQueryValueEx(
					hSubKey,			// handle of key to query 
					csValueName,		// address of name of value to query 
					0,					// reserved 
					&dwType,			// address of buffer for value type 
					0,					// address of data buffer 
					&dwMaxValueData 	// address of data buffer size 
			);

	if (lRet != ERROR_SUCCESS) {
		TRACE0("RegQueryValueEx() failed.\n");
		RegCloseKey( hSubKey );
		RegCloseKey(m_hKey);
		return(iDefaultValue);
	}

	lRet =	RegQueryValueEx(
					hSubKey,			// handle of key to query 
					csValueName,		// address of name of value to query 
					0,					// reserved 
					&dwType,			// address of buffer for value type 
					//-- by iknow... 2006.5.10 --//
					(LPBYTE)&dwValue, // address of data buffer
					//(unsigned char *)&dwValue,
					&dwMaxValueData 	// address of data buffer size 
			);

	if( lRet != ERROR_SUCCESS ) {
		TRACE0("RegQueryValueEx() failed.\n");
		RegCloseKey(hSubKey);
		RegCloseKey(m_hKey);
		return(iDefaultValue);
	}

	RegCloseKey(hSubKey);
	RegCloseKey(m_hKey);

	return((int)dwValue);

}

double CRegister::ReadKeyDouble(CString csSubKey, CString csValueName, double dDefaultValue) 
{
	ASSERT(m_hKey != 0);
	ASSERT(m_csSection != 0);
	ASSERT(csValueName != 0);

	CString csProfile;
	csProfile.Format(_T("%s\\%s"), m_csSection, csSubKey);	

	HKEY hSubKey ;
	LONG lRet =	RegOpenKeyEx(
						m_hKey,			// key handle at root level
						csProfile,	// path name of child key
						0,				// reserved
						KEY_READ,		// requesting read access
						&hSubKey		// address of key to be returned
					) ;
	
	if( lRet != ERROR_SUCCESS ) {
		TRACE0( "RegOpenKeyEx() failed.\n" ) ;
		return(dDefaultValue);
	}

	DWORD dwMaxValueData;
	DWORD dwType;

	lRet =	RegQueryValueEx(
					hSubKey,			// handle of key to query 
					csValueName,		// address of name of value to query 
					0,					// reserved 
					&dwType,			// address of buffer for value type 
					0,					// address of data buffer 
					&dwMaxValueData 	// address of data buffer size 
			);

	if (lRet != ERROR_SUCCESS) {
		TRACE0("RegQueryValueEx() failed.\n");
		RegCloseKey( hSubKey );
		RegCloseKey(m_hKey);
		return(dDefaultValue);
	}

	TCHAR szValue[125];

	lRet =	RegQueryValueEx(
					hSubKey,			// handle of key to query 
					csValueName,		// address of name of value to query 
					0,					// reserved 
					&dwType,			// address of buffer for value type 
					//-- by iknow... 2006.5.10 --//
					(LPBYTE)szValue, // address of data buffer
					//(unsigned char *)szValue,
					&dwMaxValueData 	// address of data buffer size 
			);

	if( lRet != ERROR_SUCCESS ) {
		TRACE0("RegQueryValueEx() failed.\n");
		RegCloseKey(hSubKey);
		RegCloseKey(m_hKey);
		return(dDefaultValue);
	}

	RegCloseKey(hSubKey);
	RegCloseKey(m_hKey);

	return((double)_tstof(szValue));
}


CString CRegister::ReadKeyStr(CString csSubKey, CString csValueName, CString csDefaultValue) 
{
	ASSERT(m_hKey != 0);
	ASSERT(m_csSection != 0);
	ASSERT(csValueName != 0);

	CString csProfile;
	csProfile.Format(_T("%s\\%s"), m_csSection, csSubKey);	

	HKEY hSubKey ;
	LONG lRet =	RegOpenKeyEx(
						m_hKey,			// key handle at root level
						csProfile,	// path name of child key
						0,				// reserved
						KEY_READ,		// requesting read access
						&hSubKey		// address of key to be returned
					) ;
	
	if( lRet != ERROR_SUCCESS ) {
		TRACE0( "RegOpenKeyEx() failed.\n" ) ;
		return(csDefaultValue);
	}

	DWORD dwMaxValueData;
	DWORD dwType;

	lRet =	RegQueryValueEx(
					hSubKey,			// handle of key to query 
					csValueName,		// address of name of value to query 
					0,					// reserved 
					&dwType,			// address of buffer for value type 
					0,					// address of data buffer 
					&dwMaxValueData 	// address of data buffer size 
			);

	if (lRet != ERROR_SUCCESS) {
		TRACE0("RegQueryValueEx() failed.\n");
		RegCloseKey(hSubKey);
		RegCloseKey(m_hKey);
		return(csDefaultValue);
	}

	TCHAR szValue[125];

	lRet =	RegQueryValueEx(
					hSubKey,			// handle of key to query 
					csValueName,		// address of name of value to query 
					0,					// reserved 
					&dwType,			// address of buffer for value type 
					//-- by iknow... 2006.5.10 --//
					(LPBYTE)szValue, // address of data buffer
					//(unsigned char *)szValue,
					&dwMaxValueData 	// address of data buffer size 
			);
	if( lRet != ERROR_SUCCESS ) {
		TRACE0("RegQueryValueEx() failed.\n");
		RegCloseKey(hSubKey);
		RegCloseKey(m_hKey);
		return(csDefaultValue);
	}

	RegCloseKey(hSubKey);
	RegCloseKey(m_hKey);

	CString rStr;
	rStr =  szValue;	

	return(rStr);

}

//////////////////////////////////////////////////////
