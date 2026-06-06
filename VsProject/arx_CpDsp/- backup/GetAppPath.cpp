#include "stdafx.h"
#include "getapppath.h"

CString getAppPath(CString moduleName)
{
	HMODULE hModule = ::GetModuleHandle(moduleName); // handle of current module
	ASSERT(hModule != 0);

	TCHAR Drive[_MAX_DRIVE];	// Unicode 2006.05
	TCHAR Path[_MAX_PATH];	// Unicode 2006.05
	TCHAR Filename[_MAX_FNAME];	// Unicode 2006.05
	TCHAR Ext[_MAX_EXT];	// Unicode 2006.05

	CString strExeFileName;
	VERIFY(::GetModuleFileName(hModule, strExeFileName.GetBuffer(_MAX_PATH), 
	  _MAX_PATH));

/*	char chExeFileName[_MAX_PATH];
	VERIFY(::GetModuleFileName(hModule, chExeFileName, _MAX_PATH));*/

	strExeFileName.ReleaseBuffer();
	_tsplitpath(strExeFileName, Drive, Path, Filename, Ext);	// Unicode 2006.05

	return CString(Drive)+CString(Path); // has trailing backslash
}

CString getAppPath(void)
{
HMODULE hModule = ::GetModuleHandle(NULL); // handle of current module
	ASSERT(hModule != 0);

	CString strExeFileName;
	VERIFY(::GetModuleFileName(hModule, strExeFileName.GetBuffer(_MAX_PATH), 
	  _MAX_PATH));
	strExeFileName.ReleaseBuffer();

	TCHAR Drive[_MAX_DRIVE];	// Unicode 2006.05
	TCHAR Path[_MAX_PATH];	// Unicode 2006.05
	TCHAR Filename[_MAX_FNAME];	// Unicode 2006.05
	TCHAR Ext[_MAX_EXT];	// Unicode 2006.05
	_tsplitpath(strExeFileName, Drive, Path, Filename, Ext);	// Unicode 2006.05

	return CString(Drive)+CString(Path); // has trailing backslash
}
