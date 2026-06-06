
//========================================================================
//
//  FILE:       CadPower.cpp
//
//  PROJECT:    -
//
//  COMPONENT:  -
//
//  AUTHOR:     iknow
//
//  DATE:       2005/04/22
//
//  COMMENTS:   기존 LTX 라이센스를 그대로 사용하며..
//				LT용 PRODUCT인 powerplot  기존 CP LT 와 함께 
//				사용가능하도록 프로젝트 수정.
//              
//				
//========================================================================



#include "StdAfx.h"
#include "StdArx.h"
#include "Resource.h"
#include <io.h> // _access();
#include "MsgDialog.h"


extern "C" int            icdbqueueexpr(wchar_t* expr);

//////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////

extern "C" __declspec(dllexport)
bool loadManageModule(LPCTSTR lpszFileName, bool printit)
{
	return loadManagedDll(lpszFileName, printit);
}


//-- by iknow... 2006.7.3 --// netload는 static 이어야 함...
static bool loadManagedDll(LPCTSTR lpszFileName, bool printit)
{
	Acad::ErrorStatus es;

	CString strLoader;
	CPX::AcVer acVer = AcInfoVersion();

	strLoader = _T("ACDBMGD.DLL");
	HMODULE hModule = ::GetModuleHandle(strLoader);
	if (!hModule)
	{
		acutPrintf(_T("\nGetModuleHandle() failed! - %s"), strLoader);
		return FALSE;
	}
	typedef Acad::ErrorStatus(__stdcall* funcPtr)(LPCTSTR fname);
	funcPtr pFunc = (funcPtr)::GetProcAddress(hModule, "LoadManagedDll");
	if (!pFunc)
	{
		acutPrintf(_T("\nCan't find LoadManagedDll"));
		return FALSE;
	}
	es = (*pFunc)(lpszFileName);


	if (es != Acad::eOk)
	{
		acutPrintf(_T("\n.NET DLL Load failed- %s!"), lpszFileName);
		return FALSE;
	}

	if (printit)
		acutPrintf(_T("\n.NET DLL Loaded - %s!"), lpszFileName);
	return TRUE;
}
//////////////////////////////////////////////////////////////////////////

void ChangeTitle()
{
//-- by iknow... 2007.4.4 --//
	TCHAR buf[_MAX_PATH+64] = _T("");  // Unicode 2006.05
	if (acedGetAcadFrame()->GetWindowText(buf, _MAX_PATH+64)==0) return;

//-- by iknow... 2007.4.25 --// 한정판 추가..
//CString newName = acpxProductName()	+ (!LOCK_ISAUTHO() ? _T(" 미등록판 & ") : _T(" & "));
	CString newName = _T("Cadpower 2026 ");
	if (!LOCK_ISAUTHO())  // 미등록시..
	{
		newName += _T("미등록판");
	}
	else
	{
		CString strNum = acpxSerialNumber();
		if ((strNum.Mid(2,1)==DAOU_EDITION_SN_KEYNUM_5)
			|| (strNum.Mid(2,1)==DAOU_EDITION_SN_KEYNUM_7)
			|| (strNum.Mid(2,1)==DAOU_EDITION_SN_KEYNUM_9))
			newName += LIMITED_EDITION_SUFFIX();  // 한정판 처리..
	}
	newName += _T(" & ");
//
	TCHAR *pos = _tcsstr(buf, _T(" - [")); // Unicode 2006.05
	if (pos) *pos = _T('\0'); // Unicode 2006.05
	newName += buf;

	acedGetAcadFrame()->SetWindowText(newName);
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

BOOL PeekAndPump()
{
	MSG msg;
	while (::PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE)) 
	{
		if (!acedGetAcadWinApp()->PumpMessage()) 
		{
			::PostQuitMessage(0);
			return FALSE;
		}
	}
	LONG lIdle = 0;
	while (acedGetAcadWinApp()->OnIdle(lIdle++));
	return TRUE;
}

//////////////////////////////////////////////////////////////////////////

bool LoadLisp()
{
	CString strFile;

	strFile = _T("cadpower.lsp");

	if (!strFile.IsEmpty())
	{
		CString cmdline;
		cmdline.Format(_T("(load \"%s\")"), strFile);  
		//int ret = icdbqueueexpr(cmdline.GetBuffer(0)); // 이거도 된다.
		icedPostCommand(cmdline);
		//cmdline.ReleaseBuffer();
	}

	return true;
}

//////////////////////////////////////////////////////////////////////////


void StrClear(CString& STR)
{
	while (!STR.IsEmpty() && STR.GetAt(0) == _T(' '))  
		STR = STR.Right(STR.GetLength()-1);
	while (!STR.IsEmpty() && 
		(STR.GetAt(STR.GetLength()-1) == _T(' ') ||   
		STR.GetAt(STR.GetLength()-1) == _T('\r') ||  
		STR.GetAt(STR.GetLength()-1) == _T('\n')))  
		STR = STR.Left(STR.GetLength()-1);
}

