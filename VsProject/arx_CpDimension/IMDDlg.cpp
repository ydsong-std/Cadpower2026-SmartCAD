// IMDDlg.cpp : implementation file

#include "stdafx.h"
#include "adsdlg.h"
#include "aced.h"
#include "IMDDlg.h"

/*	- blocked by iknow
#include "layer.h"
#include "cp8layer.h"
#include "acadColorTextMake.h"
#include "extDxfLib.h"
#include "profilefunc.h"
#include "getappPath.h"
#include "default.h"
#include "CpVersion.h" // modified by lado
*/

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIMDDlg dialog


CIMDDlg::CIMDDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CIMDDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CIMDDlg)
	m_A = 1000.0;
	m_B = 1000.0;
	m_colorstr = _T("");
	m_chk = TRUE;
	//}}AFX_DATA_INIT
	m_color = 1;
}

CIMDDlg::~CIMDDlg()
{
	//m_StateImageList.DeleteImageList();
}


void CIMDDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CIMDDlg)
	DDX_Text(pDX, IDC_A_EDIT, m_A);
	DDV_MinMaxDouble(pDX, m_A, 0., 10000000000000.);
	DDX_Text(pDX, IDC_B_EDIT, m_B);
	DDV_MinMaxDouble(pDX, m_B, 0., 10000000000000.);
	DDX_Text(pDX, IDC_COLOR_STATIC, m_colorstr);
	DDX_Check(pDX, IDC_CHK, m_chk);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CIMDDlg, CDialog)
	//{{AFX_MSG_MAP(CIMDDlg)
	ON_BN_CLICKED(IDC_COLOR, OnColor)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CIMDDlg message handlers

BOOL CIMDDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	LoadProfile();
	UpdateData(FALSE);

	m_colorbtn.Attach(IDC_COLOR, this);
	SetColorBtn();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CIMDDlg::OnOK() 
{
	UpdateData(TRUE);
	CWnd *pWnd = GetFocus();
	if (pWnd == GetDlgItem(IDC_A_EDIT)) {
		((CEdit *)GetDlgItem(IDC_A_EDIT))->SetSel(0, -1);
		return;
	}
	if (pWnd == GetDlgItem(IDC_B_EDIT)) {
		((CEdit *)GetDlgItem(IDC_B_EDIT))->SetSel(0, -1);
		return;
	}
	if (pWnd == GetDlgItem(IDOK)) {
		SaveProfile();
		CDialog::OnOK();
	}
}

COLORREF CIMDDlg::GetRGBColor(int acadcolor, CString LAYER)
{
	COLORREF color;
	int layercolor = getLayerColor(LAYER.GetBuffer(LAYER.GetLength()));

	if (acadcolor == 0 || acadcolor == 256) //BYBLOCK or BYLAYER
		color = AcadRgb(layercolor); //layer color로 구하기....
	else color = AcadRgb(acadcolor);
	return color;
}

void CIMDDlg::SetColorBtn()
{
	COLORREF color;
//	color = GetRGBColor(m_color, _getLayerName("C21"));
	TCHAR strbuf[50];	
	Check_Layer(_T("C21"), strbuf);	

	color = GetRGBColor(m_color, strbuf);

	m_colorbtn.SetBkColor(color);

	UpdateData(TRUE);
	m_colorstr = AcadColorText(m_color, TRUE);
	UpdateData(FALSE);
}

void CIMDDlg::OnColor() 
{
	int nColor = m_color;

	TCHAR strbuf[50];	
	Check_Layer(_T("C21"), strbuf);	
	CString layer = strbuf;
//	CString layer = _getLayerName("C21");

	if (acedSetColorDialog(nColor, Adesk::kTrue, 
		getLayerColor(layer.GetBuffer(layer.GetLength()))) == Adesk::kTrue) {
		m_color = nColor;
	}

	SetColorBtn();	
}

void CIMDDlg::SaveProfile() // Testing... by iknow
{
//  modified by iknow
//	CString inifile = getAppPath("DimDlg.irx") + _GetDlgInfoFile();
//	CString inifile = acpxDataLocation(8) + "\\" + _GetDlgInfoFile(); // modified by lado
	CString fileName = acpxDataLocation(8) + _T("\\") + _T("CPCFG.info");	
	CString section = _T("Inside Measurement Dimension");	
	_SavePro(section, _T("A"), m_A, fileName);	
	_SavePro(section, _T("B"), m_B, fileName);	
	_SavePro(section, _T("CHECK"), (bool)m_chk, fileName); // 2007.1 x64 Migration
	_SavePro(section, _T("COLOR"), m_color, fileName);	
}

void CIMDDlg::LoadProfile()
{
//  modified by iknow
//	CString inifile = getAppPath("DimDlg.irx") + _GetDlgInfoFile();
//	CString inifile = acpxDataLocation(8) + "\\" + _GetDlgInfoFile(); // modified by lado
	CString fileName = acpxDataLocation(8) + _T("\\") + _T("CPCFG.info");	
	CString section = _T("Inside Measurement Dimension");	
	_LoadPro(section, _T("A"), m_A, m_A, fileName);	
	_LoadPro(section, _T("B"), m_B, m_B, fileName);	
	_LoadPro(section, _T("CHECK"), (bool&)m_chk, m_chk, fileName);	
	_LoadPro(section, _T("COLOR"), m_color, m_color, fileName);	
}
