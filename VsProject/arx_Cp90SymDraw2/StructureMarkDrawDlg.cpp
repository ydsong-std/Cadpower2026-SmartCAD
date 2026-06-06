// StructureMarkDrawDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "rxLib.h"
//#include "AcExtensionModule.h"	//modified by iknow
//#include "ResourceHelper.h"	

#include "StructureMarkDrawCFG.h"
#include "StructureMarkDrawDlg.h"

/////////////////////////////////////////////////////////////////////////
// CADPower 8.0 Plus
/////////////////////////////////////////////////////////////////////////
#include "header.h"
//#include "common.h"

CStructureMarkDrawCFG* m_pStructureMarkDrawCFG = NULL;
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

BOOL InitStructureMarkDrawCFG();

extern void
StructureMarkDrawRun(void);

void StructureMarkDrawProc(void)
{
	if (m_pStructureMarkDrawCFG == NULL) {
		if (!InitStructureMarkDrawCFG())
			return;
	}

	CAcModuleResourceOverride thisResource;	// modified by iknow
//	CTemporaryResourceOverride thisResource;
	CStructureMarkDrawDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if (dlg.DoModal() == IDCANCEL)
		return;

	StructureMarkDrawRun();
}

BOOL InitStructureMarkDrawCFG()
{
	if ((m_pStructureMarkDrawCFG = new CStructureMarkDrawCFG()) == NULL) {
		AfxMessageBox(_T("메모리가 부족합니다."));  
		return FALSE;
	}

	/////////////////////////////////////////////////////////////////////////
	// 초기 설정을 한다.
	/////////////////////////////////////////////////////////////////////////		
	CString szTemp;

	// 유형1
	m_pStructureMarkDrawCFG->setType(CStructureMarkDrawCFG::kStructureMarkType1);

	// 유형2
	m_pStructureMarkDrawCFG->setSubType(CStructureMarkDrawCFG::kStructureMarkSubType1);
	
	// Group Number
	m_pStructureMarkDrawCFG->setGroup(TRUE);

	// 문자 유형
	m_pStructureMarkDrawCFG->setTextStyle(_T("HGTXT"));
	m_pStructureMarkDrawCFG->setTextHeight(3);
	
	// 심볼 레이어	
//	szTemp.Format("%s", setlayer("C19"));
	TCHAR tmp[12];  
	setlayer(_T("C19"), tmp);  
	szTemp.Format(tmp);

	m_pStructureMarkDrawCFG->setSymLayer(szTemp);
	m_pStructureMarkDrawCFG->setSymColor(rxDefs::kByLayer);

	// 문자  레이어	
//	szTemp.Format("%s", setlayer("C17"));
	setlayer(_T("C19"), tmp);  
	szTemp.Format(tmp);

	m_pStructureMarkDrawCFG->setTxtLayer(szTemp);
	m_pStructureMarkDrawCFG->setTxtColor(rxDefs::kByLayer);

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CStructureMarkDrawDlg dialog


CStructureMarkDrawDlg::CStructureMarkDrawDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CStructureMarkDrawDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CStructureMarkDrawDlg)
	m_nType = m_pStructureMarkDrawCFG->getType();
	m_nSubType = m_pStructureMarkDrawCFG->getSubType();
	m_bGroup = m_pStructureMarkDrawCFG->getGroup();
	//}}AFX_DATA_INIT
}


void CStructureMarkDrawDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CStructureMarkDrawDlg)
	DDX_Radio(pDX, IDC_SMS_SYMBOL1, m_nType);
	DDX_Radio(pDX, IDC_SMS_SUB_SYMBOL1, m_nSubType);
	DDX_Check(pDX, IDC_SMS_GROUP, m_bGroup);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CStructureMarkDrawDlg, CDialog)
	//{{AFX_MSG_MAP(CStructureMarkDrawDlg)
	ON_CBN_SELCHANGE(IDC_SMS_SYM_LAYER, OnSelchangeSmsSymLayer)
	ON_BN_CLICKED(IDC_SMS_SYM_COLOR, OnSmsSymColor)
	ON_CBN_SELCHANGE(IDC_SMS_TXT_LAYER, OnSelchangeSmsTxtLayer)
	ON_BN_CLICKED(IDC_SMS_TXT_COLOR, OnSmsTxtColor)
	ON_EN_CHANGE(IDC_SMS_TEXT_HEIGHT, OnChangeSmsTextHeight)
	ON_CBN_SELCHANGE(IDC_SMS_TEXT_STYLE, OnSelchangeSmsTextStyle)
	ON_BN_CLICKED(IDC_SMS_SUB_SYMBOL1, OnSmsSubSymbol1)
	ON_BN_CLICKED(IDC_SMS_SUB_SYMBOL2, OnSmsSubSymbol2)
	ON_BN_CLICKED(IDC_SMS_SUB_SYMBOL3, OnSmsSubSymbol3)
	ON_BN_CLICKED(IDC_SMS_SUB_SYMBOL4, OnSmsSubSymbol4)
	ON_BN_CLICKED(IDC_SMS_SUB_SYMBOL5, OnSmsSubSymbol5)
	ON_BN_CLICKED(IDC_SMS_SUB_SYMBOL6, OnSmsSubSymbol6)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStructureMarkDrawDlg message handlers

