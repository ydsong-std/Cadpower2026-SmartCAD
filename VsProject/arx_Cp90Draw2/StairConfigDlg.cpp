// StairConfigDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"

#include "StairCFG.h"
#include "StairConfigDlg.h"
#include "StairTypeDlg.h"

extern int st_Flag, st_Flag1;
extern int st_Land_Type1, st_Land_Type2, st_Land_Type3;

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CStairCFG* m_pStairCFG;

/////////////////////////////////////////////////////////////////////////////
// CStairConfigDlg dialog


CStairConfigDlg::CStairConfigDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CStairConfigDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CStairConfigDlg)
	m_bHandRail = m_pStairCFG->getHandRail();
	m_bNonSlip = m_pStairCFG->getNonSlip();
	m_nLanding = m_pStairCFG->getLandingType()-1;
	m_nHandRail = m_pStairCFG->getHandRailType()-1;
	m_nNonSlip = m_pStairCFG->getNonSlipType()-1;
	//}}AFX_DATA_INIT
}


void CStairConfigDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CStairConfigDlg)
	DDX_Control(pDX, IDC_STAIR_TYPE_SELECT, m_ConfigImage);
	DDX_Check(pDX, IDC_STAIR_HANDRAIL, m_bHandRail);
	DDX_Check(pDX, IDC_STAIR_NONSLIP, m_bNonSlip);
	DDX_Radio(pDX, IDC_STAIR_LANDING1, m_nLanding);
	DDX_Radio(pDX, IDC_STAIR_HANDRAIL_TYPE1, m_nHandRail);
	DDX_Radio(pDX, IDC_STAIR_NONSLIP_TYPE1, m_nNonSlip);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CStairConfigDlg, CDialog)
	//{{AFX_MSG_MAP(CStairConfigDlg)
	ON_BN_CLICKED(IDC_STAIR_TYPE_SELECT, OnStairTypeSelect)
	ON_CBN_SELCHANGE(IDC_STAIR_TEXT_STYLE, OnSelchangeStairTextStyle)
	ON_EN_CHANGE(IDC_STAIR_TEXT_HEIGHT, OnChangeStairTextHeight)
	ON_EN_CHANGE(IDC_STAIR_SLAB_THICK, OnChangeStairSlabThick)
	ON_EN_CHANGE(IDC_STAIR_FINISH_THK1, OnChangeStairFinishThk1)
	ON_EN_CHANGE(IDC_STAIR_FINISH_THK2, OnChangeStairFinishThk2)
	ON_BN_CLICKED(IDC_STAIR_HANDRAIL, OnStairHandrail)
	ON_BN_CLICKED(IDC_STAIR_NONSLIP, OnStairNonslip)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStairConfigDlg message handlers

