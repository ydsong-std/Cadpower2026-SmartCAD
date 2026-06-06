// SectionSymbolDrawDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "rxLib.h"
//#include "AcExtensionModule.h"	//modified by iknow
//#include "ResourceHelper.h"	

#include "SectionSymbolDrawCFG.h"
#include "SectionSymbolDrawDlg.h"

/////////////////////////////////////////////////////////////////////////
// CADPower 8.0 Plus
/////////////////////////////////////////////////////////////////////////
#include "header.h"
//#include "common.h"

CSectionSymbolDrawCFG* m_pSectionSymbolDrawCFG = NULL;
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

BOOL InitSectionSymbolDrawCFG();

extern void
SectionSymbolDrawRun(void);

void SectionSymbolDrawProc(void)
{
	if (m_pSectionSymbolDrawCFG == NULL) {
		if (!InitSectionSymbolDrawCFG())
			return;
	}

	CAcModuleResourceOverride thisResource;	// modified by iknow
//	CTemporaryResourceOverride thisResource;
	CSectionSymbolDrawDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if (dlg.DoModal() == IDCANCEL)
		return;

	SectionSymbolDrawRun();
}

BOOL InitSectionSymbolDrawCFG()
{
	if ((m_pSectionSymbolDrawCFG = new CSectionSymbolDrawCFG()) == NULL) {
		AfxMessageBox(_T("메모리가 부족합니다."));    
		return FALSE;
	}

	/////////////////////////////////////////////////////////////////////////
	// 초기 설정을 한다.
	/////////////////////////////////////////////////////////////////////////		
	CString szTemp;

	// 유형
	m_pSectionSymbolDrawCFG->setType(CSectionSymbolDrawCFG::kSectionSymbolType1);
	
	// Section Number
	m_pSectionSymbolDrawCFG->setSectionNum(_T("1"));

	// Section Code
	m_pSectionSymbolDrawCFG->setSectionCode(_T("A"));

	// Section No
	m_pSectionSymbolDrawCFG->setSectionNo(_T("01"));

	// 문자 유형
	m_pSectionSymbolDrawCFG->setTextStyle(_T("HGTXT"));
	m_pSectionSymbolDrawCFG->setTextHeight(3);
	
	// 심볼 레이어	
//	szTemp.Format("%s", setlayer("C19"));
	TCHAR tmp[12];   
	setlayer(_T("C19"), tmp);   
	szTemp.Format(tmp);

	m_pSectionSymbolDrawCFG->setSymLayer(szTemp);
	m_pSectionSymbolDrawCFG->setSymColor(rxDefs::kByLayer);

	// 문자  레이어	
//	szTemp.Format("%s", setlayer("C17"));
	setlayer(_T("C17"), tmp);   
	szTemp.Format(tmp);
	m_pSectionSymbolDrawCFG->setTxtLayer(szTemp);
	m_pSectionSymbolDrawCFG->setTxtColor(rxDefs::kByLayer);

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CSectionSymbolDrawDlg dialog


CSectionSymbolDrawDlg::CSectionSymbolDrawDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSectionSymbolDrawDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSectionSymbolDrawDlg)
	m_nType = m_pSectionSymbolDrawCFG->getType();
	//}}AFX_DATA_INIT
}


void CSectionSymbolDrawDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSectionSymbolDrawDlg)
	DDX_Radio(pDX, IDC_SED_SYMBOL1, m_nType);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSectionSymbolDrawDlg, CDialog)
	//{{AFX_MSG_MAP(CSectionSymbolDrawDlg)
	ON_EN_CHANGE(IDC_SED_NUM, OnChangeSedNum)
	ON_EN_CHANGE(IDC_SED_CODE, OnChangeSedCode)
	ON_EN_CHANGE(IDC_SED_NO, OnChangeSedNo)
	ON_EN_CHANGE(IDC_SED_TEXT_HEIGHT, OnChangeSedTextHeight)
	ON_CBN_SELCHANGE(IDC_SED_TEXT_STYLE, OnSelchangeSedTextStyle)
	ON_CBN_SELCHANGE(IDC_SED_TXT_LAYER, OnSelchangeSedTxtLayer)
	ON_BN_CLICKED(IDC_SED_TXT_COLOR, OnSedTxtColor)
	ON_CBN_SELCHANGE(IDC_SED_SYM_LAYER, OnSelchangeSedSymLayer)
	ON_BN_CLICKED(IDC_SED_SYM_COLOR, OnSedSymColor)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSectionSymbolDrawDlg message handlers

