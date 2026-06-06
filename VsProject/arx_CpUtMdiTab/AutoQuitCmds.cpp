#include "stdafx.h"
#include "AcDocReactor.h"
#include "AutoQuitDlg.h"
#include "AutoQuitAboutDlg.h"



BOOL gbMsgWatcherStart = FALSE;
DWORD gStartTime;
DWORD gQuitTime;
BOOL gbUseAutoQuit = FALSE; // Thered를 종료시킨다.
BOOL gbCloseDocument= FALSE;
CWinThread* gpThread=NULL;
AsdkEditorReactor* gpEditReactor=NULL;      

void cmdAutoQuit();
void cmdAutoQuitSetting();
void CheckAutoQuit();
void StartAutoQuit();
//void SendCommandToAutoCAD(CString cmd);
void EndAutoQuit();
void WatchMessageInput(const MSG *pMsg);
UINT ThreadProc(LPVOID pParam);
void StartThread();
void EndThread();

extern BOOL CloseAllDocument();

void cmdAutoQuit()
{
	if(gbUseAutoQuit){		
		gbCloseDocument = TRUE;		
		CloseAllDocument();		
	}
	
	gStartTime = GetTickCount();
}

void cmdAutoQuitSetting()
{
	CAcModuleResourceOverride useThisDllResource; // for R15...

	CAutoQuitDlg dlg;

	if(dlg.DoModal()!=IDOK) return;
	
	if(dlg.IsUseAutoQuit()==FALSE){
		EndThread();
		return;
	}

	gQuitTime = dlg.GetTime()*60; //초	

	if(gbUseAutoQuit) EndThread();
	
	StartThread();
}

void CheckAutoQuit()
{
//-- by iknow... 2007.5.4 --// ini 로 수정..
	int nTime, nMode, nTemp;
	CString strSec = _T("CpAutoQuit");
	CString strIni = acpxDataLocation(8) + _T("\\") + _T("CPCFG.info");
	_LoadPro(strSec, _T("nTime"), nTime, 30, strIni);
	_LoadPro(strSec, _T("nMode"), nMode, 0, strIni);
	_LoadPro(strSec, _T("bUseAutoQuit"), nTemp, 0, strIni);

	//int nTime = ::GetProfileInt(_T("CpAutoQuit"), _T("nTime"),30);
	//int nMode = ::GetProfileInt(_T("CpAutoQuit"), _T("nMode"),0);
	//int nTemp = ::GetProfileInt(_T("CpAutoQuit"), _T("bUseAutoQuit"),0);
//	
	BOOL bUse;
	if(nTemp==1) bUse = TRUE;
	else		 bUse = FALSE;

	if(bUse && nMode==1){
		gQuitTime = nTime*60; //초	
		StartThread();

		CAutoQuitAboutDlg dlg;
		dlg.SetTime(nTime);

		dlg.DoModal();
	}	
}

void StartAutoQuit()
{
	if (gbMsgWatcherStart== TRUE) return;

	if (acedRegisterWatchWinMsg(WatchMessageInput) == FALSE)
	{
		ads_printf(_T("\n자동종료 기능을 시작하는데 실패하였습니다.\n") );	
	}	
	else
	{
		gbMsgWatcherStart = TRUE;

		gpEditReactor = new AsdkEditorReactor();
		acedEditor->addReactor(gpEditReactor);		
	}
}

void StartThread()
{
	gpThread = AfxBeginThread(ThreadProc, NULL, THREAD_PRIORITY_NORMAL, CREATE_SUSPENDED);
	if (gpThread == NULL) return;

	gpThread->m_bAutoDelete = TRUE;
	gpThread->ResumeThread();	

	gStartTime = GetTickCount();
	gbUseAutoQuit = TRUE;	

	gStartTime = GetTickCount();

	int nTime;
	CString strSec = _T("CpAutoQuit");
	CString strIni = acpxDataLocation(8) + _T("\\") + _T("CPCFG.info");
	_LoadPro(strSec, _T("nTime"), nTime, 30, strIni);
	//int nTime = ::GetProfileInt(_T("CpAutoQuit"), _T("nTime"),30);

	ads_printf(_T("\n자동종료 기능이 시작되었습니다(종료시간 = %d분).\n"),nTime);
}


void EndThread()
{
	gbUseAutoQuit = FALSE;
	if (gpThread)
	{
	//	WaitForSingleObject(gpThread->m_hThread, INFINITE);
	//	delete gpThread;
	//	gpThread = NULL;
	}	
	ads_printf(_T("\n자동종료 기능이 해제되었습니다.\n") );
}

void EndAutoQuit()
{	
	if(gpEditReactor!=NULL){	
		acedEditor->removeReactor(gpEditReactor);
		delete gpEditReactor;
		gpEditReactor = NULL;
	}

	if(gbMsgWatcherStart == TRUE) {
		acedRemoveWatchWinMsg(WatchMessageInput); 
		gbMsgWatcherStart = FALSE;
	}	
	
	EndThread();
}

void WatchMessageInput(const MSG *pMsg)
{	
	if(gbUseAutoQuit){	
		if(pMsg->message == WM_CHAR || 
			pMsg->message == WM_LBUTTONDOWN ||
			pMsg->message == WM_LBUTTONUP)
		{
			gStartTime = GetTickCount();
		}
	}
}

UINT ThreadProc(LPVOID pParam)
{	
	for(;;)
	{
		DWORD curTime = GetTickCount();
		if(gbUseAutoQuit==FALSE) return 0;

		if((curTime-gStartTime)>gQuitTime*1000)
		//if((curTime-gStartTime)>10*1000)
		{			
			break;
		}
		Sleep(1000);
	}
	icedPostCommand(_T("_AutoQuitCmds"));
	//CString strCmd = _T("AutoQuitCmds\n");
	//SendCommandToAutoCAD(strCmd);
	
	return 0;
}

//void SendCommandToAutoCAD(CString cmd)
//{
//	CString strCmd;
//
//	//strCmd.Format("%c%c%s",3,3,cmd); // 3:CTRL+C
//	strCmd.Format(_T("%c%c%s"),27,27,cmd); // 27:ESC
//
//	COPYDATASTRUCT cmdMsg;
//	cmdMsg.dwData = (DWORD)1;
//	cmdMsg.cbData = (DWORD)_tcslen(strCmd) + 1;
//	cmdMsg.lpData = strCmd.GetBuffer(strCmd.GetLength()+1) ;                   	
//
//	::SetFocus(adsw_acadMainWnd());	
//	::SendMessage(adsw_acadMainWnd(), WM_COPYDATA, (WPARAM)adsw_acadMainWnd(), (LPARAM)&cmdMsg);
//}
