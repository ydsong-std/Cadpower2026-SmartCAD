// OpenSymbolDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "OpenSymbolDlg.h"
#include "ACADList.h"
//#include "ColorSelect.h"
#include "ImportFunc.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "ProfileFunc.h"
//#include "CpVersion.h"

//#include "CPReg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COpenSymbolDlg dialog


COpenSymbolDlg::COpenSymbolDlg(CWnd* pParent /*=NULL*/)
	: CDialog(COpenSymbolDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(COpenSymbolDlg)
	m_nSymNum = 1;
	m_dSymSize = 600.0;
	m_sSymText = _T("SW");
	m_dTextSize = 150.0;
	m_sSymLayer = _T("0");
	m_sTextLayer = _T("0");
	m_sTextStyle = _T("Standard");
	//}}AFX_DATA_INIT
	m_TextColorIndex = 256;
	m_SymColorIndex = 256;
}


void COpenSymbolDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COpenSymbolDlg)
	DDX_Control(pDX, IDC_TEXT_STYLE, m_cbTextStyle);
	DDX_Control(pDX, IDC_TEXT_COLOR, m_bnTextColor);
	DDX_Control(pDX, IDC_SYMBOL_COLOR, m_bnSymColor);
	DDX_Control(pDX, IDC_TEXT_LAYER, m_cbTextLayer);
	DDX_Control(pDX, IDC_SYMBOL_NUM_SPIN, m_sbSymNum);
	DDX_Control(pDX, IDC_SYMBOL_LAYER, m_cbSymLayer);
	DDX_Text(pDX, IDC_SYMBOL_NUM, m_nSymNum);
	DDX_Text(pDX, IDC_SYMBOL_SIZE, m_dSymSize);
	DDX_CBString(pDX, IDC_SYMBOL_TEXT, m_sSymText);
	DDX_Text(pDX, IDC_TEXT_SIZE, m_dTextSize);
	DDX_CBString(pDX, IDC_SYMBOL_LAYER, m_sSymLayer);
	DDX_CBString(pDX, IDC_TEXT_LAYER, m_sTextLayer);
	DDX_CBString(pDX, IDC_TEXT_STYLE, m_sTextStyle);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COpenSymbolDlg, CDialog)
	//{{AFX_MSG_MAP(COpenSymbolDlg)
	ON_BN_CLICKED(IDC_SYMBOL_COLOR, OnSymbolColor)
	ON_BN_CLICKED(IDC_TEXT_COLOR, OnTextColor)
	ON_CBN_SELCHANGE(IDC_SYMBOL_LAYER, OnSelchangeSymbolLayer)
	ON_CBN_SELCHANGE(IDC_TEXT_LAYER, OnSelchangeTextLayer)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// COpenSymbolDlg message handlers

BOOL COpenSymbolDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	m_sbSymNum.SetRange(0,999);

	GetLayerList(g_LayerList);
	GetTextStyleList(g_TextStyleList);

	///////레이어 초기화///////////////////////////
	m_cbTextLayer.ResetContent();
	m_cbSymLayer.ResetContent();
	POSITION POS = g_LayerList.GetHeadPosition();
	while (POS) {
		LayerRecord *LR = g_LayerList.GetNext(POS);
		m_cbSymLayer.AddString(LR->Name);
		m_cbTextLayer.AddString(LR->Name);
	}
	
	///////문자 스타일 초기화////////////////////////////
	m_cbTextStyle.ResetContent();
	POS = g_TextStyleList.GetHeadPosition();
	while (POS) {
		CString style = g_TextStyleList.GetNext(POS);
		m_cbTextStyle.AddString(style);
	}

	InitComboText();

	LoadVariable();
	UpdateData(false);

	////예외 처리/////////////////////////////////////////
	int index = m_cbTextStyle.FindString(-1, m_sTextStyle);
	if (index == CB_ERR && m_cbTextStyle.GetCount()) m_cbTextStyle.SetCurSel(0);
	else m_cbTextStyle.SetCurSel(index);

	SetColor();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void COpenSymbolDlg::SetColor()
{
	int byLayer, byBlock;
	GetSymLayerColor(byLayer, byBlock);
	m_bnSymColor.SetWindowText(AcadColorText(m_SymColorIndex, TRUE));
	if (m_SymColorIndex == 256) m_bnSymColor.SetBkColor(AcadRgb(byLayer));
	else m_bnSymColor.SetBkColor(AcadRgb(m_SymColorIndex));

	GetTextLayerColor(byLayer, byBlock);
	m_bnTextColor.SetWindowText(AcadColorText(m_TextColorIndex, TRUE));
	if (m_TextColorIndex == 256) m_bnTextColor.SetBkColor(AcadRgb(byLayer));
	else m_bnTextColor.SetBkColor(AcadRgb(m_TextColorIndex));
}

