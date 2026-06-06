// CpRegInfo.cpp : 해당 DLL의 초기화 루틴을 정의합니다.
//

#include "stdafx.h"
#include "CpRegInfo.h"
//#include <afxdllx.h>
//#include "resource.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif


//
//static AFX_EXTENSION_MODULE CpRegInfoDLL = { NULL, NULL };
//
//extern "C" int APIENTRY
//DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
//{
//	// lpReserved를 사용하는 경우 다음을 제거하십시오.
//	UNREFERENCED_PARAMETER(lpReserved);
//
//	if (dwReason == DLL_PROCESS_ATTACH)
//	{
//		TRACE0("CpRegInfo.DLL 초기화!\n");
//		
//		// 확장 DLL을 한 번만 초기화합니다.
//		if (!AfxInitExtensionModule(CpRegInfoDLL, hInstance))
//			return 0;
//
//		// 이 DLL을 리소스 체인에 삽입합니다.
//		// 참고: 이 확장 DLL이 MFC 응용 프로그램이
//		// 아닌 ActiveX 컨트롤 같은 MFC 기본 DLL에
//		// 의해 명시적으로 링크되어 있는 경우에는
//		// DllMain에서 이 줄을 제거하고, 제거한 줄은 이 확장 DLL에서
//		// 내보낸 별도의 함수에 추가합니다.
//		// 그런 다음 이 확장 DLL을 사용하는 기본 DLL은
//		// 해당 함수를 명시적으로 호출하여 이 확장 DLL을
//		// 초기화해야 합니다. 그렇지 않으면, CDynLinkLibrary 개체가
//		// 확장 DLL의 리소스 체인에 추가되지 않으므로
//		// 심각한 문제가 발생합니다.
//
//		new CDynLinkLibrary(CpRegInfoDLL);
//
//	}
//	else if (dwReason == DLL_PROCESS_DETACH)
//	{
//		TRACE0("CpRegInfo.DLL 종료!\n");
//
//		// 소멸자가 호출되기 전에 라이브러리를 종료합니다.
//		AfxTermExtensionModule(CpRegInfoDLL);
//	}
//	return 1;   // 확인
//}
//



BEGIN_MESSAGE_MAP(CpRegInfoApp, CWinApp)
END_MESSAGE_MAP()


// CpRegInfoApp 생성

CpRegInfoApp::CpRegInfoApp()
{
	// TODO: 여기에 생성 코드를 추가합니다.
	// InitInstance에 모든 중요한 초기화 작업을 배치합니다.
}


// 유일한 CpRegInfoApp 개체입니다.

CpRegInfoApp theApp;


// CUpdateFuncApp 초기화

BOOL CpRegInfoApp::InitInstance()
{
	CWinApp::InitInstance();

	return TRUE;
}

	#define REG_APP_KEY			REG_APP_1_KEY
	#define	REG_APP_VER			REG_APP_1_VER
	#define REG_APP_MGR			REG_APP_1_MGR
//
	#define REG_APP_REG_NAME	REG_APP_1_REG_NAME
	#define REG_APP_SN_POL		REG_APP_1_SN_POL
	#define REG_APP_MGR_FILTER	REG_APP_1_MGR_FILTER
	#define REG_APP_PRD_FILTER	REG_APP_1_PRD_FILTER
	#define REG_APP_VER_FILTER	REG_APP_1_VER_FILTER
	#define REG_APP_REL_FILTER	REG_APP_1_REL_FILTER



//-- by iknow... 2006.5.11 --//
// MBCS 및 UNICODE 모률의 공통 사용을 위해.. 파라미터를 MBCS 로 고정..
// 각 ARX 등의 매개변수 문자열은 MBCS로 사용...


extern "C" __declspec(dllexport) 
bool  GetCpRegString(LPSTR lpszString, int nBufferSize)
{
	return (strcpy(lpszString, CT2A(REG_APP_KEY))!=NULL);
}

//	_T("R14.0")
extern "C" __declspec(dllexport)
bool GetCpVerString(LPSTR lpszString, int nBufferSize)
{
	return (strcpy(lpszString, CT2A(REG_APP_VER))!=NULL);
}

//	_T("CADPOWER")
extern "C" __declspec(dllexport)
bool GetCpTypeString(LPSTR lpszString, int nBufferSize)
{
	return (strcpy(lpszString, CT2A(REG_APP_MGR))!=NULL);
}

//////////////////////////////////////////////////////////////////////////
// 필요에 따라 호출됨...

//	_T("CADPOWER 2009")
extern "C" __declspec(dllexport) 
bool  GetCpRegNameString(LPSTR lpszString, int nBufferSize)
{
	return (strcpy(lpszString, CT2A(REG_APP_REG_NAME))!=NULL);
}

//	_T("19")
extern "C" __declspec(dllexport) 
bool  GetCpSnPolString(LPSTR lpszString, int nBufferSize)
{
	return (strcpy(lpszString, CT2A(REG_APP_SN_POL))!=NULL);
}

extern "C" __declspec(dllexport) 
bool  GetAcFilterVal(int& nMgr, int& nPrd, int& nVer, int& nRel)
{
	nMgr = REG_APP_MGR_FILTER;
	nPrd = REG_APP_PRD_FILTER;
	nVer = REG_APP_VER_FILTER;
	nRel = REG_APP_REL_FILTER;
	return true;
}



/*
#ifdef _LT
	#define VER_APPKEY	VER_APPKEY_CPLT
	#define	VER_STRING	VER_STRING_CPLT
	#define VER_APPNAME	VER_APPNAME_CPLT
#else
	#define VER_APPKEY	VER_APPKEY_CP
	#define VER_STRING	VER_STRING_CP
	#define VER_APPNAME	VER_APPNAME_CP
#endif


//-- by iknow... 2006.5.11 --//
// MBCS 및 UNICODE 모률의 공통 사용을 위해.. 파라미터를 MBCS 로 고정..
// 각 ARX 등의 매개변수 문자열은 MBCS로 사용...
extern "C" __declspec(dllexport)
bool GetCpTypeString(LPSTR lpszString, int nBufferSize)
{
	return (strcpy(lpszString, CT2A(VER_APPNAME))!=NULL);
}


extern "C" __declspec(dllexport) 
bool  GetCpRegString(LPSTR lpszString, int nBufferSize)
{
	return (strcpy(lpszString, CT2A(VER_APPKEY))!=NULL);
}

//	R12.0 
extern "C" __declspec(dllexport)
bool GetCpVerString(LPSTR lpszString, int nBufferSize)
{
	return (strcpy(lpszString, CT2A(VER_STRING))!=NULL);
}
*/
