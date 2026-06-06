// DoorLayerDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdAfx.h"
//#include "rxLib.h"

#include "DoorCFG.h"
#include "DoorLayerDlg.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CDoorCFG* m_pDoorCFG;

/////////////////////////////////////////////////////////////////////////////
// CDoorLayerDlg dialog


CDoorLayerDlg::CDoorLayerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDoorLayerDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDoorLayerDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CDoorLayerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDoorLayerDlg)
	DDX_Control(pDX, IDC_DOOR_LAYER_IMAGE, m_LayerImage);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDoorLayerDlg, CDialog)
	//{{AFX_MSG_MAP(CDoorLayerDlg)
	ON_CBN_SELCHANGE(IDC_DOOR_LAYER, OnSelchangeDoorLayer)
	ON_BN_CLICKED(IDC_DOOR_COLOR, OnDoorColor)
	ON_BN_CLICKED(IDC_FRAME_COLOR, OnFrameColor)
	ON_BN_CLICKED(IDC_SILL_COLOR, OnSillColor)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDoorLayerDlg message handlers

BOOL CDoorLayerDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	//m_LayerImage.SubclassDlgItem(IDC_DOOR_LAYER_IMAGE, this);

	if (!InitImage())
		return FALSE;

	if (!InitDoorLayer()) 
		return FALSE;

	if (!InitDoorColor())
		return FALSE;

	if (!InitFrameColor())
		return FALSE;

	if(!InitSillColor())
		return FALSE;

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CDoorLayerDlg::InitImage()
{
	/*CButton* pButton = (CButton*)GetDlgItem(IDC_DOOR_LAYER_IMAGE);
	if (!pButton) 
		return FALSE;
	CRect rect;
	pButton->GetClientRect(rect);

	int width = rect.Width() - 10;
	int height = rect.Height() - 10;
	
	m_LayerImage.SetBitmap(IDB_DOOR_LAYER, width, height);*/
	m_LayerImage.LoadBitmap(IDB_DOOR_LAYER, false);

	return TRUE;
}

BOOL CDoorLayerDlg::InitDoorLayer()
{
	rxSortedStrList nList;
	rxSymTbl::iterateLayerTable(nList);
	
	rxStrListIterator nIter(nList);

	// 문 레이어를 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_DOOR_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!nIter.done();nIter.next())
		pCombo->AddString((LPCTSTR)nIter.item());
	
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pDoorCFG->getDoorLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);

	return TRUE;
}

BOOL CDoorLayerDlg::InitDoorColor()
{
	Adesk::UInt16 nColor, nDoorColor;
	CString szTemp;

	// 문 색상을 설정한다.
	nDoorColor = m_pDoorCFG->getDoorColor();
	nColor = nDoorColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pDoorCFG->getDoorLayer()) : nDoorColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_DoorColor.Attach(IDC_DOOR_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_DOOR_COLOR_TXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pDoorCFG->getDoorColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);


	return TRUE;
}

BOOL CDoorLayerDlg::InitFrameColor()
{
	Adesk::UInt16 nColor, nFrameColor;
	CString szTemp;

	// 문틀 색상을 설정한다.
	nFrameColor = m_pDoorCFG->getFrameColor();
	nColor = nFrameColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pDoorCFG->getDoorLayer()) : nFrameColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_FrameColor.Attach(IDC_FRAME_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_FRAME_COLOR_TXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pDoorCFG->getFrameColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CDoorLayerDlg::InitSillColor()
{
	Adesk::UInt16 nColor, nSillColor;
	CString szTemp;

	// 문턱 색상을 설정한다.
	nSillColor = m_pDoorCFG->getSillColor();
	nColor = nSillColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pDoorCFG->getDoorLayer()) : nSillColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_SillColor.Attach(IDC_SILL_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SILL_COLOR_TXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pDoorCFG->getSillColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

void CDoorLayerDlg::OnSelchangeDoorLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_DOOR_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pDoorCFG->setDoorLayer(szTemp);	

		// 문 색상을 설정한다.
		SetDoorColor();

		// 문틀 색상을 설정한다.
		SetFrameColor();

		// 문턱 색상을 설정한다.
		SetSillColor();
	}	
}

void CDoorLayerDlg::SetDoorColor()
{	
	CString szTemp;

	m_pDoorCFG->setDoorColor(rxDefs::kByLayer);
	int nColor = rxUtils::getColorByLayer(m_pDoorCFG->getDoorLayer());
	COLORREF rgbColor = acedGetRGB(nColor);
	m_DoorColor.SetBkColor(rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_DOOR_COLOR_TXT);
	if (!pStatic) 
		return;
	rxUtils::colorToStr(m_pDoorCFG->getDoorColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);
}

void CDoorLayerDlg::SetFrameColor()
{
	CString szTemp;

	m_pDoorCFG->setFrameColor(rxDefs::kByLayer);
	int nColor = rxUtils::getColorByLayer(m_pDoorCFG->getDoorLayer());
	COLORREF rgbColor = acedGetRGB(nColor);
	m_FrameColor.SetBkColor(rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_FRAME_COLOR_TXT);
	if (!pStatic) 
		return;
	rxUtils::colorToStr(m_pDoorCFG->getFrameColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);
}

void CDoorLayerDlg::SetSillColor()
{
	CString szTemp;

	m_pDoorCFG->setSillColor(rxDefs::kByLayer);
	int nColor = rxUtils::getColorByLayer(m_pDoorCFG->getDoorLayer());
	COLORREF rgbColor = acedGetRGB(nColor);
	m_SillColor.SetBkColor(rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SILL_COLOR_TXT);
	if (!pStatic) 
		return;
	rxUtils::colorToStr(m_pDoorCFG->getSillColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);
}

void CDoorLayerDlg::OnDoorColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nDoorColor;

	nDoorColor = m_pDoorCFG->getDoorColor();
	nColor = nDoorColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nDoorColor;
	curColor = nDoorColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pDoorCFG->getDoorLayer()) : nDoorColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pDoorCFG->setDoorColor(nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pDoorCFG->getDoorLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_DoorColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_DOOR_COLOR_TXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pDoorCFG->getDoorColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CDoorLayerDlg::OnFrameColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nFrameColor;

	nFrameColor = m_pDoorCFG->getFrameColor();
	nColor = nFrameColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nFrameColor;
	curColor = nFrameColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pDoorCFG->getDoorLayer()) : nFrameColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pDoorCFG->setFrameColor(nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pDoorCFG->getDoorLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_FrameColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_FRAME_COLOR_TXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pDoorCFG->getFrameColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CDoorLayerDlg::OnSillColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nSillColor;

	nSillColor = m_pDoorCFG->getSillColor();
	nColor = nSillColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nSillColor;
	curColor = nSillColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pDoorCFG->getDoorLayer()) : nSillColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pDoorCFG->setSillColor(nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pDoorCFG->getDoorLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SillColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SILL_COLOR_TXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pDoorCFG->getSillColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}
