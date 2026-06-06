// Dimension.cpp : Initialization functions
#include "StdAfx.h"
#include "resource.h"
//#include "ArcDimensionEditorReactor.h"

#include "dimplist.h"
#include "DimMainDlg.h"



/*	- blocked by iknow
#include <afxdllx.h>
#include "dimplist.h"
#include "imd.h"
#include "Drs.h" // added by lado
*/


//-- by iknow... 2006.9.21 --// 호치수 업데이트 삭제..
//AsdkDataManager<CDocData> *gpDocVars = NULL;		
//ArcDimensionEditorReactor *gpEditorReactorr = NULL;

CDimMainDlg _DimMainDlg(CWnd::FromHandle(adsw_acadMainWnd()));

HINSTANCE _hdllInstance = NULL;
HINSTANCE m_hInstanceOld;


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
AC_IMPLEMENT_EXTENSION_MODULE(CP90DimensionDLL);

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
		CP90DimensionDLL.AttachInstance(hInstance);
//		InitAcUiDLL();
		m_hInstanceOld = AfxGetResourceHandle();

	} else if (dwReason == DLL_PROCESS_DETACH) {
		// Terminate the library before destructors are called
		CP90DimensionDLL.DetachInstance();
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

//-- by iknow... 2006.9.21 --// 호치수 업데이트 삭제..
		//ArcDimensionReactor::rxInit();
		//acrxBuildClassHierarchy();
		//gpDocVars = new AsdkDataManager<CDocData>;			
		//gpEditorReactorr = new ArcDimensionEditorReactor;	// Editor Reactor 할당
		break;

	case AcRx::kUnloadAppMsg:
		UnloadApplication();

//-- by iknow... 2006.9.21 --// 호치수 업데이트 삭제..
		//deleteAcRxClass(ArcDimensionReactor::desc());
		//delete gpDocVars;								
		//delete gpEditorReactorr;	// Editor Reactor 소거

		PTL.RemoveAll();			// Point List Free
		break;

//-- by iknow... 2006.9.21 --// 호치수 업데이트 삭제..
	//case AcRx::kLoadDwgMsg:
	//	if (!gpDocVars->docData().m_ArcDimReactor)
	//		new ArcDimensionReactor;						// DimStyleReactor 할당
	//	break;

									//	DimStyleReactor 소거 AsdkDataManager 로 이전..
//	case AcRx::kUnloadDwgMsg:
//		if (ArcDimensionReactor* pDimReactor = gpDocVars->docData().m_ArcDimReactor)
//			delete pDimReactor;	
//		break;
//
	}
	return AcRx::kRetOK;
}

void InitApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_INIT
	//}}AFX_ARX_INIT

	// TODO: add your initialization functions
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimDlg"), _T("DimDlg"), ACRX_CMD_MODAL, DimDlg);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimSetup"), _T("DimSetup"), ACRX_CMD_MODAL, DimSetup);	

	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimPointDraw"), _T("DimPointDraw"), ACRX_CMD_MODAL, &DimPointDraw);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimPointDrawH"), _T("DimPointDrawH"), ACRX_CMD_MODAL, &DimPointDrawH);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimPointDrawV"), _T("DimPointDrawV"), ACRX_CMD_MODAL, &DimPointDrawV);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimPointDrawA"), _T("DimPointDrawA"), ACRX_CMD_MODAL, &DimPointDrawA);	

	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimWindowDraw"), _T("DimWindowDraw"), ACRX_CMD_MODAL, &DimWindowDraw);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimWindowDrawH"), _T("DimWindowDrawH"), ACRX_CMD_MODAL, &DimWindowDrawH);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimWindowDrawV"), _T("DimWindowDrawV"), ACRX_CMD_MODAL, &DimWindowDrawV);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimWindowDrawA"), _T("DimWindowDrawA"), ACRX_CMD_MODAL, &DimWindowDrawA);	

	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimSubDraw"), _T("DimSubDraw"), ACRX_CMD_MODAL, &DimSubDraw);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimSubDrawUp"), _T("DimSubDrawUp"), ACRX_CMD_MODAL, &DimSubDrawUp);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimSubDrawDn"), _T("DimSubDrawDn"), ACRX_CMD_MODAL, &DimSubDrawDn);	

	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimLineDraw"), _T("DimLineDraw"), ACRX_CMD_MODAL, &DimLineDraw);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimLineDrawManu"), _T("DimLineDrawManu"), ACRX_CMD_MODAL, &DimLineDrawManu);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimLineDrawAuto"), _T("DimLineDrawAuto"), ACRX_CMD_MODAL, &DimLineDrawAuto);	

	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimEntityDraw"), _T("DimEntityDraw"), ACRX_CMD_MODAL, &DimEntityDraw);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimEntityDrawH"), _T("DimEntityDrawH"), ACRX_CMD_MODAL, &DimEntityDrawH);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimEntityDrawV"), _T("DimEntityDrawV"), ACRX_CMD_MODAL, &DimEntityDrawV);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimEntityDrawA"), _T("DimEntityDrawA"), ACRX_CMD_MODAL, &DimEntityDrawA);	

	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimRadiusDraw"), _T("DimRadiusDraw"), ACRX_CMD_MODAL, &DimRadiusDraw);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimAngularDraw"), _T("DimAngularDraw"), ACRX_CMD_MODAL, &DimAngularDraw);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimArcDraw"), _T("DimArcDraw"), ACRX_CMD_MODAL, DimArcDraw);	
	

	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimBlockChange"), _T("DimBlockChange"), ACRX_CMD_MODAL, &DimBlockChange);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimDivide"), _T("DimDivide"), ACRX_CMD_MODAL, &DimDivide);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimUnion"), _T("DimUnion"), ACRX_CMD_MODAL, &DimUnion);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimTextChange"), _T("DimTextChange"), ACRX_CMD_MODAL, &DimTextChange);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimTextMove"), _T("DimTextMove"), ACRX_CMD_MODAL, &DimTextMove);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimHome"), _T("DimHome"), ACRX_CMD_MODAL, &DimHome);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimReset"), _T("DimReset"), ACRX_CMD_MODAL, &DimReset);	
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DimReset2"), _T("DimReset2"), ACRX_CMD_MODAL, &DimReset2);	
	//DRS
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_DrawCenterLine"), _T("DrawCenterLine"), ACRX_CMD_MODAL, &DrawCenterLine);	
	//BubbleDraw
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_BubbleDraw"), _T("BubbleDraw"), ACRX_CMD_MODAL, &BubbleDraw);	
	//IMD
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_InsideMeasureDim"), _T("InsideMeasureDim"), ACRX_CMD_MODAL, &InsideMeasureDim);	
	//Module
	AddCommand(_T("CP90_DIMENSION_COMMAND"), _T("_ModuleDraw"), _T("ModuleDraw"), ACRX_CMD_MODAL, &ModuleDraw);	
}

// Unload this application. Unregister all objects
// registered inE InitApplication.
void UnloadApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
	//}}AFX_ARX_EXIT

	// TODO: clean up your application
	acedRegCmds->removeGroup(_T("CP90_DIMENSION_COMMAND"));	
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