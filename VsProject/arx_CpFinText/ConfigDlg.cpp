// Config.cpp : implementation file
////////////////////////////////////////////////////////////////////////////
// 99.08.10
// 수정자 : 안창근
// 원  인 : FinText Config에서 정보들을 제대로 저장하지 못하고 있음.
//          레지스터가 존재하지 않음에 제대로 생성을 못해주고 있음.
// 변  경 : 레지스터를 이용하지 않고, 다른 것들과 동일시 되도록
//          INI파일에 등록토록 변경함.
//          Profile & GetAppPath 파일을 추가함.
////////////////////////////////////////////////////////////////////////////
//

#include "stdafx.h"
#include "ConfigDlg.h"
#include "PlotPen.h"
#include "Utility.h"
#include "Register.h"

//#include "profilefunc.h"
//#include "getAppPath.h"
//#include "CpReg.h"
//#include "CpVersion.h"

CConfigDlg pCFG;

static TCHAR *gpRegisterKey = _T("SOFTWARE\\NCP Global\\Cadpower 2026 SmartCAD\\2026\\CpFinText");	

/////////////////////////////////////////////////////////////////////////////
// CConfigDlg dialog

CConfigDlg::CConfigDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CConfigDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CConfigDlg)
	m_ArrowType = 1;
	m_TextHeight = 0.0;
// blocked by iknow......   plot configuration changed.
//	m_TextPenNo = _T("");
//	m_TextPenWidth = _T("");
//	m_RoomPenNo = _T("");
//	m_RoomPenWidth = _T("");
//	m_ArrowPenNo = _T("");
//	m_ArrowPenWidth = _T("");
	m_TextWidth = 0.0;
	m_ArrowSize = 0.0;
	m_BoxId = -1;
	m_BoxHeight = 0.0;
	m_AreaDigitNo = 0;
	m_RoomHeight = 0.0;
	m_RoomWidth = 0.0;

	//}}AFX_DATA_INIT
	
}


void CConfigDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CConfigDlg)
	DDX_Control(pDX, IDC_COMBO_TEXT_UNIFONT, m_ComboTextUniFont);
	DDX_Control(pDX, IDC_COMBO_TEXT_BIGFONT, m_ComboTextBigFont);
	DDX_Control(pDX, IDC_COMBO_ROOM_UNIFONT, m_ComboRoomUniFont);
	DDX_Control(pDX, IDC_COMBO_ROOM_BIGFONT, m_ComboRoomBigFont);
	DDX_Control(pDX, IDC_COMBO_TEXTLAYER, m_ComboTextLayer);
	DDX_Control(pDX, IDC_COMBO_ARROWLAYER, m_ComboArrowLayer);
	DDX_Control(pDX, IDC_COMBO_ROOMLAYER, m_ComboRoomLayer);
	DDX_Control(pDX, IDC_ROOM_COLOR, m_BtnRoomColor);
	DDX_Control(pDX, IDC_TEXT_COLOR, m_BtnTextColor);
	DDX_Control(pDX, IDC_ARROW_COLOR, m_BtnArrowColor);
	DDX_Radio(pDX, IDC_BOX0, m_BoxId);
	DDX_Radio(pDX, IDC_RADIO_ARROW1, m_ArrowType);
	DDX_Text(pDX, IDC_TEXT_HEIGHT, m_TextHeight);
