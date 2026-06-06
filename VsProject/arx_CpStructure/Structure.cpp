// Structure.cpp : Initialization functions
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
AC_IMPLEMENT_EXTENSION_MODULE(StructureDLL);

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
		StructureDLL.AttachInstance(hInstance);
	} else if (dwReason == DLL_PROCESS_DETACH) {
		// Terminate the library before destructors are called
		StructureDLL.DetachInstance();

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
	AddCommand(_T("CP95_STRUCTURE_COMMANDS"), _T("_FootListDraw"), _T("FootListDraw"), ACRX_CMD_MODAL, FootListDraw); 
	AddCommand(_T("CP95_STRUCTURE_COMMANDS"), _T("_PileFootListDraw"), _T("PileFootListDraw"), ACRX_CMD_MODAL, PileFootListDraw); 
	AddCommand(_T("CP95_STRUCTURE_COMMANDS"), _T("_ColumnListDraw"), _T("ColumnListDraw"), ACRX_CMD_MODAL, ColumnListDraw); 
	AddCommand(_T("CP95_STRUCTURE_COMMANDS"), _T("_BeamGirderListDraw"), _T("BeamGirderListDraw"), ACRX_CMD_MODAL, BeamGirderListDraw); 
	AddCommand(_T("CP95_STRUCTURE_COMMANDS"), _T("_SlabListDraw"), _T("SlabListDraw"), ACRX_CMD_MODAL, SlabListDraw); 
	AddCommand(_T("CP95_STRUCTURE_COMMANDS"), _T("_WallListDraw"), _T("WallListDraw"), ACRX_CMD_MODAL, WallListDraw); 
	AddCommand(_T("CP95_STRUCTURE_COMMANDS"), _T("_StairSymbolDraw"), _T("StairSymbolDraw"), ACRX_CMD_MODAL, StairSymbolDraw); 
 
	AddCommand(_T("CP95_STRUCTURE_COMMANDS"), _T("_LevelDraw"), _T("LevelDraw"), ACRX_CMD_MODAL, LevelDraw); 
	AddCommand(_T("CP95_STRUCTURE_COMMANDS"), _T("_FlatSlabDraw"), _T("FlatSlabDraw"), ACRX_CMD_MODAL, FlatSlabDraw); 
	AddCommand(_T("CP95_STRUCTURE_COMMANDS"), _T("_HallDraw"), _T("HallDraw"), ACRX_CMD_MODAL, HallDraw); 
	AddCommand(_T("CP95_STRUCTURE_COMMANDS"), _T("_RCStruct"), _T("RCStruct"), ACRX_CMD_MODAL, RCStruct); 
	AddCommand(_T("CP95_STRUCTURE_COMMANDS"), _T("_RCStruct2"), _T("RCStruct2"), ACRX_CMD_MODAL, RCStruct2); 
	AddCommand(_T("CP95_STRUCTURE_COMMANDS"), _T("_SlabLevelDraw"), _T("SlabLevelDraw"), ACRX_CMD_MODAL, SlabLevelDraw); 
	AddCommand(_T("CP95_STRUCTURE_COMMANDS"), _T("_SymbolSelect"), _T("SymbolSelect"), ACRX_CMD_MODAL, SymbolSelect); 
	//}}AFX_ARX_INIT

	// TODO: add your initialization functions

}

// Unload this application. Unregister all objects
// registered in InitApplication.
void UnloadApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
	acedRegCmds->removeGroup(_T("CP95_STRUCTURE_COMMANDS")); 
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
