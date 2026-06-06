// PMSupport.cpp : Initialization functions
#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include <afxdllx.h>

HINSTANCE _hdllInstance =NULL ;

//-- by iknow... 2004.08.18 --// 2000 ~ 2000i, 2002 라이브러리 다름.
//CpSummaryInfoReactor* g_pSIReactor = NULL;	

// This command registers an ARX command.
void AddCommand(const TCHAR* cmdGroup, const TCHAR* cmdInt, const TCHAR* cmdLoc, 
				const int cmdFlags, const AcRxFunctionPtr cmdProc, const int idLocal = -1);


// NOTE: DO NOT edit the following lines.
//{{AFX_ARX_MSG
void InitApplication();
void UnloadApplication();
void OnkLoadDwgMsg();
//}}AFX_ARX_MSG

// NOTE: DO NOT edit the following lines.
//{{AFX_ARX_ADDIN_FUNCS
//}}AFX_ARX_ADDIN_FUNCS


////////////////////////////////////////////////////////////////////////////
//
// Define the sole extension module object.
AC_IMPLEMENT_EXTENSION_MODULE(PMSupportDLL);

// Now you can use the CAcModuleRecourceOverride class in
// your application to switch to the correct resource instance.
// Please see the ObjectARX Documentation for more details

/////////////////////////////////////////////////////////////////////////////
// DLL Entry Point
extern "C"
BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID /*lpReserved*/)
{
	if (dwReason == DLL_PROCESS_ATTACH)
	{
        _hdllInstance = hInstance;
		// Extension DLL one time initialization
		PMSupportDLL.AttachInstance(hInstance);
	} else if (dwReason == DLL_PROCESS_DETACH) {
		// Terminate the library before destructors are called
		PMSupportDLL.DetachInstance();

	}
	return TRUE;    // ok
}



/////////////////////////////////////////////////////////////////////////////
// ObjectARX EntryPoint
extern "C" AcRx::AppRetCode 
acrxEntryPoint(AcRx::AppMsgCode msg, void* pkt)
{
	switch (msg) {
	case AcRx::kLoadDwgMsg:
		OnkLoadDwgMsg();
		break;
	case AcRx::kInitAppMsg:
		// Comment out the following line if your
		// application should be locked into memory
		acrxDynamicLinker->unlockApplication(pkt);
		acrxDynamicLinker->registerAppMDIAware(pkt);

//-- by iknow... 2004.12.13 --// Dependency module load...
#ifdef	_ACR15
		if (!acrxDynamicLinker->loadModule(_T("ACSIOBJ.irx"), true)) { 
    		return AcRx::kRetError;
        }
#endif//_ACR15

		InitApplication();
		break;
	case AcRx::kUnloadAppMsg:
		UnloadApplication();
		break;
	}
	return AcRx::kRetOK;
}

// Init this application. Register your
// commands, reactors...
void InitApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_INIT
	AddCommand(_T("CP10_PMSUPPORT_COMMANDS"), _T("_SetToDefaultForm"), _T("SetToDefaultForm"), ACRX_CMD_MODAL, SetToDefaultForm); 
	AddCommand(_T("CP10_PMSUPPORT_COMMANDS"), _T("_UpdateDwgForm"), _T("UpdateDwgForm"), ACRX_CMD_MODAL, UpdateDwgForm); 
	AddCommand(_T("CP10_PMSUPPORT_COMMANDS"), _T("_UpdateDwgProps"), _T("UpdateDwgProps"), ACRX_CMD_MODAL, UpdateDwgProps); 
	AddCommand(_T("CP10_PMSUPPORT_COMMANDS"), _T("_InitDwgProps"), _T("InitDwgProps"), ACRX_CMD_MODAL, InitDwgProps); 
	AddCommand(_T("CP10_PMSUPPORT_COMMANDS"), _T("_ViewDefaultForm"), _T("ViewDefaultForm"), ACRX_CMD_MODAL, ViewDefaultForm); 
	//}}AFX_ARX_INIT

	// TODO: add your initialization functions
//	g_pSIReactor = new CpSummaryInfoReactor();
}

// Unload this application. Unregister all objects
// registered in InitApplication.
void UnloadApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
	acedRegCmds->removeGroup(_T("CP10_PMSUPPORT_COMMANDS")); 
	//}}AFX_ARX_EXIT

	// TODO: clean up your application
//	if (g_pSIReactor) delete g_pSIReactor;
}

// This functions registers an ARX command.
// It can be used to read the localized command name
// from a string table stored in the resources.
void AddCommand(const TCHAR* cmdGroup, const TCHAR* cmdInt, const TCHAR* cmdLoc, 
				const int cmdFlags, const AcRxFunctionPtr cmdProc, const int idLocal)
{
	TCHAR cmdLocRes[65]; 

	// If idLocal is not -1, it's treated as an ID for
	// a string stored in the resources.
	if (idLocal != -1) {

		// Load strings from the string table and register the command.
		::LoadString(_hdllInstance, idLocal, cmdLocRes, 64);
		acedRegCmds->addCommand(cmdGroup, cmdInt, cmdLocRes, cmdFlags, cmdProc);

	} else
		// idLocal is -1, so the 'hard coded'
		// localized function name is used.
		acedRegCmds->addCommand(cmdGroup, cmdInt, cmdLoc, cmdFlags, cmdProc);
}

// Entry point message handler function
void OnkLoadDwgMsg()
{
	// TODO: Implement this message handler
//	DocVars.documentBecameCurrent(acDocManager->curDocument());
}

