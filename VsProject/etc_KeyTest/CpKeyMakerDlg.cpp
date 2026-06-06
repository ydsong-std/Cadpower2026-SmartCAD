// CpKeyMakerDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "CpKeyMaker.h"
#include "CpKeyMakerDlg.h"


long getHardDriveComputerID(); // diskid32.cpp
extern CString GetHardDriveSerialNumber();	//-- by iknow... 2007.1.9 --//	// diskid32.cpp



#ifdef _DEBUG
#define new DEBUG_NEW
#endif






// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// 대화 상자 데이터
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원

// 구현
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()


// CCpKeyMakerDlg 대화 상자



CCpKeyMakerDlg::CCpKeyMakerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCpKeyMakerDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CCpKeyMakerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CCpKeyMakerDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON1, OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON2, OnBnClickedButton2)
	ON_BN_CLICKED(IDC_BUTTON3, OnBnClickedButton3)
	ON_BN_CLICKED(IDC_BUTTON4, OnBnClickedButton4)
END_MESSAGE_MAP()


// CCpKeyMakerDlg 메시지 처리기

BOOL CCpKeyMakerDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	// 프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	
	return TRUE;  // 컨트롤에 대한 포커스를 설정하지 않을 경우 TRUE를 반환합니다.
}

void CCpKeyMakerDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면 
// 아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
// 프레임워크에서 이 작업을 자동으로 수행합니다.

void CCpKeyMakerDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다. 
HCURSOR CCpKeyMakerDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CCpKeyMakerDlg::OnBnClickedButton1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString str3;
	UpdateData(TRUE);
	GetDlgItem(IDC_EDIT3)->GetWindowText(str3);

	TCHAR decode[16] = {0};
	_tcscpy(decode, str3);

	for (int i=0; i<4; i++) 
		if (!Decoding(decode))	break;

	GetDlgItem(IDC_EDIT5)->SetWindowText(decode);
	UpdateData(FALSE);
}

void CCpKeyMakerDlg::OnBnClickedButton2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString str1,  str2, str3;
	UpdateData(TRUE);
	GetDlgItem(IDC_EDIT1)->GetWindowText(str1);
	GetDlgItem(IDC_EDIT2)->GetWindowText(str2);
	LPTSTR lpszBuf = str3.GetBuffer(64);

	GetAuthoCode(str1, str2, lpszBuf);


	//typedef int (*CallFunc)(LPCWSTR, LPCWSTR, LPWSTR);
	//HINSTANCE hDll= ::LoadLibrary(_T("D:\\- Work\\cadpower 2008\\VsProject\\ord_CpAutho\\Debug\\CpAutho.dll"));
	//if (hDll)	
	//{
	//	CallFunc lpCallFunc;
	//	char szBuf[_MAX_PATH] = {0};
	//	lpCallFunc = (CallFunc)::GetProcAddress(hDll, "GetAuthoCode");	//-- by iknow... 2006.5.2 --//
	//	if (lpCallFunc) 
	//	{
	//		wchar_t wszBuffer[_MAX_PATH] = {0};
	//		lpCallFunc(CT2W(str1), CT2W(str2), wszBuffer);
	//		str3 = CW2A(wszBuffer);
	//	}
	//	::FreeLibrary(hDll);
	//}



	GetDlgItem(IDC_EDIT4)->SetWindowText(lpszBuf);
	str3.ReleaseBuffer();
	UpdateData(FALSE);
}

void CCpKeyMakerDlg::OnBnClickedButton3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//-- by iknow... 2005.5.19 --//

//	CString strPath = acpxComnLocation() + _T("\\") + LOCK_FILE_NAME;
//	typedef int (*CallFunc)(int, LPCTSTR, int);
//	HINSTANCE hDll = NULL;
//	hDll = ::LoadLibrary(strPath);
//
////	LOCK_OK();
//	LOCK_WIZ(_T("00000000000")); // Unicode 2006.05
//
//
//	::FreeLibrary(hDll);
}



