// titlesymboldrawdlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "rxLib.h"
//#include "ResourceHelper.h"	//blocked by iknow

#include "titlesymboldrawcfg.h"
#include "titlesymboldrawdlg.h"

/////////////////////////////////////////////////////////////////////////
// CADPower 8.0 Plus
/////////////////////////////////////////////////////////////////////////
#include "header.h"
//#include "common.h"


CTitleSymbolDrawCFG* m_pTitleSymbolDrawCFG = NULL;
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

BOOL InitTitleSymbolDrawCFG();

extern void
TitleSymbolDrawRun(void);

void TitleSymbolDrawProc(void)
{
	if (m_pTitleSymbolDrawCFG == NULL) {
		if (!InitTitleSymbolDrawCFG())
			return;
	}

	CAcModuleResourceOverride thisResource;	// modified by iknow
//	CTemporaryResourceOverride thisResource;
	CTitleSymbolDrawDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if (dlg.DoModal() == IDCANCEL)
		return;

	TitleSymbolDrawRun();
}

BOOL InitTitleSymbolDrawCFG()
{
	if ((m_pTitleSymbolDrawCFG = new CTitleSymbolDrawCFG()) == NULL) {
		AfxMessageBox(_T("메모리가 부족합니다."));  
		return FALSE;
	}

	/////////////////////////////////////////////////////////////////////////
	// 초기 설정을 한다.
	/////////////////////////////////////////////////////////////////////////		
	CString szTemp;

	// 유형
	m_pTitleSymbolDrawCFG->setType(CTitleSymbolDrawCFG::kTitleSymbolType1);
	
	// 원의 직경
	m_pTitleSymbolDrawCFG->setDiameter(16);
	
	// 도면 코드
	m_pTitleSymbolDrawCFG->setDrawingCode(_T("A"));
	
	// 도면 번호
	m_pTitleSymbolDrawCFG->setDrawingNum(_T("1"));
	
	// 도면 이름
//-- by iknow... 2005.12.20 --//
	m_pTitleSymbolDrawCFG->setDrawingName(_T("1'st FLOOR PLAN"));
//	m_pTitleSymbolDrawCFG->setDrawingName(_T("CADPower 9.0"));	
//	
	// 문자
	m_pTitleSymbolDrawCFG->setTextStyle(_T("HGTXT"));
	m_pTitleSymbolDrawCFG->setTextHeight(6);
	
	// 레이어	
	//szTemp.Format("%s", setlayer("C19"));
	TCHAR tmp[12];  
	setlayer(_T("C19"), tmp);  
	szTemp.Format(tmp);

	m_pTitleSymbolDrawCFG->setSymLayer(szTemp);
	m_pTitleSymbolDrawCFG->setSymColor(rxDefs::kByLayer);
	
//	szTemp.Format("%s", setlayer("C17"));
	setlayer(_T("C19"), tmp);  
	szTemp.Format(tmp);

	m_pTitleSymbolDrawCFG->setTxtLayer(szTemp);
	m_pTitleSymbolDrawCFG->setTxtColor(rxDefs::kByLayer);

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CTitleSymbolDrawDlg dialog


CTitleSymbolDrawDlg::CTitleSymbolDrawDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTitleSymbolDrawDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTitleSymbolDrawDlg)
	m_nType = m_pTitleSymbolDrawCFG->getType();
	//}}AFX_DATA_INIT
}


void CTitleSymbolDrawDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTitleSymbolDrawDlg)
	DDX_Radio(pDX, IDC_TIT_SYMBOL1, m_nType);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTitleSymbolDrawDlg, CDialog)
	//{{AFX_MSG_MAP(CTitleSymbolDrawDlg)
	ON_CBN_SELCHANGE(IDC_TIT_STYLE_LIST, OnSelchangeTitStyleList)
	ON_EN_CHANGE(IDC_TIT_TEXT_HEIGHT, OnChangeTitTextHeight)
	ON_EN_CHANGE(IDC_TIT_CIRCLE_DIAMETER, OnChangeTitCircleDiameter)
	ON_EN_CHANGE(IDC_TIT_DRAWING_CODE, OnChangeTitDrawingCode)
	ON_EN_CHANGE(IDC_TIT_DRAWING_NUM, OnChangeTitDrawingNum)
	ON_EN_CHANGE(IDC_TIT_DRAWING_NAME, OnChangeTitDrawingName)
	ON_CBN_SELCHANGE(IDC_TIT_SYMBOL_LAYER, OnSelchangeTitSymbolLayer)
	ON_BN_CLICKED(IDC_TIT_SYMBOL_COLOR, OnTitSymbolColor)
	ON_CBN_SELCHANGE(IDC_TIT_TEXT_LAYER, OnSelchangeTitTextLayer)
	ON_BN_CLICKED(IDC_TIT_TEXT_COLOR, OnTitTextColor)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTitleSymbolDrawDlg message handlers

