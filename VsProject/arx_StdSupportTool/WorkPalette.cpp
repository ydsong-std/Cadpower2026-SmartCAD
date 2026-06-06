#include "StdAfx.h"
#include "WorkPalette.h"

// WorkPalette
//////////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNCREATE(CustPalette, CAdUiPalette)

BEGIN_MESSAGE_MAP(CustPalette, CAdUiPalette)
	ON_WM_CTLCOLOR()	
	ON_WM_SIZE()
END_MESSAGE_MAP()

CustPalette::CustPalette()
{
	m_pDlg=NULL;
}

CustPalette::~CustPalette()
{
	if(m_pDlg!=NULL)	delete m_pDlg;
}

void CustPalette::AttachDlg(UINT uId, CDialog* pDlg)
{	
	m_pDlg = pDlg;
	m_pDlg->Create(uId, this);
}

bool CustPalette::CanFrameworkTakeFocus()
{
	return GetPaletteSet()->IsFloating() ? true : false;
}

void CustPalette::OnSetActive() 
{
	return CAdUiPalette::OnSetActive(); 
}

void CustPalette::OnSize(UINT nType, int cx, int cy)
{
	CAdUiPalette::OnSize(nType, cx, cy);

	if(m_pDlg != NULL && m_pDlg->GetSafeHwnd() != NULL)	{
		m_pDlg->MoveWindow(0, 0, cx, cy);
	}
}
