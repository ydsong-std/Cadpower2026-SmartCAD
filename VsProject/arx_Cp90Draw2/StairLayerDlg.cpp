// StairLayerDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"

#include "StairCFG.h"
#include "StairLayerDlg.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CStairCFG* m_pStairCFG;

/////////////////////////////////////////////////////////////////////////////
// CStairLayerDlg dialog


CStairLayerDlg::CStairLayerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CStairLayerDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CStairLayerDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CStairLayerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CStairLayerDlg)
	DDX_Control(pDX, IDC_STAIR_LAYER_IMAGE, m_LayerImage);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CStairLayerDlg, CDialog)
	//{{AFX_MSG_MAP(CStairLayerDlg)
	ON_CBN_SELCHANGE(IDC_STAIR_COR_LAYER, OnSelchangeStairCorLayer)
	ON_CBN_SELCHANGE(IDC_STAIR_SYM_LAYER, OnSelchangeStairSymLayer)
	ON_CBN_SELCHANGE(IDC_STAIR_TXT_LAYER, OnSelchangeStairTxtLayer)
	ON_BN_CLICKED(IDC_STAIR_COR_COLOR, OnStairCorColor)
	ON_BN_CLICKED(IDC_STAIR_SYM_COLOR, OnStairSymColor)
	ON_BN_CLICKED(IDC_STAIR_TXT_COLOR, OnStairTxtColor)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStairLayerDlg message handlers

BOOL CStairLayerDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	//m_LayerImage.SubclassDlgItem(IDC_STAIR_LAYER_IMAGE, this);

	if (!InitImage())
		return FALSE;

	if (!InitStairLayer())
		return FALSE;

	if (!InitStairColor())
		return FALSE;

	if (!InitSymbolColor())
		return FALSE;

	if (!InitTextColor())
		return FALSE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CStairLayerDlg::InitImage()
{
	/*CButton* pButton = (CButton*)GetDlgItem(IDC_STAIR_LAYER_IMAGE);
	if (!pButton) 
		return FALSE;
	CRect rect;
	pButton->GetClientRect(rect);

	int width = rect.Width() - 10;
	int height = rect.Height() - 10;
	
	m_LayerImage.SetBitmap(IDB_STAIR_LAYER, width, height);*/
	m_LayerImage.LoadBitmap(IDB_STAIR_LAYER, false);

	return TRUE;
}

BOOL CStairLayerDlg::InitStairLayer()
{
	rxSortedStrList nList;
	rxSymTbl::iterateLayerTable(nList);
	
	rxStrListIterator stairIter(nList);
	rxStrListIterator symbolIter(nList);
	rxStrListIterator textIter(nList);

	// 계단 레이어를 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_STAIR_COR_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!stairIter.done();stairIter.next())
		pCombo->AddString((LPCTSTR)stairIter.item());
	
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pStairCFG->getStairLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);

	// 심볼 레이어를 설정한다.
	pCombo = (CComboBox*)GetDlgItem(IDC_STAIR_SYM_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!symbolIter.done();symbolIter.next())
		pCombo->AddString((LPCTSTR)symbolIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pStairCFG->getSymbolLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);

	// 문자 레이어를 설정한다.
	pCombo = (CComboBox*)GetDlgItem(IDC_STAIR_TXT_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!textIter.done();textIter.next())
		pCombo->AddString((LPCTSTR)textIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pStairCFG->getTextLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);

	return TRUE;
}

