// DefaultArxApp.cpp : Initialization functions
#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include <afxdllx.h>

#include "DocReactor.h"
#include "LayerReactor.h"
#include "StdReactorAtt.h"

#include "WorkPaletteMan.h"

HINSTANCE _hdllInstance =NULL ;

CStdLayerReactor *pStdLayerReactor = NULL;
CStdReactorAtt*   pStdAttReactor = NULL;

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
AC_IMPLEMENT_EXTENSION_MODULE(DefaultArxAppDLL);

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
		DefaultArxAppDLL.AttachInstance(hInstance);
		InitAcUiDLL();
	} else if (dwReason == DLL_PROCESS_DETACH) {
		// Terminate the library before destructors are called
		DefaultArxAppDLL.DetachInstance();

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
		acrxDynamicLinker->registerAppMDIAware(pkt);
		acrxDynamicLinker->unlockApplication(pkt);
		InitApplication();

		gpStdDocReactor = new AsdkDocReactor;
		pStdLayerReactor = new CStdLayerReactor();
		pStdAttReactor = new CStdReactorAtt();

		acDocManager->addReactor(gpStdDocReactor);

		break;
	case AcRx::kUnloadAppMsg:
		
		if(gpStdDocReactor != NULL)
		{
			acDocManager->removeReactor(gpStdDocReactor);
			delete gpStdDocReactor;
			gpStdDocReactor = NULL;
		}
				
		if(pStdLayerReactor != NULL)
		{
			delete pStdLayerReactor;
			pStdLayerReactor = NULL;
		}
		
		if(pStdAttReactor != NULL)
		{
			delete pStdAttReactor;
			pStdAttReactor = NULL;
		}

		UnloadApplication();

		break;
	case AcRx::kLoadDwgMsg:
        
		if (pStdLayerReactor != NULL) acdbCurDwg()->addReactor(pStdLayerReactor);
		if (pStdAttReactor != NULL) curDoc()->inputPointManager()->addInputContextReactor(pStdAttReactor);

		break;
	case AcRx::kUnloadDwgMsg:

		if (acdbCurDwg() != NULL && pStdLayerReactor != NULL) 
			acdbCurDwg()->removeReactor(pStdLayerReactor);
		if (curDoc() != NULL && pStdAttReactor != NULL)
			curDoc()->inputPointManager()->removeInputContextReactor(pStdAttReactor);
		
		break;
	default:
		break;
	}
	return AcRx::kRetOK;
}

//////////////////////////////////////////////////////////

