#include "stdafx.h"
#include "getapppath.h"
//#include "cpReg.h" // blocked by lado

CString getAppPath(CString moduleName)
{
	HMODULE hModule;
	if (moduleName.IsEmpty()) 
		hModule = ::GetModuleHandle(NULL); // handle of current module
	else hModule = ::GetModuleHandle(moduleName); // handle of current module
	ASSERT(hModule != 0);

	CString strExeFileName;
	VERIFY(::GetModuleFileName(hModule, strExeFileName.GetBuffer(_MAX_PATH), 
	  _MAX_PATH));
	strExeFileName.ReleaseBuffer();

	TCHAR Drive[_MAX_DRIVE]; // Unicode 2006.05
	TCHAR Path[_MAX_PATH]; // Unicode 2006.05
	TCHAR Filename[_MAX_FNAME]; // Unicode 2006.05
	TCHAR Ext[_MAX_EXT]; // Unicode 2006.05
	_tsplitpath(strExeFileName, Drive, Path, Filename, Ext); // Unicode 2006.05

	return CString(Drive)+CString(Path); // has trailing backslash
}

CString getAppPath(void)
{
	return getAppPath(_T("")); // Unicode 2006.05
}
/*
CString getCadpowerLocation()
{
	CPReg cpReg;
	CString path = cpReg.Location();
	if (path.IsEmpty()) return path;
	if (path.Right(1) != "\\") path += "\\";
	return path;
}*/ // blocked by lado