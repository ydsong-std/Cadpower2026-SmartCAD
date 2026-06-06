// Offset2SideDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "Offset2SideDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COffset2SideDlg dialog


COffset2SideDlg::COffset2SideDlg(CWnd* pParent /*=NULL*/)
	: CDialog(COffset2SideDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(COffset2SideDlg)
	m_bSetMode = TRUE;
	//}}AFX_DATA_INIT

	m_nColor = 256;
}


void COffset2SideDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COffset2SideDlg)
	DDX_Control(pDX, IDC_BUTTON_COLOR, m_bcColor);
	DDX_Control(pDX, IDC_COMBO_LTYPE, m_cbLType);
	DDX_Control(pDX, IDC_COMBO_LAYER, m_cbLayer);
	DDX_Check(pDX, IDC_CHECK_SETTING_MODE, m_bSetMode);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COffset2SideDlg, CDialog)
	//{{AFX_MSG_MAP(COffset2SideDlg)
	ON_BN_CLICKED(IDC_CHECK_SETTING_MODE, OnCheckSettingMode)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLTYPE_SELCHANGE, OnLTypeSelChanged)
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// COffset2SideDlg message handlers

BOOL COffset2SideDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// TODO: Add extra initialization here
	m_cbLayer.Init(m_strLayer);
	m_cbLType.Init(m_strLType);

	m_bcColor.SetColorIndex(m_nColor, m_cbLayer.GetSelLayerColor(), 7);
	m_bcColor.UpdateColor();

	OnCheckSettingMode();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void COffset2SideDlg::OnCheckSettingMode() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_cbLayer.EnableWindow(m_bSetMode);
	m_cbLType.EnableWindow(m_bSetMode);
	m_bcColor.EnableWindow(m_bSetMode);
}

LRESULT COffset2SideDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{
	int nIndex = (int)lParam;
	if (nIndex == CB_ERR) return 0L;

	if ((UINT)wParam == IDC_COMBO_LAYER) {
		m_strLayer = m_cbLayer.GetName();

		m_bcColor.SetColorIndex(256, m_cbLayer.GetSelLayerColor());
		m_bcColor.UpdateColor();
	}

	return 1L;
}

LRESULT COffset2SideDlg::OnLTypeSelChanged(WPARAM wParam, LPARAM lParam)
{
	int nIndex = (int)lParam;
	if (nIndex == CB_ERR) return 0L;

	if ((UINT)wParam == IDC_COMBO_LTYPE) {
		m_strLType = m_cbLType.GetLTypeName();
	}

	return 1L;
}

void COffset2SideDlg::OnOK() 
{
	// TODO: Add extra validation here
	m_strLayer = m_cbLayer.GetName();
	m_bcColor.GetColorIndex(&m_nColor);
	m_strLType = m_cbLType.GetLTypeName();

	CDialog::OnOK();
}
