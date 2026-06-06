// ColumnElev2Dlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "ColumnElev2Dlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CColumnElev2Dlg dialog


CColumnElev2Dlg::CColumnElev2Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CColumnElev2Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CColumnElev2Dlg)
	m_nType = 0;
	m_bBorder = FALSE;
	//}}AFX_DATA_INIT

	m_hBmpTypeA = NULL;
	m_hBmpTypeB = NULL;
	m_hBmpTypeC = NULL;

	DWORD dwType = CEditEx::FT_DIGIT | CEditEx::FT_OTHER;
	m_ecInitValue.SetFilterType(dwType);
	m_ecInitValue.SetOtherFilter(_T("."));
	m_ecIncValue.SetFilterType(dwType);
	m_ecIncValue.SetOtherFilter(_T("."));
}


void CColumnElev2Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CColumnElev2Dlg)
	DDX_Control(pDX, IDC_EDIT_INITVALUE, m_ecInitValue);
	DDX_Control(pDX, IDC_EDIT_INCVALUE, m_ecIncValue);
	DDX_Radio(pDX, IDC_RADIO_TYPE1, m_nType);
	DDX_Check(pDX, IDC_CHECK_BORDER, m_bBorder);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CColumnElev2Dlg, CDialog)
	//{{AFX_MSG_MAP(CColumnElev2Dlg)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnButtonHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CColumnElev2Dlg message handlers

BOOL CColumnElev2Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	if (m_hBmpTypeA) ::DeleteObject(m_hBmpTypeA);
	m_hBmpTypeA = ::LoadBitmap(_hdllInstance, MAKEINTRESOURCE(IDB_CED2_1));
	((CButton*)GetDlgItem(IDC_RADIO_TYPE1))->SetBitmap(m_hBmpTypeA);

	if (m_hBmpTypeB) ::DeleteObject(m_hBmpTypeB);
	m_hBmpTypeB = ::LoadBitmap(_hdllInstance, MAKEINTRESOURCE(IDB_CED2_2));
	((CButton*)GetDlgItem(IDC_RADIO_TYPE2))->SetBitmap(m_hBmpTypeB);

	if (m_hBmpTypeC) ::DeleteObject(m_hBmpTypeC);
	m_hBmpTypeC = ::LoadBitmap(_hdllInstance, MAKEINTRESOURCE(IDB_CED2_3));
	((CButton*)GetDlgItem(IDC_RADIO_TYPE3))->SetBitmap(m_hBmpTypeC);

	TCHAR buf[64];	
//-- by iknow... 2005.12.20 --// luprec 가 0 인경우 사용안돼는 버그 수정.. 십진 소수3자리로 고정
	ads_rtos(m_dInitValue, 2, 3, buf);
	m_ecInitValue.SetWindowText(buf);
	ads_rtos(m_dIncValue, 2, 3, buf);
	m_ecIncValue.SetWindowText(buf);
	//ads_rtos(m_dInitValue, -1, -1, buf);
	//m_ecInitValue.SetWindowText(buf);
	//ads_rtos(m_dIncValue, -1, -1, buf);
	//m_ecIncValue.SetWindowText(buf);
//

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CColumnElev2Dlg::OnOK() 
{
	// TODO: Add extra validation here
	CString strTemp;
//-- by iknow... 2005.12.20 --// luprec 가 0 인경우 사용안돼는 버그 수정.. 십진 소수3자리로 고정
	m_ecInitValue.GetWindowText(strTemp);
	ads_distof(strTemp, 2, &m_dInitValue);
	m_ecIncValue.GetWindowText(strTemp);
	ads_distof(strTemp, 2, &m_dIncValue);
	//m_ecInitValue.GetWindowText(strTemp);
	//ads_distof(strTemp, -1, &m_dInitValue);
	//m_ecIncValue.GetWindowText(strTemp);
	//ads_distof(strTemp, -1, &m_dIncValue);
//
	if (m_dInitValue <= 0 || m_dIncValue <= 0) {
		MessageBox(_T("초기값과 증감값으로 0보다 큰 수를 입력하십시요!!"));	
		return;
	}

	if (m_dInitValue>=1.0) {
		MessageBox(_T("초기값은 1보다 작은 값이어야 합니다!"));	
		return;
	}

	CDialog::OnOK();
}

void CColumnElev2Dlg::OnButtonHelp() 
{
	// TODO: Add your control notification handler code here
	CallCpHelp(_T("ColumnElevDraw"));	
//-- by iknow... 2004.07.06 --//	가능도 하지만.. 때로 불안해서..
//	acedCommand(RTSTR, "\'wid?", RTSTR, "", RTNONE);

}
