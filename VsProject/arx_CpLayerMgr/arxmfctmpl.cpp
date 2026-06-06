// (C) Copyright 1996-1998 by Autodesk, Inc. 
//
// Permission to use, copy, modify, and distribute this software in
// object code form for any purpose and without fee is hereby granted, 
// provided that the above copyright notice appears in all copies and 
// that both that copyright notice and the limited warranty and
// restricted rights notice below appear in all supporting 
// documentation.
//
// AUTODESK PROVIDES THIS PROGRAM "AS IS" AND WITH ALL FAULTS. 
// AUTODESK SPECIFICALLY DISCLAIMS ANY IMPLIED WARRANTY OF
// MERCHANTABILITY OR FITNESS FOR A PARTICULAR USE.  AUTODESK, INC. 
// DOES NOT WARRANT THAT THE OPERATION OF THE PROGRAM WILL BE
// UNINTERRUPTED OR ERROR FREE.
//
// Use, duplication, or disclosure by the U.S. Government is subject to 
// restrictions set forth in FAR 52.227-19 (Commercial Computer
// Software - Restricted Rights) and DFAR 252.227-7013(c)(1)(ii)
// (Rights in Technical Data and Computer Software), as applicable.
//
//////////////////////////////////////////////////////////////
//
// Includes
//
//////////////////////////////////////////////////////////////
#include "stdafx.h"
#include <aced.h>
#include <rxregsvc.h>
#include <acutads.h>
#include <rxmfcapi.h>
#include <AcExtensionModule.h>
#include "LayerReactor.h"
#include "LayerMgrDlg.h"
#include "DocReactor.h"

#include "LayerFunc.h"

#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif
HINSTANCE _hdllInstance;

//extern CString DocName; // blocked by lado
extern CLayerMgrDlg* pDlg;

////Global ACDbReactor Pointer/////////////
//class CLayerReactor; // blocked by lado
CLayerReactor *pLayerReactor = NULL;

void addLayerReactor();
void clearLayerReactor();
/////////////////////////////////////////////////////////////////////////////
// Define the sole extension module object.

AC_IMPLEMENT_EXTENSION_MODULE(theArxDLL);

//////////////////////////////////////////////////////////////
//
// MFC Initialization - DllMain will be called first once 
// the application loaded.
//
//////////////////////////////////////////////////////////////
extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH) {
        theArxDLL.AttachInstance(hInstance);
		_hdllInstance = hInstance;
	} else if (dwReason == DLL_PROCESS_DETACH)
        theArxDLL.DetachInstance();  
	
	return 1;   // ok
}

//
// Entry point - called after DllMain() is called
//

void AddCmd()
{
	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_LayerMgr"),	
							_T("LayerMgr"),	
  							ACRX_CMD_TRANSPARENT,
							&LayerMgr);
	
	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_LayerCur"),	
							_T("LayerCur"),	
  							ACRX_CMD_TRANSPARENT,
							&LayerCur);

	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_LayerOff"),	
							_T("LayerOff"),	
  							ACRX_CMD_TRANSPARENT,
							&LayerOff);
	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_LayerExceptOff"),		
							_T("LayerExceptOff"),	
  							ACRX_CMD_TRANSPARENT,
							&LayerExceptOff);

	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_LayerOn"),	
							_T("LayerOn"),	
  							ACRX_CMD_TRANSPARENT,
							&LayerOn);

	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_LayerFreeze"),	
							_T("LayerFreeze"),	
  							ACRX_CMD_TRANSPARENT,
							&LayerFreeze);
	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_LayerExceptFrozen"),	
							_T("LayerExceptFreeze"),	
  							ACRX_CMD_TRANSPARENT,
							&LayerExceptFreeze);

	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_LayerThaw"),	
							_T("LayerThaw"),	
  							ACRX_CMD_TRANSPARENT,
							&LayerThaw);

	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_LayerLock"),	
							_T("LayerLock"),	
  							ACRX_CMD_TRANSPARENT,
							&LayerLock);

	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_LayerUnLock"),	
							_T("LayerUnLock"),	
  							ACRX_CMD_TRANSPARENT,
							&LayerUnLock);

	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_LayerRegen"),		
							_T("LayerRegen"),	
  							ACRX_CMD_TRANSPARENT,
							&LayerRegen);

	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_LayerChange"),	
							_T("LayerChange"),	
  							ACRX_CMD_MODAL,
							&LayerChange);

	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_LayerOffset"),	
							_T("LayerOffset"),	
  							ACRX_CMD_MODAL,
							&LayerOffset);

	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_CurLayerChangeOffset"),	
							_T("CurLayerChangeOffset"),	
  							ACRX_CMD_MODAL,
							&CurLayerChangeOffset); // added by lado - 2002/02/20

	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_AllByLayerColor"),		
							_T("AllByLayerColor"),	
  							ACRX_CMD_MODAL,
							&AllByLayerColor);

	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_AllByLayerLineType"),		
							_T("AllByLayerLineType"),	
  							ACRX_CMD_MODAL,
							&AllByLayerLineType);

	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_AllByLayerLineWeight"),		
							_T("AllByLayerLineWeight"),	
  							ACRX_CMD_MODAL,
							&AllByLayerLineWeight);

	acedRegCmds->addCommand(_T("CP90_LAYERMGR_COMMANDS"),	
							_T("_AllByLayerProp"),		
							_T("AllByLayerProp"),	
  							ACRX_CMD_MODAL,
							&AllByLayerProp);
}

void RemoveCmd()
{
	acedRegCmds->removeGroup(_T("CP90_LAYERMGR_COMMANDS"));	
}

extern "C" __declspec(dllexport)
AcRx::AppRetCode acrxEntryPoint(AcRx::AppMsgCode msg, void* p)
{
	switch( msg ) 
	{
	case AcRx::kInitAppMsg: 
		gpDocReactor = new AsdkDocReactor;
		acrxRegisterAppMDIAware(p);
		acrxUnlockApplication(p);	
		AddCmd();
		acDocManager->addReactor(gpDocReactor);
	//	addLayerReactor(); // blocked by lado
		break;
	case AcRx::kUnloadAppMsg: 
		clearLayerReactor();
		acDocManager->removeReactor(gpDocReactor);
		RemoveCmd();
		delete gpDocReactor;
		if (pDlg) {
			pDlg->DestroyWindow();
			delete pDlg;
		}
		break;
	case AcRx::kLoadDwgMsg:
        // New AcDbDatabase, so if reactor exists attach it.
		//if (pDlg) pDlg->InitOpenedDwg();
        addLayerReactor();
		break;
	case AcRx::kUnloadDwgMsg:
		break;
	default:
		break;
	}
	return AcRx::kRetOK;
}

void addLayerReactor()
{
    if (pLayerReactor == NULL) {
        pLayerReactor = new CLayerReactor();
    }
    acdbCurDwg()->addReactor(pLayerReactor);
}
//////////////////////////////////////////////////////////
// Removes the database reactor
void clearLayerReactor()
{
    if (acdbCurDwg() != NULL) {
        acdbCurDwg()->removeReactor(pLayerReactor);
        delete pLayerReactor;
        pLayerReactor = NULL;
    }
}
