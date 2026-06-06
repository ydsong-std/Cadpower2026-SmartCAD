// LineSymbolDrawDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "rxLib.h"
//#include "AcExtensionModule.h"	//modified by iknow
//#include "ResourceHelper.h"	

#include "LineSymbolDrawCFG.h"
#include "LineSymbolDrawDlg.h"

/////////////////////////////////////////////////////////////////////////
// CADPower 8.0 Plus
/////////////////////////////////////////////////////////////////////////
#include "header.h"
//#include "common.h"

CLineSymbolDrawCFG* m_pLineSymbolDrawCFG = NULL;
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

BOOL InitLineSymbolDrawCFG();

extern void
LineSymbolDrawRun(void);

void LineSymbolDrawProc(void)
{
	if (m_pLineSymbolDrawCFG == NULL) {
		if (!InitLineSymbolDrawCFG())
			return;
	}

	CAcModuleResourceOverride thisResource;	// modified by iknow
//	CTemporaryResourceOverride thisResource;
	CLineSymbolDrawDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if (dlg.DoModal() == IDCANCEL)
		return;

	LineSymbolDrawRun();
}

BOOL InitLineSymbolDrawCFG()
{
	if ((m_pLineSymbolDrawCFG = new CLineSymbolDrawCFG()) == NULL) {
		AfxMessageBox(_T("메모리가 부족합니다."));   
		return FALSE;
	}

	/////////////////////////////////////////////////////////////////////////
	// 초기 설정을 한다.
	/////////////////////////////////////////////////////////////////////////		
	CString szTemp;

	// 유형
	m_pLineSymbolDrawCFG->setType(CLineSymbolDrawCFG::kLineSymbolType1);
	
	// 간격 A
	m_pLineSymbolDrawCFG->setDistA(12);

	// 간격 B
	m_pLineSymbolDrawCFG->setDistB(3);

	// 높이 C
	m_pLineSymbolDrawCFG->setDistC(3);

	// 높이 D
	m_pLineSymbolDrawCFG->setDistD(3);
	
	// 레이어	
//	szTemp.Format("%s", setlayer("C19"));
	TCHAR tmp[12];  
	setlayer(_T("C19"), tmp);  
	szTemp.Format(tmp);


	m_pLineSymbolDrawCFG->setSymLayer(szTemp);
	m_pLineSymbolDrawCFG->setSymColor(rxDefs::kByLayer);

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CLineSymbolDrawDlg dialog


CLineSymbolDrawDlg::CLineSymbolDrawDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLineSymbolDrawDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLineSymbolDrawDlg)
	m_nType = m_pLineSymbolDrawCFG->getType();;
	//}}AFX_DATA_INIT
}


void CLineSymbolDrawDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLineSymbolDrawDlg)
	DDX_Radio(pDX, IDC_LSD_IMAGE1, m_nType);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLineSymbolDrawDlg, CDialog)
	//{{AFX_MSG_MAP(CLineSymbolDrawDlg)
	ON_BN_CLICKED(IDC_LSD_IMAGE1, OnLsdImage1)
	ON_BN_CLICKED(IDC_LSD_IMAGE2, OnLsdImage2)
	ON_BN_CLICKED(IDC_LSD_IMAGE3, OnLsdImage3)
	ON_BN_CLICKED(IDC_LSD_IMAGE4, OnLsdImage4)
	ON_BN_CLICKED(IDC_LSD_IMAGE5, OnLsdImage5)
	ON_EN_CHANGE(IDC_LSD_DIST_A, OnChangeLsdDistA)
	ON_EN_CHANGE(IDC_LSD_DIST_B, OnChangeLsdDistB)
	ON_EN_CHANGE(IDC_LSD_DIST_C, OnChangeLsdDistC)
	ON_EN_CHANGE(IDC_LSD_DIST_D, OnChangeLsdDistD)
	ON_CBN_SELCHANGE(IDC_LSD_LAYER, OnSelchangeLsdLayer)
	ON_BN_CLICKED(IDC_LSD_COLOR, OnLsdColor)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLineSymbolDrawDlg message handlers

BOOL CLineSymbolDrawDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.


	// TODO: Add extra initialization here
	if (!InitImage())
		return FALSE;

	if (!InitDist())
		return FALSE;

	if (!InitLayerColor())
		return FALSE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CLineSymbolDrawDlg::InitImage()
{
	UINT nID[5] = { IDC_LSD_IMAGE1, IDC_LSD_IMAGE2, IDC_LSD_IMAGE3,
		IDC_LSD_IMAGE4, IDC_LSD_IMAGE5 };
	UINT rID[5] = { IDB_LSD_SYMBOL1, IDB_LSD_SYMBOL2,  IDB_LSD_SYMBOL3,
		IDB_LSD_SYMBOL4, IDB_LSD_SYMBOL5 };
	
	for (int i = 0; i < 5; i++) {
		m_Type[i].SetInfo(nID[i], this, rID[i], TRUE);
	}

	UpdateData(FALSE);
	
	return TRUE;
}

