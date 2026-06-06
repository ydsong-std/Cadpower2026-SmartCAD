#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "ads.h"
#include "adslib.h"


//#include "CpVersion.h" // added by lado
//#include "common.h"


//CString	gcpRootPath;
//CString	gcpSlidePath;
//CString	gcpSlbName;
//CString gcpBlockPath;
//CString gcpDataPath;
//CString	gcpRegRoot;
HKEY	gcpHKEY;

//CString CpGetRootPath();

void CpInitVar()
{
	gcpHKEY		=  HKEY_CURRENT_USER;
	//gcpRegRoot   = "SOFTWARE\\NCP\\CP\\R10.0";
	//gcpRegRoot   = acpxProductKey(); // modified by lado
	//gcpRootPath	 = CpGetRootPath();
	//gcpRootPath	 = acpxDataLocation(); // modified by lado
	//gcpSlidePath = gcpRootPath+"\\Common";
	//gcpSlidePath = acpxLocation(7); // modified by lado
	//gcpSlbName	 = acpxLocation(7) + _T("\\cpx"); 
	//gcpBlockPath = gcpRootPath+"\\Info\\Symb";
	//gcpBlockPath = acpxDataLocation(8)+_T("\\Symb"); // modified by lado 
	//gcpDataPath  = gcpRootPath+"\\Info";	
	//gcpDataPath  = acpxDataLocation(8); // modified by lado
}


//CString CpGetRootPath()
//{
//	CRegistry reg;	
//	CString szPath;
//	
//	reg.Open(HKEY_LOCAL_MACHINE,gcpRegRoot);	
//	reg.ReadString(_T("Location"),szPath); 
//
//	return szPath;	
//}


CString CpGetDefaultLayer(const TCHAR* szCode) 
{
	// x64...
	CString strTemp;
	setlayer(szCode, strTemp.GetBuffer(_MAX_PATH));
	strTemp.ReleaseBuffer();	
	return strTemp;
}