// blocked by iknow......   plot configuration changed.
//	DDX_Text(pDX, IDC_TEXT_PENNO, m_TextPenNo);
//	DDX_Text(pDX, IDC_TEXT_PENWIDTH, m_TextPenWidth);
//	DDX_Text(pDX, IDC_ROOM_PENNO, m_RoomPenNo);
//	DDX_Text(pDX, IDC_ROOM_PENWIDTH, m_RoomPenWidth);
//	DDX_Text(pDX, IDC_ARROW_PENNO, m_ArrowPenNo);
//	DDX_Text(pDX, IDC_ARROW_PENWIDTH, m_ArrowPenWidth);
	DDX_Text(pDX, IDC_TEXT_WIDTH, m_TextWidth);
	DDX_Text(pDX, IDC_ARROW_SIZE, m_ArrowSize);
	DDX_Text(pDX, IDC_EDIT_BOXHEIGHT, m_BoxHeight);
	DDX_Text(pDX, IDC_EDIT_DIGITNO, m_AreaDigitNo);
	DDX_Text(pDX, IDC_EDIT_ROOMTEXTH, m_RoomHeight);
	DDX_Text(pDX, IDC_EDIT_ROOMTEXTW, m_RoomWidth);

	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CConfigDlg, CDialog)
	//{{AFX_MSG_MAP(CConfigDlg)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_TEXT_COLOR, OnTextColor)
	ON_BN_CLICKED(IDC_ARROW_COLOR, OnArrowColor)
	ON_BN_CLICKED(IDC_ROOM_COLOR, OnRoomtextColor)
	ON_NOTIFY(UDN_DELTAPOS, IDC_TEXT_HEIGHT_SPIN, OnDeltaposTextHeightSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_TEXT_WIDTH_SPIN, OnDeltaposTextWidthSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_ARROW_SPIN_SIZE, OnDeltaposArrowSizeSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_ROOMTH, OnDeltaposSpinRoomTextHeight)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_ROOMTW, OnDeltaposSpinRoomTextWidth)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_BOXHEIGHT, OnDeltaposSpinBoxheight)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_AREADIGIT, OnDeltaposSpinAreaDigit)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChange)
	ON_MESSAGE(WM_LAYERCOLOR_SELCHANGE, OnLayerSelChange)
	ON_MESSAGE(WM_COMBOUNIFONT_SELCHANGE, OnUniFontSelChange)
	ON_MESSAGE(WM_COMBOBIGFONT_SELCHANGE, OnBigFontSelChange)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CConfigDlg message handlers

void CConfigDlg::OnDestroy()
{
	CDialog::OnDestroy();
}

void CConfigDlg::OnOK() 
{
	///////////////////////99.08.10///////////////////////////////////////
	UpdateData(TRUE);
	int index = m_ComboArrowLayer.GetCurSel();
	if (index != CB_ERR) m_ComboArrowLayer.GetLBText(index, m_ArrowLayer);
	index = m_ComboRoomLayer.GetCurSel();
	if (index != CB_ERR) m_ComboRoomLayer.GetLBText(index, m_RoomLayer);
	index = m_ComboTextLayer.GetCurSel();
	if (index != CB_ERR) m_ComboTextLayer.GetLBText(index, m_TextLayer);
	/////////////////////////////////////////////////////////////////////////

	SaveConfigValue();	
	CDialog::OnOK();
}