BOOL CSectionSymbolDrawDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	if (!InitImage())
		return FALSE;

	if (!InitOption())
		return FALSE;

	if (!InitStyle())
		return FALSE;

	if (!InitLayerColor())
		return FALSE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CSectionSymbolDrawDlg::InitImage() 
{
	UINT nID[8] = { IDC_SED_SYMBOL1, IDC_SED_SYMBOL2, IDC_SED_SYMBOL3,
		IDC_SED_SYMBOL4, IDC_SED_SYMBOL5, IDC_SED_SYMBOL6,
		IDC_SED_SYMBOL7, IDC_SED_SYMBOL8 };
	UINT rID[8] = { IDB_SED_SYMBOL1, IDB_SED_SYMBOL2,  IDB_SED_SYMBOL3,
		IDB_SED_SYMBOL4, IDB_SED_SYMBOL5, IDB_SED_SYMBOL6,
		IDB_SED_SYMBOL7, IDB_SED_SYMBOL8 };
	
	for (int i = 0; i < 8; i++) {
		m_Type[i].SetInfo(nID[i], this, rID[i], TRUE);
	}

	UpdateData(FALSE);

	return TRUE;
}

BOOL CSectionSymbolDrawDlg::InitOption() 
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SED_NUM);
	if (!pEdit)
		return FALSE;
	pEdit->SetWindowText((LPCTSTR)m_pSectionSymbolDrawCFG->getSectionNum());

	pEdit = (CEdit*)GetDlgItem(IDC_SED_CODE);
	if (!pEdit)
		return FALSE;
	pEdit->SetWindowText((LPCTSTR)m_pSectionSymbolDrawCFG->getSectionCode());

	pEdit = (CEdit*)GetDlgItem(IDC_SED_NO);
	if (!pEdit)
		return FALSE;
	pEdit->SetWindowText((LPCTSTR)m_pSectionSymbolDrawCFG->getSectionNo());

	return TRUE;
}

BOOL CSectionSymbolDrawDlg::InitStyle() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SED_TEXT_STYLE);
	if (!pCombo) 
		return FALSE;

	CString szTemp;
	rxSortedStrList styleList;
	rxSymTbl::iterateTextStyleTable(styleList);
	rxStrListIterator styleIter(styleList);
	for( ;!styleIter.done();styleIter.next()) {
		szTemp = styleIter.item();
		pCombo->AddString((LPCTSTR)szTemp);
	}
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pSectionSymbolDrawCFG->getTextStyle());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
//-- by iknow... 2005.12.20 --// 문자열 비어 있는경우 에러발생 방지.
	else
		pCombo->SetCurSel(0);
	OnSelchangeSedTextStyle();
//

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SED_TEXT_HEIGHT);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), (int)m_pSectionSymbolDrawCFG->getTextHeight());   
	pEdit->SetWindowText((LPCTSTR)szTemp);
	
	return TRUE;
}

