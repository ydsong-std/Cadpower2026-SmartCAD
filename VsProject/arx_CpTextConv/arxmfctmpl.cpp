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
#include "CmdReactor.h"

#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

/////////////////////////////////////////////////////////////////////////////
// Define the sole extension module object.

AC_IMPLEMENT_EXTENSION_MODULE(theArxDLL);

//extern void CpTextConvFunc();
extern "C" void TextConv();
//extern void CpTextConvPurgeFunc();
extern "C" void CpTextConvPurge();
////Global Pointer/////////////////////////
CCmdReactor *CpTextConvCmdReactor = NULL;
///////////////////////////////////////////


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

void AddCmd()
{
	acedRegCmds->addCommand(_T("CP95_TEXTCONV_COMMANDS"),  
							_T("_TextConv"),  
							_T("TextConv"), 
  							ACRX_CMD_MODAL, 
							//&CpTextConvFunc);
							&TextConv);

	acedRegCmds->addCommand(_T("CP95_TEXTCONV_COMMANDS"),  
							_T("_TextConvPurge"),  
							_T("CpTextConvPurge"), 
  							ACRX_CMD_MODAL, 
							//&CpTextConvPurgeFunc);
							&CpTextConvPurge);
}

void RemoveCmd()
{
	acedRegCmds->removeGroup(_T("CP95_TEXTCONV_COMMANDS"));	 
}

extern "C" __declspec(dllexport)
AcRx::AppRetCode acrxEntryPoint(AcRx::AppMsgCode msg, void* p)
{
	switch( msg ) 
	{
	case AcRx::kInitAppMsg: 
		acrxRegisterAppMDIAware(p);
		acrxUnlockApplication(p);
		//CpTextConvCmdReactor = new CCmdReactor();
		AddCmd();
		//acedEditor->addReactor(CpTextConvCmdReactor);
		break;
	case AcRx::kUnloadAppMsg: 
		//acedEditor->removeReactor(CpTextConvCmdReactor);
		//delete CpTextConvCmdReactor;
		RemoveCmd();
		break;
	default:
		break;
	}
	return AcRx::kRetOK;
}
