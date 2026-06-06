// WindowPlanDlg.cpp : implementation file
//

#include "stdafx.h"
//-- by iknow... 2004.12.13 --//	refactoring...
//#include "rxLib.h"
//#include <AcExtensionModule.h>
//#include "adsdlg.h"
//#include "CVar.h"
//#include "common.h"

#include "WindowCFG.h"
#include "WindowPlanDlg.h"
#include "WindowTypeDlg.h"
#include "WindowConfigDlg.h"
#include "WindowLayerDlg.h"
#include "windows.h"
#include <afxcoll.h>
#include "cadFunc.h"

//#include "CpOsMode.h"



#define POINT_INIT(pt) (pt[X]=pt[Y]=pt[Z]=0.0) // added by lado

/////////////////////////////////////////////////////////////////////////
// CADPower 8.0 Plus
/////////////////////////////////////////////////////////////////////////


extern ads_point wid_bpt, wid_hpt, wid_dpt;
extern int wid_Sill, wid_None;
extern int WID_WOT_Flag;	// WID : 1, WOT : 0, LM : 2

static TCHAR wid_Layer[20]; 
extern TCHAR fin_Layer[20]; 


struct WindowInfo
{
	ads_point StartPt;		// window가 그려지는 첫점.
	ads_point TangentPt;	// StartPt에서 벽두께만큼 떨어진 수직점.
	ads_real WindowAng;		// window angle
	ads_real AngleOfTwoPt;	// TangentPt에서 StartPt의 angle
	ads_real WallAng;		// wall angle of window displasement 
	ads_real Width;			// window size
	ads_real APickDist;		// 벽 끝점에서 StartPt까지의 거리
};
extern struct WindowInfo CurWI;

extern int wid_CaseNum;
extern ads_real wid_SlideSize, wid_SlideSize1, wid_SlideSize2;

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

static HWND hWndACAD = NULL;
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

CWindowCFG* m_pWindowCFG = NULL;

CStringArray WindowSizeList;
CStringArray WoodFrameWidthList;
CStringArray SteelFrameWidthList;
CStringArray WindowMarginList;


BOOL InitWindowCFG();

//////////////////////////////////////////////////////////////////////////////////
void WindowPlanProc(void)
{
	// 변수 초기화	
	POINT_INIT(wid_dpt);
	POINT_INIT(wid_bpt);
	POINT_INIT(wid_hpt);

	WID_WOT_Flag = 1;	// WID : 1, WOT : 0, LM : 2
	CString LAYER;
	// Layer set
	if(_tcsicmp(wid_Layer,_T("\0")) == 0){
		/*
		//strcpy(wid_Layer, setlayer("C07"));  
		setlayer(_T("C07"), wid_Layer); // modified by lado  
		*/
		//-- ryu modify start...2007/10/30
		Check_Layer(_T("C07"), wid_Layer);	LAYER= wid_Layer;
		setLayer(LAYER);
		//-- ryu modify start...2007/10/30
	}

	if(_tcsicmp(fin_Layer,_T("\0")) == 0){   
		/*
		//strcpy(fin_Layer, setlayer("C12"));
		setlayer(_T("C12"), fin_Layer); // modified by lado   
		*/
		//-- ryu modify start...2007/10/30
		Check_Layer(_T("C12"), fin_Layer);	LAYER= fin_Layer;
		setLayer(LAYER);
		//-- ryu modify start...2007/10/30
	}

	if (m_pWindowCFG == NULL) {
		if (!InitWindowCFG())
			return;
	}

	/////////////////////////////////////////////////////////////////////////
	// Modal dialog
	CAcModuleResourceOverride thisResource;
	CWindowPlanDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if (dlg.DoModal() == IDCANCEL)
		return;

	CString clayer;
	int ortho, color;
	double pwid;
	VarGetString(_T("CLAYER"), clayer); 
	VarGetShort(_T("ORTHOMODE"), ortho); 
	VarGetShort(_T("CECOLOR"), color); 
	VarGetReal(_T("PLINEWID"), pwid); 
	VarSetReal(_T("PLINEWID"), 0); 
	VarSetShort(_T("CMDECHO"), 0); 
	CpOsMode::GetPtr()->initialize();	//-- by iknow... 2003.12.03 --//

	WidMainDraw();

	VarSetString(_T("CLAYER"), clayer); 
	VarSetShort(_T("ORTHOMODE"), ortho); 
	VarSetShort(_T("CECOLOR"), color); 
	VarSetReal(_T("PLINEWID"), pwid); 
	VarSetShort(_T("CMDECHO"), 1); 
	CpOsMode::GetPtr()->restore();		//-- by iknow... 2003.12.03 --//
	
	/////////////////////////////////////////////////////////////////////////
	// Modeless dialog
	//if (!m_pWindowPlanDlg && !startWindowrPlanDlg())
	//	ads_printf("\n>> 창문 그리기 명령을 실행할 수 없습니다.");
}

