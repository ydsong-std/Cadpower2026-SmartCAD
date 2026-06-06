// SiteDrawDlg.cpp : implementation file
//

#include "stdafx.h"
#include <math.h>

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"

#include "SiteDrawCFG.h"
#include "SiteDrawDlg.h"
#include "SiteLayerDlg.h"

/////////////////////////////////////////////////////////////////////////
// CADPower 8.0 Plus
/////////////////////////////////////////////////////////////////////////
//#include "header.h" // blocked by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "common.h"


//extern char *Check_Layer(char *);
/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

//static HWND hWndACAD = NULL; // blocked by lado
CSiteDrawCFG* m_pSiteDrawCFG = NULL;
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

BOOL InitSiteDrawCFG();

void
SiteDrawProc(void)
{
	if (m_pSiteDrawCFG == NULL) {
		if (!InitSiteDrawCFG()) {
			return;
		}
	}

	/////////////////////////////////////////////////////////////////////////
	// Modal dialog
	CAcModuleResourceOverride thisResource;
	CSiteDrawDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if (dlg.DoModal() == IDOK)
		SiteDrawRun();	
}

BOOL InitSiteDrawCFG()
{	
	if ((m_pSiteDrawCFG = new CSiteDrawCFG()) == NULL) {
		AfxMessageBox(_T("메모리가 부족합니다."));  
		return FALSE;
	}

	/////////////////////////////////////////////////////////////////////////
	// 초기 설정을 한다.
	/////////////////////////////////////////////////////////////////////////		
	m_pSiteDrawCFG->setMethod(CSiteDrawCFG::InternalPoint);

	m_pSiteDrawCFG->setTableType(CSiteDrawCFG::OneColumn);

	m_pSiteDrawCFG->setRevision(FALSE);

	m_pSiteDrawCFG->setArea(0.0);

	m_pSiteDrawCFG->setUnit(CSiteDrawCFG::AreaM2);

	m_pSiteDrawCFG->setPrecision(2);

	m_pSiteDrawCFG->setTextStyle(_T("HGTXT"));
	m_pSiteDrawCFG->setTextHeight(3);

	TCHAR temp[100]; // added by lado  
	//m_pSiteDrawCFG->setSitLayer(Check_Layer("C26"));
	Check_Layer(_T("C26"), temp); m_pSiteDrawCFG->setSitLayer(temp); // modified by lado    
	m_pSiteDrawCFG->setSitColor(rxDefs::kByLayer);

	//pSiteDrawCFG->setTexLayer(Check_Layer("C17"));
	Check_Layer(_T("C17"), temp); m_pSiteDrawCFG->setTexLayer(temp); // modified by lado     
	m_pSiteDrawCFG->setTexColor(rxDefs::kByLayer);

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CSiteDrawDlg dialog


CSiteDrawDlg::CSiteDrawDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSiteDrawDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSiteDrawDlg)
	m_nMethod = m_pSiteDrawCFG->getMethod();
	m_nTable = m_pSiteDrawCFG->getTableType();
	m_bRevision = m_pSiteDrawCFG->getRevision();
	//}}AFX_DATA_INIT
}


void CSiteDrawDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSiteDrawDlg)
	DDX_Radio(pDX, IDC_SITE_METHOD1, m_nMethod);
	DDX_Radio(pDX, IDC_SITE_TABLE1, m_nTable);
	DDX_Check(pDX, IDC_SITE_REVISION, m_bRevision);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSiteDrawDlg, CDialog)
	//{{AFX_MSG_MAP(CSiteDrawDlg)
	ON_BN_CLICKED(IDC_SITE_REVISION, OnSiteRevision)
	ON_EN_CHANGE(IDC_SITE_AREA_M2, OnChangeSiteAreaM2)
	ON_BN_CLICKED(IDC_SITE_M2, OnSiteM2)
	ON_BN_CLICKED(IDC_SITE_PYUNG, OnSitePyung)
	ON_CBN_SELCHANGE(IDC_SITE_TEXT_STYLE, OnSelchangeSiteTextStyle)
	ON_EN_CHANGE(IDC_SITE_TEXT_HEIGHT, OnChangeSiteTextHeight)
	ON_EN_CHANGE(IDC_SITE_PRECISION, OnChangeSitePrecision)
	ON_BN_CLICKED(IDC_SITE_LAYERCOLOR, OnSiteLayercolor)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSiteDrawDlg message handlers