BOOL CSectionSymbolDrawDlg::InitLayerColor() 
{
	rxSortedStrList layerList;
	rxSymTbl::iterateLayerTable(layerList);
	
	rxStrListIterator symIter(layerList);
	rxStrListIterator txtIter(layerList);
	
	int nPos;
	Adesk::UInt16 nColor, nSymColor, nTxtColor;
	CString szTemp;

	//  심볼 레이어를 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SED_SYM_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!symIter.done();symIter.next())
		pCombo->AddString((LPCTSTR)symIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pSectionSymbolDrawCFG->getSymLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);
	
	// 심볼 색상을 설정한다.
	nSymColor = m_pSectionSymbolDrawCFG->getSymColor();
	nColor = nSymColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pSectionSymbolDrawCFG->getSymLayer()) : nSymColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_SymColor.Attach(IDC_SED_SYM_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SED_SYM_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pSectionSymbolDrawCFG->getSymColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	//  문자 레이어를 설정한다.
	pCombo = (CComboBox*)GetDlgItem(IDC_SED_TXT_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!txtIter.done();txtIter.next())
		pCombo->AddString((LPCTSTR)txtIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pSectionSymbolDrawCFG->getTxtLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);
	
	// 문자 색상을 설정한다.
	nTxtColor = m_pSectionSymbolDrawCFG->getTxtColor();
	nColor = nTxtColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pSectionSymbolDrawCFG->getTxtLayer()) : nTxtColor;
	rgbColor = acedGetRGB(nColor);
	m_TxtColor.Attach(IDC_SED_TXT_COLOR, this, rgbColor);

	pStatic = (CStatic*)GetDlgItem(IDC_SED_TXT_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pSectionSymbolDrawCFG->getTxtColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

void CSectionSymbolDrawDlg::OnChangeSedNum() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SED_NUM);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	m_pSectionSymbolDrawCFG->setSectionNum(szTemp);
}

void CSectionSymbolDrawDlg::OnChangeSedCode() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SED_CODE);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	m_pSectionSymbolDrawCFG->setSectionCode(szTemp);
}

void CSectionSymbolDrawDlg::OnChangeSedNo() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SED_NO);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	m_pSectionSymbolDrawCFG->setSectionNo(szTemp);	
}

void CSectionSymbolDrawDlg::OnChangeSedTextHeight() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SED_TEXT_HEIGHT);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	Adesk::UInt16 nTextHeight = (Adesk::UInt16)_ttoi((LPCTSTR)szTemp);   
	m_pSectionSymbolDrawCFG->setTextHeight(nTextHeight);
}

void CSectionSymbolDrawDlg::OnSelchangeSedTextStyle() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SED_TEXT_STYLE);
	if (pCombo == NULL) return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);
		m_pSectionSymbolDrawCFG->setTextStyle(szTemp);
	}
}

void CSectionSymbolDrawDlg::OnSelchangeSedTxtLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SED_TXT_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pSectionSymbolDrawCFG->setTxtLayer(szTemp);	

		m_pSectionSymbolDrawCFG->setTxtColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pSectionSymbolDrawCFG->getTxtLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_TxtColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SED_TXT_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pSectionSymbolDrawCFG->getTxtColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CSectionSymbolDrawDlg::OnSedTxtColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nTxtColor;

	nTxtColor = m_pSectionSymbolDrawCFG->getTxtColor();
	nColor = nTxtColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nTxtColor;
	curColor = nTxtColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pSectionSymbolDrawCFG->getTxtLayer()) : nTxtColor;
	if (acedSetColorDialog(nColor, kTrue, curColor)) {
		m_pSectionSymbolDrawCFG->setTxtColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pSectionSymbolDrawCFG->getTxtLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_TxtColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SED_TXT_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pSectionSymbolDrawCFG->getTxtColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CSectionSymbolDrawDlg::OnSelchangeSedSymLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SED_SYM_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pSectionSymbolDrawCFG->setSymLayer(szTemp);	

		m_pSectionSymbolDrawCFG->setSymColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pSectionSymbolDrawCFG->getSymLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SymColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SED_SYM_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pSectionSymbolDrawCFG->getSymColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}	
}

void CSectionSymbolDrawDlg::OnSedSymColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nSymColor;

	nSymColor = m_pSectionSymbolDrawCFG->getSymColor();
	nColor = nSymColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nSymColor;
	curColor = nSymColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pSectionSymbolDrawCFG->getSymLayer()) : nSymColor;
	if (acedSetColorDialog(nColor, kTrue, curColor)) {
		m_pSectionSymbolDrawCFG->setSymColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pSectionSymbolDrawCFG->getSymLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SymColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SED_SYM_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pSectionSymbolDrawCFG->getSymColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CSectionSymbolDrawDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	m_pSectionSymbolDrawCFG->setType(m_nType);
	
	CDialog::OnOK();
}
