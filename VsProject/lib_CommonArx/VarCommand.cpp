#include "stdafx.h"
#include "varcommand.h"
//#include "CpAcInfo.h"



//-- by iknow... 2006.8.29 --//
BOOL runByFunctionAddr(const TCHAR* globalCmd)
{
	AcRxFunctionPtr FunctionAddr;
	AcEdCommand* pCmd = acedRegCmds->lookupGlobalCmd(globalCmd);
	if (pCmd)
	{
		FunctionAddr = pCmd->functionAddr();
		if (FunctionAddr)
		{
			FunctionAddr();
			return TRUE;
		}
	}
	ads_printf(_T("\n%s 명령 수행 실패!"), globalCmd);
	acedPostCommandPrompt();
	return FALSE;
}

void ImageFrameCommand(int nVal)
{	
	TCHAR szString[8] = {0};
	_itot(nVal, szString, 10);	// 16.2 부터.. 

	ads_command(RTSTR, _T("IMAGEFRAME"), RTSTR, szString, RTNONE);
}


//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2007.5.9 --// 사용법 수정..




//CadpowerArxExpFunction* CadpowerArxExpFunction::GetInstance()	
//{
//	static CadpowerArxExpFunction instance_;
//	return &instance_; 
//}
//
//bool CadpowerArxExpFunction::loadModule(const TCHAR* fileName, bool printit, bool asCmd)
//{
//	if (CPX::eACLT == AcInfoMgroup())
//	{
//		typedef bool (*FuncPtr) (const TCHAR* fileName, bool printit, bool asCmd);
//		HMODULE hModule = GetModuleHandle(STRING_LTX_LOADER);	//-- by iknow... 2007.3.14 --// cadpower.irx 사용..
//		if (hModule) 
//		{
//			FuncPtr pFunc = (FuncPtr)::GetProcAddress(hModule, "loadModule");
//			if (pFunc)
//				return pFunc(fileName, printit, asCmd);
//		}
//	}
//	return acrxDynamicLinker->loadModule(fileName, printit, asCmd);
//}
//
//
//bool CadpowerArxExpFunction::loadModule2(const TCHAR* fileName, bool printit, bool asCmd)
//{
//	if (CPX::eACLT == AcInfoMgroup())
//	{
//		typedef bool (*FuncPtr) (const TCHAR* fileName, bool printit, bool asCmd);
//		HMODULE hModule = GetModuleHandle(STRING_LTX_LOADER);	//-- by iknow... 2007.3.14 --// cadpower.irx 사용..
//		if (hModule) 
//		{
//			FuncPtr pFunc = (FuncPtr)::GetProcAddress(hModule, "loadModule2");
//			if (pFunc)
//				return pFunc(fileName, printit, asCmd);
//		}
//	}
//	return acrxDynamicLinker->loadModule(fileName, printit, asCmd);
//}

