// ColumnLayerDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"

#include "ColumnCFG.h"
#include "ColumnLayerDlg.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CColumnCFG* m_pColumnCFG;

/////////////////////////////////////////////////////////////////////////////
// CColumnLayerDlg dialog


CColumnLayerDlg::CColumnLayerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CColumnLayerDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CColumnLayerDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CColumnLayerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CColumnLayerDlg)
	DDX_Control(pDX, IDC_COLUMN_LAYERIMG, m_LayerImage);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CColumnLayerDlg, CDialog)
	//{{AFX_MSG_MAP(CColumnLayerDlg)
	ON_CBN_SELCHANGE(IDC_COLUMN_COL_LAYER, OnSelchangeColumnColLayer)
	ON_CBN_SELCHANGE(IDC_COLUMN_FIN_LAYER, OnSelchangeColumnFinLayer)
	ON_CBN_SELCHANGE(IDC_COLUMN_STL_LAYER, OnSelchangeColumnStlLayer)
	ON_CBN_SELCHANGE(IDC_COLUMN_HAT_LAYER, OnSelchangeColumnHatLayer)
	ON_BN_CLICKED(IDC_COLUMN_COL_COLOR, OnColumnColColor)
	ON_BN_CLICKED(IDC_COLUMN_FIN_COLOR, OnColumnFinColor)
	ON_BN_CLICKED(IDC_COLUMN_STL_COLOR, OnColumnStlColor)
	ON_BN_CLICKED(IDC_COLUMN_HAT_COLOR, OnColumnHatColor)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CColumnLayerDlg message handlers

BOOL CColumnLayerDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	
	if (!InitImage())
		return FALSE;

	if (!InitColLayer())
		return FALSE;

	if (!InitColColor())
		return FALSE;

	if (!InitFinLayer())
		return FALSE;

	if (!InitFinColor())
		return FALSE;

	if (!InitStlLayer())
		return FALSE;

	if (!InitStlColor())
		return FALSE;

	if (!InitHatLayer())
		return FALSE;

	if (!InitHatColor())
		return FALSE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CColumnLayerDlg::InitImage()
{
	m_LayerImage.LoadBitmap(IDB_COLUMN_LAYER, false);
	m_LayerImage.SetToolTip(_T("Layer 구조")); 

	return TRUE;
}

BOOL CColumnLayerDlg::InitColLayer()
{
	rxSortedStrList nList;
	rxSymTbl::iterateLayerTable(nList);
	
	rxStrListIterator nIter(nList);

	// 기둥 레이어를 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COLUMN_COL_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!nIter.done();nIter.next())
		pCombo->AddString((LPCTSTR)nIter.item());
	
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pColumnCFG->getColLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);

	return TRUE;
}

BOOL CColumnLayerDlg::InitColColor()
{
	Adesk::UInt16 nColor, nColColor;
	CString szTemp;

	// 기둥 색상을 설정한다.
	nColColor = m_pColumnCFG->getColColor();
	nColor = nColColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pColumnCFG->getColLayer()) : nColColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_ColColor.Attach(IDC_COLUMN_COL_COLOR, this, rgbColor);

	return TRUE;
}

BOOL CColumnLayerDlg::InitFinLayer()
{
	rxSortedStrList nList;
	rxSymTbl::iterateLayerTable(nList);
	
	rxStrListIterator nIter(nList);

	// 마감선 레이어를 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COLUMN_FIN_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!nIter.done();nIter.next())
		pCombo->AddString((LPCTSTR)nIter.item());
	
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pColumnCFG->getFinLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);

	return TRUE;
}

BOOL CColumnLayerDlg::InitFinColor()
{
	Adesk::UInt16 nColor, nFinColor;
	CString szTemp;

	// 마감선 색상을 설정한다.
	nFinColor = m_pColumnCFG->getFinColor();
	nColor = nFinColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pColumnCFG->getFinLayer()) : nFinColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_FinColor.Attach(IDC_COLUMN_FIN_COLOR, this, rgbColor);

	return TRUE;
}

BOOL CColumnLayerDlg::InitStlLayer()
{
	rxSortedStrList nList;
	rxSymTbl::iterateLayerTable(nList);
	
	rxStrListIterator nIter(nList);

	// 철골 레이어를 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COLUMN_STL_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!nIter.done();nIter.next())
		pCombo->AddString((LPCTSTR)nIter.item());
	
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pColumnCFG->getStlLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);

	return TRUE;
}

BOOL CColumnLayerDlg::InitStlColor()
{
	Adesk::UInt16 nColor, nStlColor;
	CString szTemp;

	// 철골 색상을 설정한다.
	nStlColor = m_pColumnCFG->getStlColor();
	nColor = nStlColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pColumnCFG->getStlLayer()) : nStlColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_StlColor.Attach(IDC_COLUMN_STL_COLOR, this, rgbColor);

	return TRUE;
}

