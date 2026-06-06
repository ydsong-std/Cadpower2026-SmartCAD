// ladoUtil.cpp : Initialization functions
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


////////////////////////////////////////////////////////////////////////////
//
// Define the sole extension module object.
AC_IMPLEMENT_EXTENSION_MODULE(LadoUtilDLL);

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
		LadoUtilDLL.AttachInstance(hInstance);
	} else if (dwReason == DLL_PROCESS_DETACH) {
		// Terminate the library before destructors are called
		LadoUtilDLL.DetachInstance();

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

void Crop();

// Init this application. Register your
// commands, reactors...
void InitApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_INIT
	AddCommand(_T("CP_LADOUTIL_COMMANDS"), _T("_CenterDraw"), _T("CenterDraw"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, CenterDraw);	
	AddCommand(_T("CP_LADOUTIL_COMMANDS"), _T("_Offset2Side"), _T("Offset2Side"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, Offset2Side);	
	AddCommand(_T("CP_LADOUTIL_COMMANDS"), _T("_Text2Script"), _T("Text2Script"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, Text2Script);	
	AddCommand(_T("CP_LADOUTIL_COMMANDS"), _T("_Coord2Text"), _T("Coord2Text"), ACRX_CMD_MODAL, Coord2Text);	
	AddCommand(_T("CP_LADOUTIL_COMMANDS"), _T("_ColumnElevDraw"), _T("ColumnElevDraw"), ACRX_CMD_MODAL, ColumnElevDraw);	
	AddCommand(_T("CP_LADOUTIL_COMMANDS"), _T("_TileDraw"), _T("TileDraw"), ACRX_CMD_MODAL, TileDraw);	
	AddCommand(_T("CP_LADOUTIL_COMMANDS"), _T("_GroundSymbolDraw"), _T("GroundSymbolDraw"), ACRX_CMD_MODAL, GroundSymbolDraw);	
	AddCommand(_T("CP_LADOUTIL_COMMANDS"), _T("_RubbleSymbolDraw"), _T("RubbleSymbolDraw"), ACRX_CMD_MODAL, RubbleSymbolDraw);	
	//}}AFX_ARX_INIT

	// TODO: add your initialization functions
//	AddCommand("CP_LADOUTIL_COMMANDS", "_Crop", "Crop", ACRX_CMD_MODAL, Crop); // for debug...
}

// Unload this application. Unregister all objects
// registered in InitApplication.
void UnloadApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
	acedRegCmds->removeGroup(_T("CP_LADOUTIL_COMMANDS"));	
	//}}AFX_ARX_EXIT

	// TODO: clean up your application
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

