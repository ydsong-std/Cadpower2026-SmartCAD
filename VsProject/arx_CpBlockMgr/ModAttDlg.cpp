// ModAttDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include "ModAttDlg.h"
//#include "AcadColor.h"
//#include "extDxfLib.h"
#include "ImportFunc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CModAttDlg dialog


CModAttDlg::CModAttDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CModAttDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CModAttDlg)
	m_strString = _T("");
	m_dHeight = 0.0;
	m_strJustify = _T("");
	m_dOblique = 0.0;
	m_dRotation = 0.0;
	m_dWidthFactor = 0.0;
	//}}AFX_DATA_INIT
	m_nBlockColor = 0;
	m_bMText = FALSE;
}


void CModAttDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CModAttDlg)
	DDX_Control(pDX, IDC_COMBO_STYLE, m_cbStyle);
	DDX_Control(pDX, IDC_COMBO_LAYER, m_cbLayer);
	DDX_Control(pDX, IDC_BUTTON_COLOR, m_btColor);
	DDX_Text(pDX, IDC_EDIT_STRING, m_strString);
	DDX_Text(pDX, IDC_EDIT_HEIGHT, m_dHeight);
	DDX_CBString(pDX, IDC_COMBO_JUSTIFY, m_strJustify);
	DDX_Text(pDX, IDC_EDIT_OBLIQUE, m_dOblique);
	DDX_Text(pDX, IDC_EDIT_ROTATION, m_dRotation);
	DDX_Text(pDX, IDC_EDIT_WIDTHFACTOR, m_dWidthFactor);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CModAttDlg, CDialog)
	//{{AFX_MSG_MAP(CModAttDlg)
	ON_BN_CLICKED(IDC_BUTTON_COLOR, OnButtonColor)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOSTYLE_SELCHANGE, OnStyleSelChanged)
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CModAttDlg message handlers

BOOL CModAttDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here

	if (!m_strTitle.IsEmpty())
		SetWindowText(m_strTitle);

	m_cbStyle.Init(m_idStyle);
	m_cbLayer.Init(m_strLayer);

	SetColor();

	if (m_bMText) {
		GetDlgItem(IDC_EDIT_WIDTHFACTOR)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_OBLIQUE)->EnableWindow(FALSE);
		CComboBox *pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_JUSTIFY);
		for (int i=0; i<6; i++) pCombo->DeleteString(i);
	}
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CModAttDlg::SetColor()
{
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	m_btColor.SetWindowText(AcadColorText(m_nColor, TRUE));

	if (m_nColor == 0) m_btColor.SetBkColor(AcadRgb(m_nBlockColor));
	else if (m_nColor == 256) m_btColor.SetBkColor(AcadRgb(nLayerColor));
	else m_btColor.SetBkColor(AcadRgb(m_nColor));
}

void CModAttDlg::OnButtonColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

//	if (!acedSetColorDialog(color, true, nLayerColor)) return;
	if (!ColorSelect((UINT&)color, TRUE, nLayerColor, m_nBlockColor)) return;

	m_nColor = color;
	SetColor();
}

LRESULT CModAttDlg::OnStyleSelChanged(WPARAM wParam, LPARAM lParam)
{
	int nIndex = (int)lParam;

//	m_cbStyle.GetLBText(nIndex, m_strStyle);
	AcDbObjectId styleId;
	styleId.setFromOldId((LONG_PTR)m_cbStyle.GetItemData(nIndex)); // 2007.1 x64 Migration
//	DWORD data = m_cbStyle.GetItemData(nIndex);
//	::memcpy(&styleId, &data, sizeof(AcDbObjectId));
	m_idStyle = styleId;

	AcDbTextStyleTableRecord *pRecord;
	if (acdbOpenObject(pRecord, styleId, AcDb::kForRead) == Acad::eOk) {
		m_dHeight = pRecord->textSize();
		m_dOblique = pRecord->obliquingAngle();
		m_dWidthFactor = pRecord->xScale();
		pRecord->close();
	}

	return 1L;
}

LRESULT CModAttDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{
	int nIndex = (int)lParam;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if ((UINT)wParam == IDC_COMBO_LAYER) {
		m_strLayer = m_cbLayer.GetName();
		m_btColor.SetBkColor(AcadRgb(nLayerColor));
		m_btColor.SetWindowText(_T("ByLayer"));
		m_nColor = 256;
	}

	return 1L;
}
/*
BOOL CModAttDlg::ExtractJustify(AcDb::TextHorzMode nHMode, AcDb::TextVertMode nVMode)
{
	switch (m_nJustify) {
	case 0: nHMode = AcDb::kTextLeft; nVMode = AcDb::kTextBase; break;
	case 1: break;
	case 2: break;
	case 3: break;
	case 4: break;
	case 5: break;
	case 6: break;
	case 7: break;
	case 8: break;
	case 9: break;
	case 10: break;
	case 11: break;
	case 12: break;
	case 13: break;
	case 14: break;
	case 15: break;
	default: return FALSE;
	}

	return TRUE;
}
*/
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

bool ExtractJustifyM(const TCHAR* strJustify, enum AcDbMText::AttachmentPoint &eAttach) 
{
	if (_tcsicmp(strJustify, _T("Top Left"))==0) eAttach = AcDbMText::kTopLeft; 
	else if (_tcsicmp(strJustify, _T("Top Center"))==0) eAttach = AcDbMText::kTopCenter; 
	else if (_tcsicmp(strJustify, _T("Top Right"))==0) eAttach = AcDbMText::kTopRight; 
	else if (_tcsicmp(strJustify, _T("Middle Left"))==0) eAttach = AcDbMText::kMiddleLeft; 
	else if (_tcsicmp(strJustify, _T("Middle Center"))==0) eAttach = AcDbMText::kMiddleCenter; 
	else if (_tcsicmp(strJustify, _T("Middle Right"))==0) eAttach = AcDbMText::kMiddleRight; 
	else if (_tcsicmp(strJustify, _T("Bottom Left"))==0) eAttach = AcDbMText::kBottomLeft; 
	else if (_tcsicmp(strJustify, _T("Bottom Center"))==0) eAttach = AcDbMText::kBottomCenter; 
	else if (_tcsicmp(strJustify, _T("Bottom Right"))==0) eAttach = AcDbMText::kBottomRight; 
	else return false;

	return true;
}

bool GenJustifyM(enum AcDbMText::AttachmentPoint eAttach, TCHAR* strJustify) 
{
	switch (eAttach) {
	case AcDbMText::kTopLeft: _tcscpy(strJustify, _T("Top Left")); break; 
	case AcDbMText::kTopCenter: _tcscpy(strJustify, _T("Top Center")); break; 
	case AcDbMText::kTopRight: _tcscpy(strJustify, _T("Top Right")); break; 
	case AcDbMText::kMiddleLeft: _tcscpy(strJustify, _T("Middle Left")); break; 
	case AcDbMText::kMiddleCenter: _tcscpy(strJustify, _T("Middle Center")); break; 
	case AcDbMText::kMiddleRight: _tcscpy(strJustify, _T("Middle Right")); break; 
	case AcDbMText::kBottomLeft: _tcscpy(strJustify, _T("Bottom Left")); break; 
	case AcDbMText::kBottomCenter: _tcscpy(strJustify, _T("Bottom Center")); break; 
	case AcDbMText::kBottomRight: _tcscpy(strJustify, _T("Bottom Right")); break; 
	default: return false;
	}

	return true;
}
