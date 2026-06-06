//-----------------------------------------------------------------------------
#include "StdAfx.h"
#include "CpAoWorkPanelBar.h"

//-----------------------------------------------------------------------------
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//-----------------------------------------------------------------------------
IMPLEMENT_DYNAMIC(CpAoWorkPanelBar, CAdUiDockControlBar)

BEGIN_MESSAGE_MAP(CpAoWorkPanelBar, CAdUiDockControlBar)
	//{{AFX_MSG_MAP(CpAoWorkPanelBar)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

//-----------------------------------------------------------------------------
// CpAoWorkPanelBar *pInstance =new CpAoWorkPanelBar ;
// pInstance->Create (acedGetAcadFrame (), "My title bar") ;
// pInstance->EnableDocking (CBRS_ALIGN_ANY) ;
// pInstance->RestoreControlBar () ;


//-----------------------------------------------------------------------------
CpAoWorkPanelBar::CpAoWorkPanelBar() : CAdUiDockControlBar () {
	//{{AFX_DATA_INIT(CpAoWorkPanelBar)
	//}}AFX_DATA_INIT
}

BOOL CpAoWorkPanelBar::Create(CWnd*pParent, LPCTSTR lpszTitle) {   

	CString strWndClass ;
	strWndClass =AfxRegisterWndClass (CS_DBLCLKS, LoadCursor (NULL, IDC_ARROW)) ;
	CRect rect (0, 0, 250, 200) ;
	if ( !CAdUiDockControlBar::Create (
			strWndClass,
			lpszTitle,
			WS_VISIBLE | WS_CHILD | WS_CLIPCHILDREN,
			rect,
			pParent, 0
		)
	)
		return (FALSE) ;

	SetToolID (&clsCpAoWorkPanelBar) ;

	//----- TODO: Add your code here
	
	return (TRUE) ;
}

int CpAoWorkPanelBar::OnCreate (LPCREATESTRUCT lpCreateStruct) {
	if ( CAdUiDockControlBar::OnCreate (lpCreateStruct) == -1 )
		return (-1) ;

	//----- TODO: Add your code here

	return (0) ;
}

void CpAoWorkPanelBar::SizeChanged (CRect *lpRect, BOOL bFloating, int flags) {
	//----- TODO: Add your code here

}