BOOL InitWindowCFG()
{
	if ((m_pWindowCFG = new CWindowCFG()) == NULL) {
		AfxMessageBox(_T("메모리가 부족합니다.")); 
		return FALSE;
	}

	WindowSizeList.RemoveAll();
	WoodFrameWidthList.RemoveAll();
	SteelFrameWidthList.RemoveAll();
	WindowMarginList.RemoveAll();

//-- by iknow... 2003.12.04 --//
//	초기 실행시마다 기본값을 사용되도록하던것을. 저장값을 불러 오도록 수정.
	m_pWindowCFG->loadWindowCFG();
	CString szTemp;

	szTemp.Format(_T("%d"), m_pWindowCFG->getOpenSize()); 
	WindowSizeList.Add(szTemp);

	szTemp.Format(_T("%d"), m_pWindowCFG->getMargin()); 
	WindowMarginList.Add(szTemp);

	szTemp.Format(_T("%d"), m_pWindowCFG->getWoodSize()); 
	WoodFrameWidthList.Add(szTemp);

	szTemp.Format(_T("%d"), m_pWindowCFG->getSteelSize()); 
	SteelFrameWidthList.Add(szTemp);

	// 창문 크기
	CurWI.Width = (ads_real)m_pWindowCFG->getOpenSize();

	// 벽 끝선에서 떨어진 거리
	CurWI.APickDist = (ads_real)m_pWindowCFG->getWallDist();
	return TRUE;

//	/////////////////////////////////////////////////////////////////////////
//	// 초기 설정을 한다.
//	/////////////////////////////////////////////////////////////////////////		
//	CString szTemp;
//
//	// Detail/Simple (Detail:1 Simple:2)
//	m_pWindowCFG->setDetailSimple(CWindowCFG::Detail);
//
//	// 창문 유형
//	m_pWindowCFG->setWindowType(CWindowCFG::WindowType1);
//
//	// Side 유형 (유형 7의 경우만)
//	m_pWindowCFG->setSideType(CWindowCFG::LeftSide);
//
//	// 마구리 정리
//	m_pWindowCFG->setTrimType(CWindowCFG::TrimType1);
//
//	// Finish Width
//	m_pWindowCFG->setFinishWidth(25);
//
//	// Finish Full Size
//	m_pWindowCFG->setFinishCheck(TRUE);
//
//	// Opening Size
//	m_pWindowCFG->setOpenSize(1200);
//	szTemp.Format("%d", m_pWindowCFG->getOpenSize());
//	WindowSizeList.Add(szTemp);
//
//	// Slide Size
//	m_pWindowCFG->setSlideSize(600);
//
//	// Slide Size 1
//	m_pWindowCFG->setSlideSize1(300);
//
//	// Slide Size 2
//	m_pWindowCFG->setSlideSize2(300);
//
//	// Auto Pick / Base Point
//	m_pWindowCFG->setMethod(CWindowCFG::AutoPick);
//
//	// 벽끝에서의 거리
//	m_pWindowCFG->setWallDist(500);
//
//	// Gap Size
//	m_pWindowCFG->setGapSize(0);
//
//	// Margin Select (벽체중심/위치지정)
//	m_pWindowCFG->setMarginSelect(CWindowCFG::Center);
//
//	// Margin
//	m_pWindowCFG->setMargin(0);
//	szTemp.Format("%d", m_pWindowCFG->getMargin());
//	WindowMarginList.Add(szTemp);
//
//	// Wood Size
//	m_pWindowCFG->setWoodSize(100);
//	szTemp.Format("%d", m_pWindowCFG->getWoodSize());
//	WoodFrameWidthList.Add(szTemp);
//
//	// Steel Size
//	m_pWindowCFG->setSteelSize(80);
//	szTemp.Format("%d", m_pWindowCFG->getSteelSize());
//	SteelFrameWidthList.Add(szTemp);
//
//	// Wood Frame Full Size
//	m_pWindowCFG->setWoodCheck(FALSE);
//
//	// Steel Frame Full Size
//	m_pWindowCFG->setSteelCheck(FALSE);
//
//	// Sill Type
//	m_pWindowCFG->setSillType(CWindowCFG::Sill);
//	
//	// 창문 레이어
//	//m_pWindowCFG->setWindowLayer(_T("WID"));
//	//szTemp.Format("%s", setlayer("C07"));  
//	setlayer("C07", szTemp.GetBuffer(100)); // modified by lado  
//	m_pWindowCFG->setWindowLayer(szTemp);
//	// 창문 색상
//	m_pWindowCFG->setWindowColor(rxDefs::kByLayer);
//	// 문틀 색상
//	m_pWindowCFG->setFrameColor(rxDefs::kByLayer);
//	// 문턱 색상
//	m_pWindowCFG->setSillColor(rxDefs::kByLayer);
//
//	m_pWindowCFG->setCheckPoint(FALSE);
//
//	// 창문 크기
//	CurWI.Width = (ads_real)m_pWindowCFG->getOpenSize();
//
//	// 벽 끝선에서 떨어진 거리
//	CurWI.APickDist = (ads_real)m_pWindowCFG->getWallDist();
//
//	return TRUE;
}


/////////////////////////////////////////////////////////////////////////////
// CWindowPlanDlg dialog

CWindowPlanDlg::CWindowPlanDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWindowPlanDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWindowPlanDlg)
	m_CheckPoint = FALSE;
	m_SteelFrameChk = FALSE;
	m_WoodFrameChk = FALSE;
	m_slide1 = 0;
	m_slide2 = 0;
	//}}AFX_DATA_INIT
}


void CWindowPlanDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWindowPlanDlg)
	DDX_Control(pDX, IDC_WINDOW_WFRAME_CHECK, m_WFChkBtn);
	DDX_Control(pDX, IDC_WINDOW_SFRAME_CHECK, m_SFChkBtn);
	DDX_Control(pDX, IDC_WINDOW_SFRAME_WIDTH, m_SteelFrame);
	DDX_Control(pDX, IDC_WINDOW_WFRAME_WIDTH, m_WoodFrame);
	DDX_Control(pDX, IDC_WINDOW_MARGIN, m_WindowMargin);
	DDX_Control(pDX, IDC_WINDOW_SIZE, m_WindowSize);
	DDX_Control(pDX, IDC_WINDOW_TYPE_SELECT, m_WindowType);
	DDX_Check(pDX, IDC_CHECK_POINT, m_CheckPoint);
	DDX_Check(pDX, IDC_WINDOW_SFRAME_CHECK, m_SteelFrameChk);
	DDX_Check(pDX, IDC_WINDOW_WFRAME_CHECK, m_WoodFrameChk);
	DDX_Text(pDX, IDC_WINDOW_SLIDE1, m_slide1);
	DDX_Text(pDX, IDC_WINDOW_SLIDE2, m_slide2);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CWindowPlanDlg, CDialog)
	//{{AFX_MSG_MAP(CWindowPlanDlg)
	ON_BN_CLICKED(IDC_WINDOW_TYPE_SELECT, OnWindowTypeSelect)
	ON_BN_CLICKED(IDC_WINDOW_SETTING, OnWindowSetting)
	ON_BN_CLICKED(IDC_WINDOW_LAYER, OnWindowLayer)
	ON_CBN_SELCHANGE(IDC_WINDOW_SIZE, OnSelchangeWindowSize)
	ON_CBN_SELCHANGE(IDC_WINDOW_SILL_SELECT, OnSelchangeWindowSillSelect)
	ON_CBN_SELCHANGE(IDC_WINDOW_MARGIN_SELECT, OnSelchangeWindowMarginSelect)
	ON_CBN_SELCHANGE(IDC_WINDOW_METHOD, OnSelchangeWindowMethod)
	ON_BN_CLICKED(IDC_WINDOW_WFRAME_CHECK, OnWindowWframeCheck)
	ON_CBN_SELCHANGE(IDC_WINDOW_WFRAME_WIDTH, OnSelchangeWindowWframeWidth)
	ON_BN_CLICKED(IDC_WINDOW_SFRAME_CHECK, OnWindowSframeCheck)
	ON_CBN_SELCHANGE(IDC_WINDOW_SFRAME_WIDTH, OnSelchangeWindowSframeWidth)
	ON_CBN_SELCHANGE(IDC_WINDOW_MARGIN, OnSelchangeWindowMargin)
	ON_EN_CHANGE(IDC_WINDOW_WALLDIST, OnChangeWindowWalldist)
	ON_EN_CHANGE(IDC_WINDOW_SLIDE1, OnChangeWindowSlide1)
	ON_EN_CHANGE(IDC_WINDOW_SLIDE2, OnChangeWindowSlide2)
	ON_CBN_SELCHANGE(IDC_WINDOW_SIDETYPE, OnSelchangeWindowSidetype)
	ON_CBN_KILLFOCUS(IDC_WINDOW_MARGIN, OnKillfocusWindowMargin)
	ON_CBN_KILLFOCUS(IDC_WINDOW_SIZE, OnKillfocusWindowSize)
	ON_CBN_KILLFOCUS(IDC_WINDOW_WFRAME_WIDTH, OnKillfocusWindowWframeWidth)
	ON_CBN_KILLFOCUS(IDC_WINDOW_SFRAME_WIDTH, OnKillfocusWindowSframeWidth)
	ON_BN_CLICKED(IDC_CHECK_POINT, OnCheckPoint)
	ON_BN_CLICKED(IDC_WINDOW_KIND, OnWindowKind)

	ON_CBN_SELCHANGE(IDC_WINDOW_DATUM_POINT, OnSelchangeDoorDatumPoint)
	
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWindowPlanDlg message handlers
//
void CWindowPlanDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);
	
	CString szTemp;

	CWnd *pWnd = GetFocus();
	if (pWnd == GetDlgItem(IDC_WINDOW_SIZE)) {
		m_WindowSize.GetWindowText(szTemp);
		if (m_WindowSize.FindStringExact(-1, szTemp) == CB_ERR) {
			m_WindowSize.AddString(szTemp);
			WindowSizeList.Add(szTemp);
			
			int nWindowSize = _ttoi((LPCTSTR)szTemp);
			m_pWindowCFG->setOpenSize(nWindowSize);
		}
		return;
	}
	else if (pWnd == GetDlgItem(IDC_WINDOW_WFRAME_WIDTH)) {
		m_WoodFrame.GetWindowText(szTemp);
		if (m_WoodFrame.FindStringExact(-1, szTemp) == CB_ERR) {
			m_WoodFrame.AddString(szTemp);
			WoodFrameWidthList.Add(szTemp);
				
			int nWoodSize = _ttoi((LPCTSTR)szTemp); 
			m_pWindowCFG->setWoodSize(nWoodSize);
		}
		return;
	}
	else if (pWnd == GetDlgItem(IDC_WINDOW_SFRAME_WIDTH)) {
		m_SteelFrame.GetWindowText(szTemp);
		if (m_SteelFrame.FindStringExact(-1, szTemp) == CB_ERR) {
			m_SteelFrame.AddString(szTemp);
			SteelFrameWidthList.Add(szTemp);
				
			int nSteelSize = _ttoi((LPCTSTR)szTemp); 
			m_pWindowCFG->setSteelSize(nSteelSize);
		}
		return;
	}
	else if (pWnd == GetDlgItem(IDC_WINDOW_MARGIN)) {
		m_WindowMargin.GetWindowText(szTemp);
		if (CheckString(szTemp)) {
			if (m_WindowMargin.FindStringExact(-1, szTemp) == CB_ERR) {
				m_WindowMargin.AddString(szTemp);
				WindowMarginList.Add(szTemp);
				
				int nWindowMargin = _ttoi((LPCTSTR)szTemp); 
				m_pWindowCFG->setMargin(nWindowMargin);
			}
		}
		return;
	}
	
	m_pWindowCFG->setSteelCheck(!m_SteelFrameChk);
	m_pWindowCFG->setWoodCheck(!m_WoodFrameChk);
	m_pWindowCFG->setCheckPoint(m_CheckPoint);
	m_pWindowCFG->setSlideSize1(m_slide1);
	m_pWindowCFG->setSlideSize2(m_slide2);

	//--> ryu code... windowtype7이 아닌데 side가 RightSide이면 작도시 문제 발생
	if(m_pWindowCFG->getWindowType() != CWindowCFG::WindowType7)
		m_pWindowCFG->setSideType(CWindowCFG::LeftSide);

	//-- by iknow... 2003.12.04 --//	OnOK시 환경값 저장.
	m_pWindowCFG->saveWindowCFG();

	CDialog::OnOK();
}

void CWindowPlanDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}

/*void CWindowPlanDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default
	CDialog::OnClose();

	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
}*/

/*void CWindowPlanDlg::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
	CDialog::OnSysCommand(nID, lParam);
	if (nID == SC_CLOSE)
		OnClose();
}*/

BOOL CWindowPlanDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();	
	// TODO: Add extra initialization here

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	CRect rect, rect1;
	acedGetAcadDwgView()->GetWindowRect(rect);
	GetWindowRect(rect1);
	MoveWindow(rect.left, rect.top, rect1.Width(), rect1.Height());

	m_CheckPoint = m_pWindowCFG->getCheckPoint();

	m_bmpWinKind.Attach(IDC_WINDOW_KIND, this);
	m_bmpWinKind.SetToolTip(_T("Detail/Simple 변환")); 

	if (!InitWindowType())
		return FALSE;

	if (!InitWindowSize())
		return FALSE;

	if (!InitWindowSill())
		return FALSE;

	if (!InitWindowSide())
		return FALSE;

	if (!InitWindowMargin())
		return FALSE;

	if (!InitDrawMethod())
		return FALSE;

	if (!InitWindowFrame())
		return FALSE;

	if (!InitWallDist())
		return FALSE;

	if(!InitDatumPointType())
		return FALSE;

	m_slide1 = m_pWindowCFG->getSlideSize1();
	m_slide2 = m_pWindowCFG->getSlideSize2();
	UpdateData(false);

	SetEnableWindow(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CWindowPlanDlg::InitWindowType()
{
	int nDetailBitmap[] = { 
		IDB_WINDOW_DETAIL1, IDB_WINDOW_DETAIL2, IDB_WINDOW_DETAIL3,
		IDB_WINDOW_DETAIL4, IDB_WINDOW_DETAIL5, IDB_WINDOW_DETAIL6,
		IDB_WINDOW_DETAIL7, IDB_WINDOW_DETAIL8, IDB_WINDOW_DETAIL9,
		IDB_WINDOW_DETAIL10 
	}; 
	int nSimpleBitmap[] = { 
		IDB_WINDOW_SIMPLE1, IDB_WINDOW_SIMPLE2, IDB_WINDOW_SIMPLE3,
		IDB_WINDOW_SIMPLE4, IDB_WINDOW_SIMPLE5, IDB_WINDOW_SIMPLE6,
		IDB_WINDOW_SIMPLE7, IDB_WINDOW_SIMPLE8, IDB_WINDOW_SIMPLE9,
		IDB_WINDOW_SIMPLE10 
	}; 
		
	switch (m_pWindowCFG->getDetailSimple()) {
	case CWindowCFG::Detail :
		m_WindowType.LoadBitmap(nDetailBitmap[m_pWindowCFG->getWindowType()-1], false);
		m_bmpWinKind.LoadBitmap(IDB_KIND_DETAIL, false);
		break;
	case CWindowCFG::Simple :
		m_WindowType.LoadBitmap(nSimpleBitmap[m_pWindowCFG->getWindowType()-1], false);
		m_bmpWinKind.LoadBitmap(IDB_KIND_SIMPLE, false);
		break;
	}

	return TRUE;
}

BOOL CWindowPlanDlg::InitWindowSize()
{
	int count = WindowSizeList.GetSize();
	int nPos;
	for(int i=0; i<count; i++) {
		nPos = m_WindowSize.FindStringExact(-1, WindowSizeList.GetAt(i));
		if (nPos == CB_ERR) m_WindowSize.AddString(WindowSizeList.GetAt(i));
	}

	CString szTemp;
	szTemp.Format(_T("%d"), m_pWindowCFG->getOpenSize()); 
	nPos = m_WindowSize.FindStringExact(-1, szTemp);
	if (nPos == CB_ERR)
		nPos = m_WindowSize.AddString(szTemp);
	m_WindowSize.SetCurSel(nPos);

	return TRUE;
}

BOOL CWindowPlanDlg::InitWindowSill()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WINDOW_SILL_SELECT);
	if (!pCombo)
		return FALSE;
	pCombo->SetCurSel(m_pWindowCFG->getSillType()-1);

	return TRUE;
}

