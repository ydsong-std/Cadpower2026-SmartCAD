// ElevationSymbolDrawDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "rxLib.h"
//#include "AcExtensionModule.h"	//modified by iknow
//#include "ResourceHelper.h"	


#include "ElevationSymbolDrawCFG.h"
#include "ElevationSymbolDrawDlg.h"

/////////////////////////////////////////////////////////////////////////
// CADPower 8.0 Plus
/////////////////////////////////////////////////////////////////////////
#include "header.h"
//#include "common.h"



CElevationSymbolDrawCFG* m_pElevationSymbolDrawCFG = NULL;

#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

BOOL InitElevationSymbolDrawCFG();

extern void
ElevationSymbolDrawRun(void);

void ElevationSymbolDrawProc(void)
{
	if (m_pElevationSymbolDrawCFG == NULL) {
		if (!InitElevationSymbolDrawCFG())
			return;
	}

	CAcModuleResourceOverride thisResource;	// modified by iknow
//	CTemporaryResourceOverride thisResource;
	CElevationSymbolDrawDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if (dlg.DoModal() == IDCANCEL)
		return;

	ElevationSymbolDrawRun();
}

BOOL InitElevationSymbolDrawCFG()
{
	if ((m_pElevationSymbolDrawCFG = new CElevationSymbolDrawCFG()) == NULL) {
		AfxMessageBox(_T("메모리가 부족합니다."));  
		return FALSE;
	}

	/////////////////////////////////////////////////////////////////////////
	// 초기 설정을 한다.
	/////////////////////////////////////////////////////////////////////////		
	CString szTemp;

	// 유형
	m_pElevationSymbolDrawCFG->setType(CElevationSymbolDrawCFG::kElevationSymbolType1);
	
	// Symbol Fill On & Off
	m_pElevationSymbolDrawCFG->setFill(TRUE);

	// Diameter
	m_pElevationSymbolDrawCFG->setDiameter(4);
	
	// 문자 유형
	m_pElevationSymbolDrawCFG->setTextStyle(_T("HGTXT"));  
	m_pElevationSymbolDrawCFG->setTextHeight(3);
	
	// 심볼 레이어	
	//szTemp.Format("%s", setlayer("C19"));
	TCHAR tmp[12];
	setlayer(_T("C19"), tmp);  
	szTemp.Format(tmp);

	m_pElevationSymbolDrawCFG->setSymLayer(szTemp);
	m_pElevationSymbolDrawCFG->setSymColor(rxDefs::kByLayer);

	// 문자  레이어	
	//szTemp.Format("%s", setlayer("C17"));
	setlayer(_T("C17"), tmp);  
	szTemp.Format(tmp);


	m_pElevationSymbolDrawCFG->setTxtLayer(szTemp);
	m_pElevationSymbolDrawCFG->setTxtColor(rxDefs::kByLayer);

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CElevationSymbolDrawDlg dialog


CElevationSymbolDrawDlg::CElevationSymbolDrawDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CElevationSymbolDrawDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CElevationSymbolDrawDlg)
	m_nType = m_pElevationSymbolDrawCFG->getType();
	m_bFill = m_pElevationSymbolDrawCFG->getFill();
	//}}AFX_DATA_INIT
}


void CElevationSymbolDrawDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CElevationSymbolDrawDlg)
	DDX_Radio(pDX, IDC_ESD_SYMBOL1, m_nType);
	DDX_Check(pDX, IDC_ESD_FILL, m_bFill);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CElevationSymbolDrawDlg, CDialog)
	//{{AFX_MSG_MAP(CElevationSymbolDrawDlg)
	ON_EN_CHANGE(IDC_ESD_DIAMETER, OnChangeEsdDiameter)
	ON_EN_CHANGE(IDC_ESD_TEXT_HEIGHT, OnChangeEsdTextHeight)
	ON_CBN_SELCHANGE(IDC_ESD_TEXT_STYLE, OnSelchangeEsdTextStyle)
	ON_CBN_SELCHANGE(IDC_ESD_SYM_LAYER, OnSelchangeEsdSymLayer)
	ON_BN_CLICKED(IDC_ESD_SYM_COLOR, OnEsdSymColor)
	ON_CBN_SELCHANGE(IDC_ESD_TXT_LAYER, OnSelchangeEsdTxtLayer)
	ON_BN_CLICKED(IDC_ESD_TXT_COLOR, OnEsdTxtColor)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CElevationSymbolDrawDlg message handlers

BOOL CElevationSymbolDrawDlg::OnInitDialog() 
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

BOOL CElevationSymbolDrawDlg::InitImage() 
{
	UINT nID[4] = { IDC_ESD_SYMBOL1, IDC_ESD_SYMBOL2, 
		IDC_ESD_SYMBOL3, IDC_ESD_SYMBOL4 };
	UINT rID[4] = { IDB_ESD_SYMBOL1, IDB_ESD_SYMBOL2,  
		IDB_ESD_SYMBOL3, IDB_ESD_SYMBOL4 };
	
	for (int i = 0; i < 4; i++) {
		m_Type[i].SetInfo(nID[i], this, rID[i], TRUE);
	}

	UpdateData(FALSE);

	return TRUE;
}

