// RubbleSymbolDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include "RubbleSymbolDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CRubbleSymbolDlg dialog


CRubbleSymbolDlg::CRubbleSymbolDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CRubbleSymbolDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CRubbleSymbolDlg)
	m_nType = 0;
	m_nAngle = 0;
	//}}AFX_DATA_INIT

	m_nColor = 256;

	m_hBmpTypeA = NULL;
	m_hBmpTypeB = NULL;

	DWORD dwType = CEditEx::FT_DIGIT | CEditEx::FT_OTHER;
	m_ecGap.SetFilterType(dwType);
	m_ecGap.SetOtherFilter(_T("."));
}


void CRubbleSymbolDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CRubbleSymbolDlg)
	DDX_Control(pDX, IDC_EDIT_GAP, m_ecGap);
	DDX_Control(pDX, IDC_BUTTON_COLOR, m_bcColor);
	DDX_Control(pDX, IDC_COMBO_LAYER, m_cbLayer);
	DDX_Radio(pDX, IDC_RADIO_TYPE_A, m_nType);
	DDX_Radio(pDX, IDC_RADIO_ANGLE_1, m_nAngle);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CRubbleSymbolDlg, CDialog)
	//{{AFX_MSG_MAP(CRubbleSymbolDlg)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnButtonHelp)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRubbleSymbolDlg message handlers

BOOL CRubbleSymbolDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// TODO: Add extra initialization here
	if (m_hBmpTypeA) ::DeleteObject(m_hBmpTypeA);
	m_hBmpTypeA = ::LoadBitmap(_hdllInstance, MAKEINTRESOURCE(IDB_RUBBLE_A));
	((CButton*)GetDlgItem(IDC_RADIO_TYPE_A))->SetBitmap(m_hBmpTypeA);

	if (m_hBmpTypeB) ::DeleteObject(m_hBmpTypeB);
	m_hBmpTypeB = ::LoadBitmap(_hdllInstance, MAKEINTRESOURCE(IDB_RUBBLE_B));
	((CButton*)GetDlgItem(IDC_RADIO_TYPE_B))->SetBitmap(m_hBmpTypeB);

	TCHAR buf[64];	
	ads_rtos(m_dGap, -1, -1, buf);
	m_ecGap.SetWindowText(buf);

	m_cbLayer.Init(m_strLayer);

	m_bcColor.SetColorIndex(m_nColor, m_cbLayer.GetSelLayerColor(), 7);
	m_bcColor.UpdateColor();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

LRESULT CRubbleSymbolDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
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

void CRubbleSymbolDlg::OnOK() 
{
	// TODO: Add extra validation here
	CString strTemp;
	m_ecGap.GetWindowText(strTemp);
	ads_distof(strTemp, -1, &m_dGap);

	m_strLayer = m_cbLayer.GetName();
	m_bcColor.GetColorIndex(&m_nColor);

	CDialog::OnOK();
}

void CRubbleSymbolDlg::OnButtonHelp() 
{
	// TODO: Add your control notification handler code here
	CallCpHelp(_T("RubbleSymbolDraw"));	
}
