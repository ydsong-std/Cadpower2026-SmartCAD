// MdiTab.cpp : Initialization functions
#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include <afxdllx.h>
#include "CpAoMdiTab.h"
//#include "rInputContextReactor.h" // blocked by lado

extern CpAoMdiTab* gpDlgBar;
//extern CpAoDocReactor* gpDocReactor; // blocked by lado
extern CpAoEditorReactor* gpEditorReactor;


extern void cmdAutoQuit();;
extern void cmdAutoQuitSetting();

extern void CheckAutoQuit();
extern void EndAutoQuit();
extern void StartAutoQuit();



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
AC_IMPLEMENT_EXTENSION_MODULE(MdiTabDLL);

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
		MdiTabDLL.AttachInstance(hInstance);
		InitAcUiDLL();
	} else if (dwReason == DLL_PROCESS_DETACH) {
		// Terminate the library before destructors are called
		MdiTabDLL.DetachInstance();

	}
	return TRUE;    // ok
}

//void ComCloseAllDocs();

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
//	AddCommand("CPAO", "_MDITAB2", "MDITAB2", ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, CpAoMdiTab2); // blocked by lado
	AddCommand(_T("CPUT_MDITAB_COMMANDS"), _T("_MDITab"), _T("MDITab"), ACRX_CMD_TRANSPARENT, MDITab); // added by lado  
	AddCommand(_T("CPUT_MDITAB_COMMANDS"), _T("_CloseAllDocs"), _T("CloseAllDocs"), ACRX_CMD_SESSION, CloseAllDocs); // added by lado - 2004/05/06    

	//-- by iknow... 2006.6.27 --// 추가 기능..
	AddCommand(_T("CPUT_MDITAB_COMMANDS"), _T("_AutoQuitCmds"), _T("AutoQuitCmds"), ACRX_CMD_TRANSPARENT, &cmdAutoQuit);	
	AddCommand(_T("CPUT_MDITAB_COMMANDS"), _T("_AutoQuitSetting"), _T("AutoQuitSetting"), ACRX_CMD_MODAL, &cmdAutoQuitSetting);	

	//}}AFX_ARX_INIT

	// TODO: add your initialization functions
	gpEditorReactor = new CpAoEditorReactor(true);
	g_pDocVars = new AsdkDataManager<CDocData>; // added by lado

	StartAutoQuit();
	CheckAutoQuit();
}

// Unload this application. Unregister all objects
// registered in InitApplication.
void UnloadApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
//	acedRegCmds->removeGroup("CPAO"); // blocked by lado
	acedRegCmds->removeGroup(_T("CPUT_MDITAB_COMMANDS")); // added by lado    
	//}}AFX_ARX_EXIT

	// TODO: clean up your application
	if(gpDlgBar)
		delete gpDlgBar;
//	if(gpDocReactor)
//		delete gpDocReactor; // blocked by lado
	if(gpEditorReactor)
		delete gpEditorReactor;
	if (g_pDocVars) delete g_pDocVars; // added by lado

	EndAutoQuit();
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
