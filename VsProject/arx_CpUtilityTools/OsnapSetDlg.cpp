// ../OsnapSetDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OsnapSetDlg.h"


// OsnapSetDlg 대화 상자입니다.



//  섹션이름 구하기..
static CString GetSectionName( int nIndex )
{
	CString strRet;
	strRet.Format(_T("OSNAP %d"), (nIndex>=9)?0:nIndex+1);
	return strRet;
}

//////////////////////////////////////////////////////////////////////////


IMPLEMENT_DYNAMIC(OsnapSetDlg, CDialog)

OsnapSetDlg::OsnapSetDlg(CWnd* pParent /*=NULL*/)
	: CDialog(OsnapSetDlg::IDD, pParent)
{
}

OsnapSetDlg::~OsnapSetDlg()
{
}

//////////////////////////////////////////////////////////////////////////

BOOL OsnapSetDlg::OsnapSet( int nIndex )
{
	if (nIndex<0 || nIndex>9)	return FALSE;

	CString strSec = GetSectionName(nIndex);
	CString strIni = acpxDataLocation(8) + _T("\\") + INI_FILE_NAME;

	int nOsmode;
	_LoadPro(strSec, _T("Osmode"), nOsmode, 0, strIni);

	struct resbuf rb;
	rb.restype = RTSHORT;
	rb.resval.rint = nOsmode;
	if (acedSetVar(_T("OSMODE"), &rb) != RTNORM)	return FALSE;

	acutPrintf(_T("\n>> \"%s\" 설정이 적용 되었습니다. [ OSMODE : %d ]"), strSec, nOsmode);

	acutPrintf(_T("\n>> 적용 : "));
	if (nOsmode&kEnd)	acutPrintf(_T("끝점, "));
	if (nOsmode&kMid)	acutPrintf(_T("중간점, "));
	if (nOsmode&kCen)	acutPrintf(_T("중심, "));
	if (nOsmode&kNode)	acutPrintf(_T("노드, "));
	if (nOsmode&kQuad)	acutPrintf(_T("사분점, "));
	if (nOsmode&kInt)	acutPrintf(_T("교차점, "));
	if (nOsmode&kIns)	acutPrintf(_T("삽입점, "));
	if (nOsmode&kPerp)	acutPrintf(_T("수직, "));
	if (nOsmode&kTan)	acutPrintf(_T("접점, "));
	if (nOsmode&kNear)	acutPrintf(_T("근처, "));
	if (nOsmode&kApint)	acutPrintf(_T("가상교차점, "));
	if (nOsmode&kExt)	acutPrintf(_T("연장, "));
	if (nOsmode&kPar)	acutPrintf(_T("평행, "));

	acutPrintf(_T("\n"));

	// 사용값 저장..
	_SavePro(_T("OsnapSetDlg"), _T("UsedIndex"), nIndex, strIni);

	return TRUE;
}


void OsnapSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);	 
	DDX_Control(pDX, IDC_OSS_LIST, m_List);
	DDX_Control(pDX, IDC_OSS_BTN_APP, m_btnBitmap[0]);
	DDX_Control(pDX, IDC_OSS_BTN_CEN, m_btnBitmap[1]);
	DDX_Control(pDX, IDC_OSS_BTN_END, m_btnBitmap[2]);
	DDX_Control(pDX, IDC_OSS_BTN_EXT, m_btnBitmap[3]);
	DDX_Control(pDX, IDC_OSS_BTN_INS, m_btnBitmap[4]);
	DDX_Control(pDX, IDC_OSS_BTN_INT, m_btnBitmap[5]);
	DDX_Control(pDX, IDC_OSS_BTN_MID, m_btnBitmap[6]);
	DDX_Control(pDX, IDC_OSS_BTN_NEA, m_btnBitmap[7]);
	DDX_Control(pDX, IDC_OSS_BTN_NOD, m_btnBitmap[8]);
	DDX_Control(pDX, IDC_OSS_BTN_PAR, m_btnBitmap[9]);
	DDX_Control(pDX, IDC_OSS_BTN_PER, m_btnBitmap[10]);
	DDX_Control(pDX, IDC_OSS_BTN_QUA, m_btnBitmap[11]);
	DDX_Control(pDX, IDC_OSS_BTN_TAN, m_btnBitmap[12]);
}

