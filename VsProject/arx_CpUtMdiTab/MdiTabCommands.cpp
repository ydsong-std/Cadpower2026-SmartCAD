//
// ObjectARX defined commands, created by  [5/15/2002], , 

#include "StdAfx.h"
#include "StdArx.h"
#include "CpAoMdiTab.h"

//#include "swLock.h" // blocked by lado

//-----------------------------------------------------------------------------
// This is command 'MIDTAB, by  [5/15/2002], , 
CpAoMdiTab* gpDlgBar = NULL;
//CpAoDocReactor* gpDocReactor = NULL; // blocked by lado
CpAoEditorReactor* gpEditorReactor = NULL;


//static CLSID clsIDControlBar = // {9856E678-A4F7-11d2-BA6A-0060B0B5E151}
//        { 0x9856e678, 0xa4f7, 0x11d2, { 0xba, 0x6a, 0x0, 0x60, 0xb0, 0xb5, 0xe1, 0x51 } 
//};

//-----------------------------------------------------------------------------
// This is command 'MDITAB2, by  [5/17/2002], , 
/*
void CpAoMdiTab2()
{
#ifdef OARXWIZDEBUG
	acutPrintf ("\nOARXWIZDEBUG - CpAoMdiTab2() called.");
#endif // OARXWIZDEBUG

	// TODO: Implement the command
 	CMDIFrameWnd *pAcadFrame = acedGetAcadFrame();
	if(!gpDlgBar)
	{
		gpDlgBar = new CpAoMdiTab;
		CAcModuleResourceOverride resOverride;
		const char dlgName[] = "TestDialogBar";
		gpDlgBar->Create(pAcadFrame, dlgName);
        gpDlgBar->SetToolID (&clsIDControlBar);
	    gpDlgBar->EnableDocking(CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM | CBRS_ALIGN_LEFT);
		CRect rect(0,0,400,100);
		//gpDlgBar->InitFloatingPosition(&rect);
	//	DWORD dwStyle = GetBarStyle() | ;
	//	if(dwStyle & CBRS_GRIPPER)
	//		dwStyle &= ~CBRS_GRIPPER;
	//	SetBarStyle(dwStyle);
		gpDlgBar->RestoreControlBar ();
		
		// Reactor
		if(!gpDocReactor)
		{
		   if (gpDocReactor == NULL) {
				gpDocReactor = new CpAoDocReactor();
			}
			acDocManager->addReactor(gpDocReactor);
		}
	}
    else 
        pAcadFrame->ShowControlBar (gpDlgBar, TRUE, FALSE);
}
*/
// This is command 'CPMDITAB'
void MDITab()
{
	// TODO: Implement the command
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	//-- by iknow... 2006.6.30 --// acad2007 에서 문재 발생하여. 대화상자 동적생성에서 직접 지정으로 수정..
	if(!gpDlgBar)
	{
		gpDlgBar = new CpAoMdiTab;
		CAcModuleResourceOverride resOverride;
		const TCHAR dlgName[] = _T("MDITab");
		gpDlgBar->Create(acedGetAcadFrame(), dlgName);
		//gpDlgBar->SetToolID (&clsIDControlBar);
		gpDlgBar->EnableDocking(CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM);
		gpDlgBar->RestoreControlBar(AFX_IDW_DOCKBAR_TOP); // modified by lado
	}
	else 
	{
		acedGetAcadFrame()->ShowControlBar(gpDlgBar, TRUE, FALSE);
	}
}

/////////////////////////////////////////////////////////////////////////////
// by lado - 2004/05/06

#include "OptCloseDlg.h"

  
bool ComCloseAllDocs_Check(bool bExcCur);
bool ComCloseAllDocs_NotCheck(bool bExcCur);
bool ComCloseAllDocs_NotSave(bool bExcCur);


// This is command 'CPCLOSEALLDOCS'
void CloseAllDocs()
{
	int nOptSave = 0;
	bool bOptQuit = false;
	bool bOptExcCur = false;

//-- by iknow... 2007.5.4 --// ini 로 수정..
	CString strSec = _T("CpUtMdiTab");
	CString strIni = acpxDataLocation(8) + _T("\\") + _T("CPCFG.info");
	_LoadPro(strSec, _T("OptSave"), nOptSave, 0, strIni);
	_LoadPro(strSec, _T("OptQuit"), bOptQuit, 0, strIni);
	_LoadPro(strSec, _T("OptExcCur"), bOptExcCur, 0, strIni);
	//nOptSave = ::GetProfileInt(_T("CpUtMdiTab"), _T("OptSave"), 0);  
	//bOptQuit = (bool)::GetProfileInt(_T("CpUtMdiTab"), _T("OptQuit"), 0);  
	//bOptExcCur = (bool)::GetProfileInt(_T("CpUtMdiTab"), _T("OptExcCur"), 0);  
//
	{
		//CTemporaryResourceOverride useThisDllResource; // for R14...
		CAcModuleResourceOverride useThisDllResource; // for R15...

		COptCloseDlg dlg;
		dlg.m_nOptSave = nOptSave;
		dlg.m_bOptQuit = bOptQuit;
		dlg.m_bOptExcCur = bOptExcCur;

		if (dlg.DoModal() != IDOK) return;

		nOptSave = dlg.m_nOptSave;
		bOptQuit = dlg.m_bOptQuit;
		bOptExcCur = dlg.m_bOptExcCur;
	} // 이런 식으로 해주지 않으면 도면 닫을 때 에러 난다.

//-- by iknow... 2007.5.4 --// ini 로 수정..
	_SavePro(strSec, _T("OptSave"), nOptSave, strIni);
	_SavePro(strSec, _T("OptQuit"), bOptQuit, strIni);
	_SavePro(strSec, _T("OptExcCur"), bOptExcCur, strIni);
	//TCHAR buf[8];  
	//_stprintf(buf, _T("%d"), nOptSave);  
	//::WriteProfileString(_T("CpUtMdiTab"), _T("OptSave"), buf);  
	//_stprintf(buf, _T("%d"), (int)bOptQuit);  
	//::WriteProfileString(_T("CpUtMdiTab"), _T("OptQuit"), buf);  
	//_stprintf(buf, _T("%d"), (int)bOptExcCur);  
	//::WriteProfileString(_T("CpUtMdiTab"), _T("OptExcCur"), buf);  
//
	if (bOptQuit && nOptSave == 0) { icedPostCommand(_T("quit")); return; }  

	bool bRet = false;
	switch (nOptSave) {
	case 0: bRet = ComCloseAllDocs_Check(bOptExcCur); break;
	case 1: bRet = ComCloseAllDocs_NotCheck(bOptExcCur); break;
	case 2: bRet = ComCloseAllDocs_NotSave(bOptExcCur); break;
	}

	if (!bRet) {
		ads_alert(_T("도면을 닫는 데 실패하였습니다."));  
		return;
	}

	if (bOptQuit)
		acedGetAcadFrame()->SendMessage(WM_CLOSE);
}