void CConfigDlg::ReadConfigValue()
{
	/*CRegister Reg(gpRegisterKey);
	
	m_TextUniFont = Reg.ReadKeyStr("Config", "TextUniFont", "굴림");
	m_TextBigFont = Reg.ReadKeyStr("Config", "TextBigFont", "");
	m_TextHeight =  Reg.ReadKeyDouble("Config", "TextHeight", 2.5);
	m_TextWidth =   Reg.ReadKeyDouble("Config", "TextWidth", 1.0);
	m_TextLayer =   Reg.ReadKeyStr("Config", "TextLayer", "TEX");
	m_TextColor =   Reg.ReadKeyInt("Config", "TextColor", 3);

	m_ArrowLayer =  Reg.ReadKeyStr("Config", "ArrowLayer", "SYM");
	m_ArrowColor =  Reg.ReadKeyInt("Config", "ArrowColor", 7);
	m_ArrowSize =   Reg.ReadKeyDouble("Config", "ArrowSize", 1.0);
	m_ArrowType =   Reg.ReadKeyInt("Config", "ArrowType", 1);
	
	m_BoxId = Reg.ReadKeyInt("Config", "BoxId", 2);

	m_RoomUniFont = Reg.ReadKeyStr("Config", "RoomUniFont", "굴림");
	m_RoomBigFont = Reg.ReadKeyStr("Config", "RoomBigFont", "");
	m_RoomHeight = Reg.ReadKeyDouble("Config", "RoomHeight", 3.0);
	m_RoomWidth = Reg.ReadKeyDouble("Config", "RoomWidth", 1.0);
	m_RoomLayer = Reg.ReadKeyStr("Config", "RoomLayer", "TEX");
	m_RoomColor = Reg.ReadKeyInt("Config", "RoomColor", 3);
	m_BoxHeight = Reg.ReadKeyDouble("Config", "BoxHeight", 2.0);
	m_AreaDigitNo = Reg.ReadKeyInt("Config", "AreaDigitNo", 2);

	m_Project = Reg.ReadKeyStr("Config", "Project", "STANDARD");
	m_ListCurId = Reg.ReadKeyInt("Config", "ListCurId", -1);*/
	CString inifile;
//	CPReg cpReg;
//	inifile = cpReg.Location();
//	inifile += "\\Info\\" + _GetDlgInfoFile();
	inifile = acpxDataLocation(8) + _T("\\CPCFG.info"); // modified by lado	
	TCHAR section[20] = _T("FINTEXT CONFIG DLG");	

	_LoadPro(section, _T("TextUniFont"), m_TextUniFont, _T("굴림체"), inifile);	
	_LoadPro(section, _T("TextBigFont"), m_TextBigFont, _T(""), inifile);	
	_LoadPro(section, _T("TextHeight"), m_TextHeight, 2.5, inifile);	
	_LoadPro(section, _T("TextWidth"), m_TextWidth, 1.0, inifile);	
	_LoadPro(section, _T("TextLayer"), m_TextLayer, _T("TEX"), inifile);	
	_LoadPro(section, _T("TextColor"), m_TextColor, 3, inifile);	

	_LoadPro(section, _T("ArrowLayer"), m_ArrowLayer, _T("SYM"), inifile);	
	_LoadPro(section, _T("ArrowColor"), m_ArrowColor, 7, inifile);	
	_LoadPro(section, _T("ArrowSize"), m_ArrowSize, 1.0, inifile);	
	_LoadPro(section, _T("ArrowType"), m_ArrowType, 1, inifile);	
	
	_LoadPro(section, _T("BoxId"), m_BoxId, 2, inifile);	

	_LoadPro(section, _T("RoomUniFont"), m_RoomUniFont, _T("굴림체"), inifile);	
	_LoadPro(section, _T("RoomBigFont"), m_RoomBigFont, _T(""), inifile);	
	_LoadPro(section, _T("RoomHeight"), m_RoomHeight, 3.0, inifile);	
	_LoadPro(section, _T("RoomWidth"), m_RoomWidth, 1.0, inifile);	
	_LoadPro(section, _T("RoomLayer"), m_RoomLayer, _T("TEX"), inifile);	
	_LoadPro(section, _T("RoomColor"), m_RoomColor, 3, inifile);	

	_LoadPro(section, _T("BoxHeight"), m_BoxHeight, 2.0, inifile);	
	_LoadPro(section, _T("AreaDigitNo"), m_AreaDigitNo, 2, inifile);	

	_LoadPro(section, _T("Project"), m_Project, _T("STANDARD"), inifile);	
	_LoadPro(section, _T("ListCurId"), m_ListCurId, -1, inifile); 
}

