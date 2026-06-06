//-----------------------------------------------------------------------------
#include "StdAfx.h"
#include "CpAoMdiTab.h"
#include "resource.h"



//-----------------------------------------------------------------------------
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//-----------------------------------------------------------------------------
IMPLEMENT_DYNAMIC(CpAoMdiTab, CAcUiDockControlBar)


BEGIN_MESSAGE_MAP(CpAoMdiTab, CAcUiDockControlBar)
	//{{AFX_MSG_MAP(CpAoMdiTab)
	ON_WM_CREATE()
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

//-----------------------------------------------------------------------------

//static CLSID clsCpAoMdiTab ={ 0x1f3f18db, 0x19a9, 0x4e54, { 0xa5, 0x36, 0x62, 0x33, 0x2c, 0x51, 0x3c, 0x06 } } ;

//-----------------------------------------------------------------------------
CpAoMdiTab::CpAoMdiTab() : CAcUiDockControlBar () 
{
	//{{AFX_DATA_INIT(CpAoMdiTab)
	//}}AFX_DATA_INIT
}

BOOL CpAoMdiTab::Create(CWnd*pParent, LPCTSTR lpszTitle)  
{
	CString strWndClass ;
	strWndClass =AfxRegisterWndClass (CS_DBLCLKS, LoadCursor (NULL, IDC_ARROW)) ;
	CRect rect (0, 0, 24, 24) ;
	if ( !CAcUiDockControlBar::Create (
		strWndClass,
		lpszTitle,
		WS_VISIBLE | WS_CHILD | WS_CLIPCHILDREN,
		rect,
		pParent, IDD_DIALOG1)
		)
		return (FALSE) ;


	//CString strWndClass ;
	//strWndClass =AfxRegisterWndClass (CS_DBLCLKS, LoadCursor (NULL, IDC_ARROW)) ;
	//CRect rect (0, 0, 24, 24);
	//if ( !CAcUiDockControlBar::Create (
	//		strWndClass,
	//		lpszTitle,
	//		WS_VISIBLE/* | WS_CHILD*/ /*| WS_CLIPCHILDREN*/,
	//		rect,
	//		pParent, 0
	//	)
	//)
	//return (FALSE) ;
	//SetToolID (&clsCpAoMdiTab) ;

	return (TRUE) ;
}

int CpAoMdiTab::OnCreate (LPCREATESTRUCT lpCreateStruct)
{
	if ( CAcUiDockControlBar::OnCreate (lpCreateStruct) == -1 )
		return (-1) ;

	//----- TODO: Add your code here
	CRect rect;
	GetClientRect(&rect);
    CRect rc1(0,0,10,10);
	if (!m_ctrlTab.Create (WS_CHILD | WS_VISIBLE 	// Window Style
						  //TCS_BUTTONS | TCS_TOOLTIPS | TCS_FOCUSONBUTTONDOWN |*/	// TabCtrl Style
						  //TCS_BOTTOM,												// More Style
						  //TCS_MULTILINE	//-- by iknow... 2006.10.11 --// 생성시는 단일라인...
						  , rc1, this, IDC_TAB1))
		return -1;

	//-- by iknow... 2006.10.11 --// 막아 뒀던 폰트지정 복원...		// Font setting
	m_font.CreateFont((int)12,0, 0, 0, 400, 0, 0, 0, 129, 0, 0, 0, 2, _T("굴림체"));  
	m_ctrlTab.SetFont(&m_font);

	VERIFY(m_ctrlTab.SubclassDlgItem(IDC_TAB1, this));

    return 1;
}

void CpAoMdiTab::SizeChanged (CRect *lpRect, BOOL bFloating, int flags)
{
	//----- TODO: Add your code here
	lpRect->InflateRect(-6, 0);
	m_ctrlTab.SetWindowPos(NULL, lpRect->left+2, lpRect->top+4, 
		lpRect->Width(), lpRect->Height(), SWP_NOZORDER);

//-- by iknow... 2006.10.11 --//  2줄 이상의 높이에서만 다중줄로 보이도록 수정...
	if (lpRect->Height()>50)
	{
		if (m_ctrlTab.GetStyle() & ~TCS_MULTILINE) 
		{
			m_ctrlTab.ModifyStyle(0, TCS_MULTILINE);
		}
	}
	else
	{
		if (m_ctrlTab.GetStyle() & TCS_MULTILINE) 
		{
			m_ctrlTab.ModifyStyle(TCS_MULTILINE, 0);
			m_ctrlTab.Update();
		}
	}
//
}

void CpAoMdiTab::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CAcUiDockControlBar::OnShowWindow(bShow, nStatus);
	
	// TODO: Add your message handler code here
//	m_ctrlTab.DeleteAllItems(); // blocked by lado

	if (!bShow)		return;
	m_ctrlTab.DeleteAllItems();
	m_ctrlTab.Update();
	SelectTab(g_pDocVars->docData().m_nIndex); // added by lado
}
/////////////////////////////////////////////////////////////////////////////
//	by lado

void CpAoMdiTab::SelectTab(int index)
{
	int nCount = m_ctrlTab.GetItemCount();
	if (index >= nCount) return;

	if (index >= 0) m_ctrlTab.SetCurSel(index);
	else { // document 추가시...
		m_ctrlTab.SetCurSel(nCount-1);
	}
}
