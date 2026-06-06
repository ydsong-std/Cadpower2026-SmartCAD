//////////////////////////////////////////////////////////////
//
//	'Cp90Lib' Project
//		- CADPOWER 'CP90'에서 분리..
//
//	Release 1 : 2002/03/29 by lado (search with keyword 'lado')
//	Release 2 :
//	...
//

// Cp90Lib.cpp : Initialization functions
#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include <afxdllx.h>

#include "LibFunc.h"
#include "ii.h"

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
AC_IMPLEMENT_EXTENSION_MODULE(Cp90LibDLL);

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
		Cp90LibDLL.AttachInstance(hInstance);
	} else if (dwReason == DLL_PROCESS_DETACH) {
		// Terminate the library before destructors are called
		Cp90LibDLL.DetachInstance();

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
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib00"), _T("Lib00"), ACRX_CMD_MODAL, Lib00); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib10"), _T("Lib10"), ACRX_CMD_MODAL, Lib10); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib11"), _T("Lib11"), ACRX_CMD_MODAL, Lib11); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib12"), _T("Lib12"), ACRX_CMD_MODAL, Lib12); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib13"), _T("Lib13"), ACRX_CMD_MODAL, Lib13); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib20"), _T("Lib20"), ACRX_CMD_MODAL, Lib20); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib21"), _T("Lib21"), ACRX_CMD_MODAL, Lib21); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib22"), _T("Lib22"), ACRX_CMD_MODAL, Lib22); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib23"), _T("Lib23"), ACRX_CMD_MODAL, Lib23); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib30"), _T("Lib30"), ACRX_CMD_MODAL, Lib30); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib31"), _T("Lib31"), ACRX_CMD_MODAL, Lib31); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib32"), _T("Lib32"), ACRX_CMD_MODAL, Lib32); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib33"), _T("Lib33"), ACRX_CMD_MODAL, Lib33); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib34"), _T("Lib34"), ACRX_CMD_MODAL, Lib34); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib35"), _T("Lib35"), ACRX_CMD_MODAL, Lib35); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib40"), _T("Lib40"), ACRX_CMD_MODAL, Lib40); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib41"), _T("Lib41"), ACRX_CMD_MODAL, Lib41); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib50"), _T("Lib50"), ACRX_CMD_MODAL, Lib50); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib51"), _T("Lib51"), ACRX_CMD_MODAL, Lib51); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib52"), _T("Lib52"), ACRX_CMD_MODAL, Lib52); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib53"), _T("Lib53"), ACRX_CMD_MODAL, Lib53); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib60"), _T("Lib60"), ACRX_CMD_MODAL, Lib60); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib70"), _T("Lib70"), ACRX_CMD_MODAL, Lib70); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib80"), _T("Lib80"), ACRX_CMD_MODAL, Lib80); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib90"), _T("Lib90"), ACRX_CMD_MODAL, Lib90); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib100"), _T("Lib100"), ACRX_CMD_MODAL, Lib100); 
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_Lib101"), _T("Lib101"), ACRX_CMD_MODAL, Lib101); 

	// last icon action...
	AddCommand(_T("CP90_LIBRARY_COMMANDS"), _T("_LastIconAction"), _T("LastIconAction"), ACRX_CMD_MODAL, LastIconAction);  
}

// Unload this application. Unregister all objects
// registered in InitApplication.
void UnloadApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
	//}}AFX_ARX_EXIT

	// TODO: clean up your application
	acedRegCmds->removeGroup(_T("CP90_LIBRARY_COMMANDS")); 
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
