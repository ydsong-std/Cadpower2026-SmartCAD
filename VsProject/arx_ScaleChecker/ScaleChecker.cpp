// ScaleChecker.cpp : implementation file
//
#include "stdafx.h"
#include "ScaleChecker.h"
#include "btnfunc.h"
#include "math.h"
#include "resource.h"
#include "gepnt3d.h"
#include "adslib.h"
#include "acdb.h" 
#include "geassign.h"
#include "adeskabb.h"
#include "rxmfcapi.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CScaleChecker dialog
CScaleChecker::CScaleChecker(CWnd* pParent /*=NULL*/)
	: CDialog(CScaleChecker::IDD, pParent)
{
	//{{AFX_DATA_INIT(CScaleChecker)
	m_hsize = 100;
	m_vsize = 100;
	m_scale = 50;
	m_paperdirection = 0;
	m_paperset = 0;
	m_usrhsize = 0;
	m_usrvsize = 0;
	//}}AFX_DATA_INIT
	m_paperindex = 0;
}


void CScaleChecker::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CScaleChecker)
	DDX_Text(pDX, IDC_HSIZE, m_hsize);
	DDV_MinMaxInt(pDX, m_hsize, 0, 1000000);
	DDX_Text(pDX, IDC_VSIZE, m_vsize);
	DDV_MinMaxInt(pDX, m_vsize, 0, 1000000);
	DDX_Text(pDX, IDC_SCALE_VALUE, m_scale);
	DDX_Radio(pDX, IDC_PAPER_DIR_R1, m_paperdirection);
	DDX_Radio(pDX, IDC_PAPER_SET_R1, m_paperset);
	DDX_Text(pDX, IDC_HSIZE2, m_usrhsize);
	DDV_MinMaxInt(pDX, m_usrhsize, 0, 1000000);
	DDX_Text(pDX, IDC_VSIZE2, m_usrvsize);
	DDV_MinMaxInt(pDX, m_usrvsize, 0, 1000000);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CScaleChecker, CDialog)
	//{{AFX_MSG_MAP(CScaleChecker)
	ON_WM_PAINT()
	ON_CBN_SELCHANGE(IDC_PAGE_COMBO, OnSelchangePageCombo)
	ON_BN_CLICKED(IDC_SCALE_LIST_B, OnScaleListB)
	ON_BN_CLICKED(IDC_PICK, OnPick)
	ON_BN_CLICKED(IDC_PAPER_DIR_R1, OnPaperDirR1)
	ON_BN_CLICKED(IDC_PAPER_DIR_R2, OnPaperDirR2)
	ON_BN_CLICKED(IDC_PAPER_SET_R1, OnPaperSetR1)
	ON_BN_CLICKED(IDC_PAPER_SET_R2, OnPaperSetR2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CScaleChecker message handlers

void CScaleChecker::OnOK() 
{
	CWnd *pWnd = GetFocus();
	
	if (pWnd == GetDlgItem(IDOK)) {
		CDialog::OnOK();
		return;
	}
	if (pWnd == GetDlgItem(IDC_HSIZE) || pWnd == GetDlgItem(IDC_VSIZE)
		|| pWnd == GetDlgItem(IDC_HSIZE2) || pWnd == GetDlgItem(IDC_VSIZE2)) { //자동 스케일
		AutoScale();
	}
	//InvalidateID(IDC_DRAW);
	InvalidatePreview();
}

void CScaleChecker::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	DisplayLine();
	CalcRect();
	DrawRect();
	//DrawDownTriangle();
	// Do not call CDialog::OnPaint() for painting messages
}

BOOL CScaleChecker::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_papercount = ((CComboBox *)GetDlgItem(IDC_PAGE_COMBO))->GetCount();

	if (m_papercount)
		((CComboBox *)GetDlgItem(IDC_PAGE_COMBO))->SetCurSel(m_paperindex);

	GetDlgItem(IDC_PAGE_COMBO)->EnableWindow(!m_paperset);
	GetDlgItem(IDC_PICK)->EnableWindow(m_paperset);

	m_listbtn.SetInfo(IDC_SCALE_LIST_B, this, IDB_LIST, false);
	m_listbtn.SetToolTip(_T("Scale 목록")); 
	m_tip.Attach(IDC_PICK, this);
	m_tip.SetToolTip(_T("SmartCAD상에서 영역을 지정.")); 
	
	AutoScale();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CScaleChecker::OnSelchangePageCombo() 
{
	// TODO: Add your control notification handler code here
	if (m_papercount)
		m_paperindex = ((CComboBox *)GetDlgItem(IDC_PAGE_COMBO))->GetCurSel();
	if (!m_paperset) {
		AutoScale();
		InvalidatePreview();
	}
}

