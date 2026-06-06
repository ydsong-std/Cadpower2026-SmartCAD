//
// ObjectARX defined commands, created by  [9/02/2002], , 

#include "StdAfx.h"
#include "StdArx.h"
#include "CpAoWorkPanel.h"
#include "resource.h"

//#include "swLock.h" // added by lado



//-----------------------------------------------------------------------------
CpAoWorkPanel* gpDlgBar = NULL;
bool gbShowWP = false;
//CpAoDocReactor* gpDocReactor = NULL;
//CpAoEditorReactor* gpEditorReactor = NULL;
// This is command 'SHOWWORKPANEL, by  [9/02/2002], , 
void CpUtShowWorkPanel()
{
#ifdef OARXWIZDEBUG
	acutPrintf (_T("\nOARXWIZDEBUG - CpUtShowWorkPanel() called."));
#endif // OARXWIZDEBUG

	// TODO: Implement the command
 	CMDIFrameWnd *pAcadFrame = acedGetAcadFrame();
	if(!gpDlgBar)
	{
		gpDlgBar = new CpAoWorkPanel;
		CAcModuleResourceOverride resOverride;
		const TCHAR dlgName[] = _T("CpUtWorkPanel");     
		gpDlgBar->Create(pAcadFrame, dlgName);
        gpDlgBar->SetToolID (&clsCpAoWorkPanel);
	    gpDlgBar->EnableDocking(CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM | CBRS_ALIGN_LEFT);
	//	CRect rect(0,0,400,100); // blocked by lado
		gpDlgBar->RestoreControlBar();
		gpDlgBar->ShowWindow(SW_SHOW);
	}
	else 
        pAcadFrame->ShowControlBar (gpDlgBar, TRUE, FALSE);
}


//-----------------------------------------------------------------------------
// This is command 'WP, by  [10/05/2002], , 
void CpUtWP()
{
#ifdef OARXWIZDEBUG
	acutPrintf (_T("\nOARXWIZDEBUG - CpUtWP() called."));   
#endif // OARXWIZDEBUG

	// TODO: Implement the command
	CpUtShowWorkPanel();

}

void WorkPanel()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CpUtShowWorkPanel();
} // added by lado


#include "Dlg_WP.h"
////////////////////////////////////////////////////////////////////////////////
// Work Panel
///////////////////////////////////////////////////////////////////////////////
// global per app
Dlg_WP* gpDlg = NULL;
bool gbDisplayWP = false;

//
//	Start up the modeless dialog.
//
//
BOOL startDlg()
{
	BOOL b = TRUE;
	if(!gpDlg)
	{
		CAcModuleResourceOverride resOverride;
		gpDlg = new Dlg_WP(acedGetAcadFrame());
		b = gpDlg->Create(IDD_WP);
		gpDlg->ShowWindow(SW_SHOW);

	}
    
    return b;
}
//
//
//
BOOL endDlg()
{
    if(!gpDlg)
        return TRUE;
    
    BOOL b = gpDlg->DestroyWindow();
    if(b)
        gpDlg = NULL;
    return b;
}

//-----------------------------------------------------------------------------
// This is command 'WP2, by  [10/04/2002], , 
void CpUtWP2()
{
#ifdef OARXWIZDEBUG
	acutPrintf (_T("\nOARXWIZDEBUG - CpUtWP2() called."));   
#endif // OARXWIZDEBUG

	// TODO: Implement the command
    if(gpDlg == NULL)
	{
		gbDisplayWP = true;
        /*attachDbReactor(CUR_DB);

		gpEdReactor = new CEdReactor();
		acedEditor->addReactor(gpEdReactor);
		*/
		startDlg();
	}
    else
	{
		gbDisplayWP = false;
		/*DetachEdReactor();
        detachDbReactor(CUR_DB);*/
		endDlg();
	}
}


