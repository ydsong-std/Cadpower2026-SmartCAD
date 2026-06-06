//-- by iknow... 2003.08.01 --//

#include "stdafx.h"
#include "ImportFunc.h"
//#include "CpVersion.h"


#define	MODULENAME _T("CpDataMgr.irx")	

Acad::ErrorStatus dealDimStyleStuff(AcDbDatabase* pSourceDB, AcDbDimStyleTableRecord* pSourceRcd,
									AcDbDatabase* pTargetDB, bool bOverwrite)
{
	CString strFile = acpxDataLocation(3) + _T("\\") + MODULENAME;	
	Acad::ErrorStatus es = Acad::eNotApplicable;

	typedef Acad::ErrorStatus (*CallFunc) (AcDbDatabase* , AcDbDimStyleTableRecord* , AcDbDatabase* , bool);
	HMODULE hModule = ::LoadLibrary(strFile);
	if (hModule)
	{
		CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "dealDimStyleStuff");
		if (pFunc)
			es = pFunc(pSourceDB, pSourceRcd, pTargetDB, bOverwrite);
		::FreeLibrary(hModule);
	}
	return es;
}

Acad::ErrorStatus copySymbolTableRecord(AcDbSymbolTableRecord* pTarget, AcDbSymbolTableRecord* pSource)
{
	CString strFile = acpxDataLocation(3) + _T("\\") + MODULENAME;	
	Acad::ErrorStatus es = Acad::eNotApplicable;

	typedef Acad::ErrorStatus (*CallFunc) (AcDbSymbolTableRecord* , AcDbSymbolTableRecord*);
	HMODULE hModule = ::LoadLibrary(strFile);
	if (hModule)
	{
		CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "copySymbolTableRecord");
		if (pFunc)
			es = pFunc(pTarget, pSource);
		::FreeLibrary(hModule);
	}
	return es;
}
