// MessageDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MessageDlg.h"
//#include "CpVersion.h"	//-- by iknow... 2004.12.10 --//	refactoring...

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMessageDlg dialog


CMessageDlg::CMessageDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMessageDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMessageDlg)
	//}}AFX_DATA_INIT

	m_hBmpUp = NULL;
	m_hBmpLogo = NULL;
}

CMessageDlg::~CMessageDlg()
{
	if (m_hBmpUp) ::DeleteObject(m_hBmpUp);
	if (m_hBmpLogo) ::DeleteObject(m_hBmpLogo);
}

void CMessageDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMessageDlg)
	DDX_Control(pDX, IDC_STATIC_TEXT2, m_scText2);
	DDX_Control(pDX, IDC_STATIC_TEXT1, m_scText1);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMessageDlg, CDialog)
	//{{AFX_MSG_MAP(CMessageDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMessageDlg message handlers

BOOL CMessageDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	// TODO: Add extra initialization here

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// Set BMP...
	InitBmp();

	m_scText1.SetFontName(_T("MS Sans Serif"));
	m_scText1.SetFontBold(TRUE);
	m_scText1.SetFontSize(18);

	CString strMsg;
	strMsg.Format(_T("%s를 사용해 주셔서 감사합니다."), acpxProductName());
	m_scText1.SetText(strMsg);

	m_scText2.SetFontName(_T("MS Sans Serif"));
	m_scText2.SetFontBold(TRUE);
	m_scText2.SetFontSize(18);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CMessageDlg::InitBmp()
{
	CString strPath = acpxLocation(2) + _T("\\CpResource.dll");  

	HMODULE hModule = ::LoadLibrary(strPath);
	if (!hModule) return FALSE;

	m_hBmpUp = (HBITMAP)::LoadImage(hModule, _T("DDSTARTU"), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR);  
	m_hBmpLogo = (HBITMAP)::LoadImage(hModule, _T("CPLOGO"), IMAGE_BITMAP, 0, 0, LR_LOADMAP3DCOLORS);  
	if (!m_hBmpUp || !m_hBmpLogo) {
		::FreeLibrary(hModule);
		return FALSE;
	}

	((CStatic*)GetDlgItem(IDC_STATIC_UP))->SetBitmap(m_hBmpUp);
	((CStatic*)GetDlgItem(IDC_STATIC_CPLOGO))->SetBitmap(m_hBmpLogo);

	::FreeLibrary(hModule);

	return TRUE;
}