// Init this application. Register your
// commands, reactors...
void InitApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_INIT
	AddCommand(_T("STDSPTOOL"), _T("_StdLayerMgr"), _T("StdLayerMgr"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, StdLayerManage);
	AddCommand(_T("STDSPTOOL"), _T("_StdLayerChange"), _T("StdLayerChange"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, StdLayerChange);
	AddCommand(_T("STDSPTOOL"), _T("_StdDwgInspection"), _T("StdDwgInspection"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, StdInspection);
	
	AddCommand(_T("STDSPTOOL"), _T("_StdLayerMake"), _T("StdLayerMake"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, StdLayerMake);
	AddCommand(_T("STDSPTOOL"), _T("_StdLayerEnt"), _T("StdLayerEnt"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, StdLayerEntity);
	AddCommand(_T("STDSPTOOL"), _T("_StdLayerCur"), _T("StdLayerCur"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, StdLayerCurrent);

	AddCommand(_T("STDSPTOOL"), _T("_ComPaletteCur"), _T("ComPaletteCur"), ACRX_CMD_MODAL, ComPaletteCur);
	AddCommand(_T("STDSPTOOL"), _T("_ComPaletteOff"), _T("ComPaletteOff"), ACRX_CMD_MODAL, ComPaletteOff);
	AddCommand(_T("STDSPTOOL"), _T("_ComPaletteFreez"), _T("ComPaletteFreez"), ACRX_CMD_MODAL, ComPaletteFreez);
	AddCommand(_T("STDSPTOOL"), _T("_ComPaletteLock"), _T("ComPaletteLock"), ACRX_CMD_MODAL, ComPaletteLock);

	AddCommand(_T("STDSPTOOL"), _T("_RepSignName"), _T("RepSignName"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, SignNameDwg);
	AddCommand(_T("STDSPTOOL"), _T("_RepSignRoom"), _T("RepSignRoom"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, SignRoomName);
	AddCommand(_T("STDSPTOOL"), _T("_RepSignSpread"), _T("RepSignSpread"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, SignSpread);
	AddCommand(_T("STDSPTOOL"), _T("_RepSignWindow"), _T("RepSignWindow"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, SignWindow);

	AddCommand(_T("STDSPTOOL"), _T("_DrawCloude"), _T("DrawCloude"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, DrawCloudeBox);
	AddCommand(_T("STDSPTOOL"), _T("_ChangeFSTP"), _T("ChangeFSTP"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, ChangeFromSpLineToPLine);
	AddCommand(_T("STDSPTOOL"), _T("_MultipleDist"), _T("MultipleDist"), ACRX_CMD_SESSION, MultipleDistance);
	AddCommand(_T("STDSPTOOL"), _T("_InversSelection"), _T("InversSelection"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, InversSelection);

	AddCommand(_T("STDSPTOOL"), _T("_workpanel"), _T("workpanel"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, WorkHistoryPalette);
	AddCommand(_T("STDSPTOOL"), _T("_SelectToolPal"), _T("SelectToolPal"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, SelectToolPalette);
	AddCommand(_T("STDSPTOOL"), _T("_StdLayerMgrPalette"), _T("StdLayerMgrPalette"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, LayerMgrPalette);
	AddCommand(_T("STDSPTOOL"), _T("_WorkPaletteMgr"), _T("WorkPaletteMgr"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, WorkPaletteMgr);

	AddCommand(_T("STDSPTOOL"), _T("_UnitPlanDraw"), _T("UnitPlanDraw"), ACRX_CMD_MODAL, UnitPlanDraw);

	//--- JGKang 도면 표준화 작업---
	AddCommand(_T("STDSPTOOL"), _T("_CreateStdSheet"), _T("CreateStdSheet"), ACRX_CMD_MODAL, CreateStdSheet); // CSS
	AddCommand(_T("STDSPTOOL"), _T("_ModifyStdSheet"), _T("ModifyStdSheet"), ACRX_CMD_MODAL, ModifyStdSheet); // MSS

	AddCommand(_T("STDSPTOOL"), _T("_DrawLandBorder"), _T("DrawLandBorder"), ACRX_CMD_MODAL, DrawLandBorder);  // DLB
	AddCommand(_T("STDSPTOOL"), _T("_DrawRealLandArea"), _T("DrawRealLandArea"), ACRX_CMD_MODAL, DrawRealLandBorder); // DRB
	AddCommand(_T("STDSPTOOL"), _T("_DrawExceptedArea"), _T("DrawExceptedArea"), ACRX_CMD_MODAL, DrawExceptedArea); // DEA
	AddCommand(_T("STDSPTOOL"), _T("_DrawRoad"), _T("DrawRoad"), ACRX_CMD_MODAL, DrawRoad); // DRO
	AddCommand(_T("STDSPTOOL"), _T("_DrawCenterRoad"), _T("DrawCenterRoad"), ACRX_CMD_MODAL, DrawCenterRoad); // DCR
	AddCommand(_T("STDSPTOOL"), _T("_DrawArch"), _T("DrawArch"), ACRX_CMD_MODAL, DrawArch); // DAC
	AddCommand(_T("STDSPTOOL"), _T("_DrawCenterOutline"), _T("DrawCenterOutline"), ACRX_CMD_MODAL, DrawCenterOutline); // DCL
	AddCommand(_T("STDSPTOOL"), _T("_DrawOutline"), _T("DrawOutline"), ACRX_CMD_MODAL, DrawOutline); // DOL
	AddCommand(_T("STDSPTOOL"), _T("_DrawPublicArea"), _T("DrawPublicArea"), ACRX_CMD_MODAL, DrawPublicArea); // DTA
	AddCommand(_T("STDSPTOOL"), _T("_DrawDistToArch"), _T("DrawDistToArch"), ACRX_CMD_MODAL, DrawDistToArch); // DLA
	AddCommand(_T("STDSPTOOL"), _T("_DrawDistToLandBorder"), _T("DrawDistToLandBorder"), ACRX_CMD_MODAL, DrawDistToLandBorder); // DLA
	AddCommand(_T("STDSPTOOL"), _T("_DrawLandscapeArea"), _T("DrawLandscapeArea"), ACRX_CMD_MODAL, DrawLandscapeArea); // DLC
	AddCommand(_T("STDSPTOOL"), _T("_DrawFloorArea"), _T("DrawFloorArea"), ACRX_CMD_MODAL, DrawFloorArea); // DFA

	AddCommand(_T("STDSPTOOL"), _T("_CheckLandBorder"), _T("CheckLandBorder"),  ACRX_CMD_SESSION, CheckLandBorder); // CLB
	AddCommand(_T("STDSPTOOL"), _T("_CheckRealLandArea"), _T("CheckRealLandArea"),  ACRX_CMD_SESSION, CheckRealLandArea); // CRA
	AddCommand(_T("STDSPTOOL"), _T("_CheckExceptedArea"), _T("CheckExceptedArea"),  ACRX_CMD_SESSION, CheckExceptedArea); // CEA
	AddCommand(_T("STDSPTOOL"), _T("_CheckRoad"), _T("CheckRoad"),  ACRX_CMD_SESSION, CheckRoad); // CRO
	AddCommand(_T("STDSPTOOL"), _T("_CheckCenterRoad"), _T("CheckCenterRoad"),  ACRX_CMD_SESSION, CheckCenterRoad); // CCR
	AddCommand(_T("STDSPTOOL"), _T("_CheckArch"), _T("CheckArch"),  ACRX_CMD_SESSION, CheckArch); // CAR
	AddCommand(_T("STDSPTOOL"), _T("_CheckCenterOutline"), _T("CheckCenterOutline"),  ACRX_CMD_SESSION, CheckCenterOutline); // CCO
	AddCommand(_T("STDSPTOOL"), _T("_CheckOutline"), _T("CheckOutline"),  ACRX_CMD_SESSION, CheckOutline); // CLN
	AddCommand(_T("STDSPTOOL"), _T("_CheckPublicArea"), _T("CheckPublicArea"), ACRX_CMD_SESSION, CheckPublicArea); // CPA
	AddCommand(_T("STDSPTOOL"), _T("_CheckDistToArch"), _T("CheckDistToArch"), ACRX_CMD_SESSION, CheckDistToArch); // CDA
	AddCommand(_T("STDSPTOOL"), _T("_CheckDistToLandBorder"), _T("CheckDistToLandBorder"), ACRX_CMD_SESSION, CheckDistToLandBorder); // CDL
	AddCommand(_T("STDSPTOOL"), _T("_CheckLandscapeArea"), _T("CheckLandscapeArea"), ACRX_CMD_SESSION, CheckLandscape); // CLS
	AddCommand(_T("STDSPTOOL"), _T("_CheckFloorArea"), _T("CheckFloorArea"), ACRX_CMD_SESSION, CheckFloorArea); // CFA

	AddCommand(_T("STDSPTOOL"), _T("_RemoveAttribute"), _T("RemoveAttribute"), ACRX_CMD_SESSION, RemoveAttribute); // RAT
	AddCommand(_T("STDSPTOOL"), _T("_InspectLegalDWG"), _T("InspectLegalDWG"), ACRX_CMD_SESSION, InspectLegalDWG); // ILD
	AddCommand(_T("STDSPTOOL"), _T("_StdLegalityPalette"), _T("StdLegalityPalette"), ACRX_CMD_MODAL, StdLegalityPalette); // SLP
	//}}AFX_ARX_INIT	
}

// Unload this application. Unregister all objects
// registered in InitApplication.
void UnloadApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
	acedRegCmds->removeGroup(_T("STDSPTOOL"));
	//}}AFX_ARX_EXIT

	WorkPaletteMan::SaveInfo();
	WorkPaletteMan::Clear();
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