BOOL CSiteDrawDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	CRect rect, rect1;
	acedGetAcadDwgView()->GetWindowRect(rect);
	GetWindowRect(rect1);
	MoveWindow(rect.left, rect.top, rect1.Width(), rect1.Height());

	if (!InitMethod())
		return FALSE;

	if (!InitTableType())
		return FALSE;

	if (!InitOption())
		return FALSE;

	if (!InitUnit())
		return FALSE;

	if (!InitTextStyle())
		return FALSE;

	if (!InitPrecision())
		return FALSE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CSiteDrawDlg::InitMethod()
{
	UINT nID[2] = { IDC_SITE_METHOD1, IDC_SITE_METHOD2 };
	UINT rID[2] = { IDB_SITE_METHOD1, IDB_SITE_METHOD2 };
	_TCHAR *MSG[2] = {_T("내부점 선택"), _T("객체 선택") };
	
	for (int i = 0; i < 2; i++) {
		m_SelectButton[i].SetInfo(nID[i], this, rID[i], TRUE);
		m_SelectButton[i].SetToolTip((CString)MSG[i]);
	}

	UpdateData(FALSE);

	return TRUE;
}

BOOL CSiteDrawDlg::InitTableType()
{
	UINT nID[2] = { IDC_SITE_TABLE1, IDC_SITE_TABLE2 };
	UINT rID[2] = { IDB_SITE_TABLE1, IDB_SITE_TABLE2 };
	_TCHAR *MSG[2] = {_T("1 Column"), _T("2 Column") };
	
	for (int i = 0; i < 2; i++) {
		m_TableButton[i].SetInfo(nID[i], this, rID[i], TRUE);
		m_TableButton[i].SetToolTip((CString)MSG[i]);
	}

	UpdateData(FALSE);

	return TRUE;
}

BOOL CSiteDrawDlg::InitOption()
{
	UpdateData(FALSE);

	CButton* pRevision = (CButton*)GetDlgItem(IDC_SITE_REVISION);
	if (!pRevision)
		return FALSE;

	CEdit* pAreaM2 = (CEdit*)GetDlgItem(IDC_SITE_AREA_M2);
	if (!pAreaM2)
		return FALSE;

	CStatic* pAreaPy = (CStatic*)GetDlgItem(IDC_SITE_AREA_PY);
	if (!pAreaPy)
		return FALSE;

	CButton* pUnitM2 = (CButton*)GetDlgItem(IDC_SITE_M2);
	if (!pUnitM2)
		return FALSE;

	CButton* pUnitPy = (CButton*)GetDlgItem(IDC_SITE_PYUNG);
	if (!pUnitPy)
		return FALSE;

	CString szTemp;
	switch(m_bRevision) {
	case TRUE:
		switch(m_pSiteDrawCFG->getUnit()) {
		case CSiteDrawCFG::AreaM2:
//-- by iknow... 2005.11.25 --// 입력시 캐럿위치 및 자릿수 문제 해결..
			//szTemp.Format("%.4f", m_pSiteDrawCFG->getArea());
			//pAreaM2->SetWindowText((LPCTSTR)szTemp);
//
			szTemp.Format(_T("%.4f"), CROUNDN(MTP(m_pSiteDrawCFG->getArea()), 4));   
			pAreaPy->SetWindowText((LPCTSTR)szTemp);
			break;
		case CSiteDrawCFG::AreaPyung:
//-- by iknow... 2005.11.25 --// 입력시 캐럿위치 및 자릿수 문제 해결..
			//szTemp.Format("%.4f", m_pSiteDrawCFG->getArea());
			//pAreaM2->SetWindowText((LPCTSTR)szTemp);
//
			szTemp.Format(_T("%.4f"), CROUNDN(PTM(m_pSiteDrawCFG->getArea()), 4));   
			pAreaPy->SetWindowText((LPCTSTR)szTemp);
			break;
		}
		break;
	case FALSE:
		szTemp = _T("");
		pAreaM2->SetWindowText((LPCTSTR)szTemp);
		pAreaPy->SetWindowText((LPCTSTR)szTemp);
		break;
	}

	pAreaM2->EnableWindow(m_bRevision);
	pAreaPy->EnableWindow(m_bRevision);
	pUnitM2->EnableWindow(m_bRevision);
	pUnitPy->EnableWindow(m_bRevision);

	return TRUE;
}

