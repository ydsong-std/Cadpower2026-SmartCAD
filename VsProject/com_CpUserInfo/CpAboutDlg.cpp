// CpAboutDlg.cpp : implementation file
//

#include "stdafx.h"
#include "CpUserInfo.h"
#include "CpAboutDlg.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpAboutDlg dialog


CpAboutDlg::CpAboutDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpAboutDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpAboutDlg)
	m_strProductName = _T("");
	m_strSerialNumber = _T("");
	m_strRevision = _T("");
	m_strPatch = _T("");
	//}}AFX_DATA_INIT

	m_hBmpTop = NULL;
}

CpAboutDlg::~CpAboutDlg()
{
	CleanUpBmp();
}


void CpAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpAboutDlg)
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CpAboutDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpAboutDlg message handlers


BOOL CpAboutDlg::InitBmp()
{
	CString strPath = acpxLocation(2) + _T("\\CpResource.dll"); 
	HMODULE hModule = ::LoadLibrary(strPath);
	if (hModule)
	{
		m_hBmpTop = (HBITMAP)::LoadImage(hModule, _T("ABOUTCP"), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR); 
		if (m_hBmpTop)
			((CStatic*)GetDlgItem(IDC_BMP_TOP))->SetBitmap(m_hBmpTop);

		::FreeLibrary(hModule);
	}
	return TRUE;
}

void CpAboutDlg::CleanUpBmp()
{
	if (m_hBmpTop)
		::DeleteObject(m_hBmpTop);
}

BOOL CpAboutDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	InitBmp();

	getAppInfo();

	CString buf;
	buf.Format(
_T("제    품    명  :  %s\r\n\
개 정   번 호  :  %s\r\n\
패 치   버 전  :  %s\r\n\
일 련   번 호  :  %s\r\n\
응 용  코 드 1 :  %s\r\n\
응 용  코 드 2 :  %s\r\n\
권 한   코 드  :  %s")
				, m_strProductName, m_strRevision, m_strPatch, m_strSerialNumber, m_strAppCode1, m_strAppCode2, m_strAuthoCode);
	((CEdit*)GetDlgItem(IDC_ABOUT_EDIT))->SetSel(0,0);	
	GetDlgItem(IDC_ABOUT_EDIT)->SetWindowText(buf);
	UpdateData(TRUE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CpAboutDlg::getAppInfo()
{
	m_strProductName = acpxProductName();	//-- by iknow... 2007.3.13 --//
	m_strRevision = acpxRevision();
	m_strPatch = acpxPatch();
	m_strSerialNumber = acpxSerialNumber();
	m_strAppCode1 = acpxAppCode1();
	m_strAppCode2 = acpxAppCode2();
	m_strAuthoCode = acpxAuthoCode();

}
