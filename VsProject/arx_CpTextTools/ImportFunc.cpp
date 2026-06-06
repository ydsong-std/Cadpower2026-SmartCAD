// made by lado

#include "stdafx.h"
#include "ImportFunc.h"
//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"


int ColorSelect(UINT& ColorIndex, BOOL LogicalColor, UINT LayerColor, UINT BlockColor)
{
	typedef int (*CallFunc) (UINT&, BOOL, UINT, UINT);

	CString strPath = acpxLocation(2) + _T("\\ColorSelect.dll"); 

	HINSTANCE hDll = NULL;
	hDll = ::LoadLibrary(strPath);
	if (!hDll) return 0;
	CallFunc pFunc = NULL;
	pFunc = (CallFunc)::GetProcAddress(hDll, "ColorSelect");
	if (!pFunc) { ::FreeLibrary(hDll); return 0; }

	int ret = pFunc(ColorIndex, LogicalColor, LayerColor, BlockColor);

	::FreeLibrary(hDll);
	return ret;
}