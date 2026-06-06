// ConfigDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ConfigDlg.h"
#include "Utility.h"
#include "Register.h"
#include <aced.h>


CConfigDlg  gConfig;

/////////////////////////////////////////////////////////////////////////////
// CConfigDlg dialog


CConfigDlg::CConfigDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CConfigDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CConfigDlg)
	m_bRoundUpArea = TRUE;
	m_bRoundUpCalc = TRUE;
	m_bRoundUpSumArea = TRUE;
	m_iDigitArea = 6;
	m_iDigitCalc = 3;
	m_iDigitSumArea = 2;
	m_dTextHeight = 2.5;
	m_dTextWidth = 1.0;
	m_Pi = 3.141592;
	//}}AFX_DATA_INIT
}


void CConfigDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CConfigDlg)
	DDX_Control(pDX, IDC_COMBO_LAYER_BOUNDARY, m_ComboLayerBoundary);
	DDX_Control(pDX, IDC_COLOR_BOUNDARY, m_BtnColorBoundary);
	DDX_Control(pDX, IDC_COMBO_UNIFONT, m_ComboUniFont);
	DDX_Control(pDX, IDC_COMBO_BIGFONT, m_ComboBigFont);
	DDX_Control(pDX, IDC_COMBO_LAYER_TEXT, m_ComboLayerText);
	DDX_Control(pDX, IDC_COMBO_LAYER_LINE, m_ComboLayerLine);
	DDX_Control(pDX, IDC_COLOR_TEXT, m_BtnColorText);
	DDX_Control(pDX, IDC_COLOR_LINE, m_BtnColorLine);
	DDX_Check(pDX, IDC_CHECK_ROUNDUP_AREA, m_bRoundUpArea);
	DDX_Check(pDX, IDC_CHECK_ROUNDUP_CALC, m_bRoundUpCalc);
	DDX_Check(pDX, IDC_CHECK_ROUNDUP_SUMAREA, m_bRoundUpSumArea);
	DDX_Text(pDX, IDC_EDIT_AREA_DIGIT, m_iDigitArea);
	DDX_Text(pDX, IDC_EDIT_CALC_DIGIT, m_iDigitCalc);
	DDX_Text(pDX, IDC_EDIT_SUMAREA_DIGIT, m_iDigitSumArea);
	DDX_Text(pDX, IDC_EDIT_TEXT_HEIGHT, m_dTextHeight);
	DDX_Text(pDX, IDC_EDIT_TEXT_WIDTH, m_dTextWidth);
	DDX_Text(pDX, IDC_EDIT_PI, m_Pi);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CConfigDlg, CDialog)
	//{{AFX_MSG_MAP(CConfigDlg)
	ON_BN_CLICKED(IDC_COLOR_LINE, OnColorLine)
	ON_BN_CLICKED(IDC_COLOR_TEXT, OnColorText)
	ON_BN_CLICKED(IDC_COLOR_BOUNDARY, OnColorBoundary)
	ON_BN_CLICKED(IDC_BUTTON_PI, OnButtonPi)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOUNIFONT_SELCHANGE, OnUniFontSelChange)
	ON_MESSAGE(WM_COMBOBIGFONT_SELCHANGE, OnBigFontSelChange)
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChange)
	ON_MESSAGE(WM_LAYERCOLOR_SELCHANGE, OnColorSelChange)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CConfigDlg message handlers

