// StairPlanDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"
//#include "common.h"


#include "StairCFG.h"
#include "StairPlanDlg.h"
#include "StairConfigDlg.h"
#include "StairLayerDlg.h"
#include "StairTypeDlg.h"

/////////////////////////////////////////////////////////////////////////
// CADPower 8.0 Plus
/////////////////////////////////////////////////////////////////////////
//#include "header.h" // blocked by lado


extern int st_Flag, st_Flag1;

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

//static HWND hWndACAD = NULL; // blocked by lado
//CStairPlanDlg* m_pStairPlanDlg = NULL;
CStairCFG* m_pStairCFG = NULL;
//Adesk::Boolean m_bCreateStairPlanDlg = Adesk::kFalse;
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

BOOL InitStairCFG();

void
StairPlanProc(void)
{
	if (m_pStairCFG == NULL) {
		if (!InitStairCFG())
			return;
	}

	/////////////////////////////////////////////////////////////////////////
	// Modal dialog
	CAcModuleResourceOverride thisResource;
	CStairPlanDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if (dlg.DoModal() == IDCANCEL)
		return;

	st_main_draw();

	st_Flag = 0;
	
	/////////////////////////////////////////////////////////////////////////
	// Modeless dialog
	//if (!m_pWindowPlanDlg && !startWindowrPlanDlg())
	//	ads_printf("\n>> 창문 그리기 명령을 실행할 수 없습니다.");
}

BOOL InitStairCFG()
{
	if ((m_pStairCFG = new CStairCFG()) == NULL) {
		AfxMessageBox(_T("메모리가 부족합니다.")); 
		return FALSE;
	}

	/////////////////////////////////////////////////////////////////////////
	// 초기 설정을 한다.
	/////////////////////////////////////////////////////////////////////////		
	CString szTemp;

	// 계단 유형
	m_pStairCFG->setStairType(CStairCFG::StairType1);

	// 계단 유형 (Plan/Elevation/Section)
	m_pStairCFG->setStairCategory(CStairCFG::Detail);

	// st_Flag / st_Flag1
	st_Flag = m_pStairCFG->getStairCategory();
	st_Flag1 = m_pStairCFG->getStairCategory();

	// 방향
	m_pStairCFG->setDirection(CStairCFG::StairDn);

	// 계단참의 폭
	m_pStairCFG->setLandingWidth(1200);

	// 디딤판의 폭
	m_pStairCFG->setTreadWidth(300);

	// 디딤판의 갯수
	m_pStairCFG->setTreadNumber(10);

	// 계단참 유형
	m_pStairCFG->setLandingType(CStairCFG::LandingType1);

	// 슬라브 두께
	m_pStairCFG->setSlabThick(150);

	// 마감 두께 1
	m_pStairCFG->setFinishThk1(30);

	// 마감 두께 2
	m_pStairCFG->setFinishThk2(20);

	// 핸드 레일 여부
	m_pStairCFG->setHandRail(TRUE);

	// 핸드 레일 유형
	m_pStairCFG->setHandRailType(CStairCFG::HandRailType1);

	// 논슬립 여부
	//m_pStairCFG->setNonSlip(TRUE);
	switch(m_pStairCFG->getStairCategory()) {
	case CStairCFG::Detail:
		m_pStairCFG->setNonSlip(TRUE);
		break;
	case CStairCFG::Simple:
	case CStairCFG::Elevation:
	case CStairCFG::Section:
		m_pStairCFG->setNonSlip(FALSE);		
		break;
	}

	// 논슬립 유형
	m_pStairCFG->setNonSlipType(CStairCFG::NonSlipType1);

	// Gap Width
	m_pStairCFG->setGapWidth(100);
	m_pStairCFG->setTreadGap(30);

	// 계단 문자 유형
	m_pStairCFG->setTextStyle(_T("HGTXT"));
	m_pStairCFG->setTextHeight(3);

	// 계단 레이어
	//szTemp.Format("%s", setlayer("C15"));
	setlayer(_T("C15"), szTemp.GetBuffer(10)); // modified by lado   
	m_pStairCFG->setStairLayer(szTemp);
	m_pStairCFG->setStairColor(rxDefs::kByLayer);

	// 심볼 레이어
	//szTemp.Format("%s", setlayer("C20"));
	setlayer(_T("C20"), szTemp.GetBuffer(10)); // modified by lado   
	m_pStairCFG->setSymbolLayer(szTemp);
	m_pStairCFG->setSymbolColor(rxDefs::kByLayer);

	// 문자 레이어
	//szTemp.Format("%s", setlayer("C17"));
	setlayer(_T("C17"), szTemp.GetBuffer(10)); // modified by lado   
	m_pStairCFG->setTextLayer(szTemp);
	m_pStairCFG->setTextColor(rxDefs::kByLayer);

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CStairPlanDlg dialog


CStairPlanDlg::CStairPlanDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CStairPlanDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CStairPlanDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CStairPlanDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CStairPlanDlg)
	DDX_Control(pDX, IDC_STAIR_TYPE_SELECT, m_StairType);
	//}}AFX_DATA_MAP
}