void COpenSymbolDlg::GetSymLayerColor(int &byLayer, int &byBlock)
{
	UpdateData(true);
	POSITION POS = g_LayerList.GetHeadPosition();
	while (POS) {
		LayerRecord *LR = g_LayerList.GetNext(POS);
		if (!m_sSymLayer.CompareNoCase(LR->Name)) {
			byLayer = LR->ByLayer;
			byBlock = LR->ByBlock;
			break;
		}
	}
}

void COpenSymbolDlg::GetTextLayerColor(int &byLayer, int &byBlock)
{
	UpdateData(true);
	POSITION POS = g_LayerList.GetHeadPosition();
	while (POS) {
		LayerRecord *LR = g_LayerList.GetNext(POS);
		if (!m_sTextLayer.CompareNoCase(LR->Name)) {
			byLayer = LR->ByLayer;
			byBlock = LR->ByBlock;
			break;
		}
	}
}

void COpenSymbolDlg::OnSymbolColor() 
{
	// TODO: Add your control notification handler code here
	int byLayer, byBlock;
	GetSymLayerColor(byLayer, byBlock);

	if (!ColorSelect(m_SymColorIndex, TRUE, byLayer, byBlock)) return;
	
	SetColor();
}

void COpenSymbolDlg::OnTextColor() 
{
	// TODO: Add your control notification handler code here
	int byLayer, byBlock;
	GetTextLayerColor(byLayer, byBlock);

	if (!ColorSelect(m_TextColorIndex, TRUE, byLayer, byBlock)) return;
	
	SetColor();
}

void COpenSymbolDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData();
	SaveVariable();
	PutComboText();

	{
		POSITION POS = g_LayerList.GetHeadPosition();
		while (POS) delete g_LayerList.GetNext(POS);
		g_LayerList.RemoveAll();
		g_TextStyleList.RemoveAll();
	}
	
	CDialog::OnOK();
}

void COpenSymbolDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	{
		POSITION POS = g_LayerList.GetHeadPosition();
		while (POS) delete g_LayerList.GetNext(POS);
		g_LayerList.RemoveAll();
		g_TextStyleList.RemoveAll();
	}
	
	CDialog::OnCancel();
}

void COpenSymbolDlg::OnSelchangeSymbolLayer() 
{
	// TODO: Add your control notification handler code here
	int byLayer, byBlock;
	GetSymLayerColor(byLayer, byBlock);
	m_bnSymColor.SetBkColor(AcadRgb(byLayer));
	m_bnSymColor.SetWindowText(_T("ByLayer"));
	m_SymColorIndex = 256;
}

void COpenSymbolDlg::OnSelchangeTextLayer() 
{
	// TODO: Add your control notification handler code here
	int byLayer, byBlock;
	GetTextLayerColor(byLayer, byBlock);
	m_bnTextColor.SetBkColor(AcadRgb(byLayer));
	m_bnTextColor.SetWindowText(_T("ByLayer"));
	m_TextColorIndex = 256;
}

