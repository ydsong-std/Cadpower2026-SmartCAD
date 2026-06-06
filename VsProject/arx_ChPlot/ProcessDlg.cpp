// D:\- work\PowerPlot\VsProject\arx_PowerPlot\ProcessDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "SimpleLog.h"
#include "ProcessDlg.h"



#ifndef WM_ACAD_KEEPFOCUS
#define WM_ACAD_KEEPFOCUS	(WM_ACAD_MFC_BASE + 1)
#endif


ProcessDlg* ProcessDlg::m_pDlg = NULL;

CPlotItemList* ProcessDlg::m_pItemList = NULL;
CStringArray ProcessDlg::m_CmdArray;
CStringArray ProcessDlg::m_FnameArray;
int ProcessDlg::m_nChkVal = 0;
int ProcessDlg::m_nFormat = 0;


int ProcessDlg::m_nTotal = 0;
int ProcessDlg::m_nDoneCount = 0;
int ProcessDlg::m_nSucessCount = 0;

BOOL ProcessDlg::m_bCanStop = FALSE;
BOOL ProcessDlg::m_bPause = FALSE;
int ProcessDlg::m_nMode = 0;

static CRect RectDlg(0,0,0,0);


// 첫도면이 닫히지 않도록 하기 위해 사용...
//extern long acdbSetDbmod(AcDbDatabase* pDb, long newVal);
//ACDBCORE2D_PORT int acdbSetDbmod(AcDbDatabase* pDb, int newVal);



// ProcessDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(ProcessDlg, CDialog)
ProcessDlg::ProcessDlg(CWnd* pParent /*=NULL*/)
	: CDialog(ProcessDlg::IDD, pParent)
{
	m_pItemList = NULL;
}

ProcessDlg::~ProcessDlg()
{
}

void ProcessDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);		
	DDX_Control(pDX, IDC_PROGRESS, m_progress);
	DDX_Control(pDX, IDC_STATIC_FILENAME, m_stFile);
	DDX_Control(pDX, IDC_STATIC_COUNT, m_stCount);
	DDX_Control(pDX, IDC_BUTTON_STOP, m_btnStop);
	DDX_Control(pDX, IDC_BUTTON_PAUSE, m_btnPause);
	DDX_Control(pDX, IDC_BUTTON_PLAY, m_btnPlay);
}

BEGIN_MESSAGE_MAP(ProcessDlg, CDialog)
	ON_MESSAGE( WM_ACAD_KEEPFOCUS, onAcadKeepFocus)
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_BUTTON_STOP, OnBnClickedButtonStop)
	ON_BN_CLICKED(IDC_BUTTON_PAUSE, OnBnClickedButtonPause)
	ON_BN_CLICKED(IDC_BUTTON_PLAY, OnBnClickedButtonPlay)
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()


// ProcessDlg 메시지 처리기입니다.

afx_msg LRESULT ProcessDlg::onAcadKeepFocus(WPARAM wParam,LPARAM lParam)
{
	return TRUE;
}

BOOL ProcessDlg::StartDlg(CPlotItemList* pItemList)
{
	m_nMode = 0;
	BOOL bOk = TRUE;
	if(!m_pDlg)
	{
		CAcModuleResourceOverride UseThis;	//-- by iknow... 2005.11.4 --//
		m_pDlg = new ProcessDlg(acedGetAcadFrame());
		m_pItemList = pItemList;
		m_nTotal = pItemList->size();
		m_nDoneCount = 0;
		m_nSucessCount = 0;
		bOk = m_pDlg->Create(IDD);
	}

	SET_SIMPLE_LOG(acpxDataLocation()+_T("\\autoplot.log")); // Unicode 2006.05
	INIT_SIMPLE_LOG();
	SIMPLE_LOG(_T("[작업 시작] - 총%d개 파일 작업 시작"), m_nTotal);	 // Unicode 2006.05

	m_pDlg->ShowWindow(SW_SHOW);
	m_pDlg->Work();

	return bOk;
}