#ifndef WM_ACAD_MFC_BASE
#define WM_ACAD_MFC_BASE        (1000)
#endif

#ifndef WM_ACAD_KEEPFOCUS
#define WM_ACAD_KEEPFOCUS       (WM_ACAD_MFC_BASE + 1)
#endif

BEGIN_MESSAGE_MAP(CStairPlanDlg, CDialog)
	//{{AFX_MSG_MAP(CStairPlanDlg)
	//ON_WM_CLOSE()
	//ON_WM_SYSCOMMAND()
	ON_BN_CLICKED(IDC_STAIR_TYPE_SELECT, OnStairTypeSelect)
	ON_BN_CLICKED(IDC_START_SETTING, OnStartSetting)
	ON_BN_CLICKED(IDC_STAIR_LAYER, OnStairLayer)
	ON_BN_CLICKED(IDC_STAIR_UNDO, OnStairUndo)
	ON_BN_CLICKED(IDC_STAIR_HELP, OnStairHelp)
	ON_BN_CLICKED(IDC_STAIR_DN, OnStairDn)
	ON_BN_CLICKED(IDC_STAIR_UP, OnStairUp)
	ON_EN_CHANGE(IDC_STAIR_LANDING_WIDTH, OnChangeStairLandingWidth)
	ON_EN_CHANGE(IDC_STAIR_GAP_WIDTH, OnChangeStairGapWidth)
	ON_EN_CHANGE(IDC_STAIR_TREAD_NUMBER, OnChangeStairTreadNumber)
	ON_EN_CHANGE(IDC_STAIR_TREAD_WIDTH, OnChangeStairTreadWidth)
	//ON_BN_CLICKED(IDC_STAIR_START, OnStairStart)
	//}}AFX_MSG_MAP
	//ON_MESSAGE(WM_ACAD_KEEPFOCUS, onAcadKeepFocus)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStairPlanDlg message handlers

//
//	CWindowPlanDlg::onAcadKeepFocus()
//
//	This function gets called repeatedly whenever the mouse is moved over
//	the AutoCAD window.
//
//afx_msg LONG CStairPlanDlg::onAcadKeepFocus(UINT, LONG)
//{
//	return TRUE;
//}

void CStairPlanDlg::OnOK() 
{
	// TODO: Add extra validation here
	
	CDialog::OnOK();
}

void CStairPlanDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}

/*void CStairPlanDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default
	
	CDialog::OnClose();
}*/

/*void CStairPlanDlg::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
	CDialog::OnSysCommand(nID, lParam);
	if (nID == SC_CLOSE)
		OnClose();
}*/

