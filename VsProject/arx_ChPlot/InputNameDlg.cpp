// InputNameDlg.cpp : implementation file
//

#include "stdafx.h"
#include "InputNameDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CInputNameDlg dialog


CInputNameDlg::CInputNameDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CInputNameDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CInputNameDlg)
	m_strName = _T("");
	m_strTitle = _T("");
	//}}AFX_DATA_INIT

	m_nMode =0;
}


void CInputNameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CInputNameDlg)
	DDX_Text(pDX, IDC_PN_NAME, m_strName);
	DDX_Text(pDX, IDC_PN_TITLE, m_strTitle);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CInputNameDlg, CDialog)
	//{{AFX_MSG_MAP(CInputNameDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CInputNameDlg message handlers

BOOL CInputNameDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.11.1 --// 아이콘 추가.

	if(m_nMode ==0){
		SetWindowText(_T("폴더명 입력"));  // Unicode 2006.05	
		m_strTitle = _T("폴더명을 입력하세요.");  // Unicode 2006.05	
	}
	else if(m_nMode ==1){
		SetWindowText(_T("플롯설정 이름 입력"));  // Unicode 2006.05	
		m_strTitle = _T("플롯설정 이름을 입력하세요");  // Unicode 2006.05	
	}
	else{
		SetWindowText(_T("커맨드설정 이름 입력"));  // Unicode 2006.05	
		m_strTitle = _T("커맨드설정 이름을 입력하세요");  // Unicode 2006.05	
	}
	
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CInputNameDlg::OnOK() 
{
	UpdateData(TRUE);
	
	CDialog::OnOK();
}
