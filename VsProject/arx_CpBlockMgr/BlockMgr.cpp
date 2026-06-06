// BlockMgr.cpp : Initialization functions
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

CpDocMgrReactor* g_pDocReactor = NULL;

////////////////////////////////////////////////////////////////////////////
//
// Define the sole extension module object.
AC_IMPLEMENT_EXTENSION_MODULE(BlockMgrDLL);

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
		BlockMgrDLL.AttachInstance(hInstance);
	} else if (dwReason == DLL_PROCESS_DETACH) {
		// Terminate the library before destructors are called
		BlockMgrDLL.DetachInstance();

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
	AddCommand(_T("CP10_BLOCK_COMMANDS"), _T("_BlockMgr"), _T("BlockMgr"), ACRX_CMD_MODAL, BlockMgr); 
	AddCommand(_T("CP10_BLOCK_COMMANDS"), _T("_BlockInsert"), _T("CpBlockInsert"), ACRX_CMD_MODAL, CpBlockInsert); 
	AddCommand(_T("CP10_BLOCK_COMMANDS"), _T("_ModifyAttribute"), _T("ModifyAttribute"), ACRX_CMD_MODAL, ModifyAttribute); 
	AddCommand(_T("CP10_BLOCK_COMMANDS"), _T("_ModifyBlockText"), _T("ModifyBlockText"), ACRX_CMD_MODAL, ModifyBlockText); 
	AddCommand(_T("CP10_BLOCK_COMMANDS"), _T("_EraseAttribute"), _T("EraseAttribute"), ACRX_CMD_MODAL, EraseAttribute); 

	// from LISP...
	AddCommand(_T("CP10_BLOCK_COMMANDS"), _T("_BlockModify"), _T("BlockModify"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, BlockModify); 
	AddCommand(_T("CP10_BLOCK_COMMANDS"), _T("_BlockExplodeModify"), _T("BlockExplodeModify"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, BlockExplodeModify); 
	//}}AFX_ARX_INIT

	// TODO: add your initialization functions
	AddCommand(_T("CP10_BLOCK_COMMANDS"), _T("_ButtonPickFrom"), _T("CpButtonPickFrom"), ACRX_CMD_MODAL, CpButtonPickFrom); 
	AddCommand(_T("CP10_BLOCK_COMMANDS"), _T("_ButtonPickTo"), _T("CpButtonPickTo"), ACRX_CMD_MODAL, CpButtonPickTo); 
	AddCommand(_T("CP10_BLOCK_COMMANDS"), _T("_ButtonSelBR"), _T("CpButtonSelBR"), ACRX_CMD_MODAL, CpButtonSelBR); 
	AddCommand(_T("CP10_BLOCK_COMMANDS"), _T("_ButtonPick3"), _T("CpButtonPick3"), ACRX_CMD_MODAL, CpButtonPick3); 
	AddCommand(_T("CP10_BLOCK_COMMANDS"), _T("_ButtonDrawTable"), _T("CpButtonDrawTable"), ACRX_CMD_MODAL, CpButtonDrawTable); 

	g_pDocReactor = new CpDocMgrReactor;
}

// Unload this application. Unregister all objects
// registered in InitApplication.
void UnloadApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
	acedRegCmds->removeGroup(_T("CP10_BLOCK_COMMANDS")); 
	//}}AFX_ARX_EXIT

	// TODO: clean up your application
	if (g_pDocReactor) delete g_pDocReactor;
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