// 복사된 위치에 있는 cadpower.dat 파일 내용을 로딩하도록 수정...
void LoadList()
{
//	락 체크	???
	TCHAR szFile[_MAX_PATH] = {0};
	GetModuleFileName(_hdllInstance, szFile, sizeof(szFile));
	TCHAR* pDset = (_tcsrchr(szFile, _T('\\')) + 1);
	*pDset = _T('\0');  

	CString strFile;

	// cadpower.dat 기본리스트 로딩..
	strFile.Format(_T("%s%s"), szFile, ARX_LIST_NAME);
	//AfxMessageBox(strFile);
	if (!LoadList(strFile))
		ads_printf(_T("\n<*ERROR*> %s 응용 프로그램 올리기에 실패하였습니다!!"), acpxProductName());  

	// R16.2.dat   R11.dat  마이너 업그레이드 추가 모듈 로딩.. CpDynBlkMgr.irx : R16중 R16.2만 적용...
	strFile.Format(_T("%s%s.dat"), szFile, AcInfoReleaseStr());
	//AfxMessageBox(strFile);
	LoadList(strFile);

	// cadpowerex.dat 제품군별 모듈 로딩....CpLisp.irx : lt2002 이하 모두 적용...
	strFile.Format(_T("%s%s"), szFile, ARX_LIST_EX_NAME);
	//AfxMessageBox(strFile);
	LoadNetList(strFile);

}

// cadpower.dat 의 경로에 있는 모듈 로딩...
bool LoadList(const TCHAR* pszListFile)  
{
	FILE *fp = NULL;
	fp = _tfopen(pszListFile, _T("r"));  
	if (!fp)	return false;

	TCHAR lineBuf[1024];
	CString strLine, ArxModule;


	TCHAR szFile[_MAX_PATH] = {0};	
	_tcscpy(szFile, pszListFile);
	TCHAR* pDset = (_tcsrchr(szFile, _T('\\')) + 1);
	*pDset = _T('\0');  
	ArxModule = szFile;


	//-- by iknow... 2006.6.28 --// cadpower.dat 에서 이동...
	ads_printf(_T("\n>> %s 프로그램을 시작합니다...."), acpxProductName());  
	
	while (!feof(fp)) 
	{
		memset(lineBuf, 0, 1024);
		_fgetts(lineBuf, 1024, fp);  
		strLine = lineBuf;	// x64...
		StrClear(strLine); //앞 뒤의 공백 제거
		if (strLine.IsEmpty()) continue;//빈줄 처리
		if (strLine.Find(_T("//"))==0) continue; //comment문으로 처리         
		if (strLine.GetAt(0) == _T('@')) { //Message문으로 처리          
			strLine = strLine.Right(strLine.GetLength()-1); //@ 제거
			ads_printf(_T("\n%s"), strLine);  
			continue;
		}
		ArxModule = szFile;
		ArxModule += strLine;

		acrxDynamicLinker->loadModule(ArxModule, true, true);
	}
	fclose(fp);


	CMsgDialog::EndDlg();

	acedPostCommandPrompt();

	return true;
}

//-- by iknow... 2006.6.20 --//  임시로 헬프 모듈만...
//bool LoadNetList()	
//{
//	CPX::AcVer acVer = AcInfoVersion();
//
//	CString strLoader;
//	CString strModule = acpxLocation() + _T("\\HelpDisk\\");
//	if (CPX::v2005==acVer)
//		strModule += _T("R16.1\\HDStartup.dll");
//	else if (CPX::v2006==acVer)
//		strModule += _T("R16.2\\HDStartup.dll");
//	else if (CPX::v2007==acVer)
//		strModule += _T("R17.0\\HDStartup2007.dll");
//	else if (CPX::v2008==acVer)
//		strModule += _T("R17.1\\HDStartup2007.dll");
//	else
//		return false;
//
//	return loadManagedDll(strModule);	// 성공시 표시 하지 않음...
//}

bool LoadNetList(const TCHAR* pszListFile)
{
	FILE *fp = NULL;
	fp = _tfopen(pszListFile, _T("r"));
	if (!fp)	return false;

	TCHAR lineBuf[1024];
	CString strLine, DllModule;


	TCHAR szFile[_MAX_PATH] = { 0 };
	_tcscpy(szFile, pszListFile);
	TCHAR* pDset = (_tcsrchr(szFile, _T('\\')) + 1);
	*pDset = _T('\0');
	DllModule = szFile;


	//-- by iknow... 2006.6.28 --// cadpower.dat 에서 이동...
	ads_printf(_T("\n>> %s 프로그램을 시작합니다...."), acpxProductName());

	while (!feof(fp))
	{
		memset(lineBuf, 0, 1024);
		_fgetts(lineBuf, 1024, fp);
		strLine = lineBuf;	// x64...
		StrClear(strLine); //앞 뒤의 공백 제거
		if (strLine.IsEmpty()) continue;//빈줄 처리
		if (strLine.Find(_T("//")) == 0) continue; //comment문으로 처리         
		if (strLine.GetAt(0) == _T('@')) { //Message문으로 처리          
			strLine = strLine.Right(strLine.GetLength() - 1); //@ 제거
			ads_printf(_T("\n%s"), strLine);
			continue;
		}
		DllModule = szFile;
		DllModule += strLine;


		loadManagedDll(DllModule);	// 성공시 표시 하지 않음...
	}
	fclose(fp);

	acedPostCommandPrompt();

	return true;
}