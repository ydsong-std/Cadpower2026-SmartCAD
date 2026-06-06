// GridDlg.cpp : implementation file
//

#include "stdafx.h"
#include "GridDlg.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "profilefunc.h"
//#include "CpVersion.h" // modified by lado
//#include "extDxfLib.h" // added by lado

//#include "CpReg.h"                     

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGridDlg dialog


CGridDlg::CGridDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CGridDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CGridDlg)
	m_space = 1000.0;
	m_divide = 0;
	m_drawmethod = 0;
	m_count = 10;
	//}}AFX_DATA_INIT
	m_color1 = RGB(192, 192, 192);
	m_color2 = RGB(128, 128, 128);
}


void CGridDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CGridDlg)
	DDX_Control(pDX, IDC_DIVIDE_COMBO, m_divideCombo);
	DDX_Text(pDX, IDC_GRID_SPACE_EDIT, m_space);
	DDX_CBIndex(pDX, IDC_DIVIDE_COMBO, m_divide);
	DDX_Radio(pDX, IDC_DRAW_RADIO1, m_drawmethod);
	DDX_Text(pDX, IDC_GRID_COUNT_EDIT, m_count);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CGridDlg, CDialog)
	//{{AFX_MSG_MAP(CGridDlg)
	ON_BN_CLICKED(IDC_DRAW_RADIO1, OnDrawRadio1)
	ON_BN_CLICKED(IDC_DRAW_RADIO2, OnDrawRadio2)
	ON_BN_CLICKED(IDC_DRAW_RADIO3, OnDrawRadio3)
	ON_CBN_SELCHANGE(IDC_DIVIDE_COMBO, OnSelchangeDivideCombo)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_COLOR_WELL1, OnBnClickedColorWell1)
	ON_BN_CLICKED(IDC_COLOR_WELL2, OnBnClickedColorWell2)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CGridDlg message handlers

BOOL CGridDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	LoadProfile();
	UpdateData(false);
/*	// Attach (subclass) the well buttons
	m_colorBtn1.AttachButton(IDC_COLOR_WELL1, this);
	m_colorBtn1.SetColor(m_color1);
	m_colorBtn1.SetOtherButton(FALSE);
	m_colorBtn1.SetPaletteRealization(TRUE);	
	//m_colorBtn1.SetOtherButton(TRUE);

	m_colorBtn2.AttachButton(IDC_COLOR_WELL2, this);
	m_colorBtn2.SetColor(m_color2);
	m_colorBtn2.SetOtherButton(FALSE);
	m_colorBtn2.SetPaletteRealization(TRUE);
	//m_colorBtn2.SetOtherButton(TRUE);
*/
	m_colorBtn1.Attach(IDC_COLOR_WELL1, this, m_color1); // modified by lado - for R16
	m_colorBtn2.Attach(IDC_COLOR_WELL2, this, m_color2); // modified by lado - for R16

	if (m_drawmethod == 1)
		GetDlgItem(IDC_GRID_COUNT_EDIT)->EnableWindow(false);
	else if (m_drawmethod == 2) {
		GetDlgItem(IDC_GRID_COUNT_EDIT)->EnableWindow(false);
		GetDlgItem(IDC_GRID_SPACE_EDIT)->EnableWindow(false);
		GetDlgItem(IDC_DIVIDE_COMBO)->EnableWindow(false);
	}

	GetDlgItem(IDC_COLOR_WELL2)->EnableWindow(m_divide);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CGridDlg::OnOK() 
{
	UpdateData(true);	
	//m_color1 = m_colorBtn1.GetColor();
	m_color1 = m_colorBtn1.GetBkColor(); // modified by lado - for R16
	//m_color2 = m_colorBtn2.GetColor();
	m_color2 = m_colorBtn2.GetBkColor(); // modified by lado - for R16

	if (m_space == 0) {
		AfxMessageBox(_T("격자 간격이 0일수는 없습니다."), MB_ICONSTOP); 
		return;
	}
	if (m_drawmethod == 0 && m_count == 0) {
		AfxMessageBox(_T("격자 갯수가 0일수는 없습니다."), MB_ICONSTOP); 
		return;
	}
	SaveProfile();
	CDialog::OnOK();
}

