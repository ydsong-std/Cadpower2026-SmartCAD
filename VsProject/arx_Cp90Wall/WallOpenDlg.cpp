// WallOpenDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"
//#include "common.h"

#include "WallOpenCFG.h"
#include "WallOpenDlg.h"

/////////////////////////////////////////////////////////////////////////
// CADPower 8.0 Plus
/////////////////////////////////////////////////////////////////////////
//#include "header.h"
//#include "OldCp8\wot.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CWallOpenCFG* m_pWallOpenCFG;
extern int m_nDoorWindowWallOpen;

/////////////////////////////////////////////////////////////////////////////
// CWallOpenDlg dialog


CWallOpenDlg::CWallOpenDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWallOpenDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWallOpenDlg)
	m_nMethod = m_pWallOpenCFG->getMethod()-1;
	m_bSill = m_pWallOpenCFG->getSill();
	m_nTrimType = m_pWallOpenCFG->getTrimType()-1;
	//}}AFX_DATA_INIT
	m_dTrimWidth = m_pWallOpenCFG->getTrimWidth(); // added by lado
}


void CWallOpenDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWallOpenDlg)
	DDX_Control(pDX, IDC_WALLOPEN_IMAGE, m_Image);
	DDX_Radio(pDX, IDC_WALLOPEN_METHOD1, m_nMethod);
	DDX_Check(pDX, IDC_WALLOPEN_SILL, m_bSill);
	DDX_Radio(pDX, IDC_WALLOPEN_TRIMTYPE1, m_nTrimType);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_WALLOPEN_TRIMWIDTH, m_dTrimWidth); // added by lado
}


BEGIN_MESSAGE_MAP(CWallOpenDlg, CDialog)
	//{{AFX_MSG_MAP(CWallOpenDlg)
	ON_EN_CHANGE(IDC_WALLOPEN_WIDTH, OnChangeWallopenWidth)
	ON_BN_CLICKED(IDC_WALLOPEN_METHOD1, OnWallopenMethod1)
	ON_BN_CLICKED(IDC_WALLOPEN_METHOD2, OnWallopenMethod2)
	ON_EN_CHANGE(IDC_WALLOPEN_DIST, OnChangeWallopenDist)
	ON_BN_CLICKED(IDC_WALLOPEN_SILL, OnWallopenSill)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_WALLOPEN_TRIMTYPE1, OnWallopenTrimtype)
	ON_BN_CLICKED(IDC_WALLOPEN_TRIMTYPE2, OnWallopenTrimtype)
	ON_BN_CLICKED(IDC_WALLOPEN_TRIMTYPE3, OnWallopenTrimtype)
	ON_BN_CLICKED(IDC_WALLOPEN_TRIMTYPE4, OnWallopenTrimtype)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWallOpenDlg message handlers

BOOL CWallOpenDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	UpdateData(FALSE);

	CRect rect, rect1;
	acedGetAcadDwgView()->GetWindowRect(rect);
	GetWindowRect(rect1);
	MoveWindow(rect.left, rect.top, rect1.Width(), rect1.Height());

	m_Image.Attach(IDC_WALLOPEN_IMAGE, this);

	if (m_nDoorWindowWallOpen) {
		m_pWallOpenCFG->setMethod(CWallOpenCFG::AutoPick);

		CButton* pButton = (CButton*)GetDlgItem(IDC_WALLOPEN_METHOD2);
		if(!pButton) return FALSE;
		pButton->EnableWindow(FALSE);

		m_nDoorWindowWallOpen = 0;
	}
	
	if (!InitImage())
		return FALSE;

	if (!InitSetting())
		return FALSE;

	if (!InitTrimType())
		return FALSE;

	// begin-lado
	if (m_nTrimType == 3) GetDlgItem(IDC_WALLOPEN_TRIMWIDTH)->EnableWindow(FALSE);
	else GetDlgItem(IDC_WALLOPEN_TRIMWIDTH)->EnableWindow(TRUE);
	// end-lado

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CWallOpenDlg::InitImage()
{
	m_bSill ? m_Image.LoadBitmap(IDB_WALLOPEN_IMAGE1, TRUE) :
			  m_Image.LoadBitmap(IDB_WALLOPEN_IMAGE2, TRUE);

	return TRUE;
}

BOOL CWallOpenDlg::InitSetting()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_WALLOPEN_WIDTH);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), m_pWallOpenCFG->getWidth()); 
	pEdit->SetWindowText((LPCTSTR)szTemp);

	CEdit* pDist = (CEdit*)GetDlgItem(IDC_WALLOPEN_DIST);
	if (!pDist)
		return FALSE;
	szTemp.Format(_T("%d"), m_pWallOpenCFG->getDist()); 
	pDist->SetWindowText((LPCTSTR)szTemp);

	switch(m_nMethod+1) {
	case CWallOpenCFG::AutoPick:
		pDist->EnableWindow();
		break;
	case CWallOpenCFG::BasePoint:
		pDist->EnableWindow(FALSE);
		break;
	}

	return TRUE;
}

BOOL CWallOpenDlg::InitTrimType()
{
	UINT nID[4] = { IDC_WALLOPEN_TRIMTYPE1, IDC_WALLOPEN_TRIMTYPE2, 
		IDC_WALLOPEN_TRIMTYPE3, IDC_WALLOPEN_TRIMTYPE4 };
	UINT rID[4] = { IDB_TRIM_TYPE2, IDB_TRIM_TYPE4, 
		IDB_TRIM_TYPE3, IDB_TRIM_TYPE1 };
	_TCHAR *MSG[4] = {_T("마구리 유형1"), _T("마구리 유형2"), 
		_T("마구리 유형3"), _T("마구리 유형4") };
	
	for (int i = 0; i < 4; i++) {
		m_TrimButton[i].SetInfo(nID[i], this, rID[i], TRUE);
		m_TrimButton[i].SetToolTip((CString)MSG[i]);
	}

	return TRUE;
}

void CWallOpenDlg::OnChangeWallopenWidth() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_WALLOPEN_WIDTH);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nWidth = (int)_ttoi((LPCTSTR)szTemp); 
	m_pWallOpenCFG->setWidth(nWidth);
}

void CWallOpenDlg::OnWallopenMethod1() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	InitSetting();
}

void CWallOpenDlg::OnWallopenMethod2() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	InitSetting();
}

void CWallOpenDlg::OnChangeWallopenDist() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_WALLOPEN_DIST);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nDist = (int)_ttoi((LPCTSTR)szTemp); 
	m_pWallOpenCFG->setDist(nDist);	
}

void CWallOpenDlg::OnWallopenSill() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_Image.DeleteObject();

	InitImage();
}

// begin-lado
void CWallOpenDlg::OnWallopenTrimtype()
{
	UpdateData(TRUE);

	if (m_nTrimType == 3) GetDlgItem(IDC_WALLOPEN_TRIMWIDTH)->EnableWindow(FALSE);
	else GetDlgItem(IDC_WALLOPEN_TRIMWIDTH)->EnableWindow(TRUE);
}
// end-lado

void CWallOpenDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	CString str;
	CWnd *pWnd = GetFocus();
	if (pWnd == GetDlgItem(IDC_WALLOPEN_WIDTH) || pWnd == GetDlgItem(IDC_WALLOPEN_DIST)) {
		return;
	}

	m_pWallOpenCFG->setMethod(m_nMethod+1);
	m_pWallOpenCFG->setSill(m_bSill);
	m_pWallOpenCFG->setTrimType(m_nTrimType+1);
	m_pWallOpenCFG->setTrimWidth(m_dTrimWidth); // added by lado
	
	CDialog::OnOK();
}
