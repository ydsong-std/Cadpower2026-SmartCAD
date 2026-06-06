// WizardPage1.cpp : implementation file
//

#include "stdafx.h"
#include "WizardPage1.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


//-- by iknow... 2007.4.16 --// 패치 형태 통합으로 수정...
//bool ProcessUnzip(LPCTSTR lpctZipDPNE, LPCTSTR lpctExtractDPNE);

IMPLEMENT_DYNCREATE(CWizardPage1, CPropertyPageEx)
IMPLEMENT_DYNCREATE(CWizardPage2, CPropertyPageEx)
IMPLEMENT_DYNCREATE(CWizardPage3, CPropertyPageEx)
IMPLEMENT_DYNCREATE(CWizardPage4, CPropertyPageEx)


/////////////////////////////////////////////////////////////////////////////
// CWizardPage1 property page

CWizardPage1::CWizardPage1()
: CPropertyPageEx(CWizardPage1::IDD, IDS_CAPTION, 0, 0)
{
	//{{AFX_DATA_INIT(CWizardPage1)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_psp.dwFlags |= PSP_HIDEHEADER;
	m_psp.dwFlags &= ~PSP_HASHELP;
}

CWizardPage1::~CWizardPage1()
{
}

void CWizardPage1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPageEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWizardPage1)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CWizardPage1, CPropertyPageEx)
	//{{AFX_MSG_MAP(CWizardPage1)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CWizardPage1::OnSetActive() 
{
	// TODO: Add your specialized code here and/or call the base class	
	CPropertySheetEx* pSheet = (CPropertySheetEx*)GetParent();
	ASSERT_KINDOF(CPropertySheetEx, pSheet);
	pSheet->SetWizardButtons(PSWIZB_NEXT);	
	return CPropertyPageEx::OnSetActive();
}


/////////////////////////////////////////////////////////////////////////////
// CWizardPage2 property page

CWizardPage2::CWizardPage2()
: CPropertyPageEx(CWizardPage2::IDD, 0, 0, 0)
//: CPropertyPageEx(CWizardPage2::IDD, IDS_CAPTION, IDS_HEADER_TITLE, IDS_HEADER_SUB_TITLE)
{
	//{{AFX_DATA_INIT(CWizardPage2)
	//}}AFX_DATA_INIT
	m_psp.dwFlags |= PSP_DEFAULT|PSP_USEHEADERTITLE|PSP_USEHEADERSUBTITLE;
	m_psp.dwFlags &= ~PSP_HASHELP;

	if (IDS_CAPTION != 0) {
		VERIFY(m_strCaption.LoadString(IDS_CAPTION));
		m_psp.pszTitle = m_strCaption;
		m_psp.dwFlags |= PSP_USETITLE;
	}
//-- by iknow... 2006.4.26 --//
	m_strHeaderTitle = acpxProductName();
	m_strHeaderSubTitle.Format(_T("%s를 최신의 정보로 업데이트 합니다."), acpxProductName());	
	//if (IDS_HEADER_TITLE != 0)
	//	VERIFY(m_strHeaderTitle.LoadString(IDS_HEADER_TITLE));
	//if (IDS_HEADER_SUB_TITLE != 0)
	//	VERIFY(m_strHeaderSubTitle.LoadString(IDS_HEADER_SUB_TITLE));
//
}

CWizardPage2::~CWizardPage2()
{
}

void CWizardPage2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPageEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWizardPage2)
	DDX_Radio(pDX, IDC_RADIO_ACCEPT, m_accept);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CWizardPage2, CPropertyPageEx)
	//{{AFX_MSG_MAP(CWizardPage2)
	ON_BN_CLICKED(IDC_RADIO_ACCEPT, OnRadioAccept)
	ON_BN_CLICKED(IDC_RADIO_DECLINE, OnRadioDecline)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


