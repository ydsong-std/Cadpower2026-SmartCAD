// WallModDlg.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "WallModDlg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "profileFunc.h"
//#include "CpVersion.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWallModDlg dialog


CWallModDlg::CWallModDlg(int dType, CString title, CWnd* pParent /*=NULL*/)
	: CDialog(CWallModDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWallModDlg)
	m_type = -1;
	//}}AFX_DATA_INIT
	m_dlgType = dType;
	m_title = title;
	m_endType = m_modType = 0;
}


void CWallModDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWallModDlg)
	DDX_Radio(pDX, IDC_TYPE1, m_type);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWallModDlg, CDialog)
	//{{AFX_MSG_MAP(CWallModDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWallModDlg message handlers

BOOL CWallModDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	int nID[4] = {IDC_TYPE1, IDC_TYPE2, IDC_TYPE3, IDC_TYPE4};
	int rID[2][4] = {
				{IDB_PLUS, IDB_TEE, IDB_L, IDB_CAP},
				//{IDB_METHOD1, IDB_METHOD2, IDB_METHOD3, IDB_METHOD4}
				{IDB_METHOD5, IDB_METHOD6, IDB_METHOD7, IDB_METHOD8}
	};
	TCHAR msg[4][50] = {   
		_T("교차로 정리"), _T("T자형 정리"), _T("L자형 정리"), _T("끝 정리")
	};
	for (int i=0; i<4; i++) {
		m_bmp[i].SetInfo(nID[i], this, rID[m_dlgType][i], false);
		if (m_dlgType == 0) m_bmp[i].SetToolTip(msg[i]);
	}
	SetWindowText(m_title);

	LoadProfile();

	if (m_dlgType == 0) {
		GetDlgItem(IDC_STATIC_INFO)->ShowWindow(FALSE);
		m_type = m_modType;
	} else m_type = m_endType;

	UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CWallModDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(true);

	if (m_dlgType == 0) m_modType = m_type;
	else m_endType = m_type;

	SaveProfile();

	CDialog::OnOK();
}

int CWallModDlg::GetType()
{
	return m_type;
}

void CWallModDlg::LoadProfile()
{
	TCHAR section[50] = _T("WALL MOD DLG");  
	//CString inifile;
	//CPReg cpReg;
	//inifile = cpReg.Location();
	//if (inifile.Right(1) != "\\") inifile += "\\";
	//inifile += "Info\\Wall.info";
	CString inifile = acpxDataLocation(8) + _T("\\Wall.info"); // modified by lado  

	_LoadPro(section, _T("MODTYPE"), m_modType, m_modType, inifile); 
	_LoadPro(section, _T("ENDTYPE"), m_endType, m_endType, inifile); 
}

void CWallModDlg::SaveProfile()
{
	TCHAR section[50] = _T("WALL MOD DLG"); 
	//CString inifile;
	//CPReg cpReg;
	//inifile = cpReg.Location();
	//if (inifile.Right(1) != "\\") inifile += "\\";
	//inifile += "Info\\Wall.info";
	CString inifile = acpxDataLocation(8) + _T("\\Wall.info"); // modified by lado    

	_SavePro(section, _T("MODTYPE"), m_modType, inifile); 
	_SavePro(section, _T("ENDTYPE"), m_endType, inifile); 
}
