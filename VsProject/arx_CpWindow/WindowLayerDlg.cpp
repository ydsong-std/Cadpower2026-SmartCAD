// WindowLayerDlg.cpp : implementation file
//

#include "stdafx.h"
//-- by iknow... 2004.12.13 --//	refactoring...
//#include "rxLib.h"

#include "WindowCFG.h"
#include "WindowLayerDlg.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CWindowCFG* m_pWindowCFG;

/////////////////////////////////////////////////////////////////////////////
// CWindowLayerDlg dialog


CWindowLayerDlg::CWindowLayerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWindowLayerDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWindowLayerDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CWindowLayerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWindowLayerDlg)
	DDX_Control(pDX, IDC_WINDOW_LAYER_IMAGE, m_LayerImage);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWindowLayerDlg, CDialog)
	//{{AFX_MSG_MAP(CWindowLayerDlg)
	ON_CBN_SELCHANGE(IDC_WINDOW_LAYER, OnSelchangeWindowLayer)
	ON_BN_CLICKED(IDC_WINDOW_COLOR, OnWindowColor)
	ON_BN_CLICKED(IDC_FRAME_COLOR, OnFrameColor)
	ON_BN_CLICKED(IDC_SILL_COLOR, OnSillColor)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWindowLayerDlg message handlers

BOOL CWindowLayerDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	//m_LayerImage.SubclassDlgItem(IDC_WINDOW_LAYER_IMAGE, this);

	if (!InitImage())
		return FALSE;

	if (!InitWindowLayer())
		return FALSE;

	if (!InitWindowColor())
		return FALSE;

	if (!InitFrameColor())
		return FALSE;

	if (!InitSillColor())
		return FALSE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CWindowLayerDlg::InitImage()
{
	/*CButton* pButton = (CButton*)GetDlgItem(IDC_WINDOW_LAYER_IMAGE);
	if (!pButton) 
		return FALSE;
	CRect rect;
	pButton->GetClientRect(rect);

	int width = rect.Width() - 10;
	int height = rect.Height() - 10;
	
	m_LayerImage.SetBitmap(IDB_WINDOW_LAYER, width, height);*/
	m_LayerImage.LoadBitmap(IDB_WINDOW_LAYER, false);

	return TRUE;
}

BOOL CWindowLayerDlg::InitWindowLayer()
{
	rxSortedStrList nList;
	rxSymTbl::iterateLayerTable(nList);
	
	rxStrListIterator nIter(nList);

	// 창문 레이어를 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WINDOW_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!nIter.done();nIter.next())
		pCombo->AddString((LPCTSTR)nIter.item());
	
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pWindowCFG->getWindowLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);

	return TRUE;
}

BOOL CWindowLayerDlg::InitWindowColor()
{
	Adesk::UInt16 nColor, nWindowColor;
	CString szTemp;

	// 창문 색상을 설정한다.
	nWindowColor = m_pWindowCFG->getWindowColor();
	nColor = nWindowColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pWindowCFG->getWindowLayer()) : nWindowColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_WindowColor.Attach(IDC_WINDOW_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_WINDOW_COLOR_TXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pWindowCFG->getWindowColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);


	return TRUE;
}

BOOL CWindowLayerDlg::InitFrameColor()
{
	Adesk::UInt16 nColor, nFrameColor;
	CString szTemp;

	// 문틀 색상을 설정한다.
	nFrameColor = m_pWindowCFG->getFrameColor();
	nColor = nFrameColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pWindowCFG->getWindowLayer()) : nFrameColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_FrameColor.Attach(IDC_FRAME_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_FRAME_COLOR_TXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pWindowCFG->getFrameColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CWindowLayerDlg::InitSillColor()
{
	Adesk::UInt16 nColor, nSillColor;
	CString szTemp;

	// 문턱 색상을 설정한다.
	nSillColor = m_pWindowCFG->getSillColor();
	nColor = nSillColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pWindowCFG->getWindowLayer()) : nSillColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_SillColor.Attach(IDC_SILL_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SILL_COLOR_TXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pWindowCFG->getSillColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

void CWindowLayerDlg::OnSelchangeWindowLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WINDOW_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pWindowCFG->setWindowLayer(szTemp);	

		// 창문 색상을 설정한다.
		SetWindowColor();

		// 문틀 색상을 설정한다.
		SetFrameColor();

		// 문턱 색상을 설정한다.
		SetSillColor();
	}	
}

void CWindowLayerDlg::SetWindowColor()
{	
	CString szTemp;

	m_pWindowCFG->setWindowColor(rxDefs::kByLayer);
	int nColor = rxUtils::getColorByLayer(m_pWindowCFG->getWindowLayer());
	COLORREF rgbColor = acedGetRGB(nColor);
	m_WindowColor.SetBkColor(rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_WINDOW_COLOR_TXT);
	if (!pStatic) 
		return;
	rxUtils::colorToStr(m_pWindowCFG->getWindowColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);
}

void CWindowLayerDlg::SetFrameColor()
{
	CString szTemp;

	m_pWindowCFG->setFrameColor(rxDefs::kByLayer);
	int nColor = rxUtils::getColorByLayer(m_pWindowCFG->getWindowLayer());
	COLORREF rgbColor = acedGetRGB(nColor);
	m_FrameColor.SetBkColor(rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_FRAME_COLOR_TXT);
	if (!pStatic) 
		return;
	rxUtils::colorToStr(m_pWindowCFG->getFrameColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);
}

void CWindowLayerDlg::SetSillColor()
{
	CString szTemp;

	m_pWindowCFG->setSillColor(rxDefs::kByLayer);
	int nColor = rxUtils::getColorByLayer(m_pWindowCFG->getWindowLayer());
	COLORREF rgbColor = acedGetRGB(nColor);
	m_SillColor.SetBkColor(rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SILL_COLOR_TXT);
	if (!pStatic) 
		return;
	rxUtils::colorToStr(m_pWindowCFG->getSillColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);
}

void CWindowLayerDlg::OnWindowColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nWindowColor;

	nWindowColor = m_pWindowCFG->getWindowColor();
	nColor = nWindowColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nWindowColor;
	curColor = nWindowColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pWindowCFG->getWindowLayer()) : nWindowColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pWindowCFG->setWindowColor(nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pWindowCFG->getWindowLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_WindowColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_WINDOW_COLOR_TXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pWindowCFG->getWindowColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CWindowLayerDlg::OnFrameColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nFrameColor;

	nFrameColor = m_pWindowCFG->getFrameColor();
	nColor = nFrameColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nFrameColor;
	curColor = nFrameColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pWindowCFG->getWindowLayer()) : nFrameColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pWindowCFG->setFrameColor(nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pWindowCFG->getWindowLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_FrameColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_FRAME_COLOR_TXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pWindowCFG->getFrameColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CWindowLayerDlg::OnSillColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nSillColor;

	nSillColor = m_pWindowCFG->getSillColor();
	nColor = nSillColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nSillColor;
	curColor = nSillColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pWindowCFG->getWindowLayer()) : nSillColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pWindowCFG->setSillColor(nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pWindowCFG->getWindowLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SillColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SILL_COLOR_TXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pWindowCFG->getSillColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}
