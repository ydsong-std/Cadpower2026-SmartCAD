#include "stdafx.h"
#include "ApCommonVars.h"
//#include "ApRegistry.h"	//-- by iknow... 2006.6.9 --// Common의 Registry.h 로 통합..

//CString	gapRegRoot;
//CString	gapRootPath;
CString	gapImageRootPath;
CString	gapImageTempPath;
//BOOL	gapIsLT;

APINSERTIMAGEINFO gapImageInfo;


BOOL ApInit();
BOOL ApExistFolder(CString strFolder);


//-- by iknow... 2005.7.6 --//
//CString ApGetRootPath();

BOOL ApInit()
{
	//gapRegRoot=acpxProductKey();
	//gapRootPath=acpxLocation();
	//gapRegRoot=AP_REG_ROOT;
	//gapRootPath="";
	//gapRootPath=ApGetRootPath();


//-- by iknow... 2005.7.4 --//
//임시
//gapRootPath = "D:\\Project\\NCP\\CpImage-LT\\bin";

	if(!ApExistFolder(acpxDataLocation())){
		ads_printf(_T("\n설치 폴더가 올바르지 않습니다."));	
		return FALSE;
	}

	gapImageRootPath = acpxDataLocation() + _T("\\Image");	
	gapImageTempPath = acpxDataLocation() + _T("\\Temp");	

	if(!ApExistFolder(gapImageRootPath)){
//-- by iknow... 2005.10.5 --// 없으면 만들것.
//		ads_printf(_T("\n설치 폴더가 올바르지 않습니다."));	
//		return FALSE;
		::CreateDirectory(gapImageRootPath, NULL);
	}

	if(!ApExistFolder(gapImageTempPath)){
//-- by iknow... 2005.10.5 --// 없으면 만들것.
//		ads_printf(_T("\n설치 폴더가 올바르지 않습니다."));	
//		return FALSE;
		::CreateDirectory(gapImageTempPath, NULL);
	}

//-- by iknow... 2005.7.10 --//
	//gapIsLT = acprIsLT();
//	CString strVer;
//	strVer=xacGetVersion();
////	ads_printf("\nver:%s",strVer);
//	if(strVer.GetLength()>0)  gapIsLT=FALSE;
//	else gapIsLT=TRUE;

	return TRUE;
}

//-- by iknow... 2005.7.6 --//
//CString ApGetRootPath()
//{
//	CRegistry reg;	
//	CString szPath;
//	
//	reg.Open(HKEY_LOCAL_MACHINE,AP_REG_ROOT);	
//	reg.ReadString("Location",szPath);
//
//	return szPath;	
//}

BOOL ApExistFolder(CString strFolder)
{
	CFileFind find;

	if(find.FindFile(strFolder)) return TRUE;
	return FALSE;
}
