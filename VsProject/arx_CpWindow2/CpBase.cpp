#include "stdafx.h"	//-- by iknow... 2004.01.28 --//

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "ads.h"
//#include "adslib.h"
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
	//gcpSlbName	 = acpxLocation(7)+_T("\\cpx");     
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
	CString szTemp;
	// x64...
	setlayer(szCode, szTemp.GetBuffer(_MAX_PATH));
	szTemp.ReleaseBuffer();
	//TCHAR temp[30];
	//setlayer(szCode, temp);
	//szTemp.Format(_T("%s"),temp); 

	return szTemp;
}
