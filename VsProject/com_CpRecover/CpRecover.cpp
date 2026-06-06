// CpRecover.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "CpRecover.h"
#include "CpRecoverDlg.h"

#include <io.h>

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"
//#include "CpAppFunc.h"
//#include "CpRegVar.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCpRecoverApp

BEGIN_MESSAGE_MAP(CCpRecoverApp, CWinApp)
	//{{AFX_MSG_MAP(CCpRecoverApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCpRecoverApp construction

CCpRecoverApp::CCpRecoverApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CCpRecoverApp object

CCpRecoverApp theApp;

HINSTANCE _hdllInstance;	//-- by iknow... 2006.6.27 --// 공통헤더 링크에러 방지...

/////////////////////////////////////////////////////////////////////////////
// CCpRecoverApp initialization

BOOL CCpRecoverApp::InitInstance()
{
	AfxEnableControlContainer();


	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif


	CString strAcKey;
	CCpRecoverDlg dlg;
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
		strAcKey = dlg.GetSelectedString();
	
		if (strAcKey.IsEmpty())
		{
			AfxMessageBox(_T("설치 정보에 오류가 있습니다."), MB_ICONSTOP);
			return FALSE;
		}
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
		return FALSE;
	}

	DoWaitCursor(-1);
	AfxMessageBox(_T("설정 복구 완료!!"));

	return FALSE;


//
//	CCpRecoverDlg dlg;
////	m_pMainWnd = &dlg;
//
//	BOOL bShowWindow = TRUE;
//	int nCount = 0;
//	if (::lstrcmpi(theApp.m_lpCmdLine, _T("/All")) == 0)
//	{
//		nCount = dlg.m_count;
//		bShowWindow = FALSE;
//	}
//	else if (::lstrcmpi(theApp.m_lpCmdLine, _T("/Last")) == 0)
//	{
//		DWORD nSel;
//		if (GetVariable(_T("LastSelection"), _T(""), nSel))
//		{
//			dlg.m_selectItem = (int)nSel;
//			bShowWindow = FALSE;
//		}
//	}
//
//	if (bShowWindow)
//	{
//		int nResponse = dlg.DoModal();
//		if (nResponse == IDOK)
//		{
//			// TODO: Place code here to handle when the dialog is
//			//  dismissed with OK
//			if (dlg.m_selectItem == -1)
//			{
//				AfxMessageBox(_T("캐드파워 설치 정보에 오류가 있습니다."), MB_ICONSTOP);
//				return FALSE;
//			}
//		}
//		else if (nResponse == IDCANCEL)
//		{
//			// TODO: Place code here to handle when the dialog is
//			//  dismissed with Cancel
//			return FALSE;
//		}
//	}
//
//	if (dlg.m_menuData[dlg.m_selectItem].productName == _T("모든 AutoCAD 제품"))
//	{
//		nCount = dlg.m_selectItem;
//	}
//
//	// 필요한 dll 등록하기... (글쎄... 안해도 되지 않을까...)
//
//	// CADPOWER Registry 설정 초기화... (글쎄... 안해도 되지 않을까...)
//
//	// Support Path 정리하기...
//	
//	// Profile 기본값 되돌리기...
//
//	// CADPOWER loader ARX의 demand load 설정 되돌리기...
//
//	// PGP 파일 설정 되돌리고, PGP check count를 0으로...
//
//	// Compiled MENU file (.mnu, .mnr, .mns) 삭제...
//
//	DoWaitCursor(1);
//	if (nCount)
//	{
//		for (int i=0; i<nCount; i++)
//		{
//			ProcCleanupSupportPath(dlg.m_menuData[i]);
//			ResetProfile(dlg.m_menuData[i]);
//			//SetCpPGP(dlg.m_menuData[i].selection, FALSE);
//			//RenamePGP(dlg.m_menuData[i].acad, FALSE);
//			EnableCPLoad(dlg.m_menuData[i].selection, dlg.m_menuData[i].regPath, FALSE);
//			ProcCleanupMenuFile(dlg.m_menuData[i].selection);
//		}
//	}
//	else
//	{
//		ProcCleanupSupportPath(dlg.m_menuData[dlg.m_selectItem]);
//		ResetProfile(dlg.m_menuData[dlg.m_selectItem]);
//		//SetCpPGP(dlg.m_menuData[dlg.m_selectItem].selection, FALSE);
//		//RenamePGP(dlg.m_menuData[dlg.m_selectItem].acad, FALSE);
//		EnableCPLoad(dlg.m_menuData[dlg.m_selectItem].selection, dlg.m_menuData[dlg.m_selectItem].regPath, FALSE);
//		ProcCleanupMenuFile(dlg.m_menuData[dlg.m_selectItem].selection);
//	}
//
//	//SetVariable(_T("PGPCheck"), _T("Settings"), (DWORD)0);
//
//	DoWaitCursor(-1);
//	AfxMessageBox(_T("캐드파워 설정 복구 완료!!"));
//
//	// Since the dialog has been closed, return FALSE so that we exit the
//	//  application, rather than start the application's message pump.
//	return FALSE;
}