BOOL ProcessDlg::StartDlg(CStringArray& rCmdArray)
{
	m_nMode = 1;
	BOOL bOk = TRUE;
	if(!m_pDlg)
	{
		CAcModuleResourceOverride UseThis;	//-- by iknow... 2005.11.4 --//
		m_pDlg = new ProcessDlg(acedGetAcadFrame());
		m_CmdArray.Copy(rCmdArray);
		m_nTotal = rCmdArray.GetSize();
		m_nDoneCount = 0;
		m_nSucessCount = 0;
		bOk = m_pDlg->Create(IDD);
	}

	SET_SIMPLE_LOG(acpxDataLocation()+_T("\\autoplot.log")); // Unicode 2006.05
	INIT_SIMPLE_LOG();
	SIMPLE_LOG(_T("[작업 시작] - 총%d개 파일 작업 시작"), m_nTotal);	 // Unicode 2006.05

	m_pDlg->ShowWindow(SW_SHOW);
	m_pDlg->Work();

	return bOk;
}

BOOL ProcessDlg::StartDlg(CStringArray& rFnameArray, int nChkVal, int nFormat)
{
	m_nMode = 2;
	BOOL bOk = TRUE;
	if(!m_pDlg)
	{
		CAcModuleResourceOverride UseThis;	//-- by iknow... 2005.11.4 --//
		m_pDlg = new ProcessDlg(acedGetAcadFrame());
		m_FnameArray.Copy(rFnameArray);
		m_nChkVal = nChkVal;
		m_nFormat = nFormat;	
		m_nTotal = rFnameArray.GetSize();
		m_nDoneCount = 0;
		m_nSucessCount = 0;
		bOk = m_pDlg->Create(IDD);
	}

	SET_SIMPLE_LOG(acpxDataLocation()+_T("\\autoplot.log")); // Unicode 2006.05
	INIT_SIMPLE_LOG();
	SIMPLE_LOG(_T("[작업 시작] - 총%d개 파일 작업 시작"), m_nTotal); // Unicode 2006.05

	m_pDlg->ShowWindow(SW_SHOW);
	m_pDlg->Work();

	return bOk;
}

BOOL ProcessDlg::EndDlg()
{
	if (!m_pDlg)
		return TRUE;

	BOOL bOk = m_pDlg->DestroyWindow();
	if (m_pDlg)
	{
		delete m_pDlg;
		m_pDlg = NULL;

		if(m_nMode==0)
		{
			CPlotItemListIter Iter;
			for(Iter = m_pItemList->begin();Iter != m_pItemList->end();Iter++ )		
				delete (*Iter);
			m_pItemList->clear();
			delete m_pItemList;
			m_pItemList = NULL;
		}
	}
	return bOk;
}


BOOL ProcessDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.11.1 --// 아이콘 추가.

	m_btnStop.SetBitmaps(IDB_BUTTON_STOP, RGB(255, 255, 255));
	m_btnStop.SetFlat(TRUE);
	m_btnStop.DrawTransparent();
	m_btnStop.SetTooltipText(_T("작업 종료")); // Unicode 2006.05

	m_btnPause.SetBitmaps(IDB_BUTTON_PAUSE, RGB(255, 255, 255));
	m_btnPause.SetFlat(TRUE);
	m_btnPause.DrawTransparent();
	m_btnPause.SetTooltipText(_T("잠시 중지")); // Unicode 2006.05

	m_btnPlay.SetBitmaps(IDB_BUTTON_PLAY, RGB(255, 255, 255));
	m_btnPlay.SetFlat(TRUE);
	m_btnPlay.DrawTransparent();
	m_btnPlay.SetTooltipText(_T("작업 다시 시작")); // Unicode 2006.05

	m_progress.SetRange32(0, m_nTotal);
	m_progress.SetPos(0);
	m_stFile.SetWindowText(_T("")); // Unicode 2006.05
	m_stCount.SetWindowText(_T("")); // Unicode 2006.05