BOOL CWindowPlanDlg::InitWindowSide()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WINDOW_SIDETYPE);
	if (!pCombo)
		return FALSE;
	pCombo->SetCurSel(m_pWindowCFG->getSideType());

	return TRUE;
}

BOOL CWindowPlanDlg::InitWindowMargin()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WINDOW_MARGIN_SELECT);
	if (!pCombo)
		return FALSE;
	pCombo->SetCurSel(m_pWindowCFG->getMarginSelect());

	m_WindowMargin.EnableWindow(m_pWindowCFG->getMarginSelect());

	int count = WindowMarginList.GetSize();	
	int nPos;
	for(int i=0; i<count; i++) {
		nPos = m_WindowMargin.FindStringExact(-1, WindowMarginList.GetAt(i));
		if (nPos == CB_ERR) m_WindowMargin.AddString(WindowMarginList.GetAt(i));
	}

	CString szTemp;
	szTemp.Format(_T("%d"), m_pWindowCFG->getMargin()); 
	nPos = m_WindowMargin.FindStringExact(-1, szTemp);
	if (nPos == CB_ERR)
		nPos = m_WindowMargin.AddString(szTemp);

	m_WindowMargin.SetCurSel(nPos);

	return TRUE;
}

BOOL CWindowPlanDlg::InitDrawMethod()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WINDOW_METHOD);
	if (!pCombo)
		return FALSE;
	int nPos = m_pWindowCFG->getMethod()-1;
	pCombo->SetCurSel(nPos);

	BOOL VIEW;
	if (nPos == 1) //두점 지정
		VIEW = FALSE;
	else VIEW = TRUE;
	GetDlgItem(IDC_CHECK_POINT)->EnableWindow(VIEW);
	GetDlgItem(IDC_WINDOW_WALLDIST)->EnableWindow(VIEW & m_CheckPoint);

	if (nPos != 0) 
		VIEW = FALSE;
	else VIEW = TRUE;
	GetDlgItem(IDC_WINDOW_DATUM_POINT)->EnableWindow(VIEW);

	return TRUE;
}

BOOL CWindowPlanDlg::InitWindowFrame()
{
	m_SteelFrameChk = !m_pWindowCFG->getSteelCheck();
	m_SteelFrame.EnableWindow(m_SteelFrameChk);
	m_WoodFrameChk = !m_pWindowCFG->getWoodCheck();
	m_WoodFrame.EnableWindow(m_WoodFrameChk);
	// Wood Frame
	int count = WoodFrameWidthList.GetSize();	
	int nPos;
	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i=0; i<count; i++) 
	{
		nPos = m_WoodFrame.FindStringExact(-1, WoodFrameWidthList.GetAt(i));
		if (nPos == CB_ERR) m_WoodFrame.AddString(WoodFrameWidthList.GetAt(i));
	}

	CString szTemp;
	szTemp.Format(_T("%d"), m_pWindowCFG->getWoodSize()); 
	nPos = m_WoodFrame.FindStringExact(-1, szTemp);
	
	if (nPos == CB_ERR) 
		nPos = m_WoodFrame.AddString(szTemp);
	
	m_WoodFrame.SetCurSel(nPos);
	
	// Steel Frame
	count = SteelFrameWidthList.GetSize();	
	for(i=0; i<count; i++) {
		nPos = m_SteelFrame.FindStringExact(-1, SteelFrameWidthList.GetAt(i));	
		if (nPos == CB_ERR) m_SteelFrame.AddString(SteelFrameWidthList.GetAt(i));
	}

	szTemp.Format(_T("%d"), m_pWindowCFG->getSteelSize()); 
	nPos = m_SteelFrame.FindStringExact(-1, szTemp);
	if (nPos == CB_ERR) 
		nPos = m_SteelFrame.AddString(szTemp);
	
	m_SteelFrame.SetCurSel(nPos);

	return TRUE;
}