void CConfigDlg::Initialize()
{
	m_sLayerBoundary = gRegister.ReadKeyStr(_T("Config"), _T("LayerBoundary"), _T("AREABOUNDARY")); 
	m_iColorBoundary = gRegister.ReadKeyInt(_T("Config"), _T("ColorBoundary"), 3); 

	m_sLayerLine = gRegister.ReadKeyStr(_T("Config"), _T("LayerLine"), _T("AREALINE")); 
	m_iColorLine = gRegister.ReadKeyInt(_T("Config"), _T("ColorLine"), 1); 

    // Unicode: Leaving as char type
	m_sLayerText = gRegister.ReadKeyStr(_T("Config"), _T("LayerText"), _T("AREATEXT")); 
	m_iColorText = gRegister.ReadKeyInt(_T("Config"), _T("ColorText"), 7); 

	m_sUniFont = gRegister.ReadKeyStr(_T("Config"), _T("UniFont"), _T("굴림")); 
	m_sBigFont = gRegister.ReadKeyStr(_T("Config"), _T("BigFont"), _T("")); 
	m_dTextHeight = gRegister.ReadKeyDouble(_T("Config"), _T("TextHeight"), 2.5); 
	m_dTextWidth = gRegister.ReadKeyDouble(_T("Config"), _T("TextWidth"), 1.0); 

	m_iDigitCalc = gRegister.ReadKeyInt(_T("Config"), _T("DigitCalc"), 3); 
	m_iDigitArea = gRegister.ReadKeyInt(_T("Config"), _T("DigitArea"), 6); 
	m_iDigitSumArea = gRegister.ReadKeyInt(_T("Config"), _T("DigitSumArea"), 2); 

	m_iDigitCalc = gRegister.ReadKeyInt(_T("Config"), _T("RoundUpCalc"), 1); 
	m_iDigitArea = gRegister.ReadKeyInt(_T("Config"), _T("RoundUpArea"), 1); 
	m_iDigitSumArea = gRegister.ReadKeyInt(_T("Config"), _T("RoundUpSumArea"), 1); 
	m_Pi = gRegister.ReadKeyDouble(_T("Config"), _T("Pi"), 3.14159); 

	m_bModified = FALSE;

	CreateLayer(m_sLayerBoundary, m_iColorBoundary);
	CreateLayer(m_sLayerLine, m_iColorLine);
	CreateLayer(m_sLayerText, m_iColorText);

}
//////////////////////////////////////////////////////////////////////////
void CConfigDlg::SaveConfigIniValue()
{
	gRegister.SaveKeyStr(_T("Config"), _T("LayerBoundary"), m_sLayerBoundary);
	gRegister.SaveKeyInt(_T("Config"), _T("ColorBoundary"), m_iColorBoundary); 

	gRegister.SaveKeyStr(_T("Config"), _T("LayerLine"), m_sLayerLine); 
	gRegister.SaveKeyInt(_T("Config"), _T("ColorLine"), m_iColorLine); 

	gRegister.SaveKeyStr(_T("Config"), _T("LayerText"), m_sLayerText); 
	gRegister.SaveKeyInt(_T("Config"), _T("ColorText"), m_iColorText); 

	gRegister.SaveKeyStr(_T("Config"), _T("UniFont"), m_sUniFont); 
	gRegister.SaveKeyStr(_T("Config"), _T("BigFont"), m_sBigFont); 
	gRegister.SaveKeyDouble(_T("Config"), _T("TextHeight"), m_dTextHeight); 
	gRegister.SaveKeyDouble(_T("Config"), _T("TextWidth"), m_dTextWidth); 

	gRegister.SaveKeyInt(_T("Config"), _T("DigitCalc"), m_iDigitCalc); 
	gRegister.SaveKeyInt(_T("Config"), _T("DigitArea"), m_iDigitArea); 
	gRegister.SaveKeyInt(_T("Config"), _T("DigitSumArea"), m_iDigitSumArea); 

	gRegister.SaveKeyInt(_T("Config"), _T("RoundUpCalc"), m_iDigitCalc); 
	gRegister.SaveKeyInt(_T("Config"), _T("RoundUpArea"), m_iDigitArea); 
	gRegister.SaveKeyInt(_T("Config"), _T("RoundUpSumArea"), m_iDigitSumArea); 

	gRegister.SaveKeyDouble(_T("Config"), _T("Pi"), m_Pi); 
	
}


