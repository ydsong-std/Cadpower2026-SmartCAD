// WizardSheet.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "WizardSheet.h"

//#include <afximpl.h>
#include "afxpriv.h"
 



#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif


HBITMAP g_bmpHeader = NULL;
HBITMAP g_bmpWater = NULL;

/////////////////////////////////////////////////////////////////////////////
// CWizardSheet

IMPLEMENT_DYNAMIC(CWizardSheet, CPropertySheet)

//CWizardSheet::CWizardSheet(CWnd* pWndParent)
//	 : CPropertySheet(IDS_PROPSHT_CAPTION, pWndParent)

CWizardSheet::CWizardSheet(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
	Init();
}

CWizardSheet::CWizardSheet(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
	Init();
}

void CWizardSheet::Init(void)
{
	SetWizardMode();

	AddPage(&m_Page1);
	//AddPage(&m_Page10);
	AddPage(&m_Page2);

	m_psh.dwFlags |= PSH_WIZARD97|PSH_WATERMARK|PSH_HEADER;

	if (g_bmpWater != NULL)
	{
		m_psh.hbmWatermark = g_bmpWater;
		m_psh.dwFlags |= (PSH_USEHBMWATERMARK | PSH_WATERMARK);
		m_psh.dwSize = sizeof(m_psh);
	}
	if (g_bmpHeader != NULL)
	{
		m_psh.hbmHeader = g_bmpHeader;
		m_psh.dwFlags |= (PSH_USEHBMHEADER | PSH_HEADER);
		m_psh.dwSize = sizeof(m_psh);
	}
}

CWizardSheet::CWizardSheet(UINT nIDCaption, CWnd* pParentWnd,
							UINT iSelectPage, HBITMAP hbmWatermark,
							HPALETTE hpalWatermark, HBITMAP hbmHeader)
: CPropertySheet(nIDCaption, pParentWnd, iSelectPage,
					hbmWatermark, hpalWatermark, hbmHeader)
{
	SetWizardMode();	//-- by iknow... 2005.5.21 --//

	//AddPage(&m_Page1);
	//AddPage(&m_Page10);
	AddPage(&m_Page2);
	
	m_psh.dwFlags |= PSH_DEFAULT;
	m_psh.dwFlags |= PSH_WIZARD97;
	m_psh.dwFlags &= ~PSH_HASHELP;
	m_psh.dwFlags |= PSH_USEHBMHEADER;
	m_psh.dwFlags |= PSH_USEHBMWATERMARK;
	m_psh.dwFlags |= PSH_STRETCHWATERMARK;

//	InitMember();
}

CWizardSheet::CWizardSheet(LPCTSTR pszCaption, CWnd* pParentWnd,
							UINT iSelectPage, HBITMAP hbmWatermark,
							HPALETTE hpalWatermark, HBITMAP hbmHeader)
: CPropertySheet(pszCaption, pParentWnd, iSelectPage,
					hbmWatermark, hpalWatermark, hbmHeader)
{

	SetWizardMode();	//-- by iknow... 2005.5.21 --//
	

	AddPage(&m_Page1);
	//AddPage(&m_Page10);
	AddPage(&m_Page2);



	m_psh.dwFlags |= PSH_DEFAULT;
	m_psh.dwFlags |= PSH_WIZARD97;
	m_psh.dwFlags &= ~PSH_HASHELP;
	m_psh.dwFlags |= PSH_USEHBMHEADER;
	m_psh.dwFlags |= PSH_USEHBMWATERMARK;
	m_psh.dwFlags |= PSH_STRETCHWATERMARK;

	//	InitMember();
}

CWizardSheet::~CWizardSheet()
{
	//::DeleteObject(g_bmpHeader);
	//::DeleteObject(g_bmpWater);
}