void CConfigDlg::SaveConfigValue() 
{
	/*CRegister Reg(gpRegisterKey);
	
	Reg.SaveKeyStr("Config", "TextUniFont", m_TextUniFont);
	Reg.SaveKeyStr("Config", "TextBigFont", m_TextBigFont);
	Reg.SaveKeyDouble("Config", "TextHeight", m_TextHeight);
	Reg.SaveKeyDouble("Config", "TextWidth", m_TextWidth);
	Reg.SaveKeyStr("Config", "TextLayer", m_TextLayer);
	Reg.SaveKeyInt("Config", "TextColor", m_TextColor);

	Reg.SaveKeyStr("Config", "ArrowLayer", m_ArrowLayer);
	Reg.SaveKeyInt("Config", "ArrowColor", m_ArrowColor);
	Reg.SaveKeyDouble("Config", "ArrowSize", m_ArrowSize);
	Reg.SaveKeyInt("Config", "ArrowType", m_ArrowType);
	
	Reg.SaveKeyInt("Config", "BoxId", m_BoxId);

	Reg.SaveKeyStr("Config", "RoomUniFont", m_RoomUniFont);
	Reg.SaveKeyStr("Config", "RoomBigFont", m_RoomBigFont);
	Reg.SaveKeyDouble("Config", "RoomHeight", m_RoomHeight);
	Reg.SaveKeyDouble("Config", "RoomWidth", m_RoomWidth);
	Reg.SaveKeyStr("Config", "RoomLayer", m_RoomLayer);
	Reg.SaveKeyInt("Config", "RoomColor", m_RoomColor);
	
	Reg.SaveKeyDouble("Config", "BoxHeight", m_BoxHeight);
	Reg.SaveKeyInt("Config", "AreaDigitNo", m_AreaDigitNo);

	Reg.SaveKeyStr("Config", "Project", m_Project);
	Reg.SaveKeyInt("Config", "ListCurId", m_ListCurId);*/
	CString inifile;
//	CPReg cpReg;
//	inifile = cpReg.Location();
//	inifile += "\\Info\\" + _GetDlgInfoFile();
	inifile = acpxDataLocation(8) + _T("\\CPCFG.info"); // modified by lado	
	TCHAR section[20] = _T("FINTEXT CONFIG DLG");	

	_SavePro(section, _T("TextUniFont"), m_TextUniFont, inifile);	
	_SavePro(section, _T("TextBigFont"), m_TextBigFont, inifile);	
	_SavePro(section, _T("TextHeight"), m_TextHeight, inifile);	
	_SavePro(section, _T("TextWidth"), m_TextWidth, inifile);	
	_SavePro(section, _T("TextLayer"), m_TextLayer, inifile);	
	_SavePro(section, _T("TextColor"), m_TextColor, inifile);	

	_SavePro(section, _T("ArrowLayer"), m_ArrowLayer, inifile);	
	_SavePro(section, _T("ArrowColor"), m_ArrowColor, inifile);	
	_SavePro(section, _T("ArrowSize"), m_ArrowSize, inifile);	
	_SavePro(section, _T("ArrowType"), m_ArrowType, inifile);	
	
	_SavePro(section, _T("BoxId"), m_BoxId, inifile);	
	
	_SavePro(section, _T("RoomUniFont"), m_RoomUniFont, inifile);	
	_SavePro(section, _T("RoomBigFont"), m_RoomBigFont, inifile);	
	_SavePro(section, _T("RoomHeight"), m_RoomHeight, inifile);	
	_SavePro(section, _T("RoomWidth"), m_RoomWidth, inifile);	
	_SavePro(section, _T("RoomLayer"), m_RoomLayer, inifile);	
	_SavePro(section, _T("RoomColor"), m_RoomColor, inifile);	

	_SavePro(section, _T("BoxHeight"), m_BoxHeight, inifile);	
	_SavePro(section, _T("AreaDigitNo"), m_AreaDigitNo, inifile);	

	_SavePro(section, _T("Project"), m_Project, inifile);	
	_SavePro(section, _T("ListCurId"), m_ListCurId, inifile);	
}

BOOL CConfigDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// TODO: Add extra initialization here
	ReadConfigValue();
	InitRadioArrow();
	InitRadioBox();

	m_ComboTextLayer.Init(m_TextLayer, m_TextColor, IDC_TEXT_COLOR, IDC_STATIC_TEXT, this);
	m_ComboArrowLayer.Init(m_ArrowLayer, m_ArrowColor, IDC_ARROW_COLOR, IDC_STATIC_ARROW, this);
	m_ComboRoomLayer.Init(m_RoomLayer, m_RoomColor, IDC_ROOM_COLOR, IDC_STATIC_ROOM, this);

	m_ComboTextUniFont.Init(m_TextUniFont, IDC_COMBO_TEXT_BIGFONT, this);
	m_ComboTextBigFont.Init(m_TextBigFont, this);

	m_ComboRoomUniFont.Init(m_RoomUniFont, IDC_COMBO_ROOM_BIGFONT, this);
	m_ComboRoomBigFont.Init(m_RoomBigFont, this);


// blocked by iknow......   plot configuration changed.
/*
	int PenNo;
	double PenWidth;
	
	GetPlotterPens(m_TextColor, PenNo, PenWidth);
	m_TextPenNo.Format("%d", PenNo);
	m_TextPenWidth.Format("%g", PenWidth);

	GetPlotterPens(m_ArrowColor, PenNo, PenWidth);
	m_ArrowPenNo.Format("%d", PenNo);
	m_ArrowPenWidth.Format("%g", PenWidth);

	GetPlotterPens(m_RoomColor, PenNo, PenWidth);
	m_RoomPenNo.Format("%d", PenNo);
	m_RoomPenWidth.Format("%g", PenWidth);
*/

	UpdateData(FALSE);

	return TRUE;
}

