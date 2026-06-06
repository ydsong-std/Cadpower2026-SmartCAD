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

#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif
HINSTANCE _hdllInstance = NULL; // added by lado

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

	_hdllInstance = hInstance; // added by lado

	if (dwReason == DLL_PROCESS_ATTACH)
        theArxDLL.AttachInstance(hInstance);
	else if (dwReason == DLL_PROCESS_DETACH)
        theArxDLL.DetachInstance();  
	
	return 1;   // ok
}

//
// Entry point - called after DllMain() is called
//
//extern void CallTableDlg();
extern "C" void TableDraw();
extern "C" void Excel2Table(); // added by lado
extern "C" void PurgeText(); // added by lado

void AddCmd()
{
	acedRegCmds->addCommand( _T("CP95_TABLEDLG_COMMANDS"), _T("_TableDraw"), _T("TableDraw"), 
  				ACRX_CMD_MODAL, &TableDraw);// &CallTableDlg );

	acedRegCmds->addCommand( _T("CP10_TABLEDLG_COMMANDS"), _T("_Excel2Table"), _T("Excel2Table"), 
  				ACRX_CMD_MODAL, &Excel2Table); // added by lado
	acedRegCmds->addCommand( _T("CP10_TABLEDLG_COMMANDS"), _T("_PurgeText"), _T("PurgeText"), 
  				ACRX_CMD_MODAL, &PurgeText); // added by lado
}

void RemoveCmd()
{
	acedRegCmds->removeGroup( _T("CP95_TABLEDLG_COMMANDS") ); 

	acedRegCmds->removeGroup( _T("CP10_TABLEDLG_COMMANDS") ); // added by lado 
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
		break;
	case AcRx::kUnloadAppMsg: 
		RemoveCmd();
		break;
	default:
		break;
	}
	return AcRx::kRetOK;
}
