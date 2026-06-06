// GroundSymbolDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "GroundSymbolDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGroundSymbolDlg dialog


CGroundSymbolDlg::CGroundSymbolDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CGroundSymbolDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CGroundSymbolDlg)
	m_nAngle = 0;
	//}}AFX_DATA_INIT

	m_nColor = 256;

	m_hBmp = NULL;

	DWORD dwType = CEditEx::FT_DIGIT | CEditEx::FT_OTHER;
	m_ecGap.SetFilterType(dwType);
	m_ecGap.SetOtherFilter(_T("."));
}


void CGroundSymbolDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CGroundSymbolDlg)
	DDX_Control(pDX, IDC_EDIT_GAP, m_ecGap);
	DDX_Control(pDX, IDC_BUTTON_COLOR, m_bcColor);
	DDX_Control(pDX, IDC_COMBO_LAYER, m_cbLayer);
	DDX_Radio(pDX, IDC_RADIO_ANGLE_1, m_nAngle);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CGroundSymbolDlg, CDialog)
	//{{AFX_MSG_MAP(CGroundSymbolDlg)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnButtonHelp)
	ON_BN_CLICKED(IDC_RADIO_ANGLE_1, OnRadioOption)
	ON_BN_CLICKED(IDC_RADIO_ANGLE_2, OnRadioOption)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CGroundSymbolDlg message handlers

BOOL CGroundSymbolDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// TODO: Add extra initialization here
	TCHAR buf[64];	
	ads_rtos(m_dGap, -1, -1, buf);
	m_ecGap.SetWindowText(buf);

	OnRadioOption();

	m_cbLayer.Init(m_strLayer);

	m_bcColor.SetColorIndex(m_nColor, m_cbLayer.GetSelLayerColor(), 7);
	m_bcColor.UpdateColor();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CGroundSymbolDlg::OnRadioOption() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	if (m_hBmp) ::DeleteObject(m_hBmp);
	m_hBmp = ::LoadBitmap(_hdllInstance,
							MAKEINTRESOURCE(m_nAngle?IDB_GROUND_B:IDB_GROUND_A));
	((CStatic *)GetDlgItem(IDC_STATIC_PREVIEW))->SetBitmap(m_hBmp);
}

LRESULT CGroundSymbolDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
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

void CGroundSymbolDlg::OnOK() 
{
	// TODO: Add extra validation here
	CString strTemp;
	m_ecGap.GetWindowText(strTemp);
	ads_distof(strTemp, -1, &m_dGap);

	m_strLayer = m_cbLayer.GetName();
	m_bcColor.GetColorIndex(&m_nColor);

	CDialog::OnOK();
}

void CGroundSymbolDlg::OnButtonHelp() 
{
	// TODO: Add your control notification handler code here
	CallCpHelp(_T("GroundSymbolDraw"));	
}
