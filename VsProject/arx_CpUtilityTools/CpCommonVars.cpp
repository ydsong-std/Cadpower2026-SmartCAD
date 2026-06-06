#include "stdafx.h"
#include "CpCommonVars.h"

//#include "CpRegistry.h"	//-- by iknow... 2006.6.9 --// Common의 Registry.h 로 통합..

CString	gapRegRoot;
CString	gapRootPath;

BOOL CpInit();
BOOL CpExistFolder(CString strFolder);

//-- by iknow... 2005.7.6 --//
//CString CpGetRootPath();

BOOL CpInit()
{
	//-- by iknow... 2005.7.6 --//
	gapRegRoot=acpxProductKey();
	gapRootPath=acpxLocation();


	//gapRegRoot=CP_REG_ROOT;
	//gapRootPath="";
	//gapRootPath=CpGetRootPath();

//임시
//gapRootPath = "D:\\Project\\Cospec\\CpImage-LT\\bin";

	if(!CpExistFolder(gapRootPath)){
		ads_printf(_T("\n설치 폴더가 올바르지 않습니다.")); 
		return FALSE;
	}	

	return TRUE;
}


//-- by iknow... 2005.7.6 --//
//CString CpGetRootPath()
//{
//	CRegistry reg;	
//	CString szPath;
//	
//	reg.Open(HKEY_LOCAL_MACHINE,CP_REG_ROOT);	
//	reg.ReadString("Location",szPath);
//
//	return szPath;	
//}

BOOL CpExistFolder(CString strFolder)
{
	CFileFind find;

	if(find.FindFile(strFolder)) return TRUE;
	return FALSE;
}
