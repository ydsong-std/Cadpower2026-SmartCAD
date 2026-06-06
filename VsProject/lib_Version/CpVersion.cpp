// made by lado

#include "StdAfx.h"
#include "CpVersion.h"
#include "RegIO.h"



const static TCHAR* szPathCommon[] = // 'nType' value
{
	_T("9"),	// 배열 크기
		_T("(root)"),
		_T("Common"),
		_T("(root)"),
		_T("(root)"),
		_T("Lisp"),
		_T("Common"),
		_T("Common"),
		_T("Info"),
		_T("Libr"),
		NULL
};
const static TCHAR* szPathACAD[] = // 'nVer' value ( CP )
{
	    _T("8"),	// 배열 크기
		_T("R14"),
		_T("R15"),
		_T("R16"),
		_T("R17"),
		_T("R18"),
		_T("R19"),
		_T("2026"),
		NULL
};



extern CString GetHardDriveID();		//-- by iknow... 2007.1.9 --//
extern long getHardDriveComputerID(); 
extern CString GetHardDriveSerialNumber();

//////////////////////////////////////////////////////////////////////////

extern HINSTANCE _hdllInstance;

class CpVersion
{
public:
	CpVersion()
	{
	}
	~CpVersion()
	{
	}
	CString Type()		{ return CString(m_szType); }
	CString RegKey()	{  return CString(m_szRegKey); }
	CString Version()	{ return CString(m_szVersion); }

	void Init()
	{
		memset(m_szType, 0, sizeof(m_szType));
		memset(m_szRegKey, 0, sizeof(m_szRegKey));
		memset(m_szVersion, 0, sizeof(m_szVersion));

		TCHAR szFullPath[_MAX_PATH] = {0};
		TCHAR szBuf[_MAX_PATH] = {0};
		TCHAR *pDest = NULL;

		::GetModuleFileName(_hdllInstance, szFullPath, _MAX_PATH);	

		int nDepth = 5;	// 탐색 깊이 설정.
		pDest = _tcsrchr(szFullPath, _T('\\'));
		
	
		while(pDest)								// D:\CP LT 2005\R9\ Cp90Draw1.irx
		{							
			szFullPath[pDest-szFullPath] = _T('\0');	// D:\CP LT 2005\R9
			
			_tcscpy(szBuf, szFullPath);
			_tcscat(szBuf, _T("\\"));	
			_tcscat(szBuf, szPathCommon[2]);		// D:\CP LT 2005\R9\Common 
			_tcscat(szBuf, _T("\\"));					// D:\CP LT 2005\R9\Common\ 
			_tcscat(szBuf, STRING_VERSION_FNAME);	// D:\CP LT 2005\R9\Common\CpRegInfo.Dll

			
			CFileFind ff;

			if (ff.FindFile(szBuf))
			{
				//-- by iknow... 2006.5.11 --//
				// MBCS 및 UNICODE 모률의 공통 사용을 위해.. 파라미터를 MBCS 로 고정..
				// 각 ARX 등의 매개변수 문자열은 MBCS로 사용...
				typedef bool (*pFunc)(LPSTR, int);	
			
		
				HINSTANCE hDll = ::LoadLibrary(szBuf);
				if (hDll)
				{
					pFunc FuncPtr;

					FuncPtr = (pFunc)::GetProcAddress(hDll, "GetCpTypeString");	
					if (FuncPtr)
					{
						char szBuf[_MAX_PATH] = {0};
						FuncPtr(szBuf, _MAX_PATH);
						_tcscpy(m_szType, CA2T(szBuf));
					}

					FuncPtr = (pFunc)::GetProcAddress(hDll, "GetCpRegString");
					if (FuncPtr)
					{
						char szBuf[_MAX_PATH] = {0};
						FuncPtr(szBuf, _MAX_PATH);
						_tcscpy(m_szRegKey, CA2T(szBuf));
				
					}

					FuncPtr = (pFunc)::GetProcAddress(hDll, "GetCpVerString");
					if (FuncPtr)
					{
						char szBuf[_MAX_PATH] = {0};
						FuncPtr(szBuf, _MAX_PATH);
						_tcscpy(m_szVersion, CA2T(szBuf));
					}

					::FreeLibrary(hDll);
				}
				break;
			}
			pDest = _tcsrchr(szFullPath, _T('\\'));
			if (0 > --nDepth)	break;
		}
	}

private:
	TCHAR m_szType[_MAX_PATH];
	TCHAR m_szRegKey[_MAX_PATH];
	TCHAR m_szVersion[_MAX_PATH];
};

