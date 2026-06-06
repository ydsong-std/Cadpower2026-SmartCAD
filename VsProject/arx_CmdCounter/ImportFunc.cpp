// made by lado

#include "StdAfx.h"
#include "ImportFunc.h"
//#include "CpVersion.h"	//-- by iknow... 2004.12.10 --//	refactoring...

//-- by iknow... 2005.7.6 --//
//#ifdef _LT
//#define LOCKMODULE _T("CPINFOLT.DLL")
//#define COSPEC_PRODUCT_CODE 2
//#define CP_VERSION_NUMBER	3
//#else
//#define LOCKMODULE _T("CPINFO.DLL")
//#define COSPEC_PRODUCT_CODE 1
//#define CP_VERSION_NUMBER	11		//-- by iknow... 2004.07.07 --// 4 CP2005
//#endif
//
//int CheckAuthorization(int nType, int nValidDay)
//{
//	CString strPath = acpxLocation(2) + _T("\\") + LOCKMODULE;
//
//	typedef int (*CallFunc)(int, int);
//
//	HMODULE hDll = NULL;
//	hDll = ::LoadLibrary(strPath);
//	if (!hDll) return -100;
//
//	CallFunc lpCallFunc;
//	lpCallFunc = (CallFunc)::GetProcAddress(hDll, "CheckAuthorization");
//	if (!lpCallFunc) {
//		::FreeLibrary(hDll);
//		return -101;
//	}
//	
//	nType += (COSPEC_PRODUCT_CODE + CP_VERSION_NUMBER)*10;
//	if (nValidDay == 30) nValidDay = 1;
//	else if (nValidDay == 60) nValidDay = 2;
//
//	SYSTEMTIME systime;
//	::GetLocalTime(&systime); // lock module에서 얻어내는 값과 최대한 가깝게 하기 위해 여기서 호출한다.
//	int add = (int)systime.wDay;
//	add = add % CP_VERSION_NUMBER + COSPEC_PRODUCT_CODE;
//	add = (-2)^add;
//
//	int code = lpCallFunc(nType, nValidDay);
//
//	::FreeLibrary(hDll);
//
//	code -= add;
//	if (code > 0) code %= 100;
//	return code;
//}
//
//#undef LOCKMODULE
//#undef COSPEC_PRODUCT_CODE
//#undef CP_VERSION_NUMBER




int CallCpHelp(LPCTSTR lpszCommand, LPCTSTR lpszPath)
{
	//-- by iknow... 2006.7.4 --//	MBCS, UNICODE 혼용하므로 LPCSTR
	typedef int (*CallFunc) (LPCSTR, LPCSTR);	

	CString dllPath = acpxDataLocation(3) + _T("\\CallCpHelp.dll");
	CString path;
	if (lpszPath) path = lpszPath;
	else path = acpxLocation() + _T("\\") + HELP_FILE_NAME;

	HINSTANCE hModule = ::LoadLibrary(dllPath);
	if (!hModule) return -1;

	CallFunc lpCallFunc = (CallFunc) ::GetProcAddress(hModule, "CallCpHelp");
	if (!lpCallFunc) { ::FreeLibrary(hModule); return -1; }

	int ret = lpCallFunc(CT2A(lpszCommand), CT2A(path));	//-- by iknow... 2006.7.4 --//	MBCS, UNICODE 혼용하므로 LPCSTR

	::FreeLibrary(hModule);
	return ret;
}

#undef CHMFILE