BOOL CWizardPage2::OnInitDialog() 
{
	CPropertyPageEx::OnInitDialog();
	
	// TODO: Add extra initialization here
	m_agreement.SubclassDlgItem(IDC_EDIT_AGREEMENT, this);
	CString FileName = acpxLocation() + _T("\\") + UPDATE_LICENSE_TXT;
	m_agreement.FileOpen(FileName);
	m_accept = 1;
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CWizardPage2::OnSetActive() 
{
	// TODO: Add your specialized code here and/or call the base class
	m_agreement.SetSel(-1, 0);
	m_agreement.HideCaret();
	OnRadioDecline();

	return CPropertyPageEx::OnSetActive();
}

void CWizardPage2::OnRadioAccept() 
{
	// TODO: Add your control notification handler code here
	CPropertySheetEx* pSheet = (CPropertySheetEx*)GetParent();
	ASSERT_KINDOF(CPropertySheetEx, pSheet);
	pSheet->SetWizardButtons(PSWIZB_NEXT);	
}

void CWizardPage2::OnRadioDecline() 
{
	// TODO: Add your control notification handler code here
	CPropertySheetEx* pSheet = (CPropertySheetEx*)GetParent();
	ASSERT_KINDOF(CPropertySheetEx, pSheet);
	pSheet->SetWizardButtons(NULL);
}

/////////////////////////////////////////////////////////////////////////////
// CWizardPage3 property page

CWizardPage3::CWizardPage3()
: CPropertyPageEx(CWizardPage3::IDD, IDS_CAPTION, IDS_HEADER_TITLE, IDS_HEADER_SUB_TITLE)
{
	//{{AFX_DATA_INIT(CWizardPage3)
	m_bProc1 = FALSE;
	m_bProc2 = FALSE;
	m_bProc3 = FALSE;
	m_bProc4 = FALSE;
	//}}AFX_DATA_INIT
	m_bIsDone = FALSE;
	m_bViewInfo = TRUE;

	m_psp.dwFlags |= PSP_HIDEHEADER;
	m_psp.dwFlags &= ~PSP_HASHELP;
}

CWizardPage3::~CWizardPage3()
{
}

void CWizardPage3::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPageEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWizardPage3)
	DDX_Control(pDX, IDC_PRG_UPDATE, m_prog);
	DDX_Check(pDX, IDC_CHK_VIEWINFO, m_bViewInfo);
	DDX_Check(pDX, IDC_CHK_PROC1, m_bProc1);
	DDX_Check(pDX, IDC_CHK_PROC2, m_bProc2);
	DDX_Check(pDX, IDC_CHK_PROC3, m_bProc3);
	DDX_Check(pDX, IDC_CHK_PROC4, m_bProc4);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CWizardPage3, CPropertyPageEx)
	//{{AFX_MSG_MAP(CWizardPage3)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


BOOL CWizardPage3::OnInitDialog() 
{
	CPropertyPageEx::OnInitDialog();
	
	// TODO: Add extra initialization here
	CPropertySheetEx* pSheet = (CPropertySheetEx*)GetParent();
	ASSERT_KINDOF(CPropertySheetEx, pSheet);
	(pSheet->GetDlgItem(ID_WIZNEXT))->SetWindowText(_T("시작(&S)"));

	GetDlgItem(IDC_CHK_VIEWINFO)->ShowWindow(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CWizardPage3::OnSetActive() 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CPropertyPageEx::OnSetActive();
}

LRESULT CWizardPage3::OnWizardNext() 
{
	// TODO: Add your specialized code here and/or call the base class
	if (!m_bIsDone) {
		startUpdate();
	}
	return CPropertyPageEx::OnWizardNext();
}

BOOL CWizardPage3::OnWizardFinish() 
{
	// TODO: Add your specialized code here and/or call the base class
	UpdateData(TRUE);	

//	업데이트 내용 표시.
	if (m_bViewInfo) {
		CString txtfile = acpxLocation() + _T("\\") + UPDATE_PATCH_INFO;
		if (_taccess(txtfile, 0) != -1)
			::ShellExecute(NULL, _T("open"), txtfile, NULL, NULL, SW_SHOWNORMAL);
	}
	return CPropertyPageEx::OnWizardFinish();
}

BOOL CWizardPage3::startUpdate()
{
	m_bIsDone = TRUE;

	CWizardSheet* pDlg = (CWizardSheet*)GetParent();
	ASSERT_KINDOF(CPropertySheetEx, pDlg);

	pDlg->SetWizardButtons(PSWIZB_DISABLEDFINISH);
	pDlg->ThreadFunc(NULL);

//  체크 버튼 보이기.
	GetDlgItem(IDC_CHK_VIEWINFO)->ShowWindow(TRUE);
	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CWizardPage4 property page

CWizardPage4::CWizardPage4()
: CPropertyPageEx(CWizardPage4::IDD, IDS_CAPTION, IDS_HEADER_TITLE, IDS_HEADER_SUB_TITLE)
{
	//{{AFX_DATA_INIT(CWizardPage4)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CWizardPage4::~CWizardPage4()
{
}

void CWizardPage4::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPageEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWizardPage4)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWizardPage4, CPropertyPageEx)
	//{{AFX_MSG_MAP(CWizardPage4)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
