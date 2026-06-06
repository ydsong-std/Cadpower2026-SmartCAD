#include "StdAfx.h"
#include "stdarx.h"
//#include "CpVersion.h"


//-- by iknow... 2005.7.6 --//
//#ifdef _LT
//#define MODULENAME	"CpUserInfoLT.dll"
//
//#else
//#define MODULENAME	"CpUserInfo.dll"
//#endif


int CallAboutCP(void)
{
	TCHAR path[_MAX_PATH]; 
	_stprintf(path, _T("%s\\%s"), acpxLocation(2), USER_MODULE_NAME); 

	typedef int (*CallFunc) (int);
	HINSTANCE hModule = ::LoadLibrary(path);
	if (!hModule) return false;
	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "CallAboutCP");
	if (!pFunc) {
		::FreeLibrary(hModule);
		return 0;
	}
	int ret = pFunc (0);
	::FreeLibrary(hModule);

	return ret;
}