//
//
//int CWizardSheet::DoModeless()
//{
//	ASSERT_VALID(this);
//	ASSERT(m_hWnd == NULL);
//
//	// register common controls
//	VERIFY(AfxDeferRegisterClass(AFX_WNDCOMMCTLS_REG));
//	AfxDeferRegisterClass(AFX_WNDCOMMCTLSNEW_REG);
//
//	// finish building PROPSHEETHEADER structure
//	BuildPropPageArray();
//
//	/*	// allow OLE servers to disable themselves
//	CWinApp* pApp = AfxGetApp();
//	if (pApp != NULL)
//	pApp->EnableModeless(FALSE);
//	*/
//	// find parent HWND
//	HWND hWndTop;
//	HWND hWndParent = CWnd::GetSafeOwner_(m_pParentWnd->GetSafeHwnd(), &hWndTop);
//	AFX_OLDPROPSHEETHEADER* psh = GetPropSheetHeader();
//	psh->hwndParent = hWndParent;
//	/*	BOOL bEnableParent = FALSE;
//
//	if (hWndParent != NULL && ::IsWindowEnabled(hWndParent))
//	{
//	::EnableWindow(hWndParent, FALSE);
//	bEnableParent = TRUE;
//	}
//	*/
//	HWND hWndCapture = ::GetCapture();
//	if (hWndCapture != NULL)
//		::SendMessage(hWndCapture, WM_CANCELMODE, 0, 0);
//
//	// setup for modal loop and creation
//	m_nModalResult = 0;
//	m_nFlags |= WF_CONTINUEMODAL;
//
//	// hook for creation of window
//	AfxHookWindowCreate(this);
//	psh->dwFlags |= PSH_MODELESS;
//	m_nFlags |= WF_CONTINUEMODAL;
//	HWND hWnd = (HWND)::PropertySheet((PROPSHEETHEADER*)psh);
//#ifdef _DEBUG
//	DWORD dwError = ::GetLastError();
//#endif
//	psh->dwFlags &= ~PSH_MODELESS;
//	AfxUnhookWindowCreate();
//
//	// handle error
//	if (hWnd == NULL || hWnd == (HWND)-1)
//	{
//		TRACE1("PropertySheet() failed: GetLastError returned %d\n", dwError);
//		m_nFlags &= ~WF_CONTINUEMODAL;
//	}
//
//	int nResult = m_nModalResult;
//	if (ContinueModal())
//	{
//		// enter modal loop
//		DWORD dwFlags = MLF_SHOWONIDLE;
//		if (GetStyle() & DS_NOIDLEMSG)
//			dwFlags |= MLF_NOIDLEMSG;
//		nResult = RunModalLoop(dwFlags);
//	}
//
//	// hide the window before enabling parent window, etc.
//	if (m_hWnd != NULL)
//	{
//		SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW|
//			SWP_NOSIZE|SWP_NOMOVE|SWP_NOACTIVATE|SWP_NOZORDER);
//	}
//	/*	if (bEnableParent)
//	::EnableWindow(hWndParent, TRUE);
//	*/	if (hWndParent != NULL && ::GetActiveWindow() == m_hWnd)
//	::SetActiveWindow(hWndParent);
//
//	// cleanup
//	DestroyWindow();
//
//	/*	// allow OLE servers to enable themselves
//	if (pApp != NULL)
//	pApp->EnableModeless(TRUE);
//	if (hWndTop != NULL)
//	::EnableWindow(hWndTop, TRUE);
//	*/
//	return nResult;
//}
//
//BOOL CWizardSheet::ContinueModal() 
//{
//	// allow CWnd::EndModalLoop to be used
//	if (!CWnd::ContinueModal())
//		return FALSE;
//
//	if (!::IsWindow(m_hWnd)) return FALSE;
//
//	// when active page is NULL, the modal loop should end
//	return SendMessage(PSM_GETCURRENTPAGEHWND);
//}




BEGIN_MESSAGE_MAP(CWizardSheet, CPropertySheet)
	//{{AFX_MSG_MAP(CWizardSheet)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CWizardSheet message handlers