BOOL CElevationSymbolDrawDlg::InitOption() 
{
	CString szTemp;
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_ESD_DIAMETER);
	if (!pEdit)
		return FALSE;	
	szTemp.Format(_T("%d"), m_pElevationSymbolDrawCFG->getDiameter());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CElevationSymbolDrawDlg::InitStyle() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_ESD_TEXT_STYLE);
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
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pElevationSymbolDrawCFG->getTextStyle());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
//-- by iknow... 2005.12.20 --// 문자열 비어 있는경우 에러발생 방지.
	else
		pCombo->SetCurSel(0);
	OnSelchangeEsdTextStyle();
//

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_ESD_TEXT_HEIGHT);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), (int)m_pElevationSymbolDrawCFG->getTextHeight());  
	pEdit->SetWindowText((LPCTSTR)szTemp);
	
	return TRUE;
}

BOOL CElevationSymbolDrawDlg::InitLayerColor() 
{
	rxSortedStrList layerList;
	rxSymTbl::iterateLayerTable(layerList);
	
	rxStrListIterator symIter(layerList);
	rxStrListIterator txtIter(layerList);
	
	int nPos;
	Adesk::UInt16 nColor, nSymColor, nTxtColor;
	CString szTemp;

	//  심볼 레이어를 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_ESD_SYM_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!symIter.done();symIter.next())
		pCombo->AddString((LPCTSTR)symIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pElevationSymbolDrawCFG->getSymLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);
	
	// 심볼 색상을 설정한다.
	nSymColor = m_pElevationSymbolDrawCFG->getSymColor();
	nColor = nSymColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pElevationSymbolDrawCFG->getSymLayer()) : nSymColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_SymColor.Attach(IDC_ESD_SYM_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_ESD_SYM_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pElevationSymbolDrawCFG->getSymColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	//  문자 레이어를 설정한다.
	pCombo = (CComboBox*)GetDlgItem(IDC_ESD_TXT_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!txtIter.done();txtIter.next())
		pCombo->AddString((LPCTSTR)txtIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pElevationSymbolDrawCFG->getTxtLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);
	
	// 문자 색상을 설정한다.
	nTxtColor = m_pElevationSymbolDrawCFG->getTxtColor();
	nColor = nTxtColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pElevationSymbolDrawCFG->getTxtLayer()) : nTxtColor;
	rgbColor = acedGetRGB(nColor);
	m_TxtColor.Attach(IDC_ESD_TXT_COLOR, this, rgbColor);

	pStatic = (CStatic*)GetDlgItem(IDC_ESD_TXT_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pElevationSymbolDrawCFG->getTxtColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

void CElevationSymbolDrawDlg::OnChangeEsdDiameter() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_ESD_DIAMETER);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	m_pElevationSymbolDrawCFG->setDiameter(_ttoi((LPCTSTR)szTemp));  
}

void CElevationSymbolDrawDlg::OnChangeEsdTextHeight() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_ESD_TEXT_HEIGHT);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	Adesk::UInt16 nTextHeight = (Adesk::UInt16)_ttoi((LPCTSTR)szTemp);  
	m_pElevationSymbolDrawCFG->setTextHeight(nTextHeight);	
}

void CElevationSymbolDrawDlg::OnSelchangeEsdTextStyle() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_ESD_TEXT_STYLE);
	if (pCombo == NULL) return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);
		m_pElevationSymbolDrawCFG->setTextStyle(szTemp);
	}
}

void CElevationSymbolDrawDlg::OnSelchangeEsdSymLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_ESD_SYM_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pElevationSymbolDrawCFG->setSymLayer(szTemp);	

		m_pElevationSymbolDrawCFG->setSymColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pElevationSymbolDrawCFG->getSymLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SymColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_ESD_SYM_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pElevationSymbolDrawCFG->getSymColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}		
}

void CElevationSymbolDrawDlg::OnEsdSymColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nSymColor;

	nSymColor = m_pElevationSymbolDrawCFG->getSymColor();
	nColor = nSymColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nSymColor;
	curColor = nSymColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pElevationSymbolDrawCFG->getSymLayer()) : nSymColor;
	if (acedSetColorDialog(nColor, kTrue, curColor)) {
		m_pElevationSymbolDrawCFG->setSymColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pElevationSymbolDrawCFG->getSymLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SymColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_ESD_SYM_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pElevationSymbolDrawCFG->getSymColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CElevationSymbolDrawDlg::OnSelchangeEsdTxtLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_ESD_TXT_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pElevationSymbolDrawCFG->setTxtLayer(szTemp);	

		m_pElevationSymbolDrawCFG->setTxtColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pElevationSymbolDrawCFG->getTxtLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_TxtColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_ESD_TXT_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pElevationSymbolDrawCFG->getTxtColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}	
}

void CElevationSymbolDrawDlg::OnEsdTxtColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nTxtColor;

	nTxtColor = m_pElevationSymbolDrawCFG->getTxtColor();
	nColor = nTxtColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nTxtColor;
	curColor = nTxtColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pElevationSymbolDrawCFG->getTxtLayer()) : nTxtColor;
	if (acedSetColorDialog(nColor, kTrue, curColor)) {
		m_pElevationSymbolDrawCFG->setTxtColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pElevationSymbolDrawCFG->getTxtLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_TxtColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_ESD_TXT_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pElevationSymbolDrawCFG->getTxtColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}	
}

void CElevationSymbolDrawDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	m_pElevationSymbolDrawCFG->setType(m_nType);
	m_pElevationSymbolDrawCFG->setFill(m_bFill);
	
	CDialog::OnOK();
}
