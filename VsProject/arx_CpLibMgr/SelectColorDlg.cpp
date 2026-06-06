// SelectColorDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "SelectColorDlg.h"
//#include "AcadColor.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "extDxfLib.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSelectColorDlg dialog


CSelectColorDlg::CSelectColorDlg(UINT InitialColorIndex, BOOL LogicalColor, 
								 UINT LayerColor, UINT BlockColor,
								 CWnd* pParent /*=NULL*/)
	: CDialog(CSelectColorDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSelectColorDlg)
	m_colorvalue = _T("");
	//}}AFX_DATA_INIT
	m_ColorIndex = InitialColorIndex;
	m_InitialColor = InitialColorIndex;
	m_LogicalColor = LogicalColor;
	m_LayerColor = LayerColor;
	m_BlockColor = BlockColor;
}


void CSelectColorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSelectColorDlg)
	DDX_Text(pDX, IDC_EDIT_COLOR, m_colorvalue);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSelectColorDlg, CDialog)
	//{{AFX_MSG_MAP(CSelectColorDlg)
	ON_BN_CLICKED(IDC_BYBLOCK, OnByblock)
	ON_BN_CLICKED(IDC_BYLAYER, OnBylayer)
	ON_EN_KILLFOCUS(IDC_EDIT_COLOR, OnKillfocusEditColor)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSelectColorDlg message handlers

BOOL CSelectColorDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	/////////Create Color Control////////////////////////////////////////////
	CRect rect;
	GetDlgItem(IDC_COLOR_STANDARD)->GetWindowRect(&rect);
	ScreenToClient(&rect);
	m_StandardColorBar.Create(WS_VISIBLE|WS_CHILD, rect, this);
	GetDlgItem(IDC_COLOR_GRAY)->GetWindowRect(&rect);
	ScreenToClient(&rect);
	m_GrayColorBar.Create(WS_VISIBLE|WS_CHILD, rect, this);
	GetDlgItem(IDC_COLOR_VIEW)->GetWindowRect(&rect);
	ScreenToClient(&rect);
	m_ViewColorBar.Create(WS_VISIBLE|WS_CHILD, rect, this);
	m_ViewColorBar.SetBoundary(TRUE);
	GetDlgItem(IDC_COLOR_FULL)->GetWindowRect(&rect);
	ScreenToClient(&rect);
	m_ColorTable.Create(WS_VISIBLE|WS_CHILD, rect, this);
	/////////////////////////////////////////////////////////////////////////
	//Initialize Color
	//Standard Color

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=1; i<10; i++) 
		m_StandardColorBar.Add(AcadRgb(i));
	for (i=250; i<256; i++)
		m_GrayColorBar.Add(AcadRgb(i));
	for (i=10; i<250; i++)
		m_ColorTable.Add(AcadRgb(i));
	//////////////////////////////////////////////////////////////////////////
	
	if (m_InitialColor != 256) m_ViewColorBar.SetBkColor(AcadRgb(m_InitialColor));
	else m_ViewColorBar.SetBkColor(AcadRgb(m_LayerColor));
	m_colorvalue = AcadColorText(m_InitialColor, m_LogicalColor);
	
	UpdateData(false);

	GetDlgItem(IDC_BYBLOCK)->ShowWindow(m_LogicalColor);
	GetDlgItem(IDC_BYLAYER)->ShowWindow(m_LogicalColor);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CSelectColorDlg::OnOK() 
{
	// TODO: Add extra validation here
	if (GetFocus() != GetDlgItem(IDOK)) {
		OnKillfocusEditColor();
		return;
	}
	m_Color = m_ViewColorBar.GetBkColor();

	CDialog::OnOK();
}

void CSelectColorDlg::OnByblock() 
{
	// TODO: Add your control notification handler code here
	m_ColorIndex = 0;
	m_colorvalue = AcadColorText(0, m_LogicalColor);
	m_ViewColorBar.SetBkColor(AcadRgb(m_BlockColor));
	UpdateData(false);

	//"Invalid color" message off
	GetDlgItem(IDC_STATIC_RESULT)->ShowWindow(false);
}

void CSelectColorDlg::OnBylayer() 
{
	// TODO: Add your control notification handler code here
	m_ColorIndex = 256;
	m_colorvalue = AcadColorText(256, m_LogicalColor);
	m_ViewColorBar.SetBkColor(AcadRgb(m_LayerColor));
	UpdateData(false);
	
	//"Invalid color" message off
	GetDlgItem(IDC_STATIC_RESULT)->ShowWindow(false);
}

void CSelectColorDlg::OnKillfocusEditColor() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	//"Invalid color" message off
	GetDlgItem(IDC_STATIC_RESULT)->ShowWindow(false);
	if (m_colorvalue.FindOneOf(_T("0123456789")) == -1) { //숫자가 포함되었다면...	
		if (!m_colorvalue.CompareNoCase(_T("ByLayer"))) m_ColorIndex = 256;
		else if (!m_colorvalue.CompareNoCase(_T("ByBlock"))) m_ColorIndex = 0;
		else {
			GetDlgItem(IDC_STATIC_RESULT)->ShowWindow(true);
			return;
		}
		if (m_ColorIndex == 256) m_ViewColorBar.SetBkColor(AcadRgb(m_LayerColor));
		else if (m_ColorIndex == 0) m_ViewColorBar.SetBkColor(AcadRgb(m_BlockColor));
		else m_ViewColorBar.SetBkColor(AcadRgb(m_ColorIndex));
		m_colorvalue = AcadColorText(m_ColorIndex, m_LogicalColor);		
	} else {
		UINT color = _ttoi(m_colorvalue);	
		if (color < 0 || color > 256) {
			GetDlgItem(IDC_STATIC_RESULT)->ShowWindow(true);
			return;
		} else m_ViewColorBar.SetBkColor(AcadRgb(color));  
		m_colorvalue = AcadColorText(color, m_LogicalColor);
		m_ColorIndex = color;
	}
	UpdateData(false);
}

BOOL CSelectColorDlg::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult) 
{
	// TODO: Add your specialized code here and/or call the base class
	NMHDR *pNMHDR = (LPNMHDR)lParam;
	HWND hWnd = pNMHDR->hwndFrom;
	BOOL status = CDialog::OnNotify(wParam, lParam, pResult);
	if (hWnd == m_StandardColorBar.GetSafeHwnd() ||
		hWnd == m_GrayColorBar.GetSafeHwnd() ||
		hWnd == m_ColorTable.GetSafeHwnd()) {
		COLORREF color = (COLORREF)wParam;
		m_ViewColorBar.SetBkColor(color);

		m_ColorIndex = pNMHDR->idFrom;
		if (hWnd == m_StandardColorBar.GetSafeHwnd()) m_ColorIndex += 1;
		if (hWnd == m_ColorTable.GetSafeHwnd()) m_ColorIndex += 10;
		if (hWnd == m_GrayColorBar.GetSafeHwnd()) m_ColorIndex += 250;
		m_colorvalue = AcadColorText(m_ColorIndex, m_LogicalColor);

		UpdateData(false);
		//"Invalid color" message off
		GetDlgItem(IDC_STATIC_RESULT)->ShowWindow(false);

		if (pNMHDR->code == NM_DBLCLK) {
			m_Color = m_ViewColorBar.GetBkColor();
			CDialog::OnOK();
		}
	}
	return status;
//	return CDialog::OnNotify(wParam, lParam, pResult);
}