BOOL CColumnLayerDlg::InitHatLayer()
{
	rxSortedStrList nList;
	rxSymTbl::iterateLayerTable(nList);
	
	rxStrListIterator nIter(nList);

	// 해치 레이어를 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COLUMN_HAT_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!nIter.done();nIter.next())
		pCombo->AddString((LPCTSTR)nIter.item());
	
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pColumnCFG->getHatLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);

	return TRUE;
}

BOOL CColumnLayerDlg::InitHatColor()
{
	Adesk::UInt16 nColor, nHatColor;
	CString szTemp;

	// 해치 색상을 설정한다.
	nHatColor = m_pColumnCFG->getHatColor();
	nColor = nHatColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pColumnCFG->getHatLayer()) : nHatColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_HatColor.Attach(IDC_COLUMN_HAT_COLOR, this, rgbColor);

	return TRUE;
}

void CColumnLayerDlg::OnSelchangeColumnColLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COLUMN_COL_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pColumnCFG->setColLayer(szTemp);	

		// 기둥 색상을 설정한다.
		SetColColor();
	}		
}

void CColumnLayerDlg::OnSelchangeColumnFinLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COLUMN_FIN_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pColumnCFG->setFinLayer(szTemp);	

		// 마감선 색상을 설정한다.
		SetFinColor();
	}
}

void CColumnLayerDlg::OnSelchangeColumnStlLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COLUMN_STL_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pColumnCFG->setStlLayer(szTemp);	

		// 철골 색상을 설정한다.
		SetStlColor();
	}
}

void CColumnLayerDlg::OnSelchangeColumnHatLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COLUMN_HAT_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pColumnCFG->setHatLayer(szTemp);	

		// 해치 색상을 설정한다.
		SetHatColor();
	}
}

void CColumnLayerDlg::OnColumnColColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nColColor;

	nColColor = m_pColumnCFG->getColColor();
	nColor = nColColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nColColor;
	curColor = nColColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pColumnCFG->getColLayer()) : nColColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pColumnCFG->setColColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pColumnCFG->getColLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_ColColor.SetBkColor(rgbColor);
	}
}

void CColumnLayerDlg::OnColumnFinColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nFinColor;

	nFinColor = m_pColumnCFG->getFinColor();
	nColor = nFinColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nFinColor;
	curColor = nFinColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pColumnCFG->getFinLayer()) : nFinColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pColumnCFG->setFinColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pColumnCFG->getFinLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_FinColor.SetBkColor(rgbColor);
	}
}

void CColumnLayerDlg::OnColumnStlColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nStlColor;

	nStlColor = m_pColumnCFG->getStlColor();
	nColor = nStlColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nStlColor;
	curColor = nStlColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pColumnCFG->getStlLayer()) : nStlColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pColumnCFG->setStlColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pColumnCFG->getStlLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_StlColor.SetBkColor(rgbColor);
	}
}

void CColumnLayerDlg::OnColumnHatColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nHatColor;

	nHatColor = m_pColumnCFG->getHatColor();
	nColor = nHatColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nHatColor;
	curColor = nHatColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pColumnCFG->getHatLayer()) : nHatColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pColumnCFG->setHatColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pColumnCFG->getHatLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_HatColor.SetBkColor(rgbColor);
	}
}

void CColumnLayerDlg::SetColColor()
{
	m_pColumnCFG->setColColor(rxDefs::kByLayer);
	int nColor = rxUtils::getColorByLayer(m_pColumnCFG->getColLayer());
	COLORREF rgbColor = acedGetRGB(nColor);
	m_ColColor.SetBkColor(rgbColor);
}

void CColumnLayerDlg::SetFinColor()
{
	m_pColumnCFG->setFinColor(rxDefs::kByLayer);
	int nColor = rxUtils::getColorByLayer(m_pColumnCFG->getFinLayer());
	COLORREF rgbColor = acedGetRGB(nColor);
	m_FinColor.SetBkColor(rgbColor);
}

void CColumnLayerDlg::SetStlColor()
{
	m_pColumnCFG->setStlColor(rxDefs::kByLayer);
	int nColor = rxUtils::getColorByLayer(m_pColumnCFG->getStlLayer());
	COLORREF rgbColor = acedGetRGB(nColor);
	m_StlColor.SetBkColor(rgbColor);
}

void CColumnLayerDlg::SetHatColor()
{
	m_pColumnCFG->setHatColor(rxDefs::kByLayer);
	int nColor = rxUtils::getColorByLayer(m_pColumnCFG->getHatLayer());
	COLORREF rgbColor = acedGetRGB(nColor);
	m_HatColor.SetBkColor(rgbColor);
}
