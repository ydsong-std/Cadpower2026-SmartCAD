// Cp90Modify1.cpp : Initialization functions
#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include <afxdllx.h>

#include "Cp90Modify1.h"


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
AC_IMPLEMENT_EXTENSION_MODULE(Cp90Modify1DLL);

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
		Cp90Modify1DLL.AttachInstance(hInstance);
//		InitAcUiDLL();
	} else if (dwReason == DLL_PROCESS_DETACH) {
		// Terminate the library before destructors are called
		Cp90Modify1DLL.DetachInstance();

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
	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_ModifyTools"), _T("ModifyTools"), ACRX_CMD_MODAL, ModifyTools);  
	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_ModifyTools1"), _T("ModifyTools1"), ACRX_CMD_MODAL, ModifyTools1);  
	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_ModifyTools2"), _T("ModifyTools2"), ACRX_CMD_MODAL, ModifyTools2);  
	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_ModifyTools3"), _T("ModifyTools3"), ACRX_CMD_MODAL, ModifyTools3);  
//-- by iknow... 2004.07.21 --// 명령 분리.
	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_Fillet1Point"), _T("Fillet1Point"), ACRX_CMD_MODAL, Fillet1Point);  
	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_WindowFillet"), _T("WindowFillet"), ACRX_CMD_MODAL, WindowFillet);  
	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_ExtendFillet"), _T("ExtendFillet"), ACRX_CMD_MODAL, ExtendFillet);  
	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_XCrossClear"), _T("XCrossClear"), ACRX_CMD_MODAL, XCrossClear);  
	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_XTee3pClear"), _T("XTee3pClear"), ACRX_CMD_MODAL, XTee3pClear);  
	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_XTee2pClear"), _T("XTee2pClear"), ACRX_CMD_MODAL, XTee2pClear);  
	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_CornerOffsetFillet"), _T("CornerOffsetFillet"), ACRX_CMD_MODAL, CornerOffsetFillet);  
	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_WallOpenClear"), _T("WallOpenClear"), ACRX_CMD_MODAL, WallOpenClear);  
	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_ParallelClear"), _T("ParallelClear"), ACRX_CMD_MODAL, ParallelClear);  

	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_RecoverEntityTools"), _T("RecoverEntityTools"), ACRX_CMD_MODAL, RecoverEntityTools);  

	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_BoxCuttingEraseMove"), _T("BoxCuttingEraseMove"), ACRX_CMD_MODAL, BoxCuttingEraseMove);  
	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_ReferenceRotate"), _T("ReferenceRotate"), ACRX_CMD_MODAL, ReferenceRotate);  

	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_CenterLineFillet"), _T("CenterLineFillet"), ACRX_CMD_MODAL, CenterLineFillet);  
	AddCommand(_T("CP90_MODIFY1_COMMANDS"), _T("_CenterLineExtend"), _T("CenterLineExtend"), ACRX_CMD_MODAL, CenterLineExtend);  
}

// Unload this application. Unregister all objects
// registered in InitApplication.
void UnloadApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
	//}}AFX_ARX_EXIT

	// TODO: clean up your application
	acedRegCmds->removeGroup(_T("CP90_MODIFY1_COMMANDS"));  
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