CString CCpKeyMakerDlg::DiskIDNumber(CString DN)
//BOOL CCpKeyMakerDlg::SetDiskIDNumber(CString DN)
{
	CString strDn;

	// DiskID (7) -> Hexadecimal
	if (DN.GetLength() > 7)
		return CString(_T("")); // Unicode 2006.05
	else if(DN.GetLength() < 7) 
	{
		CString temp = _T("0"); // Unicode 2006.05
		for(int i = DN.GetLength(); i<6; i++) temp += _T("0"); // Unicode 2006.05
		strDn.Format(_T("%s%s"), temp, DN);  // Unicode 2006.05
	}
	else 
		strDn = DN;

	return strDn;
}

CString CCpKeyMakerDlg::GenerateAppKey1(int nPCODE, TCHAR chAuhto) // Unicode 2006.05
{
	CString app1;
	CString strDiskID = acpxHddID();
	CString DN = DiskIDNumber(strDiskID);


	CString temp = GetOnlyNumber(DN); // Unicode 2006.05
	TCHAR cTmp[16];
	_stprintf(cTmp, _T("%d%s"), nPCODE, DN); // Unicode 2006.05
	int sum = 0;

	if (temp.IsEmpty()) 
		cTmp[8] = _T('0'); // Unicode 2006.05
	else 
	{
		for(int i=0; i<temp.GetLength(); i++) sum += temp[i] - _T('0'); // Unicode 2006.05
		cTmp[8] = sum % 10 + _T('0'); // Unicode 2006.05
	}

	//	cTmp[9] = 'p'; // 신규 식별 코드 'p' 버전
	//	cTmp[9] = 'a'; // 신규 식별 코드 'a' 버전		
	//	cTmp[9] = 'b'; // 신규 식별 코드 'b' 버전 // 캐드파워 2005 제품군
	cTmp[9] = chAuhto;	
	cTmp[10] = _T('\0'); // Unicode 2006.05
	DN.Format(_T("%s"), cTmp); // Unicode 2006.05

	//	m_ac = Filtering(DN, "ladoiscap");
	app1 = DN; // 그대로 넣기로 결정되었기에...

	return app1;
}

CString CCpKeyMakerDlg::GenerateAppKey2(LPCTSTR lpszSn) 
{	 

	TCHAR szAcadSn[16] = {0};
	_tcscpy(szAcadSn, lpszSn);	

	if (_tcslen(szAcadSn) == 11) 
	{
		for (int i=0; i<4; i++) 
			if (!Encoding(szAcadSn)) break;
	}

	return CString(szAcadSn);
}

CString CCpKeyMakerDlg::GetOnlyNumber(CString str)
{
	if (str.IsEmpty()) return str;

	TCHAR *text=NULL; // Unicode 2006.05
	text = str.GetBuffer(0);

	int cnt = 0;
	while (*text < _T('0') || *text > _T('9')) { // Unicode 2006.05
		text++;
		cnt++;
		if(cnt >= str.GetLength()) return _T(""); // Unicode 2006.05
	}

	int len = _tcslen(text); // Unicode 2006.05

	for (int i=0; i<len; i++) {
		if (*(text+i) < _T('0') || *(text+i) > _T('9')) { //숫자가 아니면.. // Unicode 2006.05
			for (int j=i; j<len-1; j++)
				*(text+j) = *(text+j+1);
			len--;
			i--; // 잘 생각해봐.. 왜인지.
			*(text+len) = _T('\0'); // Unicode 2006.05
		}
	}
	str.Format(_T("%s"), text); // Unicode 2006.05

	return str;
}


void CCpKeyMakerDlg::OnBnClickedButton4()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	GetDlgItem(IDC_EDIT2)->SetWindowText(GenerateAppKey1(CP2008_KEY_PCODE, CP2008_AUTHO_CHAR1));
	GetDlgItem(IDC_EDIT3)->SetWindowText(GenerateAppKey2(_T("00000000000"))); // Unicode 2006.05
}



