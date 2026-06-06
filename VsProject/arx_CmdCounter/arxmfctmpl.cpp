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
#include "cmdReactor.h"
#include "VersionFunc.h" // added by lado
#include "MainFunc.h" // added by lado

HINSTANCE _hdllInstance; // added by lado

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
		_hdllInstance = hInstance; // added by lado
	} else if (dwReason == DLL_PROCESS_DETACH)
        theArxDLL.DetachInstance();  
	
	return 1;   // ok
}

// begin-lado
bool MsgHookFunc(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_F1) {
		SHORT iState = GetAsyncKeyState(VK_SHIFT);
		if (iState<0) {
			//ads_alert("OK");
			CpHelp();
			return true;
		}
	}
	return false;
}

void AddCmd()
{
	acedRegCmds->addCommand(_T("CP90_MAIN_COMMANDS"), _T("_??"), _T("CpHelp"), ACRX_CMD_TRANSPARENT, &CpHelp);  
//	acedRegCmds->addCommand("CP90_MAIN_COMMANDS", "_CadpowerLock", "CadpowerLock", ACRX_CMD_MODAL, &CadpowerLock);

	acedRegCmds->addCommand(_T("CP96_VERSION_COMMANS"), _T("_Ver"), _T("CpVer"), ACRX_CMD_MODAL, &CpVer);  
	acedRegCmds->addCommand(_T("CP96_VERSION_COMMANS"), _T("_CmdVer"), _T("CmdVer"), ACRX_CMD_TRANSPARENT, &CmdVer);

	acedRegCmds->addCommand(_T("CP96_VERSION_COMMANS"), _T("_CmdVer"), _T("CmdVer"), ACRX_CMD_TRANSPARENT, &CmdVer);

	//acedRegCmds->addCommand(_T("CP96_VERSION_COMMANS"), _T("_StartDetectiveModeless"), _T("StartDetectiveModeless"), ACRX_CMD_SESSION, &StartDetectiveModeless);
	//acedRegCmds->addCommand(_T("CP96_VERSION_COMMANS"), _T("_EndDetectiveModeless"), _T("EndDetectiveModeless"), ACRX_CMD_SESSION, &EndDetectiveModeless);

	acedRegisterFilterWinMsg(MsgHookFunc);
}

void RemoveCmd()
{
	acedRemoveFilterWinMsg(MsgHookFunc);

	acedRegCmds->removeGroup(_T("CP90_MAIN_COMMANDS"));  
	acedRegCmds->removeGroup(_T("CP96_VERSION_COMMANS"));  
}

// end-lado

//
// Entry point - called after DllMain() is called
//
CCmdReactor *gpCmdReactor = NULL;

extern "C" __declspec(dllexport)
AcRx::AppRetCode acrxEntryPoint(AcRx::AppMsgCode msg, void* p)
{
	switch( msg ) 
	{
	case AcRx::kInitAppMsg: 
		acrxRegisterAppMDIAware(p);
		acrxUnlockApplication(p);
		AddCmd(); // added by lado
		gpCmdReactor = new CCmdReactor();
		acedEditor->addReactor(gpCmdReactor);
		srand( (unsigned)time( NULL ) );
		
		StartDetectiveModeless();
		
		break;
	case AcRx::kUnloadAppMsg: 

		EndDetectiveModeless();

		acedEditor->removeReactor(gpCmdReactor);
		delete gpCmdReactor;
		RemoveCmd();

		break;
	default:
		break;
	}
	return AcRx::kRetOK;
}
