// KeyMac.cpp : Initialization functions
#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"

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


/////////////////////////////////////////////////////////////////////////////
// DLL Entry Point
extern "C"
BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID /*lpReserved*/)
{
	if (dwReason == DLL_PROCESS_ATTACH)
	{
        _hdllInstance = hInstance;
	} else if (dwReason == DLL_PROCESS_DETACH) {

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
//-- by iknow... 2004.10.13 --//
	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_STRETCH_CROSSING"), _T("STRETCH_CROSSING"), ACRX_CMD_MODAL, STRETCH_CROSSING);	

	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_ARRAY_RECT"), _T("ARRAY_RECT"), ACRX_CMD_MODAL, ARRAY_RECT);	
	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_ARRAY_POLAR"), _T("ARRAY_POLAR"), ACRX_CMD_MODAL, ARRAY_POLAR);	

	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_OSNAP_NONE"), _T("OSNAP_NONE"), ACRX_CMD_TRANSPARENT, OSNAP_NONE);	
	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_OSNAP_END"), _T("OSNAP_END"), ACRX_CMD_TRANSPARENT, OSNAP_END);	
	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_OSNAP_MID"), _T("OSNAP_MID"), ACRX_CMD_TRANSPARENT, OSNAP_MID);	
	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_OSNAP_INT"), _T("OSNAP_INT"), ACRX_CMD_TRANSPARENT, OSNAP_INT);	

	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_OSNAP_PER_INT"), _T("OSNAP_PER_INT"), ACRX_CMD_TRANSPARENT, OSNAP_PER_INT);	
	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_OSNAP_END_INT"), _T("OSNAP_END_INT"), ACRX_CMD_TRANSPARENT, OSNAP_END_INT);	

	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_VIEW_SAVE"), _T("VIEW_SAVE"), ACRX_CMD_TRANSPARENT, VIEW_SAVE);	
	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_VIEW_RESTORE"), _T("VIEW_RESTORE"), ACRX_CMD_TRANSPARENT, VIEW_RESTORE);	

	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_ZOOM_ALL"), _T("ZOOM_ALL"), ACRX_CMD_TRANSPARENT, ZOOM_ALL);	
	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_ZOOM_DYNAMIC"), _T("ZOOM_DYNAMIC"), ACRX_CMD_TRANSPARENT, ZOOM_DYNAMIC);	
	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_ZOOM_EXTENTS"), _T("ZOOM_EXTENTS"), ACRX_CMD_TRANSPARENT, ZOOM_EXTENTS);	
	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_ZOOM_WINDOW"), _T("ZOOM_WINDOW"), ACRX_CMD_TRANSPARENT, ZOOM_WINDOW);	
	AddCommand(_T("CP10_KEYMAC_COMMANDS"), _T("_ZOOM_PREVIOUS"), _T("ZOOM_PREVIOUS"), ACRX_CMD_TRANSPARENT, ZOOM_PREVIOUS);	

//-- by iknow... 2004.07.28 --//
// TextTools 로 확장 이전..
//	AddCommand("CP10_KEYMAC_COMMANDS", "_DansunText", "DansunText", ACRX_CMD_MODAL, DansunText);
//	AddCommand("CP10_KEYMAC_COMMANDS", "_BoksunText", "BoksunText", ACRX_CMD_MODAL, BoksunText);
//	AddCommand("CP10_KEYMAC_COMMANDS", "_BatangText", "BatangText", ACRX_CMD_MODAL, BatangText);
//	AddCommand("CP10_KEYMAC_COMMANDS", "_DodumText", "DodumText", ACRX_CMD_MODAL, DodumText);
//	AddCommand("CP10_KEYMAC_COMMANDS", "_GulimText", "GulimText", ACRX_CMD_MODAL, GulimText);
	//}}AFX_ARX_INIT

	// TODO: add your initialization functions

}

// Unload this application. Unregister all objects
// registered in InitApplication.
void UnloadApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
	acedRegCmds->removeGroup(_T("CP10_KEYMAC_COMMANDS"));	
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