BOOL CStairLayerDlg::InitStairColor()
{
	Adesk::UInt16 nColor, nStairColor;
	CString szTemp;

	// 계단 색상을 설정한다.
	nStairColor = m_pStairCFG->getStairColor();
	nColor = nStairColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pStairCFG->getStairLayer()) : nStairColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_StairColor.Attach(IDC_STAIR_COR_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_STAIR_COR_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pStairCFG->getStairColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CStairLayerDlg::InitSymbolColor()
{
	Adesk::UInt16 nColor, nSymbolColor;
	CString szTemp;

	// 심볼 색상을 설정한다.
	nSymbolColor = m_pStairCFG->getSymbolColor();
	nColor = nSymbolColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pStairCFG->getSymbolLayer()) : nSymbolColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_SymbolColor.Attach(IDC_STAIR_SYM_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_STAIR_SYM_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pStairCFG->getSymbolColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CStairLayerDlg::InitTextColor()
{
	Adesk::UInt16 nColor, nTextColor;
	CString szTemp;

	// 문자 색상을 설정한다.
	nTextColor = m_pStairCFG->getTextColor();
	nColor = nTextColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pStairCFG->getTextLayer()) : nTextColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_TextColor.Attach(IDC_STAIR_TXT_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_STAIR_TXT_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pStairCFG->getTextColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

void CStairLayerDlg::SetStairColor()
{	
	CString szTemp;

	m_pStairCFG->setStairColor(rxDefs::kByLayer);
	int nColor = rxUtils::getColorByLayer(m_pStairCFG->getStairLayer());
	COLORREF rgbColor = acedGetRGB(nColor);
	m_StairColor.SetBkColor(rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_STAIR_COR_COLOR_TEXT);
	if (!pStatic) 
		return;
	rxUtils::colorToStr(m_pStairCFG->getStairColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);
}

void CStairLayerDlg::SetSymbolColor()
{
	CString szTemp;

	m_pStairCFG->setSymbolColor(rxDefs::kByLayer);
	int nColor = rxUtils::getColorByLayer(m_pStairCFG->getSymbolLayer());
	COLORREF rgbColor = acedGetRGB(nColor);
	m_SymbolColor.SetBkColor(rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_STAIR_SYM_COLOR_TEXT);
	if (!pStatic) 
		return;
	rxUtils::colorToStr(m_pStairCFG->getSymbolColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);
}

void CStairLayerDlg::SetTextColor()
{
	CString szTemp;

	m_pStairCFG->setTextColor(rxDefs::kByLayer);
	int nColor = rxUtils::getColorByLayer(m_pStairCFG->getTextLayer());
	COLORREF rgbColor = acedGetRGB(nColor);
	m_TextColor.SetBkColor(rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_STAIR_TXT_COLOR_TEXT);
	if (!pStatic) 
		return;
	rxUtils::colorToStr(m_pStairCFG->getTextColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);
}

void CStairLayerDlg::OnSelchangeStairCorLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_STAIR_COR_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pStairCFG->setStairLayer(szTemp);	

		// 계단 색상을 설정한다.
		SetStairColor();
	}	
}

void CStairLayerDlg::OnSelchangeStairSymLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_STAIR_SYM_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pStairCFG->setSymbolLayer(szTemp);	

		// 심볼 색상을 설정한다.
		SetSymbolColor();
	}
}

void CStairLayerDlg::OnSelchangeStairTxtLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_STAIR_TXT_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pStairCFG->setTextLayer(szTemp);	

		// 문자 색상을 설정한다.
		SetTextColor();
	}
}

void CStairLayerDlg::OnStairCorColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nStairColor;

	nStairColor = m_pStairCFG->getStairColor();
	nColor = nStairColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nStairColor;
	curColor = nStairColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pStairCFG->getStairLayer()) : nStairColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pStairCFG->setStairColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pStairCFG->getStairLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_StairColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_STAIR_COR_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pStairCFG->getStairColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CStairLayerDlg::OnStairSymColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nSymbolColor;

	nSymbolColor = m_pStairCFG->getSymbolColor();
	nColor = nSymbolColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nSymbolColor;
	curColor = nSymbolColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pStairCFG->getSymbolLayer()) : nSymbolColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pStairCFG->setSymbolColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pStairCFG->getSymbolLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SymbolColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_STAIR_SYM_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pStairCFG->getSymbolColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CStairLayerDlg::OnStairTxtColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nTextColor;

	nTextColor = m_pStairCFG->getTextColor();
	nColor = nTextColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nTextColor;
	curColor = nTextColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pStairCFG->getTextLayer()) : nTextColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pStairCFG->setTextColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pStairCFG->getTextLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_TextColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_STAIR_TXT_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pStairCFG->getTextColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}
