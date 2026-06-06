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

HINSTANCE _hdllInstance;
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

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

void AddCmd()
{
	acedRegCmds->addCommand(_T("CP95_ONEKEY_COMMANDS"), _T("_OneKey"), _T("OneKey"), ACRX_CMD_MODAL, OneKey);	

//-- by iknow... 2003.12.31 --//
	acedRegCmds->addCommand(_T("CP95_ONEKEY_COMMANDS"), _T("_PGPupdate"), _T("PGPupdate"), ACRX_CMD_MODAL, PGPupdate);	
}

void RemoveCmd()
{
	acedRegCmds->removeGroup(_T("CP95_ONEKEY_COMMANDS"));	
}

extern "C" __declspec(dllexport)
AcRx::AppRetCode acrxEntryPoint(AcRx::AppMsgCode msg, void* p)
{
	switch( msg ) 
	{
	case AcRx::kInitAppMsg:
		acrxRegisterAppMDIAware(p);
		acrxUnlockApplication(p);	
		AddCmd();
		PGPupdate();
		break;
	case AcRx::kUnloadAppMsg: 
		RemoveCmd();
		break;
	default:
		break;
	}
	return AcRx::kRetOK;
}
