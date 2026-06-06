// WallDrawLayerDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"

#include "WallDrawCFG.h"
#include "WallDrawLayerDlg.h"

extern CWallDrawCFG* m_pWallDrawCFG;

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

/////////////////////////////////////////////////////////////////////////////
// CWallDrawLayerDlg dialog


CWallDrawLayerDlg::CWallDrawLayerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWallDrawLayerDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWallDrawLayerDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CWallDrawLayerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWallDrawLayerDlg)
	DDX_Control(pDX, IDC_WALL_IMAGE2, m_WallLayer);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWallDrawLayerDlg, CDialog)
	//{{AFX_MSG_MAP(CWallDrawLayerDlg)
	ON_CBN_SELCHANGE(IDC_WALL_COL_LAYER, OnSelchangeWallColLayer)
	ON_CBN_SELCHANGE(IDC_WALL_FIN_LAYER, OnSelchangeWallFinLayer)
	ON_CBN_SELCHANGE(IDC_WALL_WAL_LAYER, OnSelchangeWallWalLayer)
	ON_BN_CLICKED(IDC_WALL_COL_COLOR, OnWallColColor)
	ON_BN_CLICKED(IDC_WALL_FIN_COLOR, OnWallFinColor)
	ON_BN_CLICKED(IDC_WALL_WAL_COLOR, OnWallWalColor)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWallDrawLayerDlg message handlers