BOOL CStairConfigDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	UpdateData(FALSE);

	//m_ConfigImage.SubclassDlgItem(IDC_STAIR_TYPE_SELECT, this);	
	m_ConfigImage.SetBkColor(RGB(0, 0, 0));	

	if (!InitImage())
		return FALSE;

	if (!InitTextStyle())
		return FALSE;

	UINT nID[4] = { IDC_STAIR_LANDING1, IDC_STAIR_LANDING2, 
		IDC_STAIR_LANDING3, IDC_STAIR_LANDING4 };
	for (int i = 0; i < 4; i++)
		m_LandingButton[i].Attach(nID[i], this);

	if (!InitLanding())
		return FALSE;

	if (!InitHandRail())
		return FALSE;

	if (!InitNonSlip())
		return FALSE;

	SetEnableWindow();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CStairConfigDlg::InitImage()
{
	int nDetailBitmap[] = { 
		IDB_STAIR_DETAIL1, IDB_STAIR_DETAIL2, IDB_STAIR_DETAIL3, 
		IDB_STAIR_DETAIL4, IDB_STAIR_DETAIL5, IDB_STAIR_DETAIL6
	}; 
	int nSimpleBitmap[] = { 
		IDB_STAIR_SIMPLE1, IDB_STAIR_SIMPLE2, IDB_STAIR_SIMPLE3, 
		IDB_STAIR_SIMPLE4, IDB_STAIR_SIMPLE5, IDB_STAIR_SIMPLE6
	}; 
	int nElevBitmap[] = {
		IDB_STAIR_ELEV1, IDB_STAIR_ELEV2, IDB_STAIR_ELEV3, IDB_STAIR_ELEV4 
	};
	int nSectBitmap[] = {
		IDB_STAIR_SECT1, IDB_STAIR_SECT2, IDB_STAIR_SECT3, IDB_STAIR_SECT4 
	};
		
	switch(m_pStairCFG->getStairCategory()) {
	case CStairCFG::Detail:
		//m_ConfigImage.SetBitmap(nDetailBitmap[m_pStairCFG->getStairType()-1], width, height);
		m_ConfigImage.LoadBitmap(nDetailBitmap[m_pStairCFG->getStairType()-1], TRUE);

		m_pStairCFG->setNonSlip(TRUE);
		break;
	case CStairCFG::Simple:		
		//m_ConfigImage.SetBitmap(nSimpleBitmap[m_pStairCFG->getStairType()-1], width, height);
		m_ConfigImage.LoadBitmap(nSimpleBitmap[m_pStairCFG->getStairType()-1], TRUE);

		m_pStairCFG->setNonSlip(TRUE);
		break;
	case CStairCFG::Elevation:		
		//m_ConfigImage.SetBitmap(nElevBitmap[m_pStairCFG->getStairType()-1], width, height);
		m_ConfigImage.LoadBitmap(nElevBitmap[m_pStairCFG->getStairType()-1], TRUE);

		m_pStairCFG->setNonSlip(TRUE);
		break;
	case CStairCFG::Section:
		//m_ConfigImage.SetBitmap(nSectBitmap[m_pStairCFG->getStairType()-1], width, height);
		m_ConfigImage.LoadBitmap(nSectBitmap[m_pStairCFG->getStairType()-1], TRUE);

		m_pStairCFG->setNonSlip(FALSE);
		break;
	}

	// st_Flag / st_Flag1
	st_Flag = m_pStairCFG->getStairCategory();
	st_Flag1 = m_pStairCFG->getStairCategory();

	return TRUE;
}

BOOL CStairConfigDlg::InitTextStyle()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_STAIR_TEXT_STYLE);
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
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pStairCFG->getTextStyle());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
//-- by iknow... 2005.12.20 --// 문자열 비어 있는경우 에러발생 방지.
	else
		pCombo->SetCurSel(0);
	OnSelchangeStairTextStyle();
//

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_STAIR_TEXT_HEIGHT);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), (int)m_pStairCFG->getTextHeight());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CStairConfigDlg::InitLanding()
{
	UINT rID[2][4] = {
	{ IDB_STAIR_LANDING1, IDB_STAIR_LANDING2, IDB_STAIR_LANDING3, IDB_STAIR_LANDING4},
	{ IDB_STAIR_TREAD1, IDB_STAIR_TREAD2, IDB_STAIR_TREAD3, IDB_STAIR_TREAD4}
	};

	int i;
	switch(m_pStairCFG->getStairCategory()) {
	case CStairCFG::Detail:
	case CStairCFG::Simple:		
		for (i = 0; i < 4; i++)
			m_LandingButton[i].LoadBitmap(rID[0][i], FALSE);
		GetDlgItem(IDC_STATIC_TEXT)->SetWindowText(_T("층계참"));
		break;
	case CStairCFG::Elevation:		
	case CStairCFG::Section:
		for (i = 0; i < 4; i++)
			m_LandingButton[i].LoadBitmap(rID[1][i], FALSE);
		GetDlgItem(IDC_STATIC_TEXT)->SetWindowText(_T("디딤판"));
		break;
	}
	
	CString szTemp;

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_STAIR_SLAB_THICK);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), m_pStairCFG->getSlabThick());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	pEdit = (CEdit*)GetDlgItem(IDC_STAIR_FINISH_THK1);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), m_pStairCFG->getFinishThk1());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	pEdit = (CEdit*)GetDlgItem(IDC_STAIR_FINISH_THK2);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), m_pStairCFG->getFinishThk2());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CStairConfigDlg::InitHandRail()
{	
	UINT nID[2] = { IDC_STAIR_HANDRAIL_TYPE1, IDC_STAIR_HANDRAIL_TYPE2 };
	UINT rID[2] = { IDB_STAIR_HANDRAIL1, IDB_STAIR_HANDRAIL2 }; 
	
	for (int i = 0; i < 2; i++)
		m_HandRailButton[i].SetInfo(nID[i], this, rID[i], TRUE);

	return TRUE;
}

