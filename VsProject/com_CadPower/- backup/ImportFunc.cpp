// made by lado

#include "StdAfx.h"
#include "ImportFunc.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"


//int CpCallWizard(int selection, LPCTSTR serialNumber, LPCTSTR productName, int nValidDay)
//{
//	//-- by iknow... 2006.5.16 --//
//	CString strPath = acpxProductPath(2) + _T("\\") + LOCKMODULE;
//
//	typedef int (*CallFunc)(int, LPCTSTR, LPCTSTR, int);
//
//	HINSTANCE hDll = NULL;
//	hDll = ::LoadLibrary(strPath);
//	if (!hDll) return -100;
//
//	CallFunc lpCallFunc;
//	lpCallFunc = (CallFunc)::GetProcAddress(hDll, _T("CpCallWizard")); //Unicode 2006.05
//	if (!lpCallFunc) {
//		::FreeLibrary(hDll);
//		return -101;
//	}
//
//	selection += (SCRAMBLE_KEY_PCODE + SCRAMBLE_KEY_VNUM)*10;
//	if (nValidDay == 30) nValidDay = 1;
//	else if (nValidDay == 60) nValidDay = 2;
//	
//	SYSTEMTIME systime;
//	::GetLocalTime(&systime); // lock module에서 얻어내는 값과 최대한 가깝게 하기 위해 여기서 호출한다.
//	int add = (int)systime.wDay;
//	add = add % SCRAMBLE_KEY_VNUM + SCRAMBLE_KEY_PCODE;
//	add = (-2)^add;
//
//	int code = lpCallFunc(selection, serialNumber, productName, nValidDay);
//
//	::FreeLibrary(hDll);
//
//	code = code - add;
//	return code;
//}