//////////////////////////////////////////////////////////////////////////


CpVersion* CpVersionInfo()	
{
	static CpVersion _Instance;
	static BOOL _bInitialized = FALSE;
	if (!_bInitialized)
	{
		_Instance.Init();
		_bInitialized = TRUE;
	}
	return &_Instance; 
}


//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2007.4.18 --// 비스타 UAC 지원을 위해 경로 체계 수정..
// ** 변경내용..
// acpxComnLocation  -> 삭제됨...
// acpxGetArxPath   ->		   acpxGetArxPathString ("\\R17" 문자열만 리턴.. exe 용 추가함수)
// GetSubPath    -> 수정됨.    GetSubPathString ("\\R17" 문자열만 리턴하도록)
// acpxProductPath -> (분리)   acpxLocation, acpxDataLocation(DataLocation 영향.)
// acpxLocation -> (분리)      acpxLocation(), acpxDataLocation() (DataLocation 영향.)

// GetCadpowerTypeString -> acpxProductName 변경..
// GetCadpowerRegPath	-> acpxProductKey 변경.
// GetCadpowerVersion -> acpxProductVersion 변경.
// GetCadpowerUsersRegPath  -> acpxUsersProductKey 변경.

// ** 구성내용.   (우선 설치시 사용... )
// acpxLocation				-> 프로그램 폴더안 경로 구하기.  ... acpxLocation 호출..
// acpxDataLocation			-> 쓰기 가능한 경로..			.... acpxDataLocation 호출..

// acpxLocation()  	  	-> 프로그램 설치경로.. 
// acpxDataLocation()  	-> 쓰기 가능 루트 경로..	... DataLocation 구하기..

//////////////////////////////////////////////////////////////////////////


//-- by iknow... 2006.6.21 --// 
// 상대경로 로 확인하는..LT여부 체크 함수...  
// arx레벨의 acprIsLT() 와 구분...
BOOL acpxIsLT()		
{
	CString strType = acpxProductType();
	if ( strType.CompareNoCase(_T("CP LT"))==0 || strType.CompareNoCase(_T("CP LT OEM"))==0)
		return TRUE;

	return FALSE;
}

// 상대 경로에 따라 적용되는 함수.  CpRegInfo..
CString acpxProductType()		{ return CpVersionInfo()->Type(); }
CString acpxProductKey()		{ return CpVersionInfo()->RegKey(); }
CString acpxProductVersion()	{ return CpVersionInfo()->Version(); }


// 상대 경로에 따라 적용되는 함수 확장...
CString acpxRegProductName()
{
	CString strRet(_T("Unknown Error !!!"));
	typedef bool (*pFunc)(LPSTR, int);	

	CString strModulePath = acpxLocation(2) + _T("\\") + STRING_VERSION_FNAME;
	HINSTANCE hDll = ::LoadLibrary(strModulePath);
	if (hDll)
	{
		pFunc FuncPtr;
		FuncPtr = (pFunc)::GetProcAddress(hDll, "GetCpRegNameString");	
		if (FuncPtr)
		{
			char szBuf[_MAX_PATH] = {0};
			FuncPtr(szBuf, _MAX_PATH);
			strRet = CA2T(szBuf);
		}
		::FreeLibrary(hDll);
	}
	return strRet;
}