BOOL CConfigDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_ComboLayerBoundary.Init(m_sLayerBoundary, m_iColorBoundary, 
		IDC_COLOR_BOUNDARY, IDC_STATIC_BOUNDARY_COLOR, this);
	m_ComboLayerLine.Init(m_sLayerLine, m_iColorLine, IDC_COLOR_LINE, IDC_STATIC_LINE_COLOR, this);
	m_ComboLayerText.Init(m_sLayerText, m_iColorText, IDC_COLOR_TEXT, IDC_STATIC_TEXT_COLOR, this);

	m_ComboUniFont.Init(m_sUniFont, IDC_COMBO_BIGFONT, this);
	m_ComboBigFont.Init(m_sBigFont, this);

	return TRUE;
}

void CConfigDlg::OnOK() 
{
	UpdateData(TRUE);
	SaveConfigIniValue();
	
	CDialog::OnOK();
}

LRESULT CConfigDlg::OnUniFontSelChange(WPARAM wParam, LPARAM lParam) 
{
	CWnd *pWnd = (CWnd *)wParam;
	m_sUniFont = (TCHAR *)lParam; 
	return 0L;
}

LRESULT CConfigDlg::OnBigFontSelChange(WPARAM wParam, LPARAM lParam) 
{
	CWnd *pWnd = (CWnd *)wParam;
	m_sBigFont = (TCHAR *)lParam; 
	return 0L;
}

LRESULT CConfigDlg::OnLayerSelChange(WPARAM wParam, LPARAM lParam) 
{
	CWnd *pCombo = (CWnd *)wParam;
	CString name = (TCHAR *)lParam; 
	if (name.IsEmpty()) return 0L;

	if (pCombo->GetDlgCtrlID() == IDC_COMBO_LAYER_LINE) m_sLayerLine = name;
	else if (pCombo->GetDlgCtrlID() == IDC_COMBO_LAYER_TEXT) m_sLayerText = name;
	else if (pCombo->GetDlgCtrlID() == IDC_COMBO_LAYER_BOUNDARY) m_sLayerBoundary = name;

	return 0L;

}

LRESULT CConfigDlg::OnColorSelChange(WPARAM wParam, LPARAM lParam) 
{
	CWnd *pCombo = (CWnd *)wParam;
	int color = (int)lParam;

	if (pCombo->GetDlgCtrlID() == IDC_COMBO_LAYER_LINE) m_iColorLine = color;
	else if (pCombo->GetDlgCtrlID() == IDC_COMBO_LAYER_TEXT) m_iColorText = color;
	else if (pCombo->GetDlgCtrlID() == IDC_COMBO_LAYER_BOUNDARY) m_iColorBoundary = color;

	return 0L;

}

void CConfigDlg::OnColorLine() 
{
	int color;
	Adesk::Boolean bOk;
	bOk = acedSetColorDialog(color, Adesk::kTrue, m_iColorLine);
	if (bOk == Adesk::kTrue) 
	{
		m_iColorLine = color;
		m_ComboLayerLine.SetColor(m_iColorLine);
	}

}

void CConfigDlg::OnColorText() 
{
	int color;
	Adesk::Boolean bOk;
	bOk = acedSetColorDialog(color, Adesk::kTrue, m_iColorText);
	if (bOk == Adesk::kTrue) {
		m_iColorText = color;
		m_ComboLayerText.SetColor(m_iColorText);
	}
}


void CConfigDlg::OnColorBoundary() 
{
	int color;
	Adesk::Boolean bOk;
	bOk = acedSetColorDialog(color, Adesk::kTrue, m_iColorBoundary);
	if (bOk == Adesk::kTrue) {
		m_iColorBoundary = color;
		m_ComboLayerBoundary.SetColor(m_iColorBoundary);
	}
}

void CConfigDlg::OnButtonPi() 
{
	m_Pi = 3.141592;
	UpdateData(FALSE);
	getPiString();
}

CString CConfigDlg::getPiString()
{
	TCHAR str[30]; 
	_stprintf(str, _T("%.12f"), m_Pi); 
	int len = _tcslen(str); 
	for (int i = len - 1; i >= 0; i--) {
		if (str[i] == _T('0')) str[i] = _T('\0'); 
		else break;
	}
	CString csString;
	csString = str;
	return csString;
}