BOOL CSiteDrawDlg::InitUnit()
{
	CButton* pAreaM2 = (CButton*)GetDlgItem(IDC_SITE_M2);
	if (!pAreaM2)
		return FALSE;
	CStatic* pM2Static = (CStatic*)GetDlgItem(IDC_SITE_AREA_M2_TXT);
	if (!pM2Static)
		return FALSE;

	CButton* pAreaPy = (CButton*)GetDlgItem(IDC_SITE_PYUNG);
	if (!pAreaPy)
		return FALSE;
	CStatic* pPyStatic = (CStatic*)GetDlgItem(IDC_SITE_AREA_PY_TXT);
	if (!pPyStatic)
		return FALSE;

	switch(m_pSiteDrawCFG->getUnit()) {
	case CSiteDrawCFG::AreaM2:
		pAreaM2->SetCheck(1);
		pAreaPy->SetCheck(0);

		pM2Static->SetWindowText(_T("M2"));
		pPyStatic->SetWindowText(_T("PY"));
		break;
	case CSiteDrawCFG::AreaPyung:
		pAreaM2->SetCheck(0);
		pAreaPy->SetCheck(1);

		pM2Static->SetWindowText(_T("PY"));
		pPyStatic->SetWindowText(_T("M2"));
		break;
	}

	return TRUE;
}

BOOL CSiteDrawDlg::InitTextStyle()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SITE_TEXT_STYLE);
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
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pSiteDrawCFG->getTextStyle());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
//-- by iknow... 2005.12.20 --// 문자열 비어 있는경우 에러발생 방지.
	else
		pCombo->SetCurSel(0);
	OnSelchangeSiteTextStyle();
//

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SITE_TEXT_HEIGHT);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), (int)m_pSiteDrawCFG->getTextHeight());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CSiteDrawDlg::InitPrecision()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SITE_PRECISION);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), (int)m_pSiteDrawCFG->getPrecision());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

void CSiteDrawDlg::OnSiteRevision() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	InitOption();
	InitUnit();
}

void CSiteDrawDlg::OnChangeSiteAreaM2() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SITE_AREA_M2);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	double nArea = (double)_tstof((LPCTSTR)szTemp);  
	m_pSiteDrawCFG->setArea(nArea);	

	InitOption();
}

void CSiteDrawDlg::OnSiteM2() 
{
	// TODO: Add your control notification handler code here
	m_pSiteDrawCFG->setUnit(CSiteDrawCFG::AreaM2);
	
	InitUnit();
	InitOption();
}

void CSiteDrawDlg::OnSitePyung() 
{
	// TODO: Add your control notification handler code here
	m_pSiteDrawCFG->setUnit(CSiteDrawCFG::AreaPyung);
	
	InitUnit();
	InitOption();
}

void CSiteDrawDlg::OnSelchangeSiteTextStyle() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SITE_TEXT_STYLE);
	if (pCombo == NULL) return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);
		m_pSiteDrawCFG->setTextStyle(szTemp);
	}
}

void CSiteDrawDlg::OnChangeSiteTextHeight() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SITE_TEXT_HEIGHT);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	Adesk::UInt16 nTextHeight = (Adesk::UInt16)_ttoi((LPCTSTR)szTemp);  
	m_pSiteDrawCFG->setTextHeight(nTextHeight);
}

void CSiteDrawDlg::OnChangeSitePrecision() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SITE_PRECISION);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nPrecision = (int)_ttoi((LPCTSTR)szTemp);  
	m_pSiteDrawCFG->setPrecision(nPrecision);
}

void CSiteDrawDlg::OnSiteLayercolor() 
{
	// TODO: Add your control notification handler code here
	CAcModuleResourceOverride thisResource;
	//CSiteLayerDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	CSiteLayerDlg dlg;	
	dlg.DoModal();	
}

void CSiteDrawDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	// begin-lado
	CComboBox *pCombo = (CComboBox*)GetDlgItem(IDC_SITE_TEXT_STYLE);
	if (pCombo == NULL) return;
	int nPos = pCombo->GetCurSel();
	if (nPos == CB_ERR) {
		MessageBox(_T("문자 유형을 선택하시기 바랍니다."), _T("SiteDraw"));  
		return;
	}
	// end-lado

	CString str;
	CWnd *pWnd = GetFocus();
	if (pWnd == GetDlgItem(IDC_SITE_AREA_M2) ||
		pWnd == GetDlgItem(IDC_SITE_TEXT_HEIGHT) ||
		pWnd == GetDlgItem(IDC_SITE_PRECISION)) {
		return;
	}

	m_pSiteDrawCFG->setMethod(m_nMethod);
	m_pSiteDrawCFG->setTableType(m_nTable);
	m_pSiteDrawCFG->setRevision(m_bRevision);
	
	CDialog::OnOK();
}
