// ParkingLayerDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"

#include "ParkingLayerDlg.h"
#include "ParkingDrawProc.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CpParking* m_pParkingCFG;

/////////////////////////////////////////////////////////////////////////////
// CParkingLayerDlg dialog


CParkingLayerDlg::CParkingLayerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CParkingLayerDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CParkingLayerDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CParkingLayerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CParkingLayerDlg)
	DDX_Control(pDX, IDC_PARKING_IMAGE3, m_ParkingLayerImage);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CParkingLayerDlg, CDialog)
	//{{AFX_MSG_MAP(CParkingLayerDlg)
	ON_CBN_SELCHANGE(IDC_PARKING_PAR_LAYER, OnSelchangeParkingParLayer)
	ON_BN_CLICKED(IDC_PARKING_PAR_COLOR, OnParkingParColor)
	ON_CBN_SELCHANGE(IDC_PARKING_TXT_LAYER, OnSelchangeParkingTxtLayer)
	ON_BN_CLICKED(IDC_PARKING_TXT_COLOR, OnParkingTxtColor)
	ON_CBN_SELCHANGE(IDC_PARKING_SYM_LAYER, OnSelchangeParkingSymLayer)
	ON_BN_CLICKED(IDC_PARKING_SYM_COLOR, OnParkingSymColor)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CParkingLayerDlg message handlers

BOOL CParkingLayerDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	//m_ParkingLayerImage.SubclassDlgItem(IDC_PARKING_IMAGE3, this);	

	/*CButton* pButton = (CButton*)GetDlgItem(IDC_PARKING_IMAGE3);
	if (!pButton) 
		return FALSE;
	CRect rect;
	pButton->GetClientRect(rect);

	int width = rect.Width() - 10;
	int height = rect.Height() - 10;
	
	m_ParkingLayerImage.SetBitmap(IDB_PARKING_LAYER, width, height);*/
	m_ParkingLayerImage.LoadBitmap(IDB_PARKING_LAYER, false);

	rxSortedStrList layerList;
	rxSymTbl::iterateLayerTable(layerList);
	
	rxStrListIterator parIter(layerList);
	rxStrListIterator txtIter(layerList);
	rxStrListIterator symIter(layerList);
	
	int nPos;
	Adesk::UInt16 nColor, nParColor, nTxtColor, nSymColor;
	CString szTemp;

	// 주차 레이어와 색상을 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_PAR_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!parIter.done();parIter.next())
		pCombo->AddString((LPCTSTR)parIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pParkingCFG->getParLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);
	
	nParColor = m_pParkingCFG->getParColor();
	nColor = nParColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pParkingCFG->getParLayer()) : nParColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_ParColor.Attach(IDC_PARKING_PAR_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_PARKING_PAR_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pParkingCFG->getParColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	// 문자 레이어와 색상을 설정한다.
	pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_TXT_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!txtIter.done();txtIter.next())
		pCombo->AddString((LPCTSTR)txtIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pParkingCFG->getTxtLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);
	
	nTxtColor = m_pParkingCFG->getTxtColor();
	nColor = nTxtColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pParkingCFG->getTxtLayer()) : nTxtColor;
	rgbColor = acedGetRGB(nColor);
	m_TxtColor.Attach(IDC_PARKING_TXT_COLOR, this, rgbColor);

	pStatic = (CStatic*)GetDlgItem(IDC_PARKING_TXT_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pParkingCFG->getTxtColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	// 원기호 레이어와 색상을 설정한다.
	pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_SYM_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!symIter.done();symIter.next())
		pCombo->AddString((LPCTSTR)symIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pParkingCFG->getSymLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);
	
	nSymColor = m_pParkingCFG->getSymColor();
	nColor = nSymColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pParkingCFG->getSymLayer()) : nSymColor;
	rgbColor = acedGetRGB(nColor);
	m_SymColor.Attach(IDC_PARKING_SYM_COLOR, this, rgbColor);

	pStatic = (CStatic*)GetDlgItem(IDC_PARKING_SYM_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pParkingCFG->getSymColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CParkingLayerDlg::OnSelchangeParkingParLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_PAR_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pParkingCFG->setParLayer(szTemp);

		m_pParkingCFG->setParColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pParkingCFG->getParLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_ParColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_PARKING_PAR_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pParkingCFG->getParColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}	
}

void CParkingLayerDlg::OnParkingParColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nParColor;

	nParColor = m_pParkingCFG->getParColor();
	nColor = nParColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nParColor;
	curColor = nParColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pParkingCFG->getParLayer()) : nParColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pParkingCFG->setParColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pParkingCFG->getParLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_ParColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_PARKING_PAR_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pParkingCFG->getParColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}	
}

void CParkingLayerDlg::OnSelchangeParkingTxtLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_TXT_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pParkingCFG->setTxtLayer(szTemp);

		m_pParkingCFG->setTxtColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pParkingCFG->getTxtLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_TxtColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_PARKING_TXT_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pParkingCFG->getTxtColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}		
}

void CParkingLayerDlg::OnParkingTxtColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nTxtColor;

	nTxtColor = m_pParkingCFG->getTxtColor();
	nColor = nTxtColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nTxtColor;
	curColor = nTxtColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pParkingCFG->getTxtLayer()) : nTxtColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pParkingCFG->setTxtColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pParkingCFG->getTxtLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_TxtColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_PARKING_TXT_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pParkingCFG->getTxtColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}		
}

void CParkingLayerDlg::OnSelchangeParkingSymLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_SYM_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pParkingCFG->setSymLayer(szTemp);

		m_pParkingCFG->setSymColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pParkingCFG->getSymLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SymColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_PARKING_SYM_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pParkingCFG->getSymColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}		
}

void CParkingLayerDlg::OnParkingSymColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nSymColor;

	nSymColor = m_pParkingCFG->getSymColor();
	nColor = nSymColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nSymColor;
	curColor = nSymColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pParkingCFG->getSymLayer()) : nSymColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pParkingCFG->setSymColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pParkingCFG->getSymLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SymColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_PARKING_SYM_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pParkingCFG->getSymColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}		
}
