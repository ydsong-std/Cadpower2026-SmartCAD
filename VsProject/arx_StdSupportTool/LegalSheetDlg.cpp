#include "stdafx.h"
#include "LegalSheetDlg.h"

IMPLEMENT_DYNAMIC(CLegalSheetDlg, CDialog)

CLegalSheetDlg::CLegalSheetDlg(CStdSheetData* sData, CWnd* pParent /*=NULL*/)
	: CDialog(CLegalSheetDlg::IDD, pParent)
	, m_uiA3(1)
	, m_uiA2(1)
	, m_uiA1(1)
	, m_uiA0(1)
{
	m_sheetData = sData;
}

CLegalSheetDlg::~CLegalSheetDlg()
{

}

void CLegalSheetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDT_SCALE, m_dScale);
	DDX_Radio(pDX, IDC_RAD_A3, (int&)m_uiA3);
	DDX_Radio(pDX, IDC_RAD_A2, (int&)m_uiA2);
	DDX_Radio(pDX, IDC_RAD_A1, (int&)m_uiA1);
	DDX_Radio(pDX, IDC_RAD_A0, (int&)m_uiA0);
	DDX_Control(pDX, IDC_RAD_VA3, m_btn_vert);
	DDX_Control(pDX, IDC_RAD_HA3, m_btn_hor);
	DDX_Control(pDX, IDC_SPN_SCALE, m_spin_scale);
}

BEGIN_MESSAGE_MAP(CLegalSheetDlg, CDialog)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_RAD_VA3, &CLegalSheetDlg::OnBnClickedRadVa3)
	ON_BN_CLICKED(IDC_RAD_HA3, &CLegalSheetDlg::OnBnClickedRadHa3)
	ON_BN_CLICKED(IDOK, &CLegalSheetDlg::OnBnClickedOk)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPN_SCALE, &CLegalSheetDlg::OnDeltaposSpnScale)
END_MESSAGE_MAP()

BOOL CLegalSheetDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	Init();

	return TRUE;
}

void CLegalSheetDlg::Init()
{
	m_dScale = m_sheetData->m_dScale;
	m_spin_scale.SetRange(10,100);

	switch(m_sheetData->m_iPaper)
	{
	case 0:
		m_uiA0 = 0;
		break;
	case 1:
		m_uiA1 = 0;
		break;
	case 2:
		m_uiA2 = 0;
		break;
	case 3:
		m_uiA3 = 0;
		break;
	default:
		m_uiA0 = 0;
		m_uiA1 = 1;
		m_uiA2 = 1;
		m_uiA3 = 1;
		break;
	}

	if( m_sheetData->m_sheetDir == 0 )
	{
		m_vRGB = SELECTED_COLOR;
		m_hRGB = DESELECT_COLOR;
	}
	else
	{
		m_vRGB = DESELECT_COLOR;
		m_hRGB = SELECTED_COLOR;
	}

	CBitmap va3;
	CBitmap ha3;

	va3.LoadBitmap(IDB_BITMAP_STDVA3);
	ha3.LoadBitmap(IDB_BITMAP_STDHA3);

	m_btn_vert.SetBitmap(va3);
	m_btn_hor.SetBitmap(ha3);

	va3.Detach();
	ha3.Detach();

	UpdateData(FALSE);
}

void CLegalSheetDlg::OnBnClickedRadVa3()
{
	m_vRGB = SELECTED_COLOR;
	m_hRGB = DESELECT_COLOR;
	GetDlgItem(IDC_STC_TYPEA)->Invalidate();
	GetDlgItem(IDC_STC_TYPEB)->Invalidate();
}

void CLegalSheetDlg::OnBnClickedRadHa3()
{
	m_vRGB = DESELECT_COLOR;
	m_hRGB = SELECTED_COLOR;
	GetDlgItem(IDC_STC_TYPEA)->Invalidate();
	GetDlgItem(IDC_STC_TYPEB)->Invalidate();
}

void CLegalSheetDlg::OnBnClickedOk()
{
	UpdateData(TRUE);

	if(m_uiA0 == 0 )       m_sheetData->m_iPaper = 0;
	else if(m_uiA1 == 0 )  m_sheetData->m_iPaper = 1;
	else if(m_uiA2 == 0 )  m_sheetData->m_iPaper = 2;
	else if(m_uiA3 == 0 )  m_sheetData->m_iPaper = 3;

	m_sheetData->m_dScale = m_dScale;
	m_sheetData->m_sheetDir = (m_vRGB == SELECTED_COLOR) ? 0 : 1;

	OnOK();
}

void CLegalSheetDlg::OnDeltaposSpnScale(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	CString strScale = _T("");

	if( pNMUpDown->iDelta > 0 )
	{
		m_dScale+=10;
		strScale.Format(_T("%.0f"),m_dScale);
		SetDlgItemText(IDC_EDT_SCALE,strScale);
	}
	else
	{
		if((m_dScale - 10) <= 0)
			m_dScale = 1;
		else
			m_dScale -= 10;

		strScale.Format(_T("%.0f"),m_dScale);
		SetDlgItemText(IDC_EDT_SCALE,strScale);	
	}
	*pResult = 0;
}

HBRUSH CLegalSheetDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	if(pWnd->m_hWnd == GetDlgItem(IDC_STC_TYPEA)->GetSafeHwnd())
	{
		pDC->SetBkColor(m_vRGB);
		GetDlgItem(IDC_STC_TYPEB)->GetDC()->SetBkColor(m_hRGB);
	}
	else if(pWnd->m_hWnd == GetDlgItem(IDC_STC_TYPEB)->GetSafeHwnd())
	{
		pDC->SetBkColor(m_hRGB);
		GetDlgItem(IDC_STC_TYPEA)->GetDC()->SetBkColor(m_vRGB);
	}
	return hbr;
}