BOOL CWindowPlanDlg::InitWallDist()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_WINDOW_WALLDIST);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), m_pWindowCFG->getWallDist()); 
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CWindowPlanDlg::InitDatumPointType()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WINDOW_DATUM_POINT);
	if (!pCombo)
		return FALSE;
	pCombo->SetCurSel(m_pWindowCFG->getDatumPointType());

	return TRUE;
}

BOOL CWindowPlanDlg::CheckString(CString& szTemp)
{
	CString s = szTemp;
	int length = szTemp.GetLength();

	if (!length)		
		return FALSE;
	
	int positive = szTemp.Find(_T('+')); 
	int negative = szTemp.Find(_T('-')); 
	
	if ((length == 1) && (positive > -1 || negative > -1))
		return FALSE;

	if (negative > 0)
		return FALSE;

	switch(positive) {
	case -1:
		if (negative)
			szTemp =  s; // x64...
		return TRUE;
	case 1:
		return FALSE;
	default:
		return TRUE;
	}
}

void CWindowPlanDlg::SetEnableWindow(BOOL _C)
{
	UpdateData(true);
	CEdit* pSlide1 = (CEdit*)GetDlgItem(IDC_WINDOW_SLIDE1);
	if (!pSlide1)
		return;

	CEdit* pSlide2 = (CEdit*)GetDlgItem(IDC_WINDOW_SLIDE2);
	if (!pSlide2)
		return;

	CComboBox* pSide = (CComboBox*)GetDlgItem(IDC_WINDOW_SIDETYPE);
	if (!pSide)
		return;

	switch(m_pWindowCFG->getWindowType()) {
	case CWindowCFG::WindowType1:
	case CWindowCFG::WindowType2:
	case CWindowCFG::WindowType3:
	case CWindowCFG::WindowType4:
	case CWindowCFG::WindowType5:
	case CWindowCFG::WindowType6:
	case CWindowCFG::WindowType9:
		pSide->EnableWindow(FALSE);
		pSlide1->EnableWindow(FALSE);
		pSlide2->EnableWindow(FALSE);
		break;
	case CWindowCFG::WindowType7:
		pSide->EnableWindow();
		pSlide1->EnableWindow();
		pSlide2->EnableWindow(FALSE);
		break;
	case CWindowCFG::WindowType8:
		pSide->EnableWindow(FALSE);
		pSlide1->EnableWindow();
		pSlide2->EnableWindow();
		break;
	case CWindowCFG::WindowType10:		
		pSide->EnableWindow(FALSE);
		pSlide1->EnableWindow();
		pSlide2->EnableWindow(FALSE);
		break;
	}

	switch(m_pWindowCFG->getWindowType()) {
	// Steel Frame Window
	case CWindowCFG::WindowType1:	
	case CWindowCFG::WindowType4:	
	case CWindowCFG::WindowType7:
	case CWindowCFG::WindowType8:
	case CWindowCFG::WindowType9:
	case CWindowCFG::WindowType10:
		m_WFChkBtn.EnableWindow(FALSE);
		m_SFChkBtn.EnableWindow(TRUE);
		if (_C) {
			m_pWindowCFG->setWoodCheck(FALSE);
			m_WoodFrameChk = TRUE;
			m_pWindowCFG->setSteelCheck(FALSE);
			m_SteelFrameChk = TRUE;
		}
		break;
	// Wood Frame Window
	case CWindowCFG::WindowType2:
	case CWindowCFG::WindowType5:
		m_WFChkBtn.EnableWindow(TRUE);
		m_SFChkBtn.EnableWindow(FALSE);
		if (_C) {
			m_pWindowCFG->setWoodCheck(FALSE);
			m_WoodFrameChk = TRUE;
			m_pWindowCFG->setSteelCheck(FALSE);
			m_SteelFrameChk = TRUE;
		}
		break;
	// Steel/Wood Frame Window
	case CWindowCFG::WindowType3:
	case CWindowCFG::WindowType6:
		m_SFChkBtn.EnableWindow(TRUE);
		m_WFChkBtn.EnableWindow(TRUE);
		if (_C) {
			m_pWindowCFG->setWoodCheck(FALSE);
			m_WoodFrameChk = TRUE;
			m_pWindowCFG->setSteelCheck(FALSE);
			m_SteelFrameChk = TRUE;
		}
		break;
	}	
	m_WoodFrame.EnableWindow(m_WoodFrameChk);
	m_SteelFrame.EnableWindow(m_SteelFrameChk);
	UpdateData(false);
}

void CWindowPlanDlg::OnWindowTypeSelect() 
{
	UpdateData(true);
	CWindowTypeDlg dlg;
	if (dlg.DoModal() == IDOK) {
		InitWindowType();
		InitWindowFrame();
		switch(m_pWindowCFG->getWindowType()) {
		case CWindowCFG::WindowType7:
		case CWindowCFG::WindowType8:
			m_pWindowCFG->setSlideSize1(300); 
			m_pWindowCFG->setSlideSize2(300);break;
		case CWindowCFG::WindowType10:	
			m_pWindowCFG->setSlideSize1(600); break;
		}
		m_slide1 = m_pWindowCFG->getSlideSize1();
		m_slide2 = m_pWindowCFG->getSlideSize2();
		UpdateData(false);
		SetEnableWindow(TRUE);
	}
}