CString acpxProductSnPol()
{
	CString strRet(_T("99"));
	typedef bool (*pFunc)(LPSTR, int);	

	CString strModulePath = acpxLocation(2) + _T("\\") + STRING_VERSION_FNAME;
	HINSTANCE hDll = ::LoadLibrary(strModulePath);
	if (hDll)
	{
		pFunc FuncPtr;
		FuncPtr = (pFunc)::GetProcAddress(hDll, "GetCpSnPolString");	
		if (FuncPtr)
		{
			char szBuf[_MAX_PATH] = {0};
			FuncPtr(szBuf, _MAX_PATH);
			strRet = CA2T(szBuf);
		}
		::FreeLibrary(hDll);
	}
	return strRet;
}

bool acpxProductFilterVal(int& nMgr, int& nPrd, int& nVer, int& nRel)
{
	bool bRet = false;
	typedef bool (*pFunc)(int&, int&, int&, int&);	

	CString strModulePath = acpxLocation(2) + _T("\\") + STRING_VERSION_FNAME;
	::OutputDebugString(strModulePath);
	
	
	
	HINSTANCE hDll = ::LoadLibrary(strModulePath);
	if (hDll)
	{
		pFunc FuncPtr;
		FuncPtr = (pFunc)::GetProcAddress(hDll, "GetAcFilterVal");	
		if (FuncPtr)
		{
			FuncPtr(nMgr, nPrd, nVer, nRel);
			bRet = true;
		}
		::FreeLibrary(hDll);
	}
	return bRet;
}

//-- by iknow... 2007.4.17 --// users 레지스트리 경로 추가..
CString acpxUsersProductKey()	{ return CString(_T(".DEFAULT\\")) + acpxProductKey(); }

//////////////////////////////////////////////////////////////////////////

// "\\R17" 형태로 리턴...
CString GetSubPathString(int nType, int nVersion)
{
	CString strResult, strPath, strVer;
	if ( nType > 0 && _ttoi(szPathCommon[0]) >= nType ) 
		strPath = szPathCommon[nType];
	else
		strPath = _T("(root)");
	if ( strPath.CompareNoCase(_T("(root)")) ) 
	{ 
		strResult += _T("\\");
		strResult += strPath; 
	}
	//CString str;
	//str.Format(_T("if ( nVersion > 0 && _ttoi(szPathACAD[0])=%d >= nVersion=%d )"), _ttoi(szPathACAD[0]), nVersion);
	//AfxMessageBox(str);
	if ( nVersion > 0 && _ttoi(szPathACAD[0]) >= nVersion ){
		
		strVer = szPathACAD[nVersion];
	}
	else
		strVer.Empty();


	if (strVer.GetLength() > 0)
	{ 
		strResult += _T("\\"); 
		strResult += strVer; 
	}
	return strResult;
}

//-- by iknow... 2005.6.23 --// // ARX 모듈만 사용...  컴파일러 버전에 따라 자동 지정
int CheckArxVersion(int nType, int nVer)
{
	#if	defined(_ACR15)
		if (nType == 3 && nVer == 0)	nVer = 2;	// for R15
	#elif defined(_ACR16)
		if (nType == 3 && nVer == 0)	nVer = 3;	// for R16
	#elif defined(_ACR17)
		if (nType == 3 && nVer == 0)	nVer = 4;	// for R17
	#elif defined(_ACR18)
		if (nType == 3 && nVer == 0)	nVer = 5;	// for R18
	#elif defined(_ACR19)
		if (nType == 3 && nVer == 0)	nVer = 6;	// for R19
	#elif defined(_ACR23)
		if (nType == 3 && nVer == 0)	nVer = 7;	// for R22
	#endif
	
	return nVer;
}

CString acpxLocation(int nType, int nVer)
{
	int nVerNew = CheckArxVersion(nType, nVer);
			
	// GetSubPathString -> "\\Common" 형태...
	CString strSub = GetSubPathString(nType, nVerNew);
	if (strSub.IsEmpty() || strSub ==_T("(root)"))
		return acpxLocation();	
	else
		return acpxLocation() + strSub;
}