BOOL CTitleSymbolDrawDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	if (!InitImage())
		return FALSE;

	if (!InitTextStyle())
		return FALSE;

	if (!InitOption())
		return FALSE;

	if (!InitLayerColor())
		return FALSE;

	if (!InitData())
		return FALSE;
		
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CTitleSymbolDrawDlg::InitImage()
{
	UINT nID[3] = { IDC_TIT_SYMBOL1, IDC_TIT_SYMBOL2, IDC_TIT_SYMBOL3 };
	UINT rID[3] = { IDB_TIT_SYMBOL1, IDB_TIT_SYMBOL2,  IDB_TIT_SYMBOL3 };
	_TCHAR *MSG[3] = {_T("타이틀 심볼 유형1"), _T("타이틀 심볼 유형2"),  _T("타이틀 심볼 유형3") };
	
	for (int i = 0; i < 3; i++) {
		m_Type[i].SetInfo(nID[i], this, rID[i], TRUE);
		m_Type[i].SetToolTip((CString)MSG[i]);
	}

	UpdateData(FALSE);
	
	return TRUE;
}

BOOL CTitleSymbolDrawDlg::InitTextStyle()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_TIT_STYLE_LIST);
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
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pTitleSymbolDrawCFG->getTextStyle());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
//-- by iknow... 2005.12.20 --// 문자열 비어 있는경우 에러발생 방지.
	else
		pCombo->SetCurSel(0);
	OnSelchangeTitStyleList();
//

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_TIT_TEXT_HEIGHT);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), (int)m_pTitleSymbolDrawCFG->getTextHeight());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CTitleSymbolDrawDlg::InitOption()
{	
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_TIT_CIRCLE_DIAMETER);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), (int)m_pTitleSymbolDrawCFG->getDiameter());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CTitleSymbolDrawDlg::InitLayerColor()
{
	rxSortedStrList layerList;
	rxSymTbl::iterateLayerTable(layerList);
	
	rxStrListIterator symIter(layerList);
	rxStrListIterator txtIter(layerList);
	
	int nPos;
	Adesk::UInt16 nColor, nSymColor, nTxtColor;
	CString szTemp;

	//  심볼 레이어를 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_TIT_SYMBOL_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!symIter.done();symIter.next())
		pCombo->AddString((LPCTSTR)symIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pTitleSymbolDrawCFG->getSymLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);
	
	// 심볼 색상을 설정한다.
	nSymColor = m_pTitleSymbolDrawCFG->getSymColor();
	nColor = nSymColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pTitleSymbolDrawCFG->getSymLayer()) : nSymColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_SymColor.Attach(IDC_TIT_SYMBOL_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_TIT_SYMBOL_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pTitleSymbolDrawCFG->getSymColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	// 문자 레이어를 설정한다.
	pCombo = (CComboBox*)GetDlgItem(IDC_TIT_TEXT_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!txtIter.done();txtIter.next())
		pCombo->AddString((LPCTSTR)txtIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pTitleSymbolDrawCFG->getTxtLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);
	
	// 문자 색상을 설정한다.
	nTxtColor = m_pTitleSymbolDrawCFG->getTxtColor();
	nColor = nTxtColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pTitleSymbolDrawCFG->getTxtLayer()) : nTxtColor;
	rgbColor = acedGetRGB(nColor);
	m_TxtColor.Attach(IDC_TIT_TEXT_COLOR, this, rgbColor);

	pStatic = (CStatic*)GetDlgItem(IDC_TIT_TEXT_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pTitleSymbolDrawCFG->getTxtColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CTitleSymbolDrawDlg::InitData()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_TIT_DRAWING_CODE);
	if (!pEdit)
		return FALSE;
	pEdit->SetWindowText((LPCTSTR)m_pTitleSymbolDrawCFG->getDrawingCode());

	pEdit = (CEdit*)GetDlgItem(IDC_TIT_DRAWING_NUM);
	if (!pEdit)
		return FALSE;
	pEdit->SetWindowText((LPCTSTR)m_pTitleSymbolDrawCFG->getDrawingNum());

	pEdit = (CEdit*)GetDlgItem(IDC_TIT_DRAWING_NAME);
	if (!pEdit)
		return FALSE;
	pEdit->SetWindowText((LPCTSTR)m_pTitleSymbolDrawCFG->getDrawingName());
	
	return TRUE;
}

