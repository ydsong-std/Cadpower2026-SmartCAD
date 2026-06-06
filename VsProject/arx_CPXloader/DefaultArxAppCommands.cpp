//
// ObjectARX defined commands, created by  [2005-08-03], , 

#include "StdAfx.h"
#include "StdArx.h"


//////////////////////////////////////////////////////////////////////////


extern "C" __declspec(dllexport) 
bool loadModule(LPCTSTR lpszFileName, bool printit, bool asCmd)
{
//#ifndef _WIN64
	//-- by iknow... 2006.6.21 --// Unicode 및 MBCS 지원..AutoCAD LT 2007 에서도.. LTX 는 char 사용됨..
	acrxLoadModule(lpszFileName, printit);  // ?? 메시지...
//#endif
	return true;
}

extern "C" __declspec(dllexport) 
bool loadModule2(LPCTSTR lpszFileName, bool printit, bool asCmd)
{
	//-- by iknow... 2006.6.21 --//	바이너리 변환후 사용가능했으나, LT 2007 부터 사용불가
	return acrxDynamicLinker->loadModule(lpszFileName, printit, asCmd);
}



//////////////////////////////////////////////////////////////////////////

int GetTextCmdLineCount()
{
	int nCount;

	CRect rect;
	acedGetAcadTextCmdLine()->GetClientRect(&rect);
	LOGFONT lf;
	acedGetAcadTextCmdLine()->GetFont()->GetLogFont(&lf);
	nCount = rect.Height() / abs(lf.lfHeight);

	return nCount;
}

void CmdList()
{
	// TODO: Implement the command
	ads_textscr();
	ads_printf(_T("\n>> Command List.."));  

	AcEdCommandIterator * Iter;
	const AcEdCommand *pCommand;
	CString GroupName;
	int nRow = 0;
	int nMaxRow = GetTextCmdLineCount();

	Iter = acedRegCmds->iterator();
	for (; !Iter->done(); Iter->next()) {
		pCommand = Iter->command();
		if (GroupName.CompareNoCase(Iter->commandGroup())) {
			ads_printf(_T("\n")); nRow++;  
			ads_printf(_T("\nCommand Group : \"%s\""), Iter->commandGroup()); nRow++;  
			GroupName = Iter->commandGroup();	// x64...
		}
		ads_printf(_T("\n\t\t%s, %s"), pCommand->globalName(), pCommand->localName()); nRow++;  

		if (nRow >= nMaxRow-3) {
			TCHAR buf[133];  
			int rc = ads_getstring(0, _T("\n계속하시려면 ENTER/SPACE Key를 치십시요.> "), buf);  
			if (rc == RTCAN) break;
			nRow = 0;
		}
	}
	delete Iter;
}


//////////////////////////////////////////////////////////////////////////

//-- by iknow... 2007.5.8 --// LT cpxloader.irx 로 이동..
bool CpxLoadList()
{
	LPCTSTR pRegKey = NULL;
#if (defined(_ACR19) || defined(_ACR23))
	pRegKey = acdbHostApplicationServices()->getMachineRegistryProductRootKey();
#else
	pRegKey = acrxProductKey();
#endif

	RegKey reg1;
	reg1.Open(CString(pRegKey));
	if (!(HKEY)reg1)		return false;

	for (BOOL bIsFirst=TRUE;;)
	{
		CString strName = reg1.GetNextName(bIsFirst);
		if (strName.IsEmpty())	break;
		CString strVal = reg1.GetString(strName);
		loadModule(strVal, true, true);	// LTX SDK... LoadArxModule
		bIsFirst=FALSE;
	}

	return true;
}


//////////////////////////////////////////////////////////////////////////


void LoadArx()
{
	// TODO: Implement the command
	acutPrintf(_T("\nLoad ARX Module..."));  

	CFileDialog lado(TRUE, _T("arx"), NULL,   
		OFN_HIDEREADONLY | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST,
		_T("ARX files |*.irx|All files |*.*|"));  
	lado.m_ofn.lpstrTitle = _T("Select ARX Module to load");  
	int result = lado.DoModal();
	if(result!=IDOK) return;
	CString path = lado.GetPathName();

	if (!loadModule(path, 1, true))	//-- by iknow... 2005.7.1 --//
		acutPrintf(_T("\nFailed to load the module"));  
}

// This is command '-CPLOADARX'
void LoadArxNoDlg()
{
	// TODO: Implement the command
	TCHAR buf[133];  
	if (acedGetString(1, _T("\nArx File to load : "), buf) != RTNORM) return;  

	TCHAR path[_MAX_PATH];  
	if (acedFindFile(buf, path) == RTNORM)
	{
		if (!loadModule(path, 1, true))	//-- by iknow... 2005.7.1 --//
			acutPrintf(_T("\nFailed to load the module"));	  	
	}
	else
		acutPrintf(_T("\ncannot find the file.. : %s"), buf);  
}

void LoadArx2()
{
	// TODO: Implement the command
	acutPrintf(_T("\nLoad ARX Module..."));  

	CFileDialog lado(TRUE, _T("arx"), NULL,   
		OFN_HIDEREADONLY | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST,
		_T("ARX files |*.irx|All files |*.*|"));  
	lado.m_ofn.lpstrTitle = _T("Select ARX Module to load");  
	int result = lado.DoModal();
	if(result!=IDOK) return;
	CString path = lado.GetPathName();

	if (!loadModule2(path, 1, true))	//-- by iknow... 2005.7.1 --//
		acutPrintf(_T("\nFailed to load the module"));  
}

// This is command '-CPLOADARX'
void LoadArx2NoDlg()
{
	// TODO: Implement the command
	TCHAR buf[133];  
	if (acedGetString(1, _T("\nArx File to load : "), buf) != RTNORM) return;      

	TCHAR path[_MAX_PATH];  
	if (acedFindFile(buf, path) == RTNORM)
	{
		if (!loadModule2(path, 1, true))	//-- by iknow... 2005.7.1 --//
			acutPrintf(_T("\nFailed to load the module"));	  	
	}
	else
		acutPrintf(_T("\ncannot find the file.. : %s"), buf);  
}


