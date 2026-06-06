// Coord2TextDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "Coord2TextDlg.h"
#include ".\coord2textdlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCoord2TextDlg dialog
BOOL CCoord2TextDlg::m_bDetail = FALSE;

CCoord2TextDlg::CCoord2TextDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCoord2TextDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCoord2TextDlg)
	m_strTextFormat = _T("");
	m_bPosMark = FALSE;
	m_strTextAlign = _T("");
	m_nTextPrec = 0;
	//}}AFX_DATA_INIT
//	m_bDetail = FALSE;

	m_nColor = 256;

	DWORD dwType = CEditEx::FT_DIGIT | CEditEx::FT_OTHER;
	m_ecLineGap.SetFilterType(dwType);
	m_ecLineGap.SetOtherFilter(_T("."));
	m_ecTextSize.SetFilterType(dwType);
	m_ecTextSize.SetOtherFilter(_T("."));
}


void CCoord2TextDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCoord2TextDlg)
	DDX_Control(pDX, IDC_COMBO_TEXTSTYLE, m_cbTextStyle);
	DDX_Control(pDX, IDC_COMBO_LAYER, m_cbLayer);
	DDX_Control(pDX, IDC_BUTTON_COLOR, m_bcColor);
	DDX_Control(pDX, IDC_EDIT_LINEGAP, m_ecLineGap);
	DDX_Control(pDX, IDC_EDIT_TEXTSIZE, m_ecTextSize);
	DDX_Text(pDX, IDC_EDIT_TEXTFORMAT, m_strTextFormat);
	DDX_Check(pDX, IDC_CHECK_POSMARK, m_bPosMark);
	DDX_CBString(pDX, IDC_COMBO_TEXTALIGN, m_strTextAlign);
	DDX_CBIndex(pDX, IDC_COMBO_TEXTPREC, m_nTextPrec);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCoord2TextDlg, CDialog)
	//{{AFX_MSG_MAP(CCoord2TextDlg)
	ON_BN_CLICKED(IDC_BUTTON_MOREOPT, OnButtonMoreOpt)
//	ON_BN_CLICKED(IDC_BUTTON_HELP, OnButtonHelp)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOSTYLE_SELCHANGE, OnStyleSelChanged)
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
	ON_BN_CLICKED(IDC_BUTTON_INIT, OnBnClickedButtonInit)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCoord2TextDlg message handlers

BOOL CCoord2TextDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// TODO: Add extra initialization here
	TCHAR buf[64];	

	ads_rtos(m_dLineGap, -1, -1, buf);
	m_ecLineGap.SetWindowText(buf);
	ads_rtos(m_dTextSize, -1, -1, buf);
	m_ecTextSize.SetWindowText(buf);

	m_cbTextStyle.Init(m_idStyle);
	m_cbLayer.Init(m_strLayer);

	m_bcColor.SetColorIndex(m_nColor, m_cbLayer.GetSelLayerColor(), 7);
	m_bcColor.UpdateColor();

	ChangeWindowSize(m_bDetail);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CCoord2TextDlg::ChangeWindowSize(BOOL bDetail)
{
	int nSimple = 240;
	int nDetail = 472;

	CRect rectDlg;
	GetWindowRect(&rectDlg);

	if (bDetail && rectDlg.Width() == nSimple)
		rectDlg.right = rectDlg.left + nDetail;

	if (!bDetail && rectDlg.Width() == nDetail)
		rectDlg.right = rectDlg.left + nSimple;

	MoveWindow(&rectDlg);

	if (m_bDetail) GetDlgItem(IDC_BUTTON_MOREOPT)->SetWindowText(_T("<<"));	
	else GetDlgItem(IDC_BUTTON_MOREOPT)->SetWindowText(_T(">>"));	

	return TRUE;
}

void CCoord2TextDlg::OnButtonMoreOpt() 
{
	// TODO: Add your control notification handler code here
	m_bDetail = !m_bDetail;
	ChangeWindowSize(m_bDetail);
}

