// ApertureDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "ApertureDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CApertureDlg dialog


CApertureDlg::CApertureDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CApertureDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CApertureDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CApertureDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CApertureDlg)
	DDX_Control(pDX, IDC_SLIDER2, m_scPickbox);
	DDX_Control(pDX, IDC_SLIDER1, m_scAperture);
	DDX_Control(pDX, IDC_BUTTON4, m_bcPickbox);
	DDX_Control(pDX, IDC_BUTTON3, m_bcAperture);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CApertureDlg, CDialog)
	//{{AFX_MSG_MAP(CApertureDlg)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CApertureDlg message handlers

BOOL CApertureDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// TODO: Add extra initialization here
	m_scAperture.SetRange(1, 20);
	m_scPickbox.SetRange(1, 20);

//	CBitmap bm_aper;
//	bm_aper.LoadBitmap(IDB_APER1);
//	HBITMAP aaa = ::LoadBitmap(NULL, MAKEINTRESOURCE(IDB_APER1));
//	VERIFY(aaa!=NULL);
//	m_bcAperture.SetBitmap(HBITMAP(bm_aper));
//	m_bcPickbox.SetBitmap(::LoadBitmap(NULL, MAKEINTRESOURCE(IDB_PICK1)));

//	UpdateData(FALSE);
//	if(m_bcAperture.GetBitmap()==NULL) AfxMessageBox("Error");
	struct resbuf Rb1, Rb2;
	ads_getvar(_T("APERTURE"), &Rb1); 
	ads_getvar(_T("PICKBOX"), &Rb2); 
	int prevAper = Rb1.resval.rint;
	int prevPick = Rb2.resval.rint;
//	CBitmap bm_aper, bm_pick;
	m_scAperture.SetPos(prevAper);
	m_scPickbox.SetPos(prevPick);
//	bm_aper.LoadBitmap(303);
//	bm_pick.LoadBitmap(320 + prevPick);
	m_bcAperture.LoadBitmap(300 + prevAper, false);
	m_bcPickbox.LoadBitmap(320 + prevPick, false);
	
	UpdateData(FALSE);
//	Invalidate();
//	UpdateWindow();
//	UpdateDialogControls(this, TRUE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CApertureDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	int nPosition;
//	CBitmap bm_aper, bm_pick;
	int nControl = pScrollBar->GetDlgCtrlID();
	CSliderCtrl * pControl = static_cast<CSliderCtrl*>(GetDlgItem(nControl));

	switch(nControl) {
	case IDC_SLIDER1:
		ASSERT(pControl != NULL);
		nPosition = pControl->GetPos();
//		bm_aper.LoadBitmap(300 + nPosition);
		m_bcAperture.LoadBitmap(300 + nPosition, false);
		break;
	case IDC_SLIDER2:
		ASSERT(pControl != NULL);
		nPosition = pControl->GetPos();
//		bm_pick.LoadBitmap(320 + nPosition);
		m_bcPickbox.LoadBitmap(320 + nPosition, false);
		break;
	}
	UpdateData(FALSE);

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CApertureDlg::OnOK() 
{
	// TODO: Add extra validation here
	struct resbuf * pRb1, * pRb2;
	pRb1 = ads_buildlist(RTSHORT, m_scAperture.GetPos(), RTNONE);
	pRb2 = ads_buildlist(RTSHORT, m_scPickbox.GetPos(), RTNONE);
	ads_setvar(_T("APERTURE"), pRb1); 
	ads_setvar(_T("PICKBOX"), pRb2); 
	ads_relrb(pRb1);
	ads_relrb(pRb2);

	CDialog::OnOK();
}
