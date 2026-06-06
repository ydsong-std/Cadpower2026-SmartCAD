// ModifyTools.cpp : Initialization functions
#include "StdAfx.h"
#include "resource.h"
#include <afxdllx.h>

#include "OptimizeFunc.h"	//-- by iknow... 2006.6.28 --// 추가 기능..



HINSTANCE _hdllInstance =NULL;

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
AC_IMPLEMENT_EXTENSION_MODULE(ModifyToolsDLL);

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
		ModifyToolsDLL.AttachInstance(hInstance);
	} else if (dwReason == DLL_PROCESS_DETACH) {
		// Terminate the library before destructors are called
		ModifyToolsDLL.DetachInstance();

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
	case AcRx::kLoadDwgMsg:		//-- by iknow... 2004.07.15 --//
		autoDelFilter();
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
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_RelPoint"), _T("RelPoint"), ACRX_CMD_TRANSPARENT, RelPoint);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_PickMid"), _T("PickMid"), ACRX_CMD_TRANSPARENT, PickMid);		
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_RotateCopy"), _T("RotateCopy"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, RotateCopy);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_OffsetMove"), _T("OffsetMove"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, OffsetMove);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_RefScaleChange"), _T("RefScaleChange"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, RefScaleChange);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_ScaleChange"), _T("ScaleChange"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, ScaleChange);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_OverturnCopy"), _T("OverturnCopy"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, OverturnCopy);	

//-- by iknow... 2004.02.18 --//
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_LineToPline"), _T("LineToPline"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, LineToPline);	

	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_AllErase"), _T("AllErase"), ACRX_CMD_MODAL, AllErase);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_MultiStretch2"), _T("MultiStretch2"), ACRX_CMD_MODAL, MultiStretch2);	

	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_ChangeColor"), _T("ChangeColor"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, ChangeColor);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_ChangeElev"), _T("ChangeElev"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, ChangeElev);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_ChangePoint"), _T("ChangePoint"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, ChangePoint);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_ChangeThick"), _T("ChangeThick"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, ChangeThick);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_ChangeWidth"), _T("ChangeWidth"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, ChangeWidth);	

	// from... CpMaBaseFunc
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_ChangeLinetype"), _T("ChangeLinetype"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, ChangeLinetype);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_ColorExceptOff"), _T("ColorExceptOff"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, ColorExceptOff);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_ColorSelectOff"), _T("ColorSelectOff"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, ColorSelectOff);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_ColorSelectOn"), _T("ColorSelectOn"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, ColorSelectOn);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_ColorErase"), _T("ColorErase"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, ColorErase);	 
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_LayerErase"), _T("LayerErase"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, LayerErase);	 
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_BlockErase"), _T("BlockErase"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, BlockErase);	 
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_BlockCount"), _T("BlockCount"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, BlockCount);	 
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_BlockChange"), _T("BlockChange"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, BlockChange);	  
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_MultiBreak"), _T("MultiBreak"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, MultiBreak);	  
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_MultiBreak2"), _T("MultiBreak2"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, MultiBreak2);	  
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_MultiCopy"), _T("MultiCopy"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, MultiCopy);	  
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_MultiBlockInsert"), _T("MultiBlockInsert"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, MultiBlockInsert);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_MultiMove"), _T("MultiMove"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, MultiMove);	  
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_MultiOffset"), _T("MultiOffset"),ACRX_CMD_MODAL | ACRX_CMD_REDRAW, MultiOffset);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_MultiStretch"), _T("MultiStretch"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, MultiStretch);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_MultiTrim"), _T("MultiTrim"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, MultiTrim);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_MultiFillet"), _T("MultiFillet"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, MultiFillet);	 
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_MultiExtend"), _T("MultiExtend"), ACRX_CMD_MODAL | ACRX_CMD_REDRAW, MultiExtend);		

	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_LayerCopy"), _T("LayerCopy"), ACRX_CMD_MODAL, LayerCopy);	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_LayerMove"), _T("LayerMove"), ACRX_CMD_MODAL, LayerMove);	

//-- by iknow... 2003.11.25 --//	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_DivideMeasureOffset"), _T("DivideMeasureOffset"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET, DivideMeasureOffset);		

//-- by iknow... 2004.07.01 --//
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_ElevRemove"), _T("ElevRemove"), ACRX_CMD_MODAL |  ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, ElevRemove);		
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_BaseScale"), _T("BaseScale"), ACRX_CMD_MODAL |  ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, BaseScale);		
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_BaseRotate"), _T("BaseRotate"), ACRX_CMD_MODAL |  ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, BaseRotate);		
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_Cpdeletelayerfilter"), _T("deletelayerfilter"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, DelFilter);		

//-- by iknow... 2006.6.27 --// 추가기능..
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_DeleteGhost"), _T("DeleteGhost"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, DeleteGhost);
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_DeleteGroup"), _T("DeleteGroup"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, DeleteGroup);
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_InitUcs"), _T("InitUcs"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, InitUcs);

//-- ryu code (2009.03.31) : 추가
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_Hatch2Boundary"), _T("Hatch2Boundary"), ACRX_CMD_MODAL|ACRX_CMD_USEPICKSET, Hatch2Boundary);
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_HatchTrim"), _T("HatchTrim"), ACRX_CMD_MODAL, HatchTrim);
	
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_ChamferCorner"), _T("ChamferCorner"), ACRX_CMD_MODAL|ACRX_CMD_REDRAW, ChamferCorner);

	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_MultiBreakOne"), _T("MultiBreakOne"), ACRX_CMD_MODAL|ACRX_CMD_REDRAW, MultiBreakOne);
	AddCommand(_T("CP10_MODIFYTOOLS_COMMANDS"), _T("_MultiBreakOne2"), _T("MultiBreakOne2"), ACRX_CMD_MODAL|ACRX_CMD_REDRAW, MultiBreakOne2);
}

// Unload this application. Unregister all objects
// registered in InitApplication.
void UnloadApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
	acedRegCmds->removeGroup(_T("CP10_MODIFYTOOLS_COMMANDS"));	
	//}}AFX_ARX_EXIT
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