void CConfigDlg::InitRadioArrow()
{
	UINT nID[4] = {
		IDC_RADIO_ARROW1, 
		IDC_RADIO_ARROW2, 
		IDC_RADIO_ARROW3, 
		IDC_RADIO_ARROW4
	};
	UINT rID[4] = {	
		IDB_ARROW1, 
		IDB_ARROW2, 
		IDB_ARROW3, 
		IDB_ARROW4 
	};
	_TCHAR* MSG[4] = {
		_T("속빈 화살 지시선"), 
		_T("속찬 화살 지시선"), 
		_T("속빈 도트 지시선"), 
		_T("속찬 도트 지시선")
	};

	for (int i = 0; i < 4; i++) {
		m_RadioArrow[i].SetInfo(nID[i], this, rID[i], false);
		m_RadioArrow[i].SetToolTip(MSG[i]);
	}

}

void CConfigDlg::InitRadioBox()
{
	UINT nID[6] = {	IDC_BOX0, IDC_BOX1, IDC_BOX2, IDC_BOX3, IDC_BOX4, IDC_BOX5 };
	UINT rID[6] = { IDB_BOX0, IDB_BOX1, IDB_BOX2, IDB_BOX3, IDB_BOX4, IDB_BOX5 };

	for (int i = 0; i < 6; i++) {
		m_RadioBox[i].SetInfo(nID[i], this, rID[i], false);
	}


}

LRESULT CConfigDlg::OnLayerSelChange(WPARAM wParam, LPARAM lParam) 
{
	CWnd *pWnd = (CWnd *)wParam;
	CString name = (TCHAR *)lParam;	

	if (name.IsEmpty()) return 0L;

	if (pWnd->GetDlgCtrlID() == IDC_COMBO_TEXTLAYER) m_TextLayer = name;
	else if (pWnd->GetDlgCtrlID() == IDC_COMBO_ARROWLAYER) m_ArrowLayer = name;
	else if (pWnd->GetDlgCtrlID() == IDC_COMBO_ROOMLAYER) m_RoomLayer = name;

	return 0L;
}

LRESULT CConfigDlg::OnColorSelChange(WPARAM wParam, LPARAM lParam) 
{
// blocked by iknow......   plot configuration changed.
/*
	CWnd *pWnd = (CWnd *)wParam;
	int color = (int)lParam;
	int PenNo;
	double PenWidth;

	if (pWnd->GetDlgCtrlID()  == IDC_COMBO_TEXTLAYER) {
		m_TextColor = color;
		GetPlotterPens(m_TextColor, PenNo, PenWidth);
		m_TextPenNo.Format("%d", PenNo);
		m_TextPenWidth.Format("%g", PenWidth);
	}
	else if (pWnd->GetDlgCtrlID()  == IDC_COMBO_ARROWLAYER) {
		m_ArrowColor = color;
		GetPlotterPens(m_ArrowColor, PenNo, PenWidth);
		m_ArrowPenNo.Format("%d", PenNo);
		m_ArrowPenWidth.Format("%g", PenWidth);
	}
	else if (pWnd->GetDlgCtrlID()  == IDC_COMBO_ROOMLAYER) {
		m_RoomColor = color;
		GetPlotterPens(m_RoomColor, PenNo, PenWidth);
		m_RoomPenNo.Format("%d", PenNo);
		m_RoomPenWidth.Format("%g", PenWidth);
	}
*/
	return 0L;
}

LRESULT CConfigDlg::OnUniFontSelChange(WPARAM wParam, LPARAM lParam) 
{
	CWnd *pWnd = (CWnd *)wParam;
	CString fontname = (TCHAR *)lParam;	
	if (fontname.IsEmpty()) return 0L;
	if (pWnd->GetDlgCtrlID() == IDC_COMBO_TEXT_UNIFONT) m_TextUniFont = fontname;
	else if (pWnd->GetDlgCtrlID() == IDC_COMBO_ROOM_UNIFONT) m_RoomUniFont = fontname;
	return 0L;
}

LRESULT CConfigDlg::OnBigFontSelChange(WPARAM wParam, LPARAM lParam) 
{
	CWnd *pWnd = (CWnd *)wParam;
	CString fontname = (TCHAR *)lParam;	
	if (pWnd->GetDlgCtrlID()  == IDC_COMBO_TEXT_BIGFONT) m_TextBigFont = fontname;
	else if (pWnd->GetDlgCtrlID()  == IDC_COMBO_ROOM_BIGFONT) m_RoomBigFont = fontname;
	return 0L;
}

void CConfigDlg::OnTextColor() 
{
	int color;
	Adesk::Boolean bOk;
	bOk = acedSetColorDialog(color, Adesk::kTrue, m_TextColor);
	if (bOk == Adesk::kTrue) {
		m_TextColor = color;
		m_ComboTextLayer.SetColor(m_TextColor);
	}
}


