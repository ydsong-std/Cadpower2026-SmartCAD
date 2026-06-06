// Cp90Draw1.cpp : Initialization functions
#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include <afxdllx.h>

HINSTANCE _hdllInstance =NULL ;

// This command registers an ARX command.
void AddCommand(const TCHAR* cmdGroup, const TCHAR* cmdInt, const TCHAR* cmdLoc, 
				const int cmdFlags, const AcRxFunctionPtr cmdProc, const int idLocal = -1);


// NOTE: DO NOT edit the following lines.
//{{AFX_ARX_MSG
void InitApplication();
void UnloadApplication();
//}}AFX_ARX_MSG

// NOTE: DO NOT edit the following lines.
//{{AFX_ARX_ADDIN_FUNCS
//}}AFX_ARX_ADDIN_FUNCS

void BCN();
int FOD();
void GWD();
void hld();
void iod_start();
void ULD();
void LED();
int LTL();
int TL();
//void UPD();

extern "C" {
void BalconyDraw() { BCN(); }
void FootingDraw() { FOD(); }
void GlassWallDraw() { GWD(); }
void HiddenLineDraw() { hld(); }
void InsulationOpenMarkDraw() { iod_start(); }
void ToiletDraw() { ULD(); }
void LeaderDraw() { LED(); }
void LeaderTextLibrary() { LTL(); }
void TextLibrary () { TL(); }
//void UnitPlanDraw() { UPD(); }
void CloudDraw();
}

////////////////////////////////////////////////////////////////////////////
//
// Define the sole extension module object.
AC_IMPLEMENT_EXTENSION_MODULE(Cp90Draw1DLL);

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
		Cp90Draw1DLL.AttachInstance(hInstance);
	} else if (dwReason == DLL_PROCESS_DETACH) {
		// Terminate the library before destructors are called
		Cp90Draw1DLL.DetachInstance();

	}
	return TRUE;    // ok
}



/////////////////////////////////////////////////////////////////////////////
// ObjectARX EntryPoint
extern "C" AcRx::AppRetCode 
acrxEntryPoint(AcRx::AppMsgCode msg, void* pkt)
{
	switch (msg) {
	case AcRx::kInitAppMsg:
		// Comment out the following line if your
		// application should be locked into memory
		acrxDynamicLinker->unlockApplication(pkt);
		acrxDynamicLinker->registerAppMDIAware(pkt);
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
	//}}AFX_ARX_INIT

	// TODO: add your initialization functions
	AddCommand(_T("CP90_DRAW1_COMMANDS"), _T("_BalconyDraw"), _T("BalconyDraw"),  
		ACRX_CMD_MODAL, BalconyDraw);
	AddCommand(_T("CP90_DRAW1_COMMANDS"), _T("_FootingDraw"), _T("FootingDraw"),  
		ACRX_CMD_MODAL, FootingDraw);
	AddCommand(_T("CP90_DRAW1_COMMANDS"), _T("_GlassWallDraw"), _T("GlassWallDraw"),  
		ACRX_CMD_MODAL, GlassWallDraw);
	AddCommand(_T("CP90_DRAW1_COMMANDS"), _T("_HiddenLineDraw"), _T("HiddenLineDraw"),  
		ACRX_CMD_MODAL, HiddenLineDraw);

	AddCommand(_T("CP90_DRAW1_COMMANDS"), _T("_InsulationOpenMarkDraw"), _T("InsulationOpenMarkDraw"),  
		ACRX_CMD_MODAL, InsulationOpenMarkDraw);

	AddCommand(_T("CP90_DRAW1_COMMANDS"), _T("_ToiletDraw"), _T("ToiletDraw"),  
		ACRX_CMD_MODAL, ToiletDraw);
	AddCommand(_T("CP90_DRAW1_COMMANDS"), _T("_LeaderDraw"), _T("LeaderDraw"),  
		ACRX_CMD_MODAL, LeaderDraw);
	AddCommand(_T("CP90_DRAW1_COMMANDS"), _T("_LeaderTextLibrary"), _T("LeaderTextLibrary"),  
		ACRX_CMD_MODAL, LeaderTextLibrary);
	AddCommand(_T("CP90_DRAW1_COMMANDS"), _T("_TextLibrary"), _T("TextLibrary"),  
		ACRX_CMD_MODAL, TextLibrary);
	//AddCommand(_T("CP90_DRAW1_COMMANDS"), _T("_UnitPlanDraw"), _T("UnitPlanDraw"),  
	//	ACRX_CMD_MODAL, UnitPlanDraw);
	AddCommand(_T("CP90_DRAW1_COMMANDS"), _T("_CloudDraw"), _T("CloudDraw"),  
		ACRX_CMD_MODAL, CloudDraw);
}

// Unload this application. Unregister all objects
// registered in InitApplication.
void UnloadApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
	//}}AFX_ARX_EXIT

	// TODO: clean up your application
	acedRegCmds->removeGroup(_T("CP90_DRAW1_COMMANDS")); 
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