BOOL CStructureMarkDrawDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	if (!InitImage())
		return FALSE;

	if (!InitSubImage())
		return FALSE;

	if (!InitStyle())
		return FALSE;

	if (!InitLayerColor())
		return FALSE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CStructureMarkDrawDlg::InitImage()
{
	UINT nID[6] = { IDC_SMS_SYMBOL1, IDC_SMS_SYMBOL2, 
		IDC_SMS_SYMBOL3, IDC_SMS_SYMBOL4,
		IDC_SMS_SYMBOL5, IDC_SMS_SYMBOL6 };
	UINT ID1[6] = { IDB_SMS_B1, IDB_SMS_C1, IDB_SMS_F1,
		IDB_SMS_G1, IDB_SMS_S1, IDB_SMS_W1 };
	UINT ID2[6] = { IDB_SMS_B2, IDB_SMS_C2, IDB_SMS_F2,
		IDB_SMS_G2, IDB_SMS_S2, IDB_SMS_W2 };
	UINT ID3[6] = { IDB_SMS_B3, IDB_SMS_C3, IDB_SMS_F3,
		IDB_SMS_G3, IDB_SMS_S3, IDB_SMS_W3 };
	UINT ID4[6] = { IDB_SMS_B4, IDB_SMS_C4, IDB_SMS_F4,
		IDB_SMS_G4, IDB_SMS_S4, IDB_SMS_W4 };
	UINT ID5[6] = { IDB_SMS_B5, IDB_SMS_C5, IDB_SMS_F5,
		IDB_SMS_G5, IDB_SMS_S5, IDB_SMS_W5 };
	UINT ID6[6] = { IDB_SMS_B6, IDB_SMS_C6, IDB_SMS_F6,
		IDB_SMS_G6, IDB_SMS_S6, IDB_SMS_W6 };

	int i;
	switch(m_nSubType) {
	// B Type
	case 0:
		for(i = 0; i < 6; i++) 
			m_Type[i].SetInfo(nID[i], this, ID1[i], TRUE);		
		break;
	// C Type
	case 1:
		for(i = 0; i < 6; i++) 
			m_Type[i].SetInfo(nID[i], this, ID2[i], TRUE);		
		break;
	// F Type
	case 2:
		for(i = 0; i < 6; i++) 
			m_Type[i].SetInfo(nID[i], this, ID3[i], TRUE);		
		break;
	// G Type
	case 3:
		for(i = 0; i < 6; i++) 
			m_Type[i].SetInfo(nID[i], this, ID4[i], TRUE);		
		break;
	// S Type
	case 4:
		for(i = 0; i < 6; i++) 
			m_Type[i].SetInfo(nID[i], this, ID5[i], TRUE);		
		break;
	// W Type
	case 5:
		for(i = 0; i < 6; i++) 
			m_Type[i].SetInfo(nID[i], this, ID6[i], TRUE);		
		break;
	}

	UpdateData(FALSE);

	return TRUE;
}

BOOL CStructureMarkDrawDlg::InitSubImage()
{
	UINT nID[6] = { IDC_SMS_SUB_SYMBOL1, IDC_SMS_SUB_SYMBOL2, 
		IDC_SMS_SUB_SYMBOL3, IDC_SMS_SUB_SYMBOL4,
		IDC_SMS_SUB_SYMBOL5, IDC_SMS_SUB_SYMBOL6 };
	UINT rID[6] = { IDB_SMS_SUB_SYMBOL1, IDB_SMS_SUB_SYMBOL2,  
		IDB_SMS_SUB_SYMBOL3, IDB_SMS_SUB_SYMBOL4,
		IDB_SMS_SUB_SYMBOL5, IDB_SMS_SUB_SYMBOL6 };
	
	for (int i = 0; i < 6; i++) {
		m_SubType[i].SetInfo(nID[i], this, rID[i], TRUE);
	}

	UpdateData(FALSE);

	return TRUE;
}

BOOL CStructureMarkDrawDlg::InitStyle()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SMS_TEXT_STYLE);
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
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pStructureMarkDrawCFG->getTextStyle());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
//-- by iknow... 2005.12.20 --// 문자열 비어 있는경우 에러발생 방지.
	else
		pCombo->SetCurSel(0);
	OnSelchangeSmsTextStyle();