//AfxMessageBox("OnInitDialog");
	CpCoVariable vl(_T("ProcessDlg\\DlgRectL")); // Unicode 2006.05
	RectDlg.left = (vl.Type()==CpCoVariable::VTINT)?(int)vl:0;
	CpCoVariable vt(_T("ProcessDlg\\DlgRectT")); // Unicode 2006.05
	RectDlg.top = (vt.Type()==CpCoVariable::VTINT)?(int)vt:0;
	if (RectDlg.right!=0)
	{
		MoveWindow(RectDlg, TRUE);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

BOOL ProcessDlg::PeekAndPump()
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

BOOL ProcessDlg::Work()
{
	AcApDocument* pDoc = acDocManager->curDocument();
	if (!pDoc)
	{
		SIMPLE_LOG(_T("현재 문서 찾기 실패")); // Unicode 2006.05
		return FALSE;
	}
	acDocManager->lockDocument(pDoc, AcAp::kWrite);	// Lock
	CString str = xacGetVarStr(_T("DWGNAME"));
	
	// ydsong 20230626 : 캐디안에서는 아래 함수 지원 안되는것으로 판단됨
	//acdbSetDbmod(pDoc->database(), 4);				// 작업없던 빈문서가 닫히는것을 막아보기 위해..

	struct resbuf rbb;	
	rbb.restype= RTSHORT;
	rbb.resval.rint= 0;
	ads_setvar(_T("PROXYNOTICE"), &rbb);				// 프록시 경고창 방지.   // Unicode 2006.05
	ads_setvar(_T("SIGWARN"), &rbb);				// 서명 경고창 방지..   // Unicode 2006.05
	ads_setvar(_T("BACKGROUNDPLOT"), &rbb);			// autocad 가 하나더 뜨는현상 방지.	    // Unicode 2006.05


	acutPrintf(_T("\n[작업 시작] - 총%d개 파일 작업 시작"), m_nTotal);	 // Unicode 2006.05	
	acedPostCommandPrompt();

	acDocManager->unlockDocument(pDoc);

	m_bPause = FALSE;
	m_bCanStop = FALSE;
	if(m_nMode==0)		// 출력 모드..
	{
		CPlotItemListIter Iter;
		while ((Iter = m_pItemList->begin())!=m_pItemList->end())
		{
			PeekAndPump();
			if (m_bPause)	break;

			PLOTITEM* pItem = *Iter;
			CString strDisp1(pItem->strFileName);
			int nTxtPos = strDisp1.ReverseFind(_T('\\'));  // Unicode 2006.05	
			if (nTxtPos)
				strDisp1 = strDisp1.Mid(nTxtPos+1);
			m_stFile.SetWindowText(strDisp1);
			CString strDisp2;
			strDisp2.Format(_T("[작업 진행중] - 총%d개 파일중 %d번째 파일"), m_nTotal, m_nDoneCount+1);
			m_stCount.SetWindowText(strDisp2);

			PeekAndPump();
			if (m_bPause)	break;

			PlotBase* pAgent = CreatePlotAgent(*pItem);
			BOOL bOk = (pAgent->Plot()==Acad::eOk)?TRUE:FALSE;

			delete pAgent;
			delete (pItem);				// 플롯후 삭제....
			m_pItemList->erase(Iter);

			m_nDoneCount++;
			if (bOk)	m_nSucessCount++;

			m_progress.SetPos(m_nDoneCount);
		}
	}

	else if(m_nMode==1)		// 사용자 명령 모드..
	{		
		while (m_CmdArray.GetSize()>0)
		{
			PeekAndPump();
			if (m_bPause)	break;

			CString strDisp1(m_CmdArray.GetAt(0));
			int nTxtPos = strDisp1.Find(_T('|')); // Unicode 2006.05	
			if (nTxtPos)
				strDisp1 = strDisp1.Left(nTxtPos);
			nTxtPos = strDisp1.ReverseFind(_T('\\')); // Unicode 2006.05	
			if (nTxtPos)
				strDisp1 = strDisp1.Mid(nTxtPos+1);
			m_stFile.SetWindowText(strDisp1);
			CString strDisp2;
			strDisp2.Format(_T("[작업 진행중] - 총%d개 파일중 %d번째 파일"), m_nTotal, m_nDoneCount+1);
			m_stCount.SetWindowText(strDisp2);

			PeekAndPump();
			if (m_bPause)	break;

			BOOL bOk = ExcuteUserCommand(m_CmdArray.GetAt(0));		
	
			m_CmdArray.RemoveAt(0);
			m_nDoneCount++;
			if (bOk)	m_nSucessCount++;

			m_progress.SetPos(m_nDoneCount);
		}
	}

	else if(m_nMode==2)		// 배경 명령 모드..
	{
		while (m_FnameArray.GetSize()>0)
		{
			PeekAndPump();
			if (m_bPause)	break;

			CString strDisp1(m_FnameArray.GetAt(0));
			int nTxtPos = strDisp1.ReverseFind(_T('\\')); // Unicode 2006.05	
			if (nTxtPos)
				strDisp1 = strDisp1.Mid(nTxtPos+1);
			m_stFile.SetWindowText(strDisp1);
			CString strDisp2;
			strDisp2.Format(_T("[작업 진행중] - 총%d개 파일중 %d번째 파일"), m_nTotal, m_nDoneCount+1);
			m_stCount.SetWindowText(strDisp2);

			PeekAndPump();
			if (m_bPause)	break;

			BOOL bOk = ExcuteBkgCommand(m_FnameArray.GetAt(0), m_nChkVal, m_nFormat);

			m_FnameArray.RemoveAt(0);

			m_nDoneCount++;
			if (bOk)	m_nSucessCount++;

			m_progress.SetPos(m_nDoneCount);
		}
	}
	PeekAndPump();
	if (m_bPause)	
	{
		CString strDisp2;
		strDisp2.Format(_T("[중지됨] - 총%d개 파일중 %d개 파일 완료"), m_nTotal, m_nDoneCount);
		m_stCount.SetWindowText(strDisp2);
		SIMPLE_LOG(strDisp2);

		if (m_bCanStop)		OnClose();
	}

	if (m_nTotal<=m_nDoneCount)
	{
		CString strMsg;
		strMsg.Format(_T("[작업 완료] - 총%d개 파일 작업 완료, 실패 %d     "), m_nTotal, m_nTotal-m_nSucessCount);
		SIMPLE_LOG(strMsg);

		acutPrintf(_T("\n%s"), strMsg);  // Unicode 2006.05	
		acedPostCommandPrompt();

		strMsg += _T("\n\n지금 로그를 확인하시겠습니까?");

		if (AfxMessageBox(strMsg, MB_YESNO|MB_ICONQUESTION)==IDYES)
			SHOW_SIMPLE_LOG();

		CPwrPlotDlg::StartDlg();
		return EndDlg();
	}

	return TRUE;
}


void ProcessDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	m_bPause = TRUE;

	if (m_bCanStop && m_nTotal>m_nDoneCount && 
		AfxMessageBox(_T("작업이 남아있습니다. 종료하시겠습니까?     "), MB_YESNO|MB_ICONQUESTION)==IDYES )  // Unicode 2006.05	
	{
		CString strMsg;
		strMsg.Format(_T("[작업 중단] - 총%d개 파일중 %d개 파일 완료, 성공 %d     "), m_nTotal, m_nDoneCount, m_nSucessCount);
		SIMPLE_LOG(strMsg);
		SHOW_SIMPLE_LOG();

		CPwrPlotDlg::StartDlg();
		EndDlg();
	}

	m_bCanStop = TRUE;

//	CDialog::OnClose();
}


void ProcessDlg::OnBnClickedButtonStop()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	OnClose();
}

void ProcessDlg::OnBnClickedButtonPause()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_bPause = TRUE;
}

void ProcessDlg::OnBnClickedButtonPlay()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SIMPLE_LOG(_T("[작업 재시작] - 총%d개 파일중 %d번째 파일"), m_nTotal, m_nDoneCount+1);  // Unicode 2006.05	
	m_bPause = FALSE;
	Work();
}

void ProcessDlg::OnCancel()
{
	OnClose();
}


void ProcessDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialog::OnShowWindow(bShow, nStatus);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

BOOL ProcessDlg::DestroyWindow()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

//AfxMessageBox("DestroyWindow");

	GetWindowRect(RectDlg);	
	CpCoVariable vl(_T("ProcessDlg\\DlgRectL"));  // Unicode 2006.05	
	vl = RectDlg.left;
	CpCoVariable vt(_T("ProcessDlg\\DlgRectT"));  // Unicode 2006.05	
	vt = RectDlg.top;

	return CDialog::DestroyWindow();
}
