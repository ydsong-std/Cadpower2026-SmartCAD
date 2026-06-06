// TileDrawDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "TileDrawDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTileDrawDlg dialog


CTileDrawDlg::CTileDrawDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTileDrawDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTileDrawDlg)
	m_bBoundary = FALSE;
	m_bCenAlign = FALSE;
	//}}AFX_DATA_INIT

	m_dHorzGap = 150.0;
	m_dVertGap = 150.0;

	m_nColorT = 256;
	m_nColorB = 256;

	m_hBmp = NULL;

	DWORD dwType = CEditEx::FT_DIGIT | CEditEx::FT_OTHER;
	m_ecHorzGap.SetFilterType(dwType);
	m_ecHorzGap.SetOtherFilter(_T("."));
	m_ecVertGap.SetFilterType(dwType);
	m_ecVertGap.SetOtherFilter(_T("."));
}


void CTileDrawDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTileDrawDlg)
	DDX_Control(pDX, IDC_BUTTON_COLOR_T, m_bcColorT);
	DDX_Control(pDX, IDC_BUTTON_COLOR_B, m_bcColorB);
	DDX_Control(pDX, IDC_COMBO_LAYER_T, m_cbLayerT);
	DDX_Control(pDX, IDC_COMBO_LAYER_B, m_cbLayerB);
	DDX_Control(pDX, IDC_EDIT_VERTGAP, m_ecVertGap);
	DDX_Control(pDX, IDC_EDIT_HORZGAP, m_ecHorzGap);
	DDX_Check(pDX, IDC_CHECK_BOUNDARY, m_bBoundary);
	DDX_Check(pDX, IDC_CHECK_CENALIGN, m_bCenAlign);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTileDrawDlg, CDialog)
	//{{AFX_MSG_MAP(CTileDrawDlg)
	ON_BN_CLICKED(IDC_CHECK_BOUNDARY, OnCheckOption)
	ON_BN_CLICKED(IDC_CHECK_CENALIGN, OnCheckOption)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnButtonHelp)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTileDrawDlg message handlers

BOOL CTileDrawDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// TODO: Add extra initialization here
	TCHAR buf[64];	

	ads_rtos(m_dHorzGap, -1, -1, buf);
	m_ecHorzGap.SetWindowText(buf);
	ads_rtos(m_dVertGap, -1, -1, buf);
	m_ecVertGap.SetWindowText(buf);

	OnCheckOption();

	m_cbLayerT.Init(m_strLayerT);
	m_cbLayerB.Init(m_strLayerB);

	m_bcColorT.SetColorIndex(m_nColorT, m_cbLayerT.GetSelLayerColor(), 7);
	m_bcColorT.UpdateColor();
	m_bcColorB.SetColorIndex(m_nColorB, m_cbLayerB.GetSelLayerColor(), 7);
	m_bcColorB.UpdateColor();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CTileDrawDlg::OnCheckOption() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	int nID[2][2] = {
		{IDB_TILED_00, IDB_TILED_01},
		{IDB_TILED_10, IDB_TILED_11}
	};

	if (m_hBmp) ::DeleteObject(m_hBmp);
	m_hBmp = ::LoadBitmap(_hdllInstance,
					MAKEINTRESOURCE(nID[m_bBoundary?1:0][m_bCenAlign?1:0]));
	((CStatic *)GetDlgItem(IDC_STATIC_PREVIEW))->SetBitmap(m_hBmp);
}

LRESULT CTileDrawDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{
	int nIndex = (int)lParam;
	if (nIndex == CB_ERR) return 0L;

	if ((UINT)wParam == IDC_COMBO_LAYER_T) {
		m_strLayerT = m_cbLayerT.GetName();

		m_bcColorT.SetColorIndex(256, m_cbLayerT.GetSelLayerColor());
		m_bcColorT.UpdateColor();
	}
	else if ((UINT)wParam == IDC_COMBO_LAYER_B) {
		m_strLayerB = m_cbLayerB.GetName();

		m_bcColorB.SetColorIndex(256, m_cbLayerB.GetSelLayerColor());
		m_bcColorB.UpdateColor();
	}

	return 1L;
}

void CTileDrawDlg::OnOK() 
{
	// TODO: Add extra validation here
	CString strTemp;

	m_ecHorzGap.GetWindowText(strTemp);
	ads_distof(strTemp, -1, &m_dHorzGap);
	m_ecVertGap.GetWindowText(strTemp);
	ads_distof(strTemp, -1, &m_dVertGap);

	m_strLayerT = m_cbLayerT.GetName();
	m_bcColorT.GetColorIndex(&m_nColorT);
	m_strLayerB = m_cbLayerB.GetName();
	m_bcColorB.GetColorIndex(&m_nColorB);

	CDialog::OnOK();
}

void CTileDrawDlg::OnButtonHelp() 
{
	// TODO: Add your control notification handler code here
	CallCpHelp(_T("TileDraw"));	
}
