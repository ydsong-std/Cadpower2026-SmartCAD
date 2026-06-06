// UserInfoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "CpUserInfo.h"
#include "UserInfoDlg.h"

#include "CpRegUser.h"
#include "SystemInfoDlg.h"
#include "InfoPrintView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CUserInfoDlg dialog


CUserInfoDlg::CUserInfoDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CUserInfoDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CUserInfoDlg)
	m_cadpower_sn = _T("");
	m_company = _T("");
	m_dealer = _T("");
	m_application_code1 = _T("");
	m_application_code2 = _T("");
	m_dealer_phone = _T("");
	m_company_user = _T("");
	m_company_address = _T("");
	m_company_phone = _T("");
	m_company_fax = _T("");
	//}}AFX_DATA_INIT
}


void CUserInfoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CUserInfoDlg)
	DDX_Text(pDX, IDC_CADPOWER_SN, m_cadpower_sn);
	DDX_Text(pDX, IDC_COMPANY, m_company);
	DDX_Text(pDX, IDC_DEALER, m_dealer);
	DDX_Text(pDX, IDC_APPLICATION_CODE1, m_application_code1);
	DDX_Text(pDX, IDC_APPLICATION_CODE2, m_application_code2);
	DDX_Text(pDX, IDC_DEALER_PHONE, m_dealer_phone);
	DDX_Text(pDX, IDC_USER, m_company_user);
	DDX_Text(pDX, IDC_USER_ADDRESS, m_company_address);
	DDX_Text(pDX, IDC_USER_PHONE, m_company_phone);
	DDX_Text(pDX, IDC_USER_FAX, m_company_fax);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CUserInfoDlg, CDialog)
	//{{AFX_MSG_MAP(CUserInfoDlg)
	ON_BN_CLICKED(IDC_USER_HARDWARE_INFO, OnUserHardwareInfo)
	ON_BN_CLICKED(IDC_PRINT, OnPrint)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CUserInfoDlg message handlers

BOOL CUserInfoDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
//	CString company, companyAddress, companyUser, companyPhone, cardDisplay, dealer, dealerPhone;
	CpRegUser rUser;
	if (rUser.IsOpened())
		rUser.Get(m_company, m_company_address, m_company_user, m_company_phone,
		//	m_card_display, m_dealer, m_dealer_phone);
			m_company_fax, m_dealer, m_dealer_phone);

	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CUserInfoDlg::OnUserHardwareInfo() 
{
	// TODO: Add your control notification handler code here
	CSystemInfoDlg dlg;
	dlg.DoModal();
}

void CUserInfoDlg::OnPrint() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	// check input...
	if (m_company.IsEmpty()
		|| m_company_address.IsEmpty()
		|| m_company_user.IsEmpty()
		|| m_company_phone.IsEmpty()
		|| m_company_fax.IsEmpty()
	//	|| m_card_display.IsEmpty()
	//	|| m_dealer.IsEmpty()
	//	|| m_dealer_phone.IsEmpty()
		) {
		MessageBox(_T("항목을 채워주시기 바랍니다."), _T("CADPOWER"), MB_ICONINFORMATION); 
//		return;
	}

	CpRegUser rUser;
	// CpRegUser 키가 registry에 없을 수도 있으므로 IsOpened 체크하지 않는다.
	rUser.Set(m_company, m_company_address, m_company_user, m_company_phone,
	//	m_card_display, m_dealer, m_dealer_phone);
		m_company_fax, m_dealer, m_dealer_phone);
	rUser.save();

	CInfoPrintView pv;
	
	pv.SetAutoCADInfo(_T(""), m_autocad_name);
	pv.SetCADPOWERInfo(m_cadpower_sn, m_application_code1, m_application_code2);
	pv.Printing();
}

void CUserInfoDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	// check input...
	if (m_company.IsEmpty()
		|| m_company_address.IsEmpty()
		|| m_company_user.IsEmpty()
		|| m_company_phone.IsEmpty()
		|| m_company_fax.IsEmpty()
	//	|| m_card_display.IsEmpty()
	//	|| m_dealer.IsEmpty()
	//	|| m_dealer_phone.IsEmpty()
		) {
		MessageBox(_T("항목을 채워주시기 바랍니다."), _T("CADPOWER"), MB_ICONINFORMATION); 
		return;
	}

	CpRegUser rUser;
	// CpRegUser 키가 registry에 없을 수도 있으므로 IsOpened 체크하지 않는다.
	rUser.Set(m_company, m_company_address, m_company_user, m_company_phone,
	//	m_card_display, m_dealer, m_dealer_phone);
		m_company_fax, m_dealer, m_dealer_phone);
	rUser.save();

	CDialog::OnOK();
}
