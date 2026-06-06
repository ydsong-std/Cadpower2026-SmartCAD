//-----------------------------------------------------------------------------
#include "StdAfx.h"
#include "CpAoWorkPanel.h"

//-- by iknow... 2004.08.19 --//	stdafx.h 에서 이동.
FileArray g_FileArray;


//-----------------------------------------------------------------------------
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//-----------------------------------------------------------------------------
IMPLEMENT_DYNAMIC(CpAoWorkPanel, CAcUiDockControlBar)

BEGIN_MESSAGE_MAP(CpAoWorkPanel, CAcUiDockControlBar)
	//{{AFX_MSG_MAP(CpAoWorkPanel)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

//-----------------------------------------------------------------------------
// CpAoWorkPanel *pInstance =new CpAoWorkPanel ;
// pInstance->Create (acedGetAcadFrame (), "My title bar") ;
// pInstance->EnableDocking (CBRS_ALIGN_ANY) ;
// pInstance->RestoreControlBar () ;

// Header로 이동.
//static CLSID clsCpAoWorkPanel ={ 0x18c637ed, 0xccaf, 0x4bec, { 0xa9, 0x1f, 0xfb, 0xcb, 0x37, 0x65, 0x1c, 0x83 } } ;

//-----------------------------------------------------------------------------
CpAoWorkPanel::CpAoWorkPanel() : CAcUiDockControlBar () {
	//{{AFX_DATA_INIT(CpAoWorkPanel)
	//}}AFX_DATA_INIT
	m_pMainFrm = NULL;
}

BOOL CpAoWorkPanel::Create(CWnd*pParent, LPCTSTR lpszTitle) {   
	CString strWndClass ;
	strWndClass =AfxRegisterWndClass (CS_DBLCLKS, LoadCursor (NULL, IDC_ARROW)) ;
	//CRect rect (0, 0, 250, 200) ;
	CRect rect (0, 0, 200, 200) ; // modified by lado
	if ( !CAcUiDockControlBar::Create (
			strWndClass,
			lpszTitle,
			WS_VISIBLE | WS_CHILD | WS_CLIPCHILDREN,
			rect,
			pParent, 0
		)
	)
		return (FALSE) ;

	SetToolID (&clsCpAoWorkPanel) ;

	//----- TODO: Add your code here
	m_pMainFrm = new CMainFrame;
	m_pMainFrm->Create(NULL, _T("mania"),WS_CHILD | WS_VISIBLE, rect,this, NULL);   
	return (TRUE) ;
}

int CpAoWorkPanel::OnCreate (LPCREATESTRUCT lpCreateStruct) {
	if ( CAcUiDockControlBar::OnCreate (lpCreateStruct) == -1 )
		return (-1) ;

	//----- TODO: Add your code here

	return (0) ;
}

void CpAoWorkPanel::SizeChanged (CRect *lpRect, BOOL bFloating, int flags)
{
	//----- TODO: Add your code here
//		acutPrintf("\nSizeChanged");

}
/*
void CpAoWorkPanel::OnWindowPosChanged(WINDOWPOS* lpwndpos)
{
	UpdateChilds();
	CGuiOfficeBar::OnWindowPosChanged(lpwndpos);
	// TODO: Add your message handler code here
}
void CpAoWorkPanel::UpdateChilds()
{
	CRect rc;
	GetClientRect(rc);
	CWnd* pWnd = GetWindow(GW_CHILD);
	while (pWnd != NULL)
    {
        if (pWnd->IsWindowVisible())
		{
			pWnd->MoveWindow(rc);
			break;
		}
            pWnd=pWnd->GetWindow(GW_HWNDNEXT);
	}
}
void CpAoWorkPanel::OnSize(UINT nType, int cx, int cy)
{
	
	UpdateChilds();
	CGuiOfficeBar::OnSize(nType, cx, cy);
	//nunca utilice el timer 1 porque es utilizado por la ventana padre
	//para manejar los botones de control
	SetTimer(100,100,NULL);
	// TODO: Add your message handler code here
}

void CpAoWorkPanel::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default
	KillTimer(100);
	UpdateChilds();
	CGuiOfficeBar::OnTimer(nIDEvent);
}
*/

void CpAoWorkPanel::OnSize(UINT nType, int cx, int cy) 
{
	CControlBar::OnSize(nType, cx, cy);
//	acutPrintf("\nOnSize");
	// TODO: Add your message handler code here
	if(m_pMainFrm)
		m_pMainFrm->MoveWindow(0,15,cx, cy);
	
}
void CpAoWorkPanel::OnDestroy() 
{
	CAcUiDockControlBar::OnDestroy();

	//AfxMessageBox("OnDestroy()");
	if(m_pMainFrm)
		delete m_pMainFrm;

}