void CConfigDlg::OnArrowColor() 
{
	int color;
	Adesk::Boolean bOk;
	bOk = acedSetColorDialog(color, Adesk::kTrue, m_ArrowColor);
	if (bOk == Adesk::kTrue) {
		m_ArrowColor = color;
		m_ComboArrowLayer.SetColor(m_ArrowColor);
	}
}

void CConfigDlg::OnRoomtextColor() 
{
	int color;
	Adesk::Boolean bOk;
	bOk = acedSetColorDialog(color, Adesk::kTrue, m_RoomColor);
	if (bOk == Adesk::kTrue) {
		m_RoomColor = color;
		m_ComboRoomLayer.SetColor(m_RoomColor);
	}
}

void CConfigDlg::OnDeltaposTextHeightSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if (pNMUpDown->iDelta == -1) { //incase UP
		m_TextHeight += 0.1;
		if (m_TextHeight > 10.0) m_TextHeight = 10.0;
	}
	else { //incase DOWN
		m_TextHeight -= 0.1;
		if (m_TextHeight < 1.0) m_TextHeight = 1.0;
	}
	UpdateData(FALSE);
	*pResult = 0;
}

void CConfigDlg::OnDeltaposTextWidthSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	UpdateData(TRUE);
	if (pNMUpDown->iDelta == -1) { //incase UP
		m_TextWidth += 0.1;
		if (m_TextWidth > 2.0) m_TextWidth = 2.0;
	}
	else { //incase DOWN
		m_TextWidth -= 0.1;
		if (m_TextWidth < 0.5) m_TextWidth = 0.5;
	}
	UpdateData(FALSE);
	*pResult = 0;
}

void CConfigDlg::OnDeltaposArrowSizeSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	UpdateData(TRUE);
	if (pNMUpDown->iDelta == -1) { //incase UP
		m_ArrowSize += 0.1;
		if (m_ArrowSize > 2.0) m_ArrowSize = 2.0;
	}
	else { //incase DOWN
		m_ArrowSize -= 0.1;
		if (m_ArrowSize < 0.1) m_ArrowSize = 0.1;
	}
	UpdateData(FALSE);
	*pResult = 0;
}

void CConfigDlg::OnDeltaposSpinRoomTextHeight(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	UpdateData(TRUE);
	if (pNMUpDown->iDelta == -1) { //incase UP
		m_RoomHeight += 0.1;
		if (m_RoomHeight > 10.0) m_RoomHeight = 10.0;
	}
	else { //incase DOWN
		m_RoomHeight -= 0.1;
		if (m_RoomHeight < 0.1) m_RoomHeight = 0.1;
	}
	UpdateData(FALSE);
	*pResult = 0;
}

void CConfigDlg::OnDeltaposSpinRoomTextWidth(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	UpdateData(TRUE);
	if (pNMUpDown->iDelta == -1) { //incase UP
		m_RoomWidth += 0.1;
		if (m_RoomWidth > 2.0) m_RoomHeight = 2.0;
	}
	else { //incase DOWN
		m_RoomWidth -= 0.1;
		if (m_RoomWidth < 0.1) m_RoomWidth = 0.1;
	}
	UpdateData(FALSE);	
	*pResult = 0;
}

void CConfigDlg::OnDeltaposSpinBoxheight(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	UpdateData(TRUE);
	if (pNMUpDown->iDelta == -1) { //incase UP
		m_BoxHeight += 0.1;
		if (m_BoxHeight > 4.0) m_BoxHeight = 4.0;
	}
	else { //incase DOWN
		m_BoxHeight -= 0.1;
		if (m_BoxHeight < 1.5) m_BoxHeight = 1.5;
	}
	UpdateData(FALSE);	
	*pResult = 0;
}

void CConfigDlg::OnDeltaposSpinAreaDigit(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	UpdateData(TRUE);
	if (pNMUpDown->iDelta == -1) { //incase UP
		m_AreaDigitNo += 1;
		if (m_AreaDigitNo > 6) m_AreaDigitNo = 6;
	}
	else { //incase DOWN
		m_AreaDigitNo -= 1;
		if (m_AreaDigitNo < 0) m_AreaDigitNo = 0;
	}
	UpdateData(FALSE);	
	*pResult = 0;
}