void CScaleChecker::CalcRect()
{
	if (m_paperset) {
		m_paperRect.SetRectEmpty();
		if (m_paperdirection) {
			m_paperRect.right = m_usrvsize;
			m_paperRect.bottom = m_usrhsize;
		} else {
			m_paperRect.right = m_usrhsize;
			m_paperRect.bottom = m_usrvsize;
		}
	} else m_paperRect = GetPaperRect();
	
	UpdateData(true);
	long hsize, vsize;

	if (m_scale) {
		hsize = m_hsize * 1000 / m_scale;
		vsize = m_vsize * 1000 / m_scale;
		m_buildingRect.SetRect(0, 0, hsize, vsize);
	} else m_buildingRect.SetRect(0, 0, 0, 0);
}

void CScaleChecker::DisplayLine()
{
	ButtonBG(this, IDC_PAPER_LINE, RGB(0, 0, 0), 0, 2);
	ButtonBG(this, IDC_BUILDING_LINE, RGB(255, 0, 0), 0, 2);
}


void CScaleChecker::DrawRect()
{
	//// Ratio Calculation
	long paperDist, buildingDist;
	if (m_paperRect.Width() > m_paperRect.Height())
		paperDist = m_paperRect.Width();
	else paperDist = m_paperRect.Height();
	if (m_buildingRect.Width() > m_buildingRect.Height())
		buildingDist = m_buildingRect.Width();
	else buildingDist = m_buildingRect.Height();

	CPen pen1, pen2, *oldpen;
	CRect rect1, rect2, BtnRect, rect;
	CWnd *pWnd = GetDlgItem(IDC_DRAW);
	CClientDC BtnDc(pWnd);
	long ox, oy;
	double scale;
	CBrush* OldBrush = (CBrush *)BtnDc.SelectStockObject(NULL_BRUSH);
	CBrush buildingBrush;
	bool status=true;

	pWnd->GetClientRect(&BtnRect);
	if (paperDist > buildingDist) {
		rect1 = m_paperRect;
		rect2 = m_buildingRect;
		pen1.CreatePen(PS_DASH, 2, RGB(0, 0, 0));
		pen2.CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
	} else {
		status = false;
		rect2 = m_paperRect;
		rect1 = m_buildingRect;
		pen2.CreatePen(PS_DASH, 3, RGB(0, 0, 0));
		pen1.CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
	}
	if (rect1.Width() > rect1.Height()) {
		if (rect1.Width() != 0)
			scale = (double)BtnRect.Width() / (double)rect1.Width();
		else scale = 1;
	} else {
		if (rect1.Height() != 0)
			scale = (double)BtnRect.Height() / (double)rect1.Height();
		else scale = 1;
	}

	scale = scale * 0.8;

	ButtonBG(this, IDC_DRAW, RGB(255, 255, 255), 2, 2);
	BtnDc.SetBkMode(TRANSPARENT);

	if (!status) {
		buildingBrush.CreateHatchBrush(HS_BDIAGONAL, RGB(255, 0, 0));
		BtnDc.SelectObject(&buildingBrush);
	}
	oldpen = BtnDc.SelectObject(&pen1);
	rect.SetRect(0, 0, rect1.right * scale, rect1.bottom * scale);
	ox = (BtnRect.Width() - rect.Width())/2;
	oy = (BtnRect.Height() - rect.Height())/2;
	rect.OffsetRect(ox, oy);
	BtnDc.Rectangle(&rect);

	if (status) {
		buildingBrush.CreateHatchBrush(HS_BDIAGONAL, RGB(255, 0, 0));
		BtnDc.SelectObject(&buildingBrush);
	}
	BtnDc.SelectObject(&pen2);
	rect.SetRect(0, 0, rect2.right * scale, rect2.bottom * scale);
	ox = (BtnRect.Width() - rect.Width())/2;
	oy = (BtnRect.Height() - rect.Height())/2;
	rect.OffsetRect(ox, oy);
	BtnDc.Rectangle(&rect);

	BtnDc.SelectObject(oldpen);
	BtnDc.SelectObject(OldBrush);
	buildingBrush.DeleteObject();
	pen1.DeleteObject();
	pen2.DeleteObject();
}

CRect CScaleChecker::GetPaperRect()
{
	CRect paperRect[5];
	CRect rect;
	
	paperRect[0].SetRect(0,0,841,1189);
	paperRect[1].SetRect(0,0,594,841);
	paperRect[2].SetRect(0,0,420,594);
	paperRect[3].SetRect(0,0,297,420);
	paperRect[4].SetRect(0,0,210,297);

	if (m_papercount-1 < m_paperindex)
		m_paperindex = m_papercount-1;
	if (m_paperdirection) rect = paperRect[m_paperindex];
	else {
		rect = paperRect[m_paperindex];
		rect.right = paperRect[m_paperindex].bottom;
		rect.bottom = paperRect[m_paperindex].right;
	}
	return rect;
}

void CScaleChecker::InvalidateID(int nID)
{
	((CWnd *)GetDlgItem(nID))->Invalidate();
}

void CScaleChecker::InvalidatePreview()
{
	InvalidateID(IDC_DRAW);
	OnPaint();
}

