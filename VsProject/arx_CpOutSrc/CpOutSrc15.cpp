#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include <aced.h>
#include <rxregsvc.h>
#include <acutads.h>
#include <rxmfcapi.h>
#include "AcExtensionModule.h"


//	HINSTANCE _hdllInstance =NULL ;			//-- by iknow... 2003.10.09 --//


void initApp();
void unloadApp();
void CpInitVar();

extern "C" {
void AreaCut();
void CeilFrameDraw();
void GridElevDraw();
void GlassWallDraw2();
void RampDraw();
void SlabBeamDraw();
void SpiralStairDraw();

// 추가
void DimensionLengthenModify();	//-- by iknow... 2004.07.23 --//
void DimensionAlign(); 
void ExtendLine();
void MultiLengthen();
void AreaStretch();
void LayerCheck();
void LayerJoin();

}

/////////////////////////////////////////////////////////////////////////////
// Define the sole extension module object.

AC_IMPLEMENT_EXTENSION_MODULE(theArxDLL);

//////////////////////////////////////////////////////////////
//
// MFC Initialization - DllMain will be called first once 
// the application loaded.
//
//////////////////////////////////////////////////////////////

HINSTANCE _hdllInstance =NULL ;	//-- by iknow... 2005.5.12 --//  refactoring

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		_hdllInstance = hInstance;	//-- by iknow... 2005.5.12 --//  refactoring
		theArxDLL.AttachInstance(hInstance);
	}
	else if (dwReason == DLL_PROCESS_DETACH)
		theArxDLL.DetachInstance();  

	return 1;   // ok
}

//
// Entry point - called after DllMain() is called
//
extern "C" __declspec(dllexport)
AcRx::AppRetCode acrxEntryPoint(AcRx::AppMsgCode msg, void* p)
{
	switch( msg ) 
	{
	case AcRx::kInitAppMsg: 
		acrxDynamicLinker->unlockApplication(p);
		acrxDynamicLinker->registerAppMDIAware(p);	

		initApp();
		break;
	case AcRx::kUnloadAppMsg: 
		unloadApp();
		break;
	default:
		break;
	}
	return AcRx::kRetOK;
}

void initApp()
{	
	acedRegCmds->addCommand( _T("CP10_OUTSRC_COMMANDS"), _T("_AreaCut"), _T("AreaCut"), ACRX_CMD_MODAL, &AreaCut);	
	acedRegCmds->addCommand( _T("CP10_OUTSRC_COMMANDS"), _T("_CeilFrameDraw"), _T("CeilFrameDraw"), ACRX_CMD_MODAL, &CeilFrameDraw);	
	acedRegCmds->addCommand( _T("CP10_OUTSRC_COMMANDS"), _T("_GridElevDraw"), _T("GridElevDraw"), ACRX_CMD_MODAL, &GridElevDraw);	
	acedRegCmds->addCommand( _T("CP10_OUTSRC_COMMANDS"), _T("_GlassWallDraw2"), _T("GlassWallDraw2"), ACRX_CMD_MODAL, &GlassWallDraw2);	
	acedRegCmds->addCommand( _T("CP10_OUTSRC_COMMANDS"), _T("_RampDraw"), _T("RampDraw"), ACRX_CMD_MODAL, &RampDraw);	
	acedRegCmds->addCommand( _T("CP10_OUTSRC_COMMANDS"), _T("_SlabBeamDraw"), _T("SlabBeamDraw"), ACRX_CMD_MODAL, &SlabBeamDraw);	
	acedRegCmds->addCommand( _T("CP10_OUTSRC_COMMANDS"), _T("_SpiralStairDraw"), _T("SpiralStairDraw"), ACRX_CMD_MODAL, &SpiralStairDraw);	

	acedRegCmds->addCommand( _T("CP10_OUTSRC_COMMANDS"), _T("_DimExtensionModi"), _T("DimExtensionModi"), ACRX_CMD_MODAL, &DimensionLengthenModify);	
	acedRegCmds->addCommand( _T("CP10_OUTSRC_COMMANDS"), _T("_DimensionAlign"), _T("DimensionAlign"), ACRX_CMD_MODAL, &DimensionAlign);	
	acedRegCmds->addCommand( _T("CP10_OUTSRC_COMMANDS"), _T("_ExtendLine"), _T("ExtendLine"), ACRX_CMD_MODAL, &ExtendLine);	
	acedRegCmds->addCommand( _T("CP10_OUTSRC_COMMANDS"), _T("_MultiLengthen"), _T("MultiLengthen"), ACRX_CMD_MODAL, &MultiLengthen);	
	acedRegCmds->addCommand( _T("CP10_OUTSRC_COMMANDS"), _T("_AreaStretch"), _T("AreaStretch"), ACRX_CMD_MODAL, &AreaStretch);	
	acedRegCmds->addCommand( _T("CP10_OUTSRC_COMMANDS"), _T("_LayerTest"), _T("LayerTest"), ACRX_CMD_MODAL, &LayerCheck);	
	acedRegCmds->addCommand( _T("CP10_OUTSRC_COMMANDS"), _T("_LayerMerge"), _T("LayerMerge"), ACRX_CMD_MODAL, &LayerJoin);	
	CpInitVar();
}



void unloadApp()
{
	acedRegCmds->removeGroup( _T("CP10_OUTSRC_COMMANDS") );	
}


bool CheckFunction()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return false;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return false;
	}
	return true;
}