void CWindowPlanDlg::OnWindowSetting() 
{
	UpdateData(true);
	CWindowConfigDlg dlg;
	if (dlg.DoModal() == IDOK) {
		InitWindowSill();
		InitWindowFrame();
		SetEnableWindow(FALSE);
		UpdateData(false);
	}
}

void CWindowPlanDlg::OnWindowLayer() 
{
	CWindowLayerDlg dlg;
	dlg.DoModal();	
}

void CWindowPlanDlg::OnSelchangeWindowSize() 
{
	// TODO: Add your control notification handler code here
	int nPos = m_WindowSize.GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		m_WindowSize.GetLBText(nPos, szTemp);		
		int nWindowSize = _ttoi((LPCTSTR)szTemp); 
		m_pWindowCFG->setOpenSize(nWindowSize);
	}
}

void CWindowPlanDlg::OnSelchangeWindowSillSelect() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WINDOW_SILL_SELECT);
	if (!pCombo)
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR)
		m_pWindowCFG->setSillType(nPos+1);
}

void CWindowPlanDlg::OnSelchangeWindowMarginSelect() 
{
	UpdateData(true);
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WINDOW_MARGIN_SELECT);
	if (!pCombo) return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		m_pWindowCFG->setMarginSelect(nPos);
		//m_pWindowCFG->setMargin(0);
		//CString szTemp("0");
		//int id = m_WindowMargin.FindStringExact(-1, szTemp);
		//if (id == CB_ERR) {
		//	id = m_WindowMargin.AddString(szTemp);
		//	WindowMarginList.Add(szTemp);
		//}
		//m_WindowMargin.SetCurSel(id);
		m_WindowMargin.EnableWindow(m_pWindowCFG->getMarginSelect());
	}

	if (nPos == 1) { //위치지정
		m_pWindowCFG->setWoodCheck(TRUE);
		m_WoodFrameChk = TRUE;
		m_WFChkBtn.EnableWindow(FALSE);
		m_WoodFrame.EnableWindow(TRUE);
	}
	else {
		if (m_pWindowCFG->getWindowType() == CWindowCFG::WindowType2 ||
			m_pWindowCFG->getWindowType() == CWindowCFG::WindowType5)
		{
			m_pWindowCFG->setWoodCheck(TRUE);
			m_WoodFrameChk = TRUE;
			m_WFChkBtn.EnableWindow(TRUE);
			m_WoodFrame.EnableWindow(TRUE);
		}
	}
	UpdateData(false);
}

void CWindowPlanDlg::OnSelchangeWindowMethod() 
{
	UpdateData(true);
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WINDOW_METHOD);
	if (!pCombo)
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		m_pWindowCFG->setMethod(nPos+1);
		BOOL VIEW;
		if (nPos == 1) //두점 지정
			VIEW = FALSE;
		else VIEW = TRUE;
		GetDlgItem(IDC_CHECK_POINT)->EnableWindow(VIEW);
		GetDlgItem(IDC_WINDOW_WALLDIST)->EnableWindow(VIEW & m_CheckPoint);

		if (nPos != 0) 
			VIEW = FALSE;
		else VIEW = TRUE;
		GetDlgItem(IDC_WINDOW_DATUM_POINT)->EnableWindow(VIEW);
	}
}

void CWindowPlanDlg::OnWindowWframeCheck() 
{
	UpdateData(true);
	m_pWindowCFG->setWoodCheck(!m_WoodFrameChk);
	m_WoodFrame.EnableWindow(m_WoodFrameChk);

	if (!m_WoodFrameChk) {
		CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WINDOW_MARGIN_SELECT);
		if (!pCombo) return;
		int nPos = pCombo->GetCurSel();
		if (nPos != 0) {
			m_pWindowCFG->setMargin(0);
			pCombo->SetCurSel(0);
		}
	}

}

void CWindowPlanDlg::OnSelchangeWindowWframeWidth() 
{
	// TODO: Add your control notification handler code here
	int nPos = m_WoodFrame.GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		m_WoodFrame.GetLBText(nPos, szTemp);		
		int nWoodSize = _ttoi((LPCTSTR)szTemp); 
		m_pWindowCFG->setWoodSize(nWoodSize);
	}
}

void CWindowPlanDlg::OnWindowSframeCheck() 
{
	UpdateData(true);

	m_pWindowCFG->setSteelCheck(!m_SteelFrameChk);
	m_SteelFrame.EnableWindow(m_SteelFrameChk);
}

void CWindowPlanDlg::OnSelchangeWindowSframeWidth() 
{
	// TODO: Add your control notification handler code here
	int nPos = m_SteelFrame.GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		m_SteelFrame.GetLBText(nPos, szTemp);		
		int nSteelSize = _ttoi((LPCTSTR)szTemp); 
		m_pWindowCFG->setSteelSize(nSteelSize);
	}
}

void CWindowPlanDlg::OnSelchangeWindowMargin() 
{
	// TODO: Add your control notification handler code here
	int nPos = m_WindowMargin.GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		m_WindowMargin.GetLBText(nPos, szTemp);		
		int nMargin  = _ttoi((LPCTSTR)szTemp); 
		m_pWindowCFG->setMargin(nMargin);
	}
}

