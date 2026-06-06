// CallCpHelp.cpp : Defines the entry point for the DLL application.
//

#include "stdafx.h"
#include "tchar.h"


//-- by iknow... 2007.4.20 --// PlatformSDK 폴더 라이브러리 사용...
#include <HtmlHelp.h>
#pragma comment(lib, "HtmlHelp.lib")
//#include "./Lib/HtmlHelp.h"
//#pragma comment(lib, "../Lib/HtmlHelp.lib")



BOOL APIENTRY DllMain( HANDLE hModule, 
                       DWORD  ul_reason_for_call, 
                       LPVOID lpReserved
					 )
{
    return TRUE;
}

extern "C" __declspec(dllexport)
int CallCpHelp(LPCTSTR lpszCommand, LPCTSTR lpszPath)
{
	TCHAR pszPath[256] = {0};
	if (lpszPath) ::lstrcpy(pszPath, lpszPath);
	else return 0;


	HtmlHelp(NULL, pszPath, HH_DISPLAY_TOPIC, NULL);
	return 1;

	if (!lpszCommand) {
		HtmlHelp(NULL, pszPath, HH_DISPLAY_TOPIC, NULL);
		return 1;
	}

	HH_AKLINK link;
	link.cbStruct =     sizeof(HH_AKLINK) ;
	link.fReserved =    FALSE;
	link.pszKeywords =  lpszCommand  ; 
	link.pszUrl =       NULL ; 
	link.pszMsgText =   _T("해당 항목을 찾을 수 없습니다.") ; 
	link.pszMsgTitle =  _T("HELP Error") ; 
	link.pszWindow =    NULL ;
	link.fIndexOnFail = FALSE;

	HtmlHelp(NULL, pszPath, HH_DISPLAY_INDEX, (DWORD)lpszCommand);
	HtmlHelp(NULL, pszPath, HH_KEYWORD_LOOKUP, (DWORD)&link);

	return 1;
}