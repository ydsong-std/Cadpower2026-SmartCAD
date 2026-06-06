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

//-- by iknow... 2007.4.18 --//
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


//-- by iknow... 2007.4.18 --//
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
	TCHAR temp[30];	

	setlayer(szCode, temp);
	szTemp = temp;		// x64...

	return szTemp;
}