void CWindowPlanDlg::OnChangeWindowWalldist() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_WINDOW_WALLDIST);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nWallDist = (int)_ttoi((LPCTSTR)szTemp); 
	m_pWindowCFG->setWallDist(nWallDist);	
}

void CWindowPlanDlg::OnChangeWindowSlide1() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_WINDOW_SLIDE1);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nSlideSize = (int)_ttoi((LPCTSTR)szTemp); 

	switch(m_pWindowCFG->getWindowType()) {
	case CWindowCFG::WindowType7:
		m_pWindowCFG->setSlideSize(nSlideSize);
		wid_SlideSize = (ads_real)nSlideSize;
		break;
	case CWindowCFG::WindowType8:
		m_pWindowCFG->setSlideSize1(nSlideSize);
		wid_SlideSize1 = (ads_real)nSlideSize;
		break;
	case CWindowCFG::WindowType10:
		wid_CaseNum = nSlideSize;
		break;
	}	
}

void CWindowPlanDlg::OnChangeWindowSlide2() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_WINDOW_SLIDE2);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nSlideSize = (int)_ttoi((LPCTSTR)szTemp); 
	m_pWindowCFG->setSlideSize2(nSlideSize);
	wid_SlideSize2 = (ads_real)nSlideSize;
}

void CWindowPlanDlg::OnSelchangeWindowSidetype() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WINDOW_SIDETYPE);
	if (!pCombo)
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR)
		m_pWindowCFG->setSideType(nPos);
}

/*void CWindowPlanDlg::OnWindowStart() 
{
	// TODO: Add your control notification handler code here
	CDialog::OnOK();	
}*/

BOOL CWindowPlanDlg::PreTranslateMessage(MSG* pMsg) 
{
	// ENTER key를 누르면
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN)
	{
		// ENTER key를 Tab키로 바꾼다.
		if (GetDlgItem(IDOK)->m_hWnd != pMsg->hwnd &&
			GetDlgItem(IDCANCEL)->m_hWnd != pMsg->hwnd)	pMsg->wParam = VK_TAB;
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CWindowPlanDlg::OnKillfocusWindowMargin() 
{
	CString szTemp;
	m_WindowMargin.GetWindowText(szTemp);
	if (CheckString(szTemp)) {
		if (m_WindowMargin.FindStringExact(-1, szTemp) == CB_ERR) {
			m_WindowMargin.AddString(szTemp);
			WindowMarginList.Add(szTemp);
		}
		int nWindowMargin = _ttoi((LPCTSTR)szTemp); 
		m_pWindowCFG->setMargin(nWindowMargin);
	}
}

void CWindowPlanDlg::OnKillfocusWindowSize() 
{
	CString szTemp;
	m_WindowSize.GetWindowText(szTemp);
	if (m_WindowSize.FindStringExact(-1, szTemp) == CB_ERR) {
		m_WindowSize.AddString(szTemp);
		WindowSizeList.Add(szTemp);
	}	
	int nWindowSize = _ttoi((LPCTSTR)szTemp); 
	m_pWindowCFG->setOpenSize(nWindowSize);
}

void CWindowPlanDlg::OnKillfocusWindowWframeWidth() 
{
	CString szTemp;
	m_WoodFrame.GetWindowText(szTemp);
	if (m_WoodFrame.FindStringExact(-1, szTemp) == CB_ERR) {
		m_WoodFrame.AddString(szTemp);
		WoodFrameWidthList.Add(szTemp);
	}	
	int nWoodSize = _ttoi((LPCTSTR)szTemp); 
	m_pWindowCFG->setWoodSize(nWoodSize);
}

void CWindowPlanDlg::OnKillfocusWindowSframeWidth() 
{
	CString szTemp;
	m_SteelFrame.GetWindowText(szTemp);
	if (m_SteelFrame.FindStringExact(-1, szTemp) == CB_ERR) {
		m_SteelFrame.AddString(szTemp);
		SteelFrameWidthList.Add(szTemp);
	}
	int nSteelSize = _ttoi((LPCTSTR)szTemp); 
	m_pWindowCFG->setSteelSize(nSteelSize);
}

void CWindowPlanDlg::OnCheckPoint() 
{
	UpdateData(TRUE);
	m_pWindowCFG->setCheckPoint(m_CheckPoint);
	GetDlgItem(IDC_WINDOW_WALLDIST)->EnableWindow(m_CheckPoint);	
}

void CWindowPlanDlg::OnWindowKind() 
{
	UpdateData(TRUE);
	CWindowCFG::WindowDetailSimple WDS;
	WDS = (CWindowCFG::WindowDetailSimple)m_pWindowCFG->getDetailSimple();	
	switch (WDS) {
	case CWindowCFG::Detail :
		m_pWindowCFG->setDetailSimple(CWindowCFG::Simple);
		break;
	case CWindowCFG::Simple :
		m_pWindowCFG->setDetailSimple(CWindowCFG::Detail);
		break;
	}
	InitWindowType();	
}

void CWindowPlanDlg::OnSelchangeDoorDatumPoint() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WINDOW_DATUM_POINT);
	if (!pCombo)
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR)
		m_pWindowCFG->setDatumPointType(nPos);
}