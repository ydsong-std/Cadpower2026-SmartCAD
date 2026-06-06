// Arx.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include <aced.h>
#include <rxregsvc.h>
#include <acutads.h>
#include <rxmfcapi.h>
#include <AcExtensionModule.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//
//	Note!
//
//		If this DLL is dynamically linked against the MFC
//		DLLs, any functions exported from this DLL which
//		call into MFC must have the AFX_MANAGE_STATE macro
//		added at the very beginning of the function.
//
//		For example:
//
//		extern "C" BOOL PASCAL EXPORT ExportedFunction()
//		{
//			AFX_MANAGE_STATE(AfxGetStaticModuleState());
//			// normal function body here
//		}
//
//		It is very important that this macro appear in each
//		function, prior to any calls into MFC.  This means that
//		it must appear as the first statement within the 
//		function, even before any object variable declarations
//		as their constructors may generate calls into the MFC
//		DLL.
//
//		Please see MFC Technical Notes 33 and 58 for additional
//		details.
//
AC_IMPLEMENT_EXTENSION_MODULE(theArxDLL);

//extern void CallWMod1();
extern "C" void WallModify1();
//extern void CallWMod2();
extern "C" void WallModify2();
//extern void CallWOT();
extern "C" void WallOpenTrim2();

void _add_Command()
{
	acedRegCmds->addCommand( _T("CP95_WALLMOD_COMMANDS"), _T("_WallModify1"), _T("WallModify1"),
  				ACRX_CMD_MODAL, &WallModify1);// &CallWMod1);
  acedRegCmds->addCommand( _T("CP95_WALLMOD_COMMANDS"), _T("_WallModify2"), _T("WallModify2"),
  				ACRX_CMD_MODAL, &WallModify2);// &CallWMod2);
  acedRegCmds->addCommand( _T("CP95_WALLMOD_COMMANDS"), _T("_WallOpenTrim2"), _T("WallOpenTrim2"),
  				ACRX_CMD_MODAL, &WallOpenTrim2);// &CallWOT);
}

void _remove_Command()
{
	acedRegCmds->removeGroup( _T("CP95_WALLMOD_COMMANDS") );
}

//
// Entry point - called after DllMain() is called
//
extern "C" __declspec(dllexport)
AcRx::AppRetCode acrxEntryPoint(AcRx::AppMsgCode msg, void* p)
{
	switch (msg) {
	case AcRx::kInitAppMsg: 
		acrxRegisterAppMDIAware(p);
		acrxUnlockApplication(p);
		_add_Command();
		break;
	case AcRx::kUnloadAppMsg: 
		_remove_Command();
		break;
	default:
		break;
	}
	return AcRx::kRetOK;
}

//////////////////////////////////////////////////////////////
//
// MFC Initialization - DllMain will be called first once 
// the application loaded.
//
//////////////////////////////////////////////////////////////

HINSTANCE _hdllInstance =NULL ;	//-- by iknow... 2005.5.12 --//  refactoring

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