BOOL CLineSymbolDrawDlg::InitDist()
{
	CString szTemp;
	CEdit* pDistA = (CEdit*)GetDlgItem(IDC_LSD_DIST_A);
	if (!pDistA)
		return FALSE;
	szTemp.Format(_T("%d"), m_pLineSymbolDrawCFG->getDistA());  
	pDistA->SetWindowText((LPCTSTR)szTemp);

	CEdit* pDistB = (CEdit*)GetDlgItem(IDC_LSD_DIST_B);
	if (!pDistB)
		return FALSE;
	szTemp.Format(_T("%d"), m_pLineSymbolDrawCFG->getDistB());  
	pDistB->SetWindowText((LPCTSTR)szTemp);

	CEdit* pDistC = (CEdit*)GetDlgItem(IDC_LSD_DIST_C);
	if (!pDistC)
		return FALSE;
	szTemp.Format(_T("%d"), m_pLineSymbolDrawCFG->getDistC());  
	pDistC->SetWindowText((LPCTSTR)szTemp);

	CEdit* pDistD = (CEdit*)GetDlgItem(IDC_LSD_DIST_D);
	if (!pDistD)
		return FALSE;
	szTemp.Format(_T("%d"), m_pLineSymbolDrawCFG->getDistD());  
	pDistD->SetWindowText((LPCTSTR)szTemp); 

	switch(m_pLineSymbolDrawCFG->getType()) {
	case CLineSymbolDrawCFG::kLineSymbolType1:
	case CLineSymbolDrawCFG::kLineSymbolType2:
	case CLineSymbolDrawCFG::kLineSymbolType3:
	case CLineSymbolDrawCFG::kLineSymbolType5:
		pDistC->EnableWindow(FALSE);
		pDistD->EnableWindow(FALSE);
		break;
	case CLineSymbolDrawCFG::kLineSymbolType4:
		pDistC->EnableWindow();
		pDistD->EnableWindow();
		break;
	}

	return TRUE;
}

BOOL CLineSymbolDrawDlg::InitLayerColor()
{
	rxSortedStrList layerList;
	rxSymTbl::iterateLayerTable(layerList);
	
	rxStrListIterator symIter(layerList);
	
	int nPos;
	Adesk::UInt16 nColor, nSymColor;
	CString szTemp;

	//  심볼 레이어를 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_LSD_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!symIter.done();symIter.next())
		pCombo->AddString((LPCTSTR)symIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pLineSymbolDrawCFG->getSymLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);
	
	// 심볼 색상을 설정한다.
	nSymColor = m_pLineSymbolDrawCFG->getSymColor();
	nColor = nSymColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pLineSymbolDrawCFG->getSymLayer()) : nSymColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_SymColor.Attach(IDC_LSD_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_LSD_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pLineSymbolDrawCFG->getSymColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}


void CLineSymbolDrawDlg::OnLsdImage1() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_pLineSymbolDrawCFG->setType(m_nType);
	
	InitDist();
}

void CLineSymbolDrawDlg::OnLsdImage2() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_pLineSymbolDrawCFG->setType(m_nType);
	
	InitDist();
}

void CLineSymbolDrawDlg::OnLsdImage3() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_pLineSymbolDrawCFG->setType(m_nType);
	
	InitDist();
}

void CLineSymbolDrawDlg::OnLsdImage4() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_pLineSymbolDrawCFG->setType(m_nType);
	
	InitDist();
}

void CLineSymbolDrawDlg::OnLsdImage5() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_pLineSymbolDrawCFG->setType(m_nType);
	
	InitDist();
}

void CLineSymbolDrawDlg::OnChangeLsdDistA() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_LSD_DIST_A);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	m_pLineSymbolDrawCFG->setDistA(_ttoi((LPCTSTR)szTemp));	  
}

void CLineSymbolDrawDlg::OnChangeLsdDistB() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_LSD_DIST_B);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	m_pLineSymbolDrawCFG->setDistB(_ttoi((LPCTSTR)szTemp));	  
}

void CLineSymbolDrawDlg::OnChangeLsdDistC() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_LSD_DIST_C);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	m_pLineSymbolDrawCFG->setDistC(_ttoi((LPCTSTR)szTemp));	  
}

void CLineSymbolDrawDlg::OnChangeLsdDistD() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_LSD_DIST_D);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	m_pLineSymbolDrawCFG->setDistD(_ttoi((LPCTSTR)szTemp));	  
	// TODO: Add your control notification handler code here
	
}

void CLineSymbolDrawDlg::OnSelchangeLsdLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_LSD_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pLineSymbolDrawCFG->setSymLayer(szTemp);	

		m_pLineSymbolDrawCFG->setSymColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pLineSymbolDrawCFG->getSymLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SymColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_LSD_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pLineSymbolDrawCFG->getSymColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}	
}

void CLineSymbolDrawDlg::OnLsdColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nSymColor;

	nSymColor = m_pLineSymbolDrawCFG->getSymColor();
	nColor = nSymColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nSymColor;
	curColor = nSymColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pLineSymbolDrawCFG->getSymLayer()) : nSymColor;
	if (acedSetColorDialog(nColor, kTrue, curColor)) {
		m_pLineSymbolDrawCFG->setSymColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pLineSymbolDrawCFG->getSymLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SymColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_LSD_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pLineSymbolDrawCFG->getSymColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}	
}

void CLineSymbolDrawDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	m_pLineSymbolDrawCFG->setType(m_nType);
	
	CDialog::OnOK();
}
