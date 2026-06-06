#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include <aced.h>
#include <rxregsvc.h>
#include <acutads.h>
#include <rxmfcapi.h>
#include "AcExtensionModule.h"

HINSTANCE _hdllInstance =NULL ;

void initApp();
void unloadApp();

extern "C" {
void DoorElevDraw();
void DoorSectionDraw();
}

void CpInitVar();

/////////////////////////////////////////////////////////////////////////////
// Define the sole extension module object.

AC_IMPLEMENT_EXTENSION_MODULE(theArxDLL);

//////////////////////////////////////////////////////////////
//
// MFC Initialization - DllMain will be called first once 
// the application loaded.
//
//////////////////////////////////////////////////////////////
extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH){
		_hdllInstance = hInstance;
        theArxDLL.AttachInstance(hInstance);
	}
	else if (dwReason == DLL_PROCESS_DETACH)
        theArxDLL.DetachInstance();  
	
	return 1;   // ok
}

//
// Entry point - called after DllMain() is called
//
extern "C" __declspec(dllexport)
AcRx::AppRetCode acrxEntryPoint(AcRx::AppMsgCode msg, void* p)
{
	switch( msg ) 
	{
	case AcRx::kInitAppMsg: 
		acrxDynamicLinker->unlockApplication(p);
		acrxDynamicLinker->registerAppMDIAware(p);	

		initApp();
		break;
	case AcRx::kUnloadAppMsg: 
		unloadApp();
		break;
	default:
		break;
	}
	return AcRx::kRetOK;
}

void initApp()
{
/*
   	acedRegCmds->addCommand( "CP10_DOOR2_COMMANDS", "_DoorElevDraw", "dod",	ACRX_CMD_MODAL, &DoorElevDraw); 
	acedRegCmds->addCommand( "CP10_DOOR2_COMMANDS", "_DoorSectDraw", "dsd",	ACRX_CMD_MODAL, &DoorSectDraw); 
*/
	acedRegCmds->addCommand( _T("CP10_DOOR2_COMMANDS"), _T("_DoorElevDraw"), _T("DoorElevDraw"),	ACRX_CMD_MODAL, &DoorElevDraw);		
	acedRegCmds->addCommand( _T("CP10_DOOR2_COMMANDS"), _T("_DoorSectionDraw"), _T("DoorSectionDraw"),	ACRX_CMD_MODAL, &DoorSectionDraw);	
	
	CpInitVar();
}


void unloadApp()
{
	
    acedRegCmds->removeGroup( _T("CP10_DOOR2_COMMANDS") );	
}


bool CheckFunction()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return false;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return false;
	}
	return true;
}