BOOL CStairPlanDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	CRect rect, rect1;
	acedGetAcadDwgView()->GetWindowRect(rect);
	GetWindowRect(rect1);
	MoveWindow(rect.left, rect.top, rect1.Width(), rect1.Height());

	//m_StairType.SubclassDlgItem(IDC_STAIR_TYPE_SELECT, this);	

	if (!InitStairType())
		return FALSE;

	if (!InitDirection())
		return FALSE;

	if (!InitLandingWidth()) 
		return FALSE;

	if (!InitGapSize())
		return FALSE;

	if (!InitTreadWidth())
		return FALSE;

	if (!InitTreadNumber())
		return FALSE;

	SetEnableWindow();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CStairPlanDlg::InitStairType()
{
	/*CButton* pButton = (CButton*)GetDlgItem(IDC_STAIR_TYPE_SELECT);
	if (!pButton) 
		return FALSE;
	CRect rect;
	pButton->GetClientRect(rect);

	int width = rect.Width() - 10;
	int height = rect.Height() - 10;*/

	int nDetailBitmap[] = { 
		IDB_STAIR_DETAIL1, IDB_STAIR_DETAIL2, IDB_STAIR_DETAIL3, 
		IDB_STAIR_DETAIL4, IDB_STAIR_DETAIL5, IDB_STAIR_DETAIL6
	}; 
	int nSimpleBitmap[] = { 
		IDB_STAIR_SIMPLE1, IDB_STAIR_SIMPLE2, IDB_STAIR_SIMPLE3, 
		IDB_STAIR_SIMPLE4, IDB_STAIR_SIMPLE5, IDB_STAIR_SIMPLE6
	}; 
	int nElevBitmap[] = {
		IDB_STAIR_ELEV1, IDB_STAIR_ELEV2, IDB_STAIR_ELEV3, IDB_STAIR_ELEV4 
	};
	int nSectBitmap[] = {
		IDB_STAIR_SECT1, IDB_STAIR_SECT2, IDB_STAIR_SECT3, IDB_STAIR_SECT4 
	};
		
	switch(m_pStairCFG->getStairCategory()) {
	case CStairCFG::Detail:
		//m_StairType.SetBitmap(nDetailBitmap[m_pStairCFG->getStairType()-1], width, height);
		m_StairType.LoadBitmap(nDetailBitmap[m_pStairCFG->getStairType()-1], false);
		break;
	case CStairCFG::Simple:		
		//m_StairType.SetBitmap(nSimpleBitmap[m_pStairCFG->getStairType()-1], width, height);
		m_StairType.LoadBitmap(nSimpleBitmap[m_pStairCFG->getStairType()-1], false);
		break;
	case CStairCFG::Elevation:		
		//m_StairType.SetBitmap(nElevBitmap[m_pStairCFG->getStairType()-1], width, height);
		m_StairType.LoadBitmap(nElevBitmap[m_pStairCFG->getStairType()-1], false);
		break;
	case CStairCFG::Section:		
		//m_StairType.SetBitmap(nSectBitmap[m_pStairCFG->getStairType()-1], width, height);
		m_StairType.LoadBitmap(nSectBitmap[m_pStairCFG->getStairType()-1], false);
		break;
	}

	// st_Flag / st_Flag1
	st_Flag = m_pStairCFG->getStairCategory();
	st_Flag1 = m_pStairCFG->getStairCategory();

	return TRUE;
}

BOOL CStairPlanDlg::InitDirection()
{
	CButton* pDn = (CButton*)GetDlgItem(IDC_STAIR_DN);
	if (!pDn)
		return FALSE;

	CButton* pUp = (CButton*)GetDlgItem(IDC_STAIR_UP);
	if (!pUp)
		return FALSE;

	switch(m_pStairCFG->getDirection()) {
	case CStairCFG::StairDn:
		pDn->SetCheck(1);
		pUp->SetCheck(0);
		break;
	case CStairCFG::StairUp:
		pDn->SetCheck(0);
		pUp->SetCheck(1);
		break;
	}	

	return TRUE;
}

BOOL CStairPlanDlg::InitLandingWidth()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_STAIR_LANDING_WIDTH);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), m_pStairCFG->getLandingWidth());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CStairPlanDlg::InitGapSize()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_STAIR_GAP_WIDTH);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	switch(m_pStairCFG->getStairCategory()) {
	case CStairCFG::Detail:
	case CStairCFG::Simple:
		szTemp.Format(_T("%d"), m_pStairCFG->getGapWidth());  
		break;		
	case CStairCFG::Elevation:
	case CStairCFG::Section:
		szTemp.Format(_T("%d"), m_pStairCFG->getTreadGap());  
		break;
	}
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CStairPlanDlg::InitTreadWidth()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_STAIR_TREAD_WIDTH);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), m_pStairCFG->getTreadWidth());  
	pEdit->SetWindowText((LPCTSTR)szTemp); 

	return TRUE;
}

BOOL CStairPlanDlg::InitTreadNumber()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_STAIR_TREAD_NUMBER);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), m_pStairCFG->getTreadNumber());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

