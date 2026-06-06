// WindowConfigDlg.cpp : implementation file
//

#include "stdafx.h"
//-- by iknow... 2004.12.13 --//	refactoring...
//#include "rxLib.h"

#include "WindowCFG.h"
#include "WindowConfigDlg.h"
#include <afxcoll.h>

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CWindowCFG* m_pWindowCFG;

extern CStringArray WoodFrameWidthList;
extern CStringArray SteelFrameWidthList;

/////////////////////////////////////////////////////////////////////////////
// CWindowConfigDlg dialog


CWindowConfigDlg::CWindowConfigDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWindowConfigDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWindowConfigDlg)
	m_nSillType = m_pWindowCFG->getSillType()-1;
	m_nTrimType = m_pWindowCFG->getTrimType()-1;
	m_GapSpace = m_pWindowCFG->getGapSize();
	m_finwidth = 0;
	//}}AFX_DATA_INIT
}


void CWindowConfigDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWindowConfigDlg)
	DDX_Radio(pDX, IDC_WINDOW_SILL1, m_nSillType);
	DDX_Radio(pDX, IDC_WINDOW_TRIMTYPE1, m_nTrimType);
	DDX_Text(pDX, IDC_EDIT_GAP, m_GapSpace);
	DDV_MinMaxUInt(pDX, m_GapSpace, 0, 200);
	DDX_Text(pDX, IDC_WINDOW_FINISH_WIDTH, m_finwidth);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWindowConfigDlg, CDialog)
	//{{AFX_MSG_MAP(CWindowConfigDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWindowConfigDlg message handlers

BOOL CWindowConfigDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	if (!InitSill())
		return FALSE;

	if (!InitFinish())
		return FALSE;

	if (!InitTrim())
		return FALSE;

	m_finwidth = m_pWindowCFG->getFinishWidth();

	UpdateData(false);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CWindowConfigDlg::InitSill()
{
	UINT nID[2] = { IDC_WINDOW_SILL1, IDC_WINDOW_SILL2 };
	UINT rID[2] = { IDB_WINDOW_SILL1, IDB_WINDOW_SILL2 };
	_TCHAR *MSG[2] = {_T("그려짐"), _T("안그려짐") };
	
	for (int i = 0; i < 2; i++) {
		m_SillButton[i].SetInfo(nID[i], this, rID[i], TRUE);
		m_SillButton[i].SetToolTip((CString)MSG[i]);
	}

	UpdateData(FALSE);

	return TRUE;
}

BOOL CWindowConfigDlg::InitFinish()
{
	UpdateData(FALSE);

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_WINDOW_FINISH_WIDTH);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), m_pWindowCFG->getFinishWidth()); 
	pEdit->SetWindowText((LPCTSTR)szTemp); 

	return TRUE;
}

BOOL CWindowConfigDlg::InitTrim()
{
	UINT nID[4] = { IDC_WINDOW_TRIMTYPE1, IDC_WINDOW_TRIMTYPE2, 
		IDC_WINDOW_TRIMTYPE3, IDC_WINDOW_TRIMTYPE4 };
	UINT rID[4] = { IDB_TRIM_TYPE2, IDB_TRIM_TYPE4, 
		IDB_TRIM_TYPE3, IDB_TRIM_TYPE1 };
	_TCHAR *MSG[4] = {_T("마구리 유형1"), _T("마구리 유형2"), 
		_T("마구리 유형3"), _T("마구리 유형4") };
	
	for (int i = 0; i < 4; i++) {
		m_TrimButton[i].SetInfo(nID[i], this, rID[i], TRUE);
		m_TrimButton[i].SetToolTip((CString)MSG[i]);
	}

	UpdateData(FALSE);

	return TRUE;
}

void CWindowConfigDlg::OnOK() 
{
	UpdateData(true);
	
	m_pWindowCFG->setFinishWidth(m_finwidth);	

	m_pWindowCFG->setSillType(m_nSillType + 1);
	m_pWindowCFG->setTrimType(m_nTrimType + 1);
	m_pWindowCFG->setGapSize(m_GapSpace);

	//if (m_GapSpace > 0) m_pWindowCFG->setFinishWidth(m_GapSpace + m_finwidth);
	CDialog::OnOK();
}