BOOL CWallDrawLayerDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	/*m_WallLayer.SubclassDlgItem(IDC_WALL_IMAGE2, this);	

	CButton* pButton = (CButton*)GetDlgItem(IDC_WALL_IMAGE2);
	if (!pButton) 
		return FALSE;
	CRect rect;
	pButton->GetClientRect(rect);

	int width = rect.Width() - 10;
	int height = rect.Height() - 10;
	
	m_WallLayer.SetBitmap(IDB_WALL_LAYER, width, height);*/
	m_WallLayer.LoadBitmap(IDB_WALL_LAYER, false);
	
	rxSortedStrList layerList;
	rxSymTbl::iterateLayerTable(layerList);
	
	rxStrListIterator colIter(layerList);
	rxStrListIterator finIter(layerList);
	rxStrListIterator walIter(layerList);
	
	int nPos;
	Adesk::UInt16 nColor, nColColor, nFinColor, nWalColor;
	CString szTemp;

	// 벽선 레이어와 색상을 설정한다.
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WALL_COL_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!colIter.done();colIter.next())
		pCombo->AddString((LPCTSTR)colIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pWallDrawCFG->getColLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);
	
	nColColor = m_pWallDrawCFG->getColColor();
	nColor = nColColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pWallDrawCFG->getColLayer()) : nColColor;
	COLORREF rgbColor = acedGetRGB(nColor);
	m_ColColor.Attach(IDC_WALL_COL_COLOR, this, rgbColor);

	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_WALL_COL_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pWallDrawCFG->getColColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	// 마감선 레이어와 색상을 설정한다.
	pCombo = (CComboBox*)GetDlgItem(IDC_WALL_FIN_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!finIter.done();finIter.next())
		pCombo->AddString((LPCTSTR)finIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pWallDrawCFG->getFinLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);
	
	nFinColor = m_pWallDrawCFG->getFinColor();
	nColor = nFinColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pWallDrawCFG->getFinLayer()) : nFinColor;
	rgbColor = acedGetRGB(nColor);
	m_FinColor.Attach(IDC_WALL_FIN_COLOR, this, rgbColor);

	pStatic = (CStatic*)GetDlgItem(IDC_WALL_FIN_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pWallDrawCFG->getFinColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);

	// 공간벽선 레이어와 색상을 설정한다.
	pCombo = (CComboBox*)GetDlgItem(IDC_WALL_WAL_LAYER);
	if (!pCombo) 
		return FALSE;
	for( ;!walIter.done();walIter.next())
		pCombo->AddString((LPCTSTR)walIter.item());
	
	nPos = pCombo->FindString(0, (LPCTSTR)m_pWallDrawCFG->getWalLayer());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
	else
		pCombo->SetCurSel(0);
	
	nWalColor = m_pWallDrawCFG->getWalColor();
	nColor = nWalColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pWallDrawCFG->getWalLayer()) : nWalColor;
	rgbColor = acedGetRGB(nColor);
	m_WalColor.Attach(IDC_WALL_WAL_COLOR, this, rgbColor);

	pStatic = (CStatic*)GetDlgItem(IDC_WALL_WAL_COLOR_TEXT);
	if (!pStatic) 
		return FALSE;
	rxUtils::colorToStr(m_pWallDrawCFG->getWalColor(), szTemp);
	pStatic->SetWindowText((LPCTSTR)szTemp);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CWallDrawLayerDlg::OnSelchangeWallColLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WALL_COL_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pWallDrawCFG->setColLayer(szTemp);

		m_pWallDrawCFG->setColColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pWallDrawCFG->getColLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_ColColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_WALL_COL_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pWallDrawCFG->getColColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CWallDrawLayerDlg::OnSelchangeWallFinLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WALL_FIN_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pWallDrawCFG->setFinLayer(szTemp);

		m_pWallDrawCFG->setFinColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pWallDrawCFG->getFinLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_FinColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_WALL_FIN_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pWallDrawCFG->getFinColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CWallDrawLayerDlg::OnSelchangeWallWalLayer() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WALL_WAL_LAYER);
	if (!pCombo) 
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);	
		m_pWallDrawCFG->setWalLayer(szTemp);

		m_pWallDrawCFG->setWalColor(rxDefs::kByLayer);
		int nColor = rxUtils::getColorByLayer(m_pWallDrawCFG->getWalLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_WalColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_WALL_WAL_COLOR_TEXT);
		if (!pStatic) 
			return;
		rxUtils::colorToStr(m_pWallDrawCFG->getWalColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CWallDrawLayerDlg::OnWallColColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nColColor;

	nColColor = m_pWallDrawCFG->getColColor();
	nColor = nColColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nColColor;
	curColor = nColColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pWallDrawCFG->getColLayer()) : nColColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pWallDrawCFG->setColColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pWallDrawCFG->getColLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_ColColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_WALL_COL_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pWallDrawCFG->getColColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CWallDrawLayerDlg::OnWallFinColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nFinColor;

	nFinColor = m_pWallDrawCFG->getFinColor();
	nColor = nFinColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nFinColor;
	curColor = nFinColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pWallDrawCFG->getFinLayer()) : nFinColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pWallDrawCFG->setFinColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pWallDrawCFG->getFinLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_FinColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_WALL_FIN_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pWallDrawCFG->getFinColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CWallDrawLayerDlg::OnWallWalColor() 
{
	// TODO: Add your control notification handler code here
	int nColor, curColor, nWalColor;

	nWalColor = m_pWallDrawCFG->getWalColor();
	nColor = nWalColor == rxDefs::kByLayer ? 
		rxDefs::kByLayer : nWalColor;
	curColor = nWalColor == rxDefs::kByLayer ? 
		rxUtils::getColorByLayer(m_pWallDrawCFG->getWalLayer()) : nWalColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, curColor)) {
		m_pWallDrawCFG->setWalColor((Adesk::UInt16)nColor);

		if (nColor == rxDefs::kByLayer)
			nColor = rxUtils::getColorByLayer(m_pWallDrawCFG->getWalLayer());
		COLORREF rgbColor = acedGetRGB(nColor);
		m_WalColor.SetBkColor(rgbColor);

		CStatic* pStatic = (CStatic*)GetDlgItem(IDC_WALL_WAL_COLOR_TEXT);
		if (!pStatic) 
			return;
		CString szTemp;
		rxUtils::colorToStr(m_pWallDrawCFG->getWalColor(), szTemp);
		pStatic->SetWindowText((LPCTSTR)szTemp);
	}
}

void CWallDrawLayerDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	OnOK();
}