void CScaleChecker::AutoScale()
{
	UpdateData(true);

	long hsize, vsize;

	hsize = m_hsize * 1000;
	vsize = m_vsize * 1000;
	if (m_paperset) {
		m_paperRect.SetRectEmpty();
		if (m_paperdirection) {
			m_paperRect.right = m_usrvsize;
			m_paperRect.bottom = m_usrhsize;
		} else {
			m_paperRect.right = m_usrhsize;
			m_paperRect.bottom = m_usrvsize;
		}
	} else m_paperRect = GetPaperRect();	

	double hscale, vscale;
	hscale = (double)hsize / (double)m_paperRect.Width() / 10;
	hscale = hscale + hscale * 0.4;
	hscale = ceil(hscale) * 10;
	vscale = (double)vsize / (double)m_paperRect.Height() / 10;
	vscale = vscale + vscale * 0.4;
	vscale = ceil(vscale) * 10;
	if (hscale > vscale) m_scale = hscale;
	else m_scale = vscale;
	
	UpdateData(false);
}

void CScaleChecker::OnPaperDirR1() 
{
	// TODO: Add your control notification handler code here
	if (m_paperdirection == 0) return;
	AutoScale();
	InvalidatePreview();
}

void CScaleChecker::OnPaperDirR2() 
{
	// TODO: Add your control notification handler code here
	if (m_paperdirection == 1) return;
	AutoScale();
	InvalidatePreview();
}

void CScaleChecker::OnPaperSetR1() 
{
	// TODO: Add your control notification handler code here
	if (m_paperset == 0) return;
	GetDlgItem(IDC_PAGE_COMBO)->EnableWindow(true);
	GetDlgItem(IDC_PICK)->EnableWindow(false);
	AutoScale();
	InvalidatePreview();
}

void CScaleChecker::OnPaperSetR2() 
{
	// TODO: Add your control notification handler code here
	if (m_paperset == 1) return;
	GetDlgItem(IDC_PAGE_COMBO)->EnableWindow(false);
	GetDlgItem(IDC_PICK)->EnableWindow(true);
	AutoScale();
	InvalidatePreview();
}

void CScaleChecker::OnScaleListB() 
{
	CRect rect;

	GetDlgItem(IDC_SCALE_LIST_B)->GetWindowRect(rect);
	
	CMenu menu;

	VERIFY(menu.LoadMenu(IDR_SCALE_MENU));

	CMenu* pPopup = menu.GetSubMenu(0);
	ASSERT(pPopup != NULL);

	DWORD ret = pPopup->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON | TPM_RETURNCMD
		, rect.right, rect.top, this);
	pPopup->DestroyMenu();
	switch (ret) {
	case IDM_10 : m_scale = 10; break;
	case IDM_50 : m_scale = 50; break;
	case IDM_100 : m_scale = 100; break;
	case IDM_150 : m_scale = 150; break;
	case IDM_200 : m_scale = 200; break;
	case IDM_250 : m_scale = 250; break;
	default : return;
	}
	UpdateData(false);
	InvalidatePreview();
}

void CScaleChecker::OnPick() 
{
	UpdateData(true);
	CWnd *pWnd = CWnd::FromHandle(adsw_acadMainWnd());

	pWnd->EnableWindow(true);
	EnableWindow(false);
	ShowWindow(SW_HIDE);

	/////////////////////////////////////////////////////////////////////////
	int status;
	ads_point p1, p2;
	ads_initget(0, NULL);
	status = GetPoint(NULL, _T("\n>> 사용자 영역..\n영역의 대각선 시작점 : "), p1); 

	if (status==RTNONE)	{
		p1[X] = p1[Y] = p1[Z] = 0.0;
		//ads_printf("<0, 0, 0>");
		status = RTNORM;
	}

	if (status!=RTNORM) {
		ads_printf(_T("\n입력 취소.")); 
		pWnd->EnableWindow(false);
		EnableWindow(true);
		ShowWindow(SW_SHOW);
		return;
	}
	//ads_printf("<%lf, %lf>", p1[X], p1[Y]);

	status = GetCorner(p1, _T("\n영역 대각선 끝점 : "), p2); 
	switch (status) {
	case RTNONE :
		ads_printf(_T("입력 취소.")); 
		break;
	case RTNORM :
		//ads_printf("<%lf, %lf>\n", p2[X], p2[Y]);
		m_usrhsize = (int)ceil(p2[X] - p1[X]);
		if (m_usrhsize < 0) m_usrhsize = -m_usrhsize;
		m_usrvsize = (int)ceil(p2[Y] - p1[Y]);
		if (m_usrvsize < 0) m_usrvsize = -m_usrvsize;
		UpdateData(false);
		AutoScale();
		InvalidatePreview();
		break;
	}
		
	///////////////////////////////////////////////////////////////////////////
	pWnd->EnableWindow(false);
	EnableWindow(true);
	ShowWindow(SW_SHOW);
}