LRESULT CCoord2TextDlg::OnStyleSelChanged(WPARAM wParam, LPARAM lParam)
{
	int nIndex = (int)lParam;
	if (nIndex == CB_ERR) return 0L;

	AcDbObjectId styleId;
	styleId.setFromOldId((LONG_PTR)m_cbTextStyle.GetItemData(nIndex)); // 2007.1 x64 Migration
	m_idStyle = styleId;
	if (m_cbTextStyle.GetHeight()>0.0) m_dTextSize = m_cbTextStyle.GetHeight();

	UpdateData(FALSE);

	return 1L;
}

LRESULT CCoord2TextDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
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

void CCoord2TextDlg::OnOK() 
{
	// TODO: Add extra validation here
	CString strTemp;

	m_ecLineGap.GetWindowText(strTemp);
	ads_distof(strTemp, -1, &m_dLineGap);
	m_ecTextSize.GetWindowText(strTemp);
	ads_distof(strTemp, -1, &m_dTextSize);

	m_strLayer = m_cbLayer.GetName();
	m_bcColor.GetColorIndex(&m_nColor);

	CDialog::OnOK();
}

/////////////////////////////////////////////////////////////////////////////

bool ExtractJustify(const TCHAR* strJustify, enum AcDb::TextHorzMode &eHorzMode, enum AcDb::TextVertMode &eVertMode)	
{
	if (_tcsstr(strJustify, _T("Top"))) eVertMode = AcDb::kTextTop;	
	else if (_tcsstr(strJustify, _T("Middle")) && _tcslen(strJustify)>6) eVertMode = AcDb::kTextVertMid;	
	else if (_tcsstr(strJustify, _T("Bottom"))) eVertMode = AcDb::kTextBottom;	
	else eVertMode = AcDb::kTextBase;

	if (_tcsstr(strJustify, _T("Left"))) eHorzMode = AcDb::kTextLeft;	
	else if (_tcsstr(strJustify, _T("Center"))) eHorzMode = AcDb::kTextCenter;	
	else if (_tcsstr(strJustify, _T("Right"))) eHorzMode = AcDb::kTextRight;	
	else if (_tcsstr(strJustify, _T("Align"))) eHorzMode = AcDb::kTextAlign;	
	else if (_tcsstr(strJustify, _T("Fit"))) eHorzMode = AcDb::kTextFit;	
	else if (_tcsicmp(strJustify, _T("Middle")) == 0) eHorzMode = AcDb::kTextMid;	
	else return false;

	return true;
}

bool GenJustify(enum AcDb::TextHorzMode eHorzMode, enum AcDb::TextVertMode eVertMode, TCHAR* strJustify)	
{
	if (eVertMode == AcDb::kTextTop) _tcscpy(strJustify, _T("Top "));	
	else if (eVertMode == AcDb::kTextVertMid) _tcscpy(strJustify, _T("Middle "));	
	else if (eVertMode == AcDb::kTextBottom) _tcscpy(strJustify, _T("Bottom "));	
	else _tcscpy(strJustify, _T(""));	

	if (eHorzMode == AcDb::kTextLeft) _tcscat(strJustify, _T("Left"));	
	else if (eHorzMode == AcDb::kTextCenter) _tcscat(strJustify, _T("Center"));	
	else if (eHorzMode == AcDb::kTextRight) _tcscat(strJustify, _T("Right"));	
	else if (eHorzMode == AcDb::kTextAlign) _tcscat(strJustify, _T("Align"));	
	else if (eHorzMode == AcDb::kTextFit) _tcscat(strJustify, _T("Fit"));	
	else if (eHorzMode == AcDb::kTextMid) _tcscat(strJustify, _T("Middle"));	
	else return false;

	return true;
}

//-- by iknow... 2005.11.25 --//  일단 비활성화. 추후 전체적으로 추가..
//
//void CCoord2TextDlg::OnButtonHelp() 
//{
//	// TODO: Add your control notification handler code here
//	CallCpHelp("Coord2Text");
//}

//-- by iknow... 2005.11.25 --//	내용 초기화 추가...
void CCoord2TextDlg::OnBnClickedButtonInit()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	GetDlgItem(IDC_EDIT_TEXTFORMAT)->SetWindowText(_T("X=|x|, Y=|y|, Z=|z|"));	
}