void COpenSymbolDlg::InitComboText()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SYMBOL_TEXT);
	if (!pCombo) return;

	CString filename = acpxDataLocation(8) + _T("\\OpenSym.info"); 
	int nCount = ::GetPrivateProfileInt(_T("OPENSYMTEXT"), _T("count"), 0, filename); 
	for (int i=0; i<nCount; i++) {
		TCHAR key[8], buf[16]; 
		_stprintf(key, _T("data%d"), i+1);  
		::GetPrivateProfileString(_T("OPENSYMTEXT"), key, _T("(none)"), buf, 16, filename);  
		if (_tcsicmp(buf, _T("(none)"))) pCombo->InsertString(0, buf);  
	}
}

void COpenSymbolDlg::PutComboText()
{
	BOOL bExist = FALSE;
	CString filename = acpxDataLocation(8) + _T("\\OpenSym.info"); 
	int nCount = ::GetPrivateProfileInt(_T("OPENSYMTEXT"), _T("count"), 0, filename);  
	for (int i=0; i<nCount; i++) {
		TCHAR key[8], buf[16];  
		_stprintf(key, _T("data%d"), i+1);  
		::GetPrivateProfileString(_T("OPENSYMTEXT"), key, _T("(none)"), buf, 16, filename);  
		if (_tcsicmp(buf, m_sSymText)==0) bExist = TRUE;  
	}
	if (!bExist) {
		TCHAR key[8], buf[16];  
		_stprintf(buf, _T("%d"), nCount+1);  
		::WritePrivateProfileString(_T("OPENSYMTEXT"), _T("count"), buf, filename); 
		_stprintf(key, _T("data%d"), nCount+1); 
		::WritePrivateProfileString(_T("OPENSYMTEXT"), key, m_sSymText, filename); 
	}
}

void COpenSymbolDlg::LoadVariable()
{
//	CString filename = getAppPath() + "OpenSym.info";
//	CPReg cpReg;
//	CString filename = cpReg.Location();
//	if (filename.Right(1) != "\\") filename += "\\";
//	filename += "info\\OpenSym.info";
	CString filename = acpxDataLocation(8) + _T("\\OpenSym.info");  

	_LoadPro(_T("OPEN_SYMBOL"), _T("SymSize"), m_dSymSize, 600.0, filename); 
	_LoadPro(_T("OPEN_SYMBOL"), _T("TextSize"), m_dTextSize, 150.0, filename); 
	_LoadPro(_T("OPEN_SYMBOL"), _T("SymNum"), m_nSymNum, 1, filename); 
	_LoadPro(_T("OPEN_SYMBOL"), _T("SymLayer"), m_sSymLayer, _T("0"), filename); 
	_LoadPro(_T("OPEN_SYMBOL"), _T("SymText"), m_sSymText, _T("AW"), filename); 
	_LoadPro(_T("OPEN_SYMBOL"), _T("TextLayer"), m_sTextLayer, _T("0"), filename); 
	_LoadPro(_T("OPEN_SYMBOL"), _T("TextStyle"), m_sTextStyle, _T("Standard"), filename); 
}

void COpenSymbolDlg::SaveVariable()
{
//	CString filename = getAppPath() + "OpenSym.info";
//	CPReg cpReg;
//	CString filename = cpReg.Location();
//	if (filename.Right(1) != "\\") filename += "\\";
//	filename += "info\\OpenSym.info";
	CString filename = acpxDataLocation(8) + _T("\\OpenSym.info"); 

	_SavePro(_T("OPEN_SYMBOL"), _T("SymSize"), m_dSymSize, filename); 
	_SavePro(_T("OPEN_SYMBOL"), _T("TextSize"), m_dTextSize, filename); 
	_SavePro(_T("OPEN_SYMBOL"), _T("SymNum"), m_nSymNum, filename); 
	_SavePro(_T("OPEN_SYMBOL"), _T("SymLayer"), m_sSymLayer, filename); 
	_SavePro(_T("OPEN_SYMBOL"), _T("SymText"), m_sSymText, filename); 
	_SavePro(_T("OPEN_SYMBOL"), _T("TextLayer"), m_sTextLayer, filename); 
	_SavePro(_T("OPEN_SYMBOL"), _T("TextStyle"), m_sTextStyle, filename); 
}