void CGridDlg::OnDrawRadio1() 
{
	UINT nID[3] = {
		IDC_GRID_COUNT_EDIT,
		IDC_GRID_SPACE_EDIT,
		IDC_DIVIDE_COMBO };
	for (int i=0; i<3; i++)
		GetDlgItem(nID[i])->EnableWindow(true);

}

void CGridDlg::OnDrawRadio2() 
{
	GetDlgItem(IDC_GRID_COUNT_EDIT)->EnableWindow(false);
	GetDlgItem(IDC_GRID_SPACE_EDIT)->EnableWindow(true);
	GetDlgItem(IDC_DIVIDE_COMBO)->EnableWindow(true);
}

void CGridDlg::OnDrawRadio3() 
{
	((CWnd *)GetDlgItem(IDC_GRID_COUNT_EDIT))->EnableWindow(false);
	((CWnd *)GetDlgItem(IDC_GRID_SPACE_EDIT))->EnableWindow(false);
	((CWnd *)GetDlgItem(IDC_DIVIDE_COMBO))->EnableWindow(false);
}

void CGridDlg::OnSelchangeDivideCombo() 
{
	UpdateData(true);
	((CWnd *)GetDlgItem(IDC_COLOR_WELL2))->EnableWindow(m_divide);
}

// begin-lado
void CGridDlg::OnBnClickedColorWell1()
{
	int nColor = RgbAcad(m_color1);

	if (!acedSetColorDialog(nColor, 0, nColor)) return;

	m_color1 = AcadRgb(nColor);
	m_colorBtn1.SetBkColor(m_color1);
}

void CGridDlg::OnBnClickedColorWell2()
{
	int nColor = RgbAcad(m_color2);

	if (!acedSetColorDialog(nColor, 0, nColor)) return;

	m_color2 = AcadRgb(nColor);
	m_colorBtn2.SetBkColor(m_color2);
}
// end-lado - for R16

void CGridDlg::SaveProfile()
{
	TCHAR section[50] = _T("GRID DLG"); 
	//CString inifile = _GetINIDlgFile();
//	CPReg cpReg;
//	CString inifile;
//	inifile = cpReg.Location();
//	if (inifile.Right(1) != "\\") inifile += "\\";
//	inifile += "Info\\" + _GetDlgInfoFile();
	CString inifile = acpxDataLocation(8) + _T("\\CPCFG.info"); // modified by lado 

	_SavePro(section, _T("COUNT"), m_count, inifile); 
	_SavePro(section, _T("SPACE"), m_space, inifile); 
	_SavePro(section, _T("DIVIDE"), m_divide, inifile); 
	_SavePro(section, _T("DRAWMETHOD"), m_drawmethod, inifile); 
	_SavePro(section, _T("COLOR1"), m_color1, inifile); 
	_SavePro(section, _T("COLOR2"), m_color2, inifile); 
}

void CGridDlg::LoadProfile()
{
	TCHAR section[50] = _T("GRID DLG"); 
	//CString inifile = _GetINIDlgFile();
//	CPReg cpReg;
//	CString inifile;
//	inifile = cpReg.Location();
//	if (inifile.Right(1) != "\\") inifile += "\\";
//	inifile += "Info\\" + _GetDlgInfoFile();
	CString inifile = acpxDataLocation(8) + _T("\\CPCFG.info"); // modified by lado      

	_LoadPro(section, _T("COUNT"), m_count, m_count, inifile); 
	_LoadPro(section, _T("SPACE"), m_space, m_space, inifile); 
	_LoadPro(section, _T("DIVIDE"), m_divide, m_divide, inifile); 
	_LoadPro(section, _T("DRAWMETHOD"), m_drawmethod, m_drawmethod, inifile); 
	_LoadPro(section, _T("COLOR1"), m_color1, m_color1, inifile); 
	_LoadPro(section, _T("COLOR2"), m_color2, m_color2, inifile);
} 
