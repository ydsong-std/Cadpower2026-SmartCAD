//
// ObjectARX defined commands, created by  [2005-08-03], , 

#include "StdAfx.h"
#include "StdArx.h"

#include "PwrPlotDlg.h"

//#include "XBrowseForFolder.h"
//#include "SADirRead.h"

#include "DbApplyFunc.h"
#include "DwgViewDlg.h"
#include "ConfigDlg.h"




//-----------------------------------------------------------------------------



void PowerPlot()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}
	ads_printf(_T("\n>> 자동화 플롯을 시작합니다..."));  // Unicode 2006.05	

	CPwrPlotDlg::StartDlg();
}

void SetPlotView()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	ads_printf(_T("\n>> 자동화 플롯 출력 전용 뷰 설정..."));  // Unicode 2006.05	
	CAcModuleResourceOverride UseThis;	//-- by iknow... 2005.11.4 --//
	UINT nCtrlID = 0;
	do 
	{
		DwgViewDlg dlg;
		nCtrlID = dlg.DoModal();
	} while(nCtrlID==IDC_BUTTON_VIEW_ADD);
}

void PpConfig()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	ads_printf(_T("\n>> 자동화 플롯 환경 설정...")); // Unicode 2006.05	
	CAcModuleResourceOverride UseThis;	//-- by iknow... 2005.11.4 --//
	ConfigDlg dlg;
	dlg.DoModal();
}

void PpDeleteFilter()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	Acad::ErrorStatus es = Acad::eNotApplicable;
	long lCount = 0;
	AcApDocument* pDoc = acDocManager->curDocument();
	if (pDoc)
	{
		if (acDocManager->lockDocument(pDoc, AcAp::kWrite)==Acad::eOk)
		{
			AcDbDatabase*pDb = pDoc->database();
			es = deleteLayerFilter(pDb, &lCount);
		}
	}
	acDocManager->unlockDocument(pDoc);

	if (es==Acad::eOk)
		ads_printf(_T("\n>> %d개의 도면층 필터 제거 완료"), lCount); // Unicode 2006.05	
	else
		ads_printf(_T("\n>> 도면층 필터 제거시 에러 발생"));
	acedPostCommandPrompt();

}

void PpDeleteGhost()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	AcApDocument* pDoc = acDocManager->curDocument();
	if (pDoc)
	{
		if (acDocManager->lockDocument(pDoc, AcAp::kWrite)==Acad::eOk)
		{
			AcDbDatabase*pDb = pDoc->database();
			deleteGhostEntity(pDb);
		}
	}
	acDocManager->unlockDocument(pDoc);
	ads_printf(_T("\n>> 고스트 객체 제거 완료"));  // Unicode 2006.05	
	acedPostCommandPrompt();
}

void PpDeleteGroup()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	AcApDocument* pDoc = acDocManager->curDocument();
	if (pDoc)
	{
		if (acDocManager->lockDocument(pDoc, AcAp::kWrite)==Acad::eOk)
		{
			AcDbDatabase*pDb = pDoc->database();
			deleteEmptyGroup(pDb);
		}
	}
	acDocManager->unlockDocument(pDoc);
	ads_printf(_T("\n>> 빈 객체 그룹 제거 완료"));  // Unicode 2006.05	
	acedPostCommandPrompt();
}

void PpPurge()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	AcApDocument* pDoc = acDocManager->curDocument();
	if (pDoc)
	{
		if (acDocManager->lockDocument(pDoc, AcAp::kWrite)==Acad::eOk)
		{
			VarSetShort(_T("CMDECHO"), 0);  // Unicode 2006.05	
			ads_command(RTSTR, _T("_.purge"), RTSTR, _T("a"), RTSTR, _T("*"), RTSTR, _T("_n"), RTNONE);  // Unicode 2006.05	
			ads_command(RTSTR, _T("_.purge"), RTSTR, _T("a"), RTSTR, _T("*"), RTSTR, _T("_n"), RTNONE);  // Unicode 2006.05	
			acedPostCommandPrompt();
			acedPostCommandPrompt();
			VarSetShort(_T("CMDECHO"), 1);  // Unicode 2006.05	
		}
	}
	acDocManager->unlockDocument(pDoc);
	ads_printf(_T("\n>> 퍼지 완료"));  // Unicode 2006.05	
	acedPostCommandPrompt();
}

void PpInitUcs()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	AcApDocument* pDoc = acDocManager->curDocument();
	if (pDoc)
	{
		if (acDocManager->lockDocument(pDoc, AcAp::kWrite)==Acad::eOk)
		{
			AcDbDatabase*pDb = pDoc->database();
			InitEntityUcs(pDb);
		}
	}
	acDocManager->unlockDocument(pDoc);
	ads_printf(_T("\n>> UCS 초기화 완료"));  // Unicode 2006.05	
	acedPostCommandPrompt();
}

void PpHelp()
{
	::ShellExecute(NULL, NULL, _T("PowerPlot.chm"), NULL, acpxLocation(), SW_SHOWNORMAL);  // Unicode 2006.05	
}

void AboutPP()
{
	TCHAR path[_MAX_PATH] = {0};  // Unicode 2006.05	 
	_stprintf(path, _T("%s\\%s"), acpxDataLocation(2), _T("CpUserInfo.dll"));  // Unicode 2006.05	

	typedef int (*CallFunc) (int);
	HINSTANCE hModule = ::LoadLibrary(path);
	if (!hModule) return;
	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "CallAboutCP");  // Unicode 2006.05	
	if (!pFunc) {
		::FreeLibrary(hModule);
		return;
	}
	int ret = pFunc (0);
	::FreeLibrary(hModule);
}


