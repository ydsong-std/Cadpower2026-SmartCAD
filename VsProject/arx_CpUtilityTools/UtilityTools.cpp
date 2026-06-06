// UtilityTools.cpp : Initialization functions
#include "StdAfx.h"
#include "resource.h"
#include <afxdllx.h>
#include "CpCommonVars.h"

HINSTANCE _hdllInstance =NULL ;
HMODULE hMod=NULL;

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
AC_IMPLEMENT_EXTENSION_MODULE(UtilityToolsDLL);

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

		hMod = GetModuleHandle(NULL);

		// Extension DLL one time initialization
		UtilityToolsDLL.AttachInstance(hInstance);
	} else if (dwReason == DLL_PROCESS_DETACH) {
		// Terminate the library before destructors are called
		UtilityToolsDLL.DetachInstance();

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
	if(!CpInit()) return;

	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_INIT
	//}}AFX_ARX_INIT
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_AboutCP"), _T("AboutCP"), ACRX_CMD_MODAL, AboutCP);	//-- by iknow... 2003.10.02 --//    

	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_AperturePickbox"), _T("AperturePickbox"), ACRX_CMD_MODAL, AperturePickbox);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_SnapUCSMode"), _T("SnapUCSMode"), ACRX_CMD_MODAL, SnapUCSMode);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_Zoom1"), _T("Zoom1"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, Zoom1);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_Zoom2"), _T("Zoom2"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, Zoom2);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_Zoom3"), _T("Zoom3"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, Zoom3);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_Zoom4"), _T("Zoom4"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, Zoom4);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_Zoom5"), _T("Zoom5"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, Zoom5);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_ZoomX"), _T("ZoomX"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, ZoomX);  

	// from  CpmaBaseFunc...
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_ListBlockName"), _T("ListBlockName"), ACRX_CMD_MODAL, ListBlockName);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_ListEntityName"), _T("ListEntityName"), ACRX_CMD_MODAL, ListEntityName);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_ListLinetypeName"), _T("ListLinetypeName"), ACRX_CMD_MODAL, ListLinetypeName);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_ListTextStyle"), _T("ListTextStyle"), ACRX_CMD_MODAL, ListTextStyle);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_ListColorNumber"), _T("ListColorNumber"), ACRX_CMD_MODAL, ListColorNumber);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_LimitsUpdate"), _T("LimitsUpdate"), ACRX_CMD_MODAL, LimitsUpdate);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_ListLayerName"), _T("ListLayerName"), ACRX_CMD_MODAL, ListLayerName);  

	// HCH 2006 추가 기능. explode 후 블록의 레이어로 변경기능.
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_ExplodeByLayer"), _T("ExplodeByLayer"), ACRX_CMD_MODAL, ExplodeByLayer);  

	// Cp2006 OutSourcing Func
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_DraworderUtility"), _T("DraworderUtility"), ACRX_CMD_MODAL, DraworderUtility); 
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_TextNameChange"), _T("TextNameChange"), ACRX_CMD_MODAL, TextNameChange);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_FileNameChange"), _T("FileNameChange"), ACRX_CMD_MODAL, FileNameChange);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_DivideMeasurePost"), _T("DivideMeasurePost"), ACRX_CMD_MODAL, DivideMeasurePost);  

	// ryu code (2009.04.01) : 오스냅 설정 추가
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_OsnapSet"), _T("OsnapSet"), ACRX_CMD_TRANSPARENT, OsnapSet);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_OSNAP1"), _T("OSNAP1"), ACRX_CMD_TRANSPARENT, OSNAP1);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_OSNAP2"), _T("OSNAP2"), ACRX_CMD_TRANSPARENT, OSNAP2);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_OSNAP3"), _T("OSNAP3"), ACRX_CMD_TRANSPARENT, OSNAP3);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_OSNAP4"), _T("OSNAP4"), ACRX_CMD_TRANSPARENT, OSNAP4);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_OSNAP5"), _T("OSNAP5"), ACRX_CMD_TRANSPARENT, OSNAP5);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_OSNAP6"), _T("OSNAP6"), ACRX_CMD_TRANSPARENT, OSNAP6);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_OSNAP7"), _T("OSNAP7"), ACRX_CMD_TRANSPARENT, OSNAP7);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_OSNAP8"), _T("OSNAP8"), ACRX_CMD_TRANSPARENT, OSNAP8);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_OSNAP9"), _T("OSNAP9"), ACRX_CMD_TRANSPARENT, OSNAP9);  
	AddCommand(_T("CP10_UTIL_COMMANDS"), _T("_OSNAP0"), _T("OSNAP0"), ACRX_CMD_TRANSPARENT, OSNAP0);  

}

// Unload this application. Unregister all objects
// registered in InitApplication.
void UnloadApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
	acedRegCmds->removeGroup(_T("CP10_UTIL_COMMANDS"));  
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