CString acpxDataLocation(int nType, int nVer)
{
	int nVerNew = CheckArxVersion(nType, nVer);
	// GetSubPathString -> "\\Common" 형태...
	CString strSub = GetSubPathString(nType, nVerNew);
	if (strSub.IsEmpty() || strSub ==_T("(root)"))
		return acpxDataLocation();
	else
		return acpxDataLocation() + strSub;
}

// exe 모듈(등록...)에서 사용.  "\\R17"
CString acpxGetArxPathString(CPX::AcRel rRel)
{
	int nVer;
	switch (rRel)
	{
	case CPX::r14 : nVer = 1;	break;
	case CPX::r15 : nVer = 2;	break;
	case CPX::r16 : nVer = 3;	break;
	case CPX::r17 :	nVer = 4;	break;
	case CPX::r18 :	nVer = 5;	break;
	case CPX::r19 :	nVer = 6;	break;
	case CPX::r26 :	nVer = 7;	break;
	default : nVer = 4;
	}
	return GetSubPathString(3, nVer);
}

//////////////////////////////////////////////////////////////////////////

CString GetRegString(LPCTSTR lpszKey, LPCTSTR lpszName, HKEY hkOpenKey, BOOL bNoCreate)
{

	CString buf;
	RegKey rKey(lpszKey, hkOpenKey, bNoCreate);
	if (HKEY(rKey))		
		buf = rKey.GetString(lpszName);
	return buf;
}

void SetRegString(LPCTSTR lpszKey, LPCTSTR lpszName, LPCTSTR lpszVal, HKEY hkOpenKey, BOOL bNoCreate)
{
	RegKey rKey(lpszKey, hkOpenKey, bNoCreate);
	if (HKEY(rKey))		
		rKey.SetValue(lpszName, lpszVal);	
}

DWORD GetRegDword(LPCTSTR lpszKey, LPCTSTR lpszName, HKEY hkOpenKey, BOOL bNoCreate)
{
	DWORD dwTmp = (DWORD)0;
	RegKey rKey(lpszKey, hkOpenKey, bNoCreate);
	if (HKEY(rKey))		
		dwTmp = rKey.GetDword(lpszName);
	return dwTmp;
}

void SetRegDword(LPCTSTR lpszKey, LPCTSTR lpszName, DWORD dwVal, HKEY hkOpenKey, BOOL bNoCreate)
{
	RegKey rKey(lpszKey, hkOpenKey, bNoCreate);
	if (HKEY(rKey))		
		rKey.SetValue(lpszName, dwVal);	
}

//////////////////////////////////////////////////////////////////////////

// 별도의 모듈 작업 없이 설치시 설정으로 여러가지 버전 사용이 가능하도록 함.
// 레지스트리 조작을 힘들게 하기 위해 몇가지 작업 추가..


//-- by iknow... 2006.6.2 --// MBCS로 유지..
BYTE acpxIDCharacter(int nPos)	//	TCHAR acpxIDCharacter(int nPos)
{
	LPSTR pszSerial = strdup(CT2A((LPCTSTR)GetHardDriveSerialNumber()));
	int nLen = strlen(pszSerial);
	if (nLen>0)
	{
		if(nPos>nLen)
			nPos%=nLen;
		return pszSerial[nPos];
	}
	return 0x6E;	// 110 정도가 적당...
	//CString strSn = GetHardDriveSerialNumber();
	//int nLen = strSn.GetLength();
	//if (nLen>0)
	//{
	//	if(nPos>nLen)
	//		nPos%=nLen;
	//	return strSn.GetAt(nPos);
	//}
	//return 110;
}

CString acpxHddID()			{ return GetHardDriveID(); }				//-- by iknow... 2007.1.9 --// 추가..
//long acpxHddIdNum()			{ return getHardDriveComputerID(); }  // 2007.1 x64 Migration
CString acpxHddSnString()	{ return GetHardDriveSerialNumber(); }



