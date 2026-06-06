#include "stdafx.h"
#include "CpCommonVars.h"

void FileNameChange();
void FileNameChange()
{
	CString strExeName;
	//-- by iknow... 2005.7.6 --//
	strExeName = acpxLocation() + _T("\\CpRename.exe");
	//strExeName = gapRootPath + "\\CpRename.exe";
	ShellExecute(NULL,_T("open"),strExeName,NULL,NULL,SW_SHOWNORMAL); 
}