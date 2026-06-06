// PowerPlot.cpp : Initialization functions
#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include <afxdllx.h>



HINSTANCE _hdllInstance =NULL ;

// This command registers an ARX command.
void AddCommand(const TCHAR* cmdGroup, const TCHAR* cmdInt, const TCHAR* cmdLoc,  // Unicode 2006.05	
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
AC_IMPLEMENT_EXTENSION_MODULE(PowerPlotDLL);

// Now you can use the CAcModuleResourceOverride class in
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
		PowerPlotDLL.AttachInstance(hInstance);
		InitAcUiDLL();
	} else if (dwReason == DLL_PROCESS_DETACH) {
		// Terminate the library before destructors are called
		PowerPlotDLL.DetachInstance();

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

		CPwrPlotDlg::EndDlg();			//-- by iknow... 2005.8.31 --//
		ProcessDlg::EndDlg();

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

	//-- by iknow... 2005.9.29 --//
	// 마지막에 사용되었던 키를 등록해서.. Exe 실행시 실행...

	//CpCoVariable LastUsedAc(_T("Start\\strLastUsedAc"));
	//LastUsedAc = acrxProductKey();

	AddCommand(_T("CAD_POWERPLOT_CMDS"), _T("_AtPlot"), _T("AtPlot"), ACRX_CMD_SESSION, PowerPlot);
	AddCommand(_T("CAD_POWERPLOT_CMDS"), _T("_AtSetPlotView"), _T("AtSetPlotView"), ACRX_CMD_MODAL, SetPlotView);
	AddCommand(_T("CAD_POWERPLOT_CMDS"), _T("_AtPlotCfg"), _T("AtPlotCfg"), ACRX_CMD_MODAL, PpConfig);
	
	//AddCommand(_T("CAD_POWERPLOT_CMDS"), _T("_ChDeleteLayerFilter"), _T("ChDeleteLayerFilter"), ACRX_CMD_MODAL, PpDeleteFilter);

	//AddCommand(_T("CAD_POWERPLOT_CMDS"), _T("_PpDeleteFilter"), _T("PpDeleteFilter"), ACRX_CMD_MODAL, PpDeleteFilter);
	//AddCommand(_T("CAD_POWERPLOT_CMDS"), _T("_PpDeleteGhost"), _T("PpDeleteGhost"), ACRX_CMD_MODAL, PpDeleteGhost);
	//AddCommand(_T("CAD_POWERPLOT_CMDS"), _T("_PpDeleteGroup"), _T("PpDeleteGroup"), ACRX_CMD_MODAL, PpDeleteGroup);
	//AddCommand(_T("CAD_POWERPLOT_CMDS"), _T("_PpPurge"), _T("PpPurge"), ACRX_CMD_MODAL, PpPurge);
	//AddCommand(_T("CAD_POWERPLOT_CMDS"), _T("_PpInitUcs"), _T("PpInitUcs"), ACRX_CMD_MODAL, PpInitUcs);
	//AddCommand(_T("CAD_POWERPLOT_CMDS"), _T("_PpHelp"), _T("PpHelp"), ACRX_CMD_TRANSPARENT, PpHelp);
	//AddCommand(_T("CAD_POWERPLOT_CMDS"), _T("_AboutPP"), _T("AboutPP"), ACRX_CMD_TRANSPARENT, AboutPP);
}

// Unload this application. Unregister all objects
// registered in InitApplication.
void UnloadApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
	//}}AFX_ARX_EXIT
	acedRegCmds->removeGroup(_T("CAD_POWERPLOT_CMDS"));

	// TODO: clean up your application
}

// This functions registers an ARX command.
// It can be used to read the localized command name
// from a string table stored in the resources.
void AddCommand(const TCHAR* cmdGroup, const TCHAR* cmdInt, const TCHAR* cmdLoc,  // Unicode 2006.05	
				const int cmdFlags, const AcRxFunctionPtr cmdProc, const int idLocal)
{
	TCHAR cmdLocRes[65];  // Unicode 2006.05	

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
