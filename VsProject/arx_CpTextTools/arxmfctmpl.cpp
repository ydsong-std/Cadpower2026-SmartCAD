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

#include "TextFunc.h" // added by lado
#include "TextUtil.h" //-- by iknow... 2004.07.28 --//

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
	acedRegCmds->addCommand( _T("CP95_TEXTTOOL_COMMANDS"), _T("_CharChange"), _T("CharChange"),  
							ACRX_CMD_MODAL, &CharChange);
	acedRegCmds->addCommand( _T("CP95_TEXTTOOL_COMMANDS"), _T("_NumAlphaDraw"), _T("NumAlphaDraw"), 
							ACRX_CMD_MODAL, &NumAlphaDraw);
	acedRegCmds->addCommand( _T("CP95_TEXTTOOL_COMMANDS"), _T("_TextSizeModify"), _T("TextSizeModify"),  
							ACRX_CMD_MODAL, &TextSizeModify);
	acedRegCmds->addCommand( _T("CP95_TEXTTOOL_COMMANDS"), _T("_TextAllSame"), _T("TextAllSame"),//-- by iknow... 2004.02.17 --//...
				ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET |ACRX_CMD_REDRAW , &TextAllSame);		
	acedRegCmds->addCommand( _T("CP95_TEXTTOOL_COMMANDS"), _T("_TextScaleChange"), _T("TextScaleChange"),  
							ACRX_CMD_MODAL, &TextScaleChange);

	acedRegCmds->addCommand( _T("CP95_TEXTTOOL_COMMANDS"), _T("_TextChange"), _T("TextChange"), ACRX_CMD_MODAL| ACRX_CMD_REDRAW, TextChange);

	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_ChangeText"), _T("ChangeText"), ACRX_CMD_MODAL| ACRX_CMD_REDRAW, ChangeText);

	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_TextStrMod"), _T("TextStrMod"), ACRX_CMD_MODAL| ACRX_CMD_REDRAW, TextStrMod);


	acedRegCmds->addCommand( _T("CP95_TEXTTOOL_COMMANDS"), _T("_BoxTextDraw"), _T("BoxTextDraw"),  
							ACRX_CMD_MODAL, &BoxTextDraw);
	acedRegCmds->addCommand( _T("CP95_TEXTTOOL_COMMANDS"), _T("_TextBoxDraw"), _T("TextBoxDraw"),  
							ACRX_CMD_MODAL, &TextBoxDraw);

	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_ChangeStyle"), _T("ChangeStyle"), 
				 ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, ChangeStyle);
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_ChangeHeight"), _T("ChangeHeight"), 
				 ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, ChangeHeight);
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_SmallNumberText"), _T("SmallNumberText"), 
				 ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, SmallNumberText);
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_SelectTextStyle"), _T("SelectTextStyle"), 
				 ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, SelectTextStyle);
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_TextCutMerge"), _T("TextCutMerge"), 
				 ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, TextCutMerge);
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_TextJustifyModify"), _T("TextJustifyModify"), 
				 ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, TextJustifyModify);
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_TextRotate"), _T("TextRotate"), 
				 ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, TextRotate);
//	acedRegCmds->addCommand("CP10_TEXT_COMMANDS", "_TextSizeModify2", "TextSizeModify2",
//				 ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, TextSizeModify2);
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_TextStyleModify"), _T("TextStyleModify"), 
				 ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, TextStyleModify);
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_TextSelectDraw"), _T("TextSelectDraw"), 
				 ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, TextSelectDraw);
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_TextWidthFactor"), _T("TextWidthFactor"), 
				 ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, TextWidthFactor);
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_LineTextDraw"), _T("LineTextDraw"), 
				 ACRX_CMD_MODAL, LineTextDraw);
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_WindowSymbolText"), _T("WindowSymbolText"), 
				 ACRX_CMD_MODAL, WindowSymbolText);
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_TextExplode"), _T("TextExplode"), 
				 ACRX_CMD_MODAL, TextExplode);

//-- by iknow... 2004.07.28 --//	keyMac 에서 가져옴.
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_DansunText"), _T("DansunText"), ACRX_CMD_MODAL, DansunText); 
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_BoksunText"), _T("BoksunText"), ACRX_CMD_MODAL, BoksunText); 
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_BatangText"), _T("BatangText"), ACRX_CMD_MODAL, BatangText); 
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_DodumText"), _T("DodumText"), ACRX_CMD_MODAL, DodumText); 
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_GulimText"), _T("GulimText"), ACRX_CMD_MODAL, GulimText); 

//-- by iknow... 2005.12.7 --//	명령행 기반 이전 명령 추가. 추후 삭제 예정...(사용자 요청)
	acedRegCmds->addCommand( _T("CP10_TEXT_COMMANDS"), _T("_TextChange_"), _T("TextChange_"), ACRX_CMD_MODAL, TextChange_); 
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_ChangeText_"), _T("ChangeText_"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, ChangeText_); 
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_TextStrMod_"), _T("TextStrMod_"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, TextStrMod_); 
	acedRegCmds->addCommand(_T("CP10_TEXT_COMMANDS"), _T("_TextJustifyModify_"), _T("TextJustifyModify_"), ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET | ACRX_CMD_REDRAW, TextJustifyModify_); 

}

void RemoveCmd()
{
	acedRegCmds->removeGroup(_T("CP95_TEXTTOOL_COMMANDS")); 
	acedRegCmds->removeGroup(_T("CP10_TEXT_COMMANDS")); 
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
