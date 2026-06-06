#include "stdafx.h"
#include <aced.h>
#include <rxregsvc.h>
#include <acutads.h>
#include <rxmfcapi.h>
#include "AcExtensionModule.h"



HINSTANCE _hdllInstance =NULL ;

void initApp();
void unloadApp();

extern void cmdChangeDynBlocks();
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

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		_hdllInstance = hInstance;	//-- by iknow... 2005.5.12 --//  refactoring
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

	acedRegCmds->addCommand(_T("CP10_DYNBLOCK_COMMANDS"), _T("_DynBlockMgr"), _T("DynBlockMgr"), ACRX_CMD_MODAL, cmdChangeDynBlocks);
}


void unloadApp()
{
    acedRegCmds->removeGroup( _T("CP10_DYNBLOCK_COMMANDS") );
}