void CStairPlanDlg::SetEnableWindow()
{
	CEdit* pLandingWidth = (CEdit*)GetDlgItem(IDC_STAIR_LANDING_WIDTH);
	if (!pLandingWidth)
		return;

	CEdit* pGapWidth = (CEdit*)GetDlgItem(IDC_STAIR_GAP_WIDTH);
	if (!pGapWidth)
		return;

	switch(m_pStairCFG->getStairCategory()) {
	case CStairCFG::Detail:
	case CStairCFG::Simple:
		pLandingWidth->EnableWindow();
		pGapWidth->EnableWindow();
		break;
	case CStairCFG::Elevation:
	case CStairCFG::Section:
		pLandingWidth->EnableWindow(FALSE);
		pGapWidth->EnableWindow(FALSE);
		break;
	}
}

void CStairPlanDlg::SetNonSlip()
{
	switch(m_pStairCFG->getStairCategory()) {
	case CStairCFG::Detail:
		m_pStairCFG->setNonSlip(TRUE);
		break;
	case CStairCFG::Simple:
	case CStairCFG::Elevation:
	case CStairCFG::Section:
		m_pStairCFG->setNonSlip(FALSE);
		break;
	}
}

void CStairPlanDlg::OnStairTypeSelect() 
{
	// TODO: Add your control notification handler code here
	CAcModuleResourceOverride thisResource;
	//CStairTypeDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	CStairTypeDlg dlg;
	if (dlg.DoModal() == IDOK) {
		InitStairType();
		InitDirection();
		InitGapSize();
		SetEnableWindow();
		SetNonSlip();
	}
}

void CStairPlanDlg::OnStartSetting() 
{
	// TODO: Add your control notification handler code here
	CAcModuleResourceOverride thisResource;
	//CStairConfigDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	CStairConfigDlg dlg;
	dlg.DoModal();	
	InitStairType();
}

void CStairPlanDlg::OnStairLayer() 
{
	// TODO: Add your control notification handler code here
	CAcModuleResourceOverride thisResource;
	//CStairLayerDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	CStairLayerDlg dlg;
	dlg.DoModal();	
}

void CStairPlanDlg::OnStairUndo() 
{
	// TODO: Add your control notification handler code here
	CString cmd(_T("\x1B\x1Bu "));
	COPYDATASTRUCT cmdMsg;
	cmdMsg.dwData = (DWORD)1;
	cmdMsg.cbData = (DWORD)_tcslen(cmd) + 1;
	cmdMsg.lpData = cmd.GetBuffer(cmd.GetLength()+1) ;
	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_COPYDATA, NULL, (LPARAM)&cmdMsg);
}

void CStairPlanDlg::OnStairHelp() 
{
	// TODO: Add your control notification handler code here
	AfxMessageBox(_T("Help"));  
}

void CStairPlanDlg::OnStairDn() 
{
	// TODO: Add your control notification handler code here
	m_pStairCFG->setDirection(CStairCFG::StairDn);
}

void CStairPlanDlg::OnStairUp() 
{
	// TODO: Add your control notification handler code here
	m_pStairCFG->setDirection(CStairCFG::StairUp);
}

void CStairPlanDlg::OnChangeStairLandingWidth() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_STAIR_LANDING_WIDTH);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nLandingWidth = (int)_ttoi((LPCTSTR)szTemp);  
	m_pStairCFG->setLandingWidth(nLandingWidth);
}

void CStairPlanDlg::OnChangeStairGapWidth() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_STAIR_GAP_WIDTH);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nGapWidth = (int)_ttoi((LPCTSTR)szTemp);
	
	switch(m_pStairCFG->getStairCategory()) {
	case CStairCFG::Detail:
	case CStairCFG::Simple:
		m_pStairCFG->setGapWidth(nGapWidth);
		break;		
	case CStairCFG::Elevation:
	case CStairCFG::Section:
		m_pStairCFG->setTreadGap(nGapWidth);
		break;
	}
}

void CStairPlanDlg::OnChangeStairTreadNumber() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_STAIR_TREAD_NUMBER);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nTreadNumber = (int)_ttoi((LPCTSTR)szTemp);
	m_pStairCFG->setTreadNumber(nTreadNumber);
}

void CStairPlanDlg::OnChangeStairTreadWidth() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_STAIR_TREAD_WIDTH);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nTreadWidth = (int)_ttoi((LPCTSTR)szTemp);
	m_pStairCFG->setTreadWidth(nTreadWidth);
}

/*void CStairPlanDlg::OnStairStart() 
{
	// TODO: Add your control notification handler code here
	CDialog::OnOK();
}*/
