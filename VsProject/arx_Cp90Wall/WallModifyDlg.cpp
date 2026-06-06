// WallModifyDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h"
//#include "rxLib.h"
//#include "common.h"


#include "WallModifyCFG.h"
#include "WallModifyDlg.h"

/////////////////////////////////////////////////////////////////////////
// CADPower 8.0 Plus
/////////////////////////////////////////////////////////////////////////
//#include "header.h"
#include "wmod.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CWallModifyCFG* m_pWallModifyCFG;

/////////////////////////////////////////////////////////////////////////////
// CWallModifyDlg dialog


CWallModifyDlg::CWallModifyDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWallModifyDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWallModifyDlg)
	m_nTrimType = m_pWallModifyCFG->getTrimType()-1;
	m_bDiffWall = m_pWallModifyCFG->getDiffWall();
	m_nMethod = 0;
	//}}AFX_DATA_INIT
}


void CWallModifyDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWallModifyDlg)
	DDX_Radio(pDX, IDC_WALLMOD_TRIMTYPE1, m_nTrimType);
	DDX_Check(pDX, IDC_WALLMOD_DIFFWALL, m_bDiffWall);
	DDX_Radio(pDX, IDC_WALLMOD_METHOD1, m_nMethod);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWallModifyDlg, CDialog)
	//{{AFX_MSG_MAP(CWallModifyDlg)
	ON_EN_CHANGE(IDC_WALLMOD_TRIMWIDTH, OnChangeWallmodTrimwidth)
	ON_BN_CLICKED(IDC_WALLMOD_METHOD1, OnWallmodMethod)
	ON_BN_CLICKED(IDC_WALLMOD_METHOD2, OnWallmodMethod)
	ON_BN_CLICKED(IDC_WALLMOD_METHOD3, OnWallmodMethod)
	ON_BN_CLICKED(IDC_WALLMOD_METHOD4, OnWallmodMethod)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWallModifyDlg message handlers

BOOL CWallModifyDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	CRect rect, rect1;
	acedGetAcadDwgView()->GetWindowRect(rect);
	GetWindowRect(rect1);
	MoveWindow(rect.left, rect.top, rect1.Width(), rect1.Height());

	/*m_Method1.Attach(IDC_WALLMOD_METHOD1, this);
	m_Method2.Attach(IDC_WALLMOD_METHOD2, this);
	m_Method3.Attach(IDC_WALLMOD_METHOD3, this);
	m_Method4.Attach(IDC_WALLMOD_METHOD4, this);*/

	if (!InitMethod())
		return FALSE;

	if (!InitSetting())
		return FALSE;

	if (!InitTrimType())
		return FALSE;

	m_nMethod = m_pWallModifyCFG->getMethod() - 1;
	UpdateData(false); 

	OnWallmodMethod();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CWallModifyDlg::InitMethod()
{
	int nMethodBitmap[4] = { 
		IDB_WALLMOD_METHOD1, IDB_WALLMOD_METHOD2, 
		IDB_WALLMOD_METHOD3, IDB_WALLMOD_METHOD4
	}; 
	int nId[4] = {
		IDC_WALLMOD_METHOD1, IDC_WALLMOD_METHOD2,
		IDC_WALLMOD_METHOD3, IDC_WALLMOD_METHOD4
	};

	for (int i=0; i<4; i++) 
		m_image[i].SetInfo(nId[i], this, nMethodBitmap[i], false);

	return TRUE;
}

BOOL CWallModifyDlg::InitSetting()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_WALLMOD_TRIMWIDTH);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), m_pWallModifyCFG->getTrimWidth()); 
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CWallModifyDlg::InitTrimType()
{
	UINT nID[4] = { IDC_WALLMOD_TRIMTYPE1, IDC_WALLMOD_TRIMTYPE2, 
		IDC_WALLMOD_TRIMTYPE3, IDC_WALLMOD_TRIMTYPE4 };
	UINT rID[4] = { IDB_TRIM_TYPE1, IDB_TRIM_TYPE2, 
		IDB_TRIM_TYPE3, IDB_TRIM_TYPE4 };
	_TCHAR *MSG[4] = {_T("마구리 유형1"), _T("마구리 유형2"), 
		_T("마구리 유형3"), _T("마구리 유형4") };
	
	for (int i = 0; i < 4; i++) {
		m_TrimButton[i].Attach(nID[i], this);
		m_TrimButton[i].SetBkColor(RGB(0, 0, 0));
		m_TrimButton[i].LoadBitmap(rID[i], false);
		m_TrimButton[i].SetToolTip((CString)MSG[i]);
	}

	UpdateData(FALSE);

	return TRUE;
}

void CWallModifyDlg::OnChangeWallmodTrimwidth() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_WALLMOD_TRIMWIDTH);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nTrimWidth = (int)_ttoi((LPCTSTR)szTemp); 
	m_pWallModifyCFG->setTrimWidth(nTrimWidth);
}

void CWallModifyDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	switch (m_nMethod) {
	case 0 : m_pWallModifyCFG->setMethod(CWallModifyCFG::CrossTrim);
			break;
	case 1 : m_pWallModifyCFG->setMethod(CWallModifyCFG::TeeTrim);
		break;
	case 2 : m_pWallModifyCFG->setMethod(CWallModifyCFG::CornerTrim);
		break;
	case 3 : m_pWallModifyCFG->setMethod(CWallModifyCFG::WallCap);
		break;
	}

	CString str;
	CWnd *pWnd = GetFocus();
	if (pWnd == GetDlgItem(IDC_WALLMOD_TRIMWIDTH)) {
		return;
	}

	m_pWallModifyCFG->setTrimType(m_nTrimType+1);
	m_pWallModifyCFG->setDiffWall(m_bDiffWall);
	
	CDialog::OnOK();
}

void CWallModifyDlg::OnWallmodMethod() 
{
	UpdateData(true);
	int nID[3] = { IDC_WALLMOD_TRIMTYPE1, 
		IDC_WALLMOD_TRIMTYPE3, IDC_WALLMOD_TRIMTYPE4 };
	int i;
	switch (m_nMethod) 
	{
	case 0 :
	case 1 : 
		for (i = 0; i<3; i++) 
			GetDlgItem(nID[i])->EnableWindow(false);
		if (m_nTrimType != 1) 
			m_nTrimType = 1;
		break;
	case 2 : 
	case 3 :
		for (i = 0; i<3; i++) 
			GetDlgItem(nID[i])->EnableWindow(true);
		break;
	}
	UpdateData(false);
}