//-- by iknow... 2007.3.12 --// 문자열 처리 제외..
//
//// 권한코드 발급전 이름 : 
//// CADPOWER 2006 시험판, CADPOWER 2006 미등록 버전. CADPOWER 2006 교육용 미등록 버전....
//CString acpxTitleName()
//{
//	CString buf;
//	RegKey rKey(acpxProductKey(), HKEY_LOCAL_MACHINE);
//	if (HKEY(rKey))		
//		buf = rKey.GetEncodeString(_T("SYSDAT02"), acpxIDCharacter(4));
//// 비어있거나, 적거나, 바뀐경우
//	if ( buf.IsEmpty() || 5 > buf.GetLength() || buf.FindOneOf(_T("!@#$%^;?/"))!=-1 )
//		buf.Empty();
//	return buf;
//}
//
//void acpxSetTitleName(LPCTSTR strVal)
//{
//	CString buf(strVal);
//	RegKey rKey(acpxProductKey(), HKEY_LOCAL_MACHINE);
//	if (HKEY(rKey))		
//		rKey.SetEncodeString(_T("SYSDAT02"), buf.GetBuffer(128), acpxIDCharacter(4));
//	buf.ReleaseBuffer();
//}
//
//// 권한코드 발급후 이름 : 교육용 버전 은 등록을 해도. 계속 교육용..
//CString acpxRegProductName()
//{
//	CString buf;
//	RegKey rKey(acpxProductKey(), HKEY_LOCAL_MACHINE);
//	if (HKEY(rKey))		
//		buf = rKey.GetEncodeString(_T("SYSDAT03"), acpxIDCharacter(6));
//	// 비어있거나, 적거나, 바뀐경우
//	if ( buf.IsEmpty() || 5 > buf.GetLength() || buf.FindOneOf(_T("!@#$%^;?/"))!=-1 )
//		buf.Empty();
//	return buf;
//}
//
//void acpxSetRegProductName(LPCTSTR strVal)
//{
//	CString buf(strVal);
//	RegKey rKey(acpxProductKey(), HKEY_LOCAL_MACHINE);
//	if (HKEY(rKey))		
//		rKey.SetEncodeString(_T("SYSDAT03"), buf.GetBuffer(128), acpxIDCharacter(6));
//	buf.ReleaseBuffer();
//}

//////////////////////////////////////////////////////////////////////////

//-- by iknow... 2007.3.13 --//  SetRegString...FALSE for UAC
CString acpxLocation()						
	{ return GetRegString(acpxProductKey(), _T("Location"), HKEY_LOCAL_MACHINE, TRUE);}
void	acpxSetLocation(LPCTSTR strVal)		
	{ return SetRegString(acpxProductKey(), _T("Location"), strVal, HKEY_LOCAL_MACHINE, FALSE); }
CString acpxDataLocation()						
	{ return GetRegString(acpxProductKey(), _T("DataLocation"), HKEY_LOCAL_MACHINE, TRUE);}
void	acpxSetDataLocation(LPCTSTR strVal)		
	{ return SetRegString(acpxProductKey(), _T("DataLocation"), strVal, HKEY_LOCAL_MACHINE, FALSE); }
CString acpxProductName()					
	{ return GetRegString(acpxProductKey(), _T("ProductName"), HKEY_LOCAL_MACHINE, TRUE); }
void	acpxSetProductName(LPCTSTR strVal)	
	{ return SetRegString(acpxProductKey(), _T("ProductName"), strVal, HKEY_LOCAL_MACHINE, FALSE); }
CString acpxRevision()						
	{ return GetRegString(acpxProductKey(), _T("Revision"), HKEY_LOCAL_MACHINE, TRUE); }
void	acpxSetRevision(LPCTSTR strVal)		
	{ return SetRegString(acpxProductKey(), _T("Revision"), strVal, HKEY_LOCAL_MACHINE, FALSE); }