void CTitleSymbolDrawDlg::OnSelchangeTitStyleList() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_TIT_STYLE_LIST);
	if (pCombo == NULL) return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);
		m_pTitleSymbolDrawCFG->setTextStyle(szTemp);
	}	
}

void CTitleSymbolDrawDlg::OnChangeTitTextHeight() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_TIT_TEXT_HEIGHT);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	Adesk::UInt16 nTextHeight = (Adesk::UInt16)_ttoi((LPCTSTR)szTemp);
	m_pTitleSymbolDrawCFG->setTextHeight(nTextHeight);	  
}

void CTitleSymbolDrawDlg::OnChangeTitCircleDiameter() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_TIT_CIRCLE_DIAMETER);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nDiameter = (int)_ttoi((LPCTSTR)szTemp);  
	m_pTitleSymbolDrawCFG->setDiameter(nDiameter);	
}

void CTitleSymbolDrawDlg::OnChangeTitDrawingCode() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_TIT_DRAWING_CODE);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	m_pTitleSymbolDrawCFG->setDrawingCode(szTemp);	
}

void CTitleSymbolDrawDlg::OnChangeTitDrawingNum() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_TIT_DRAWING_NUM);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	m_pTitleSymbolDrawCFG->setDrawingNum(szTemp);	
}

void CTitleSymbolDrawDlg::OnChangeTitDrawingName() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_TIT_DRAWING_NAME);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	m_pTitleSymbolDrawCFG->setDrawingName(szTemp);	
}

void CTitleSymbolDrawDlg::OnSelchangeTitSymbolLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_TIT_SYMBOL_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pTitleSymbolDrawCFG->setSymLayer(szTemp);	

		m_pTitleSymbolDrawCFG->setSymColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pTitleSymbolDrawCFG->getSymLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SymColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_TIT_SYMBOL_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pTitleSymbolDrawCFG->getSymColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}	
}

void CTitleSymbolDrawDlg::OnTitSymbolColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nSymColor;

	nSymColor = m_pTitleSymbolDrawCFG->getSymColor();
	nColor = nSymColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nSymColor;
	curColor = nSymColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pTitleSymbolDrawCFG->getSymLayer()) : nSymColor;
	if (acedSetColorDialog(nColor, kTrue, curColor)) {
		m_pTitleSymbolDrawCFG->setSymColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pTitleSymbolDrawCFG->getSymLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SymColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_TIT_SYMBOL_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pTitleSymbolDrawCFG->getSymColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CTitleSymbolDrawDlg::OnSelchangeTitTextLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_TIT_TEXT_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pTitleSymbolDrawCFG->setTxtLayer(szTemp);	

		m_pTitleSymbolDrawCFG->setTxtColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pTitleSymbolDrawCFG->getTxtLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_TxtColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_TIT_TEXT_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pTitleSymbolDrawCFG->getTxtColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CTitleSymbolDrawDlg::OnTitTextColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nTxtColor;

	nTxtColor = m_pTitleSymbolDrawCFG->getTxtColor();
	nColor = nTxtColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nTxtColor;
	curColor = nTxtColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pTitleSymbolDrawCFG->getTxtLayer()) : nTxtColor;
	if (acedSetColorDialog(nColor, kTrue, curColor)) {
		m_pTitleSymbolDrawCFG->setTxtColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pTitleSymbolDrawCFG->getTxtLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_TxtColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_TIT_TEXT_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pTitleSymbolDrawCFG->getTxtColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CTitleSymbolDrawDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	m_pTitleSymbolDrawCFG->setType(m_nType);
	
	CDialog::OnOK();
}