//
//
//BOOL CCpRecoverApp::ProcCleanupSupportPath(const MenuData& menuData)
//{
//	CString strSupportPath = menuData.profile;
//	strSupportPath.MakeUpper();
//	CString strCPPath = GetCadpowerLocation();
//	strCPPath.MakeUpper();
//	if (strSupportPath.Find(strCPPath) != -1)
//	{
//		RegKey rAcad(menuData.regPath, HKEY_CURRENT_USER, TRUE);
//		if (!HKEY(rAcad)) return FALSE;
//
//		RegKey rACProfile(_T("Profiles"), rAcad, TRUE);
//		if (!HKEY(rACProfile)) { rAcad.Close(); return FALSE; }
//		RegKey rACGeneral(rACProfile.GetString(_T(""))+_T("\\General"), rACProfile, TRUE);
//		if (!HKEY(rACGeneral)) { rACProfile.Close(); rAcad.Close(); return FALSE; }
//
//		strSupportPath = rACGeneral.GetString(_T("ACAD"));
//		if (CleanupSupportPath(menuData.selection, strSupportPath))
//			rACGeneral.SetValue(_T("ACAD"), strSupportPath);
//
//		rACGeneral.Close();
//		rACProfile.Close();
//		rAcad.Close();
//	}
//
//	return TRUE;
//}
//
//BOOL CCpRecoverApp::CleanupSupportPath(int nType, CString& strPath)
//{
//	BOOL ret = FALSE;
//	int nHeadPos = 0, nTailPos = 0;
//	while ((nTailPos = strPath.Find(_T(";"), nHeadPos)) != -1)
//	{
//		CString strParse = strPath.Mid(nHeadPos, nTailPos - nHeadPos);
//		if (strParse.Right(1)==_T("\\")) strParse = strParse.Left(strParse.GetLength()-1);
//
//		if (strParse.CompareNoCase(GetCadpowerLocation(0))==0 || // (root)
//			strParse.CompareNoCase(GetCadpowerLocation(3, nType))==0 || // for ARX
//			strParse.CompareNoCase(GetCadpowerLocation(2))==0 || // for Common dll
//			strParse.CompareNoCase(GetCadpowerLocation(5))==0) // for Lisp
//		{
//			strPath.Delete(nHeadPos, nTailPos - nHeadPos + 1);
//			ret = TRUE;
//		}
//		else
//		{
//			nHeadPos = nTailPos + 1;
//		}
//	}
//
//	return ret;
//}
//
//BOOL CCpRecoverApp::ResetProfile(const MenuData& menuData)
//{
//	RegKey rAcad(menuData.regPath, HKEY_CURRENT_USER, TRUE);
//	if (!HKEY(rAcad)) return FALSE;
//
//	RegKey rACProfile(_T("Profiles"), rAcad, TRUE);
//	if (!HKEY(rACProfile)) { rAcad.Close(); return FALSE; }
//
//	CString strDefProfile;
//	CString profile = rACProfile.GetNextKey(TRUE);
//	while (!profile.IsEmpty()) {
//		if (profile.Find(_T("<<"))==0) {
//			strDefProfile = profile;
//			break;
//		}
//		profile = rACProfile.GetNextKey(FALSE);
//	}
//
//	if (!strDefProfile.IsEmpty())
//		rACProfile.SetValue(_T(""), strDefProfile);
//
//	rACProfile.Close();
//	rAcad.Close();
//
//	return TRUE;
//}
//
//BOOL CCpRecoverApp::SetCpPGP(int selection, BOOL bSet)
//{
//	CString strPath = GetCadpowerLocation(3, selection);
//
//	TCHAR temp[2][_MAX_PATH];
//	_stprintf(temp[bSet?0:1], _T("%s\\%s"), strPath, _T("cadpower.pgp"));
//	_stprintf(temp[bSet?1:0], _T("%s\\%s"), strPath, _T("acad.pgp"));
//
//	if (_taccess(temp[0], 0) != -1) _trename(temp[0], temp[1]);
//	else return FALSE;
//
//	return TRUE;
//}
//
//BOOL CCpRecoverApp::RenamePGP(CString acadpath, BOOL bRename)
//{
//	TCHAR* buf = _tcsdup(acadpath);
////	CString strPath = CmdLineParse(_T(""), acadpath);
////	strPath = strPath.Mid(strPath.Find(_T("/s")) + 4);
////	strPath = strPath.Left(strPath.Find(_T("\"")));
////	TCHAR* buf = _tcsdup(strPath);
//
//	TCHAR temp[2][_MAX_PATH];
//	TCHAR* pos = _tcstok(buf, _T(";"));
//	while (pos)
//	{
//		if (pos[_tcslen(pos)-1] == _T('\\'))
//		{
//			_stprintf(temp[bRename?0:1], _T("%s%s"), pos, _T("acad.pgp"));
//			_stprintf(temp[bRename?1:0], _T("%s%s.cpb"), pos, _T("acad.pgp"));
//		}
//		else
//		{
//			_stprintf(temp[bRename?0:1], _T("%s\\%s"), pos, _T("acad.pgp"));
//			_stprintf(temp[bRename?1:0], _T("%s\\%s.cpb"), pos, _T("acad.pgp"));
//		}
//
//		if (_taccess(temp[0], 0) != -1) _trename(temp[0], temp[1]);
//
//		pos = _tcstok(NULL, _T(";"));
//	}
//
//	free(buf);
//
//	return TRUE;
//}
//
//BOOL CCpRecoverApp::EnableCPLoad(int nType, CString regPath, BOOL bEnabled)
//{
//	CString ACRegAppPath = regPath + _T("\\Applications");
////	CString AppName = _T("CpLoader");
//	CString AppName;
//	AppName.LoadString(IDS_CPLOADER);
//
//	RegKey rACKey(ACRegAppPath + _T("\\") + AppName, HKEY_LOCAL_MACHINE, FALSE);
//	if (!HKEY(rACKey))
//	{
//		AfxMessageBox(_T("캐드파워 Loader 설정 중에 오류가 발생하였습니다."), MB_ICONSTOP);
//		return FALSE;
//	}
//
//	CString temp = GetCpAppPath(nType, AppName);
//
//	rACKey.SetValue(_T("REGPATH"), _T("\\\\HKEY_LOCAL_MACHINE\\") + temp); // 무조건 덮어쓴다!!
//	rACKey.SetValue(_T("LOADCTRLS"), bEnabled ? 0x02 : 0x10);
//	rACKey.Close();
//
//	CString ModulePath = GetCadpowerLocation(3, nType);
//	ModulePath += _T("\\") + AppName + _T(".irx");
//
//	AddCPApp(nType, AppName, ModulePath);
//
//	return TRUE;
//}
//
//BOOL CCpRecoverApp::ProcCleanupMenuFile(int nType)
//{
//	CString strPath = GetCadpowerLocation(1); // root는 무조건...
//
//	SearchNDelFile(strPath, _T("*.mnc"));
//	SearchNDelFile(strPath, _T("*.mnr"));
//	SearchNDelFile(strPath, _T("*.mns"));
//
//	strPath = GetCadpowerLocation(1, nType);
//
//	SearchNDelFile(strPath, _T("*.mnc"));
//	SearchNDelFile(strPath, _T("*.mnr"));
//	SearchNDelFile(strPath, _T("*.mns"));
//
//	return TRUE;
//}
//
//BOOL CCpRecoverApp::SearchNDelFile(LPCTSTR lpszDefaultPath, LPCTSTR lpszFile)
//{
//	CString strFind = lpszDefaultPath;
//	if (strFind.Right(1) != _T("\\")) strFind += _T("\\");
//	strFind += lpszFile;
//
//	CFileFind finder;
//	BOOL bWorking = finder.FindFile(strFind);
//	if (!bWorking) return FALSE;
//
//	while (bWorking) {
//		bWorking = finder.FindNextFile();
//
//		if (finder.IsDots()) continue;
//		else if (finder.IsDirectory()) SearchNDelFile(finder.GetRoot(), lpszFile);
//		else _tremove(finder.GetFilePath());
//	}
//
//	finder.Close();
//
//	return TRUE;
//}
