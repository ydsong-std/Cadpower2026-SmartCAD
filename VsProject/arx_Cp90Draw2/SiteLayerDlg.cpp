// SiteLayerDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"

#include "SiteDrawCFG.h"
#include "SiteLayerDlg.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CSiteDrawCFG* m_pSiteDrawCFG;

/////////////////////////////////////////////////////////////////////////////
// CSiteLayerDlg dialog


CSiteLayerDlg::CSiteLayerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSiteLayerDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSiteLayerDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CSiteLayerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSiteLayerDlg)
	DDX_Control(pDX, IDC_SITE_LAYER_IMAGE, m_Image);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSiteLayerDlg, CDialog)
	//{{AFX_MSG_MAP(CSiteLayerDlg)
	ON_CBN_SELCHANGE(IDC_SITE_SIT_LAYER, OnSelchangeSiteSitLayer)
	ON_CBN_SELCHANGE(IDC_SITE_TEX_LAYER, OnSelchangeSiteTexLayer)
	ON_BN_CLICKED(IDC_SITE_SIT_COLOR, OnSiteSitColor)
	ON_BN_CLICKED(IDC_SITE_TEX_COLOR, OnSiteTexColor)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSiteLayerDlg message handlers

BOOL CSiteLayerDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	//m_Image.SubclassDlgItem(IDC_SITE_LAYER_IMAGE, this);

	if (!InitImage())
		return FALSE;

	if (!InitSitLayer())
		return FALSE;

	if (!InitSitColor())
		return FALSE;

	if (!InitTexLayer())
		return FALSE;

	if (!InitTexColor())
		return FALSE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CSiteLayerDlg::InitImage()
{
	/*CButton* pButton = (CButton*)GetDlgItem(IDC_SITE_LAYER_IMAGE);
	if (!pButton) 
		return FALSE;
	CRect rect;
	pButton->GetClientRect(rect);

	int width = rect.Width() - 10;
	int height = rect.Height() - 10;
	
	m_Image.SetBitmap(IDB_SITE_LAYER, width, height);*/
	m_Image.LoadBitmap(IDB_SITE_LAYER, false);

	return TRUE;
}

BOOL CSiteLayerDlg::InitSitLayer()
{
	rxSortedStrList nList;
	rxSymTbl::iterateLayerTable(nList);
	
	rxStrListIterator sitIter(nList);

	// 구적 레이어를 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SITE_SIT_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!sitIter.done();sitIter.next())
		pCombo->AddString((LPCTSTR)sitIter.item());
	
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pSiteDrawCFG->getSitLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);

	return TRUE;
}

BOOL CSiteLayerDlg::InitSitColor()
{
	Adesk::UInt16 nColor, nSitColor;
	CString szTemp;

	// 구적 색상을 설정한다.
	nSitColor = m_pSiteDrawCFG->getSitColor();
	nColor = nSitColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pSiteDrawCFG->getSitLayer()) : nSitColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_SitColor.Attach(IDC_SITE_SIT_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SITE_SIT_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pSiteDrawCFG->getSitColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CSiteLayerDlg::InitTexLayer()
{
	rxSortedStrList nList;
	rxSymTbl::iterateLayerTable(nList);
	
	rxStrListIterator texIter(nList);

	// 문자 레이어를 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SITE_TEX_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!texIter.done();texIter.next())
		pCombo->AddString((LPCTSTR)texIter.item());
	
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pSiteDrawCFG->getTexLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);

	return TRUE;
}

BOOL CSiteLayerDlg::InitTexColor()
{
	Adesk::UInt16 nColor, nTexColor;
	CString szTemp;

	// 문자 색상을 설정한다.
	nTexColor = m_pSiteDrawCFG->getTexColor();
	nColor = nTexColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pSiteDrawCFG->getTexLayer()) : nTexColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_TexColor.Attach(IDC_SITE_TEX_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SITE_TEX_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pSiteDrawCFG->getTexColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

void CSiteLayerDlg::OnSelchangeSiteSitLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SITE_SIT_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pSiteDrawCFG->setSitLayer(szTemp);	

		m_pSiteDrawCFG->setSitColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pSiteDrawCFG->getSitLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SitColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SITE_SIT_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pSiteDrawCFG->getSitColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CSiteLayerDlg::OnSelchangeSiteTexLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SITE_TEX_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pSiteDrawCFG->setTexLayer(szTemp);	

		m_pSiteDrawCFG->setTexColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pSiteDrawCFG->getTexLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_TexColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SITE_TEX_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pSiteDrawCFG->getTexColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CSiteLayerDlg::OnSiteSitColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nSitColor;

	nSitColor = m_pSiteDrawCFG->getSitColor();
	nColor = nSitColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nSitColor;
	curColor = nSitColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pSiteDrawCFG->getSitLayer()) : nSitColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pSiteDrawCFG->setSitColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pSiteDrawCFG->getSitLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_SitColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SITE_SIT_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pSiteDrawCFG->getSitColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CSiteLayerDlg::OnSiteTexColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nTexColor;

	nTexColor = m_pSiteDrawCFG->getTexColor();
	nColor = nTexColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nTexColor;
	curColor = nTexColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pSiteDrawCFG->getTexLayer()) : nTexColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pSiteDrawCFG->setTexColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pSiteDrawCFG->getTexLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_TexColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_SITE_TEX_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pSiteDrawCFG->getTexColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}