BOOL CStairConfigDlg::InitNonSlip()
{
	UINT nID[2] = { IDC_STAIR_NONSLIP_TYPE1, IDC_STAIR_NONSLIP_TYPE2 };
	UINT rID[2] = { IDB_STAIR_NONSLIP1, IDB_STAIR_NONSLIP2 }; 
	
	for (int i = 0; i < 2; i++)
		m_NonSlipButton[i].SetInfo(nID[i], this, rID[i], TRUE);

	return TRUE;
}

void CStairConfigDlg::SetEnableWindow()
{
	// Landing Type Setting
	CEdit* pSlabThick = (CEdit*)GetDlgItem(IDC_STAIR_SLAB_THICK);
	if (!pSlabThick)
		return;	
	CEdit* pFinishThk1 = (CEdit*)GetDlgItem(IDC_STAIR_FINISH_THK1);
	if (!pFinishThk1)
		return;	
	CEdit* pFinishThk2 = (CEdit*)GetDlgItem(IDC_STAIR_FINISH_THK2);
	if (!pFinishThk2)
		return;

	CButton* pHandRail = (CButton*)GetDlgItem(IDC_STAIR_HANDRAIL);
	if (!pHandRail)
		return;
	CButton* pHandRailType1 = (CButton*)GetDlgItem(IDC_STAIR_HANDRAIL_TYPE1);
	if (!pHandRailType1)
		return;
	CButton* pHandRailType2 = (CButton*)GetDlgItem(IDC_STAIR_HANDRAIL_TYPE2);
	if (!pHandRailType2)
		return;

	CButton* pNonSlip = (CButton*)GetDlgItem(IDC_STAIR_NONSLIP);
	if (!pNonSlip)
		return;
	CButton* pNonSlipType1 = (CButton*)GetDlgItem(IDC_STAIR_NONSLIP_TYPE1);
	if (!pNonSlipType1)
		return;
	CButton* pNonSlipType2 = (CButton*)GetDlgItem(IDC_STAIR_NONSLIP_TYPE2);
	if (!pNonSlipType2)
		return;
	
	switch(m_pStairCFG->getStairCategory()) {
	case CStairCFG::Detail:
		pSlabThick->EnableWindow(FALSE);
		pFinishThk1->EnableWindow(FALSE);
		pFinishThk2->EnableWindow(FALSE);

		pHandRail->EnableWindow();		
		if (m_bHandRail) {
			pHandRailType1->EnableWindow();
			pHandRailType2->EnableWindow();
		}

		pNonSlip->EnableWindow();
		if (m_bNonSlip) {
			pNonSlipType1->EnableWindow();
			pNonSlipType2->EnableWindow();
		}
		break;
	case CStairCFG::Simple:
		pSlabThick->EnableWindow(FALSE);
		pFinishThk1->EnableWindow(FALSE);
		pFinishThk2->EnableWindow(FALSE);

		pHandRail->EnableWindow();
		if (m_bHandRail) {
			pHandRailType1->EnableWindow();
			pHandRailType2->EnableWindow();
		}

		pNonSlip->EnableWindow(FALSE);
		pNonSlipType1->EnableWindow(FALSE);
		pNonSlipType2->EnableWindow(FALSE);
		break;
	case CStairCFG::Elevation:
		pSlabThick->EnableWindow();
		pFinishThk1->EnableWindow();
		pFinishThk2->EnableWindow();

		pHandRail->EnableWindow(FALSE);
		pHandRailType1->EnableWindow(FALSE);
		pHandRailType2->EnableWindow(FALSE);

		pNonSlip->EnableWindow(FALSE);
		pNonSlipType1->EnableWindow(FALSE);
		pNonSlipType2->EnableWindow(FALSE);
		break;
	case CStairCFG::Section:
		pSlabThick->EnableWindow();
		pFinishThk1->EnableWindow();
		pFinishThk2->EnableWindow();

		pHandRail->EnableWindow(FALSE);
		pHandRailType1->EnableWindow(FALSE);
		pHandRailType2->EnableWindow(FALSE);

		pNonSlip->EnableWindow(FALSE);
		pNonSlipType1->EnableWindow(FALSE);
		pNonSlipType2->EnableWindow(FALSE);
		break;
	}
}

