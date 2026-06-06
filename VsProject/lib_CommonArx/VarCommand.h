#pragma once


//////////////////////////////////////////////////////////////////////////
//
//  FILE:       
//
//  PROJECT:    -
//
//  COMPONENT:  -
//
//  AUTHOR:     iknow
//
//  DATE:       2005/04/22
//
//  COMMENTS:	 LT 버전에서 arx load가 cadpower.irx 에서만 가능
//				acrxDynamicLinker->loadModule() 에서
//				CADPOWER_LTX_FUNC->loadModule() 로...
//             
//              
//////////////////////////////////////////////////////////////////////////



//////////////////////////////////////////////////////////////////////////

extern "C" int ads_queueexpr(TCHAR*);

//////////////////////////////////////////////////////////////////////////

#define IMAGE_FRAME_CMD(x)	ImageFrameCommand(x)

void ImageFrameCommand(int nVal);

BOOL runByFunctionAddr(const TCHAR* globalCmd);


//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2007.5.9 --// 사용법 수정..
inline bool CpxLoadModule(const TCHAR* fileName, bool printit, bool asCmd = false)
{
	//typedef bool (*FuncPtr) (const TCHAR* fileName, bool printit, bool asCmd);
	//HMODULE hModule = GetModuleHandle(STRING_LTX_LOADER);
	//if (hModule) 
	//{
	//	FuncPtr pFunc = (FuncPtr)::GetProcAddress(hModule, "loadModule");
	//	if (pFunc)
	//		return pFunc(fileName, printit, asCmd);
	//	if (printit)
	//		acutPrintf(_T("\n해당 기능을 찾을수 없습니다!"));

	//}
	//else if(printit)
	//	acutPrintf(_T("\n해당 모듈을 찾을수 없습니다!"));
	return false;
};

//#define CADPOWER_LTX_FUNC	CadpowerArxExpFunction::GetInstance()
//class CadpowerArxExpFunction
//{
//public:
//	static CadpowerArxExpFunction* GetInstance();
//	bool loadModule(const TCHAR* fileName, bool printit, bool asCmd = false);
//	bool loadModule2(const TCHAR* fileName, bool printit, bool asCmd = false);
//};






