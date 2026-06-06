#include "stdafx.h"			//-- by iknow... 2004.01.28 --//
#include <aced.h>
#include <rxregsvc.h>
#include <acutads.h>
#include <rxmfcapi.h>
#include "AcExtensionModule.h"

HINSTANCE _hdllInstance =NULL ;

void initApp();
void unloadApp();
void CpInitVar();

extern "C" {
void WindowSlidingElevDraw();
void WindowProjectElevDraw();
void WindowSlidingFixElevDraw();
void WindowFixSlidingElevDraw();
void WindowCurtainWallElevDraw();
void WindowSectionDraw();
void WindowElevDraw();
}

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
  acedRegCmds->addCommand( "CP10_WINDOW2_COMMANDS", "_WindowSlidingElevDraw",	  "swe",	ACRX_CMD_MODAL, &WindowSlidingElevDraw); 
  acedRegCmds->addCommand( "CP10_WINDOW2_COMMANDS", "_WindowProjectElevDraw",	  "pwe",	ACRX_CMD_MODAL, &WindowProjectElevDraw); 
  acedRegCmds->addCommand( "CP10_WINDOW2_COMMANDS", "_WindowSlidingFixElevDraw", "sfe",	ACRX_CMD_MODAL, &WindowSlidingFixElevDraw); 
  acedRegCmds->addCommand( "CP10_WINDOW2_COMMANDS", "_WindowFixSlidingElevDraw", "fse",	ACRX_CMD_MODAL, &WindowFixSlidingElevDraw); 
  acedRegCmds->addCommand( "CP10_WINDOW2_COMMANDS", "_WindowCurtainWallElevDraw","cwe",	ACRX_CMD_MODAL, &WindowCurtainWallElevDraw); 
  acedRegCmds->addCommand( "CP10_WINDOW2_COMMANDS", "_WindowSectDraw",	          "dsw",	ACRX_CMD_MODAL, &WindowSectDraw); 
*/

  acedRegCmds->addCommand( _T("CP10_WINDOW2_COMMANDS"), _T("_WindowSlidingElevDraw"),	  _T("WindowSlidingElevDraw"),	    ACRX_CMD_MODAL, &WindowSlidingElevDraw); 
  acedRegCmds->addCommand( _T("CP10_WINDOW2_COMMANDS"), _T("_WindowProjectElevDraw"),	  _T("WindowProjectElevDraw"),	    ACRX_CMD_MODAL, &WindowProjectElevDraw);  
  acedRegCmds->addCommand( _T("CP10_WINDOW2_COMMANDS"), _T("_WindowSlidingFixElevDraw"), _T("WindowSlidingFixElevDraw"),	ACRX_CMD_MODAL, &WindowSlidingFixElevDraw);  
  acedRegCmds->addCommand( _T("CP10_WINDOW2_COMMANDS"), _T("_WindowFixSlidingElevDraw"), _T("WindowFixSlidingElevDraw"),	ACRX_CMD_MODAL, &WindowFixSlidingElevDraw);  
  acedRegCmds->addCommand( _T("CP10_WINDOW2_COMMANDS"), _T("_WindowCurtainWallElevDraw"),_T("WindowCurtainWallElevDraw"),	ACRX_CMD_MODAL, &WindowCurtainWallElevDraw);  
  acedRegCmds->addCommand( _T("CP10_WINDOW2_COMMANDS"), _T("_WindowSectionDraw"),	      _T("WindowSectionDraw"),		    ACRX_CMD_MODAL, &WindowSectionDraw);  
  acedRegCmds->addCommand( _T("CP10_WINDOW2_COMMANDS"), _T("_WindowElevDraw"),	          _T("WindowElevDraw"),				ACRX_CMD_MODAL, &WindowElevDraw);  

  CpInitVar();
}


void unloadApp()
{	
    acedRegCmds->removeGroup( _T("CP10_WINDOW2_COMMANDS") ); 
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