BEGIN_MESSAGE_MAP(OsnapSetDlg, CDialog)
	ON_LBN_SELCHANGE(IDC_OSS_LIST, OnLbnSelchangeOssList)
	ON_BN_CLICKED(IDC_OSS_SELALL, OnBnClickedOssSelall)
	ON_BN_CLICKED(IDC_OSS_UNSELALL, OnBnClickedOssUnselall)
	ON_LBN_DBLCLK(IDC_OSS_LIST, OnLbnDblclkOssList)
END_MESSAGE_MAP()


// OsnapSetDlg 메시지 처리기입니다.

BOOL OsnapSetDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	if (pMsg->message == WM_KEYDOWN) 
	{
		switch (pMsg->wParam) 
		{	
		case '0' : m_List.SetCurSel(9);	OnLbnSelchangeOssList(); return TRUE;
		case '1' : m_List.SetCurSel(0);	OnLbnSelchangeOssList(); return TRUE; 
		case '2' : m_List.SetCurSel(1);	OnLbnSelchangeOssList(); return TRUE; 
		case '3' : m_List.SetCurSel(2);	OnLbnSelchangeOssList(); return TRUE; 
		case '4' : m_List.SetCurSel(3);	OnLbnSelchangeOssList(); return TRUE; 
		case '5' : m_List.SetCurSel(4);	OnLbnSelchangeOssList(); return TRUE; 
		case '6' : m_List.SetCurSel(5);	OnLbnSelchangeOssList(); return TRUE; 
		case '7' : m_List.SetCurSel(6);	OnLbnSelchangeOssList(); return TRUE; 
		case '8' : m_List.SetCurSel(7);	OnLbnSelchangeOssList(); return TRUE; 
		case '9' : m_List.SetCurSel(8);	OnLbnSelchangeOssList(); return TRUE; 

		case VK_NUMPAD0 : m_List.SetCurSel(9);	OnLbnSelchangeOssList(); return TRUE;
		case VK_NUMPAD1 : m_List.SetCurSel(0);	OnLbnSelchangeOssList(); return TRUE; 
		case VK_NUMPAD2 : m_List.SetCurSel(1);	OnLbnSelchangeOssList(); return TRUE; 
		case VK_NUMPAD3 : m_List.SetCurSel(2);	OnLbnSelchangeOssList(); return TRUE; 
		case VK_NUMPAD4 : m_List.SetCurSel(3);	OnLbnSelchangeOssList(); return TRUE; 
		case VK_NUMPAD5 : m_List.SetCurSel(4);	OnLbnSelchangeOssList(); return TRUE; 
		case VK_NUMPAD6 : m_List.SetCurSel(5);	OnLbnSelchangeOssList(); return TRUE; 
		case VK_NUMPAD7 : m_List.SetCurSel(6);	OnLbnSelchangeOssList(); return TRUE; 
		case VK_NUMPAD8 : m_List.SetCurSel(7);	OnLbnSelchangeOssList(); return TRUE; 
		case VK_NUMPAD9 : m_List.SetCurSel(8);	OnLbnSelchangeOssList(); return TRUE; 

		case VK_ADD :		OnBnClickedOssSelall();		return TRUE; 
		case VK_SUBTRACT :	OnBnClickedOssUnselall();	return TRUE; 					 

		case VK_OEM_PLUS :	OnBnClickedOssSelall();		return TRUE; 
		case VK_OEM_MINUS :	OnBnClickedOssUnselall();	return TRUE; 
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}


BOOL OsnapSetDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	SET_ICON_ARX_APP;

	// 오스냅 아이콘 설정..
	COLORREF clr = RGB(255,255,255);
	m_btnBitmap[0].SetBitmaps(IDB_OSS_APP, clr);
	m_btnBitmap[1].SetBitmaps(IDB_OSS_CEN, clr);
	m_btnBitmap[2].SetBitmaps(IDB_OSS_END, clr);
	m_btnBitmap[3].SetBitmaps(IDB_OSS_EXT, clr);
	m_btnBitmap[4].SetBitmaps(IDB_OSS_INS, clr);
	m_btnBitmap[5].SetBitmaps(IDB_OSS_INT, clr);
	m_btnBitmap[6].SetBitmaps(IDB_OSS_MID, clr);
	m_btnBitmap[7].SetBitmaps(IDB_OSS_NEA, clr);
	m_btnBitmap[8].SetBitmaps(IDB_OSS_NOD, clr);
	m_btnBitmap[9].SetBitmaps(IDB_OSS_PAR, clr);
	m_btnBitmap[10].SetBitmaps(IDB_OSS_PER, clr);
	m_btnBitmap[11].SetBitmaps(IDB_OSS_QUA, clr);
	m_btnBitmap[12].SetBitmaps(IDB_OSS_TAN, clr);
	int i;
	for (i=0;i<13;i++)
	{
		m_btnBitmap[i].SetFlat(TRUE);
		m_btnBitmap[i].SetWindowText(_T(""));
		m_btnBitmap[i].DrawBorder(FALSE);
	}

	// 리스트 채우기..	  
	for (i=0;i<10;i++)
	{
		m_List.AddString(GetSectionName(i));
	}																	  
					  
	// 사용항목 선택..
	CString strIni = acpxDataLocation(8) + _T("\\") + INI_FILE_NAME;
	_LoadPro(_T("OsnapSetDlg"), _T("UsedIndex"), m_nSelection, 0, strIni);
	m_List.SetCurSel(m_nSelection);
	LoadProfile(TRUE);	 

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void OsnapSetDlg::LoadProfile( BOOL bLoad /*= TRUE*/ )
{
	if (m_nSelection<0 || m_nSelection>9)	return;

	int nOsmode = 0;
	CString strSec = GetSectionName(m_nSelection);
	CString strIni = acpxDataLocation(8) + _T("\\") + INI_FILE_NAME;

	if (bLoad)
	{
		_LoadPro(strSec, _T("Osmode"), nOsmode, 0, strIni);
		if (nOsmode>kBITALL || nOsmode<0)	nOsmode = 0;

		SetCheckData(this, IDC_OSS_CHK_APP, (nOsmode&kApint)?1:0);
		SetCheckData(this, IDC_OSS_CHK_CEN, (nOsmode&kCen)?1:0);
		SetCheckData(this, IDC_OSS_CHK_END, (nOsmode&kEnd)?1:0);
		SetCheckData(this, IDC_OSS_CHK_EXT, (nOsmode&kExt)?1:0);
		SetCheckData(this, IDC_OSS_CHK_INS, (nOsmode&kIns)?1:0);
		SetCheckData(this, IDC_OSS_CHK_INT, (nOsmode&kInt)?1:0);
		SetCheckData(this, IDC_OSS_CHK_MID, (nOsmode&kMid)?1:0);
		SetCheckData(this, IDC_OSS_CHK_NEA, (nOsmode&kNear)?1:0);
		SetCheckData(this, IDC_OSS_CHK_NOD, (nOsmode&kNode)?1:0);
		SetCheckData(this, IDC_OSS_CHK_PAR, (nOsmode&kPar)?1:0);
		SetCheckData(this, IDC_OSS_CHK_PER, (nOsmode&kPerp)?1:0);
		SetCheckData(this, IDC_OSS_CHK_QUA, (nOsmode&kQuad)?1:0);
		SetCheckData(this, IDC_OSS_CHK_TAN, (nOsmode&kTan)?1:0);

		UpdateData(FALSE);
	}
	else
	{
		UpdateData(TRUE);

		if ( GetCheckData(this, IDC_OSS_CHK_APP) ) nOsmode|=kApint;
		if ( GetCheckData(this, IDC_OSS_CHK_CEN) ) nOsmode|=kCen;	
		if ( GetCheckData(this, IDC_OSS_CHK_END) ) nOsmode|=kEnd;	
		if ( GetCheckData(this, IDC_OSS_CHK_EXT) ) nOsmode|=kExt;	
		if ( GetCheckData(this, IDC_OSS_CHK_INS) ) nOsmode|=kIns;	
		if ( GetCheckData(this, IDC_OSS_CHK_INT) ) nOsmode|=kInt;	
		if ( GetCheckData(this, IDC_OSS_CHK_MID) ) nOsmode|=kMid;	
		if ( GetCheckData(this, IDC_OSS_CHK_NEA) ) nOsmode|=kNear;
		if ( GetCheckData(this, IDC_OSS_CHK_NOD) ) nOsmode|=kNode;
		if ( GetCheckData(this, IDC_OSS_CHK_PAR) ) nOsmode|=kPar;	
		if ( GetCheckData(this, IDC_OSS_CHK_PER) ) nOsmode|=kPerp;
		if ( GetCheckData(this, IDC_OSS_CHK_QUA) ) nOsmode|=kQuad;
		if ( GetCheckData(this, IDC_OSS_CHK_TAN) ) nOsmode|=kTan;	

		_SavePro(strSec, _T("Osmode"), nOsmode, strIni);
	}
}

BOOL OsnapSetDlg::DestroyWindow()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	return CDialog::DestroyWindow();
}

void OsnapSetDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	LoadProfile(FALSE);

	// 현재 선택값으로 오스냅 설정..
	OsnapSet(m_nSelection);	

	CDialog::OnOK();
}

void OsnapSetDlg::OnBnClickedOssSelall()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCheckData(this, IDC_OSS_CHK_APP, 1);
	SetCheckData(this, IDC_OSS_CHK_CEN, 1);
	SetCheckData(this, IDC_OSS_CHK_END, 1);
	SetCheckData(this, IDC_OSS_CHK_EXT, 1);
	SetCheckData(this, IDC_OSS_CHK_INS, 1);
	SetCheckData(this, IDC_OSS_CHK_INT, 1);
	SetCheckData(this, IDC_OSS_CHK_MID, 1);
	SetCheckData(this, IDC_OSS_CHK_NEA, 1);
	SetCheckData(this, IDC_OSS_CHK_NOD, 1);
	SetCheckData(this, IDC_OSS_CHK_PAR, 1);
	SetCheckData(this, IDC_OSS_CHK_PER, 1);
	SetCheckData(this, IDC_OSS_CHK_QUA, 1);
	SetCheckData(this, IDC_OSS_CHK_TAN, 1);
}

void OsnapSetDlg::OnBnClickedOssUnselall()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.	
	SetCheckData(this, IDC_OSS_CHK_APP, 0);
	SetCheckData(this, IDC_OSS_CHK_CEN, 0);
	SetCheckData(this, IDC_OSS_CHK_END, 0);
	SetCheckData(this, IDC_OSS_CHK_EXT, 0);
	SetCheckData(this, IDC_OSS_CHK_INS, 0);
	SetCheckData(this, IDC_OSS_CHK_INT, 0);
	SetCheckData(this, IDC_OSS_CHK_MID, 0);
	SetCheckData(this, IDC_OSS_CHK_NEA, 0);
	SetCheckData(this, IDC_OSS_CHK_NOD, 0);
	SetCheckData(this, IDC_OSS_CHK_PAR, 0);
	SetCheckData(this, IDC_OSS_CHK_PER, 0);
	SetCheckData(this, IDC_OSS_CHK_QUA, 0);
	SetCheckData(this, IDC_OSS_CHK_TAN, 0);
}
		 
void OsnapSetDlg::OnLbnSelchangeOssList()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.	

	LoadProfile(FALSE);

	m_nSelection = m_List.GetCurSel();

	// 저장값 불러오기.
	LoadProfile(TRUE);	 
}

void OsnapSetDlg::OnLbnDblclkOssList()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	OnOK();
}