CString acpxPatch()							
	{ return GetRegString(acpxProductKey(), _T("Patch"), HKEY_LOCAL_MACHINE, TRUE); }
void	acpxSetPatch(LPCTSTR strVal)		
	{ return SetRegString(acpxProductKey(), _T("Patch"), strVal, HKEY_LOCAL_MACHINE, FALSE); }
CString acpxPMRegKey()						
	{ return GetRegString(acpxProductKey(), _T("PMRegKey"), HKEY_LOCAL_MACHINE, TRUE); }
void	acpxSetPMRegKey(LPCTSTR strVal)		
	{ return SetRegString(acpxProductKey(), _T("PMRegKey"), strVal, HKEY_LOCAL_MACHINE, FALSE); }
DWORD	acpxSubProduct()					
	{ return GetRegDword(acpxProductKey(), _T("SubProduct"), HKEY_LOCAL_MACHINE, TRUE); }
void	acpxSetSubProduct(DWORD dwVal)		
	{ return SetRegDword(acpxProductKey(), _T("SubProduct"), dwVal, HKEY_LOCAL_MACHINE, FALSE); }
DWORD	acpxSupportType()					
	{ return GetRegDword(acpxProductKey(), _T("SupportType"), HKEY_LOCAL_MACHINE, TRUE); }
void	acpxSetSupportType(DWORD dwVal)		
	{ return SetRegDword(acpxProductKey(), _T("SupportType"), dwVal, HKEY_LOCAL_MACHINE, FALSE); }

//-- by iknow... 2008.4.18 --// 
// 권한등록시 UAC 제한없는 권한처리를 위해..
// HKEY_USERS 사용이 x64 에서 제한되어 HKEY_CURRENT_USER 로 이동...
CString acpxSerialNumber()	
	{ return GetRegString(acpxProductKey(), _T("SerialNumber"), HKEY_CURRENT_USER, TRUE); }
void	acpxSetSerialNumber(LPCTSTR strVal)	
	{ return SetRegString(acpxProductKey(), _T("SerialNumber"), strVal, HKEY_CURRENT_USER, FALSE); }
CString acpxAppCode1()						
	{ return GetRegString(acpxProductKey(), _T("ApplicationCode"), HKEY_CURRENT_USER, TRUE); }
void	acpxSetAppCode1(LPCTSTR strVal)		
	{ return SetRegString(acpxProductKey(), _T("ApplicationCode"), strVal, HKEY_CURRENT_USER, FALSE); }
CString acpxAppCode2()						
	{ return GetRegString(acpxProductKey(), _T("ApplicationCode1"), HKEY_CURRENT_USER, TRUE); }
void	acpxSetAppCode2(LPCTSTR strVal)		
	{ return SetRegString(acpxProductKey(), _T("ApplicationCode1"), strVal, HKEY_CURRENT_USER, FALSE); }
CString acpxAuthoCode()						
	{ return GetRegString(acpxProductKey(), _T("AuthorityCode"), HKEY_CURRENT_USER, TRUE); }
void	acpxSetAuthoCode(LPCTSTR strVal)	
	{ return SetRegString(acpxProductKey(), _T("AuthorityCode"), strVal, HKEY_CURRENT_USER, FALSE); }
CString acpxDefaultMenu()					
	{ return GetRegString(acpxProductKey(), _T("DefaultMenu"), HKEY_CURRENT_USER, TRUE); }
void	acpxSetDefaultMenu(LPCTSTR strVal)	
	{ return SetRegString(acpxProductKey(), _T("DefaultMenu"), strVal, HKEY_CURRENT_USER, FALSE); }
CString acpxInfoData()					
	{ return GetRegString(acpxProductKey(), _T("InfoData"), HKEY_CURRENT_USER, TRUE); }
void	acpxSetInfoData(LPCTSTR strVal)	
	{ return SetRegString(acpxProductKey(), _T("InfoData"), strVal, HKEY_CURRENT_USER, FALSE); }


//////////////////////////////////////////////////////////////////////////