void CStairConfigDlg::OnStairTypeSelect() 
{
	// TODO: Add your control notification handler code here
	CStairTypeDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	if (dlg.DoModal() == IDOK) {
		InitImage();
		InitLanding();
		SetEnableWindow();

		// st_Flag / st_Flag1
		st_Flag = m_pStairCFG->getStairCategory();
		st_Flag1 = m_pStairCFG->getStairCategory();
	}
}

void CStairConfigDlg::OnSelchangeStairTextStyle() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_STAIR_TEXT_STYLE);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);

		m_pStairCFG->setTextStyle(szTemp);
	}
}

void CStairConfigDlg::OnChangeStairTextHeight() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_STAIR_TEXT_HEIGHT);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nTextHeight = (int)_ttoi((LPCTSTR)szTemp);  

	m_pStairCFG->setTextHeight(nTextHeight);
}

void CStairConfigDlg::OnChangeStairSlabThick() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_STAIR_SLAB_THICK);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nSlabThick = (int)_ttoi((LPCTSTR)szTemp);  

	m_pStairCFG->setSlabThick(nSlabThick);
}

void CStairConfigDlg::OnChangeStairFinishThk1() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_STAIR_FINISH_THK1);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nFinishThk = (int)_ttoi((LPCTSTR)szTemp);  

	m_pStairCFG->setFinishThk1(nFinishThk);
}

void CStairConfigDlg::OnChangeStairFinishThk2() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_STAIR_FINISH_THK2);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nFinishThk = (int)_ttoi((LPCTSTR)szTemp);  

	m_pStairCFG->setFinishThk2(nFinishThk);
}

void CStairConfigDlg::OnStairHandrail() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	CButton* pButton = (CButton*)GetDlgItem(IDC_STAIR_HANDRAIL_TYPE1);
	if (!pButton)
		return;
	pButton->EnableWindow(m_bHandRail);

	pButton = (CButton*)GetDlgItem(IDC_STAIR_HANDRAIL_TYPE2);
	if (!pButton)
		return;
	pButton->EnableWindow(m_bHandRail);
}

void CStairConfigDlg::OnStairNonslip() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	CButton* pButton = (CButton*)GetDlgItem(IDC_STAIR_NONSLIP_TYPE1);
	if (!pButton)
		return;
	pButton->EnableWindow(m_bNonSlip);

	pButton = (CButton*)GetDlgItem(IDC_STAIR_NONSLIP_TYPE2);
	if (!pButton)
		return;
	pButton->EnableWindow(m_bNonSlip);
}

void CStairConfigDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	m_pStairCFG->setLandingType(m_nLanding+1);
	
	m_pStairCFG->setHandRail(m_bHandRail);
	m_pStairCFG->setHandRailType(m_nHandRail+1);
	
	m_pStairCFG->setNonSlip(m_bNonSlip);
	m_pStairCFG->setNonSlipType(m_nNonSlip+1);

	switch(m_pStairCFG->getStairCategory()) {
	case CStairCFG::Detail:
	case CStairCFG::Simple:
		st_Land_Type1 = m_pStairCFG->getLandingType();
		break;
	case CStairCFG::Elevation:
		st_Land_Type2 = m_pStairCFG->getLandingType();
		break;
	case CStairCFG::Section:
		st_Land_Type3 = m_pStairCFG->getLandingType();
		break;
	}
	
	CDialog::OnOK();
}