//

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SMS_TEXT_HEIGHT);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), (int)m_pStructureMarkDrawCFG->getTextHeight());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CStructureMarkDrawDlg::InitLayerColor()
{
	rxSortedStrList layerList;
	rxSymTbl::iterateLayerTable(layerList);
	
	rxStrListIterator symIter(layerList);
	rxStrListIterator txtIter(layerList);
	
	int nPos;
	Adesk::UInt16 nColor, nSymColor, nTxtColor;
	CString szTemp;

	//  심볼 레이어를 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SMS_SYM_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!symIter.done();symIter.next())
		pCombo->AddString((LPCTSTR)symIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pStructureMarkDrawCFG->getSymLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);
	
	// 심볼 색상을 설정한다.
	nSymColor = m_pStructureMarkDrawCFG->getSymColor();
	nColor = nSymColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pStructureMarkDrawCFG->getSymLayer()) : nSymColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_SymColor.Attach(IDC_SMS_SYM_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SMS_SYM_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pStructureMarkDrawCFG->getSymColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	//  문자 레이어를 설정한다.
	pCombo = (CComboBox*)GetDlgItem(IDC_SMS_TXT_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!txtIter.done();txtIter.next())
		pCombo->AddString((LPCTSTR)txtIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pStructureMarkDrawCFG->getTxtLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);
	
	// 문자 색상을 설정한다.
	nTxtColor = m_pStructureMarkDrawCFG->getTxtColor();
	nColor = nTxtColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pStructureMarkDrawCFG->getTxtLayer()) : nTxtColor;
	rgbColor = acedGetRGB(nColor);
	m_TxtColor.Attach(IDC_SMS_TXT_COLOR, this, rgbColor);

	pStatic = (CStatic*)GetDlgItem(IDC_SMS_TXT_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pStructureMarkDrawCFG->getTxtColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

void CStructureMarkDrawDlg::OnSelchangeSmsSymLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SMS_SYM_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pStructureMarkDrawCFG->setSymLayer(szTemp);	

		m_pStructureMarkDrawCFG->setSymColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pStructureMarkDrawCFG->getSymLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SymColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SMS_SYM_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pStructureMarkDrawCFG->getSymColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CStructureMarkDrawDlg::OnSmsSymColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nSymColor;

	nSymColor = m_pStructureMarkDrawCFG->getSymColor();
	nColor = nSymColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nSymColor;
	curColor = nSymColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pStructureMarkDrawCFG->getSymLayer()) : nSymColor;
	if (acedSetColorDialog(nColor, kTrue, curColor)) {
		m_pStructureMarkDrawCFG->setSymColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pStructureMarkDrawCFG->getSymLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SymColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SMS_SYM_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pStructureMarkDrawCFG->getSymColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}	
}

void CStructureMarkDrawDlg::OnSelchangeSmsTxtLayer() 
{
	// TODO: Add your control notification handler code here
		CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SMS_TXT_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pStructureMarkDrawCFG->setTxtLayer(szTemp);	

		m_pStructureMarkDrawCFG->setTxtColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pStructureMarkDrawCFG->getTxtLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_TxtColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SMS_TXT_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pStructureMarkDrawCFG->getTxtColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CStructureMarkDrawDlg::OnSmsTxtColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nTxtColor;

	nTxtColor = m_pStructureMarkDrawCFG->getTxtColor();
	nColor = nTxtColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nTxtColor;
	curColor = nTxtColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pStructureMarkDrawCFG->getTxtLayer()) : nTxtColor;
	if (acedSetColorDialog(nColor, kTrue, curColor)) {
		m_pStructureMarkDrawCFG->setTxtColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pStructureMarkDrawCFG->getTxtLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_TxtColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SMS_TXT_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pStructureMarkDrawCFG->getTxtColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CStructureMarkDrawDlg::OnChangeSmsTextHeight() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SMS_TEXT_HEIGHT);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	Adesk::UInt16 nTextHeight = (Adesk::UInt16)_ttoi((LPCTSTR)szTemp);  
	m_pStructureMarkDrawCFG->setTextHeight(nTextHeight);		
}

void CStructureMarkDrawDlg::OnSelchangeSmsTextStyle() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SMS_TEXT_STYLE);
	if (pCombo == NULL) return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);
		m_pStructureMarkDrawCFG->setTextStyle(szTemp);
	}
}

void CStructureMarkDrawDlg::OnSmsSubSymbol1() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	InitImage();
}

void CStructureMarkDrawDlg::OnSmsSubSymbol2() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	InitImage();
}

void CStructureMarkDrawDlg::OnSmsSubSymbol3() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	InitImage();
}

void CStructureMarkDrawDlg::OnSmsSubSymbol4() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	InitImage();
}

void CStructureMarkDrawDlg::OnSmsSubSymbol5() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	InitImage();
}

void CStructureMarkDrawDlg::OnSmsSubSymbol6() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	InitImage();
}

void CStructureMarkDrawDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	m_pStructureMarkDrawCFG->setType(m_nType);
	m_pStructureMarkDrawCFG->setSubType(m_nSubType);
	m_pStructureMarkDrawCFG->setGroup(m_bGroup);
	
	CDialog::OnOK();
}


