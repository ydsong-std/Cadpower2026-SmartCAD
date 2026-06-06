// TCDialog.cpp : implementation file
//

#include "stdafx.h"
#include "TCDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


CRect TCDialog::m_Rect = CRect(0,0,0,0);
/////////////////////////////////////////////////////////////////////////////
// TCDialog dialog


TCDialog::TCDialog(CWnd* pParent /*=NULL*/)
	: CDialog(TCDialog::IDD, pParent)
{
	//{{AFX_DATA_INIT(TCDialog)
	m_strComboText = _T("");
	//}}AFX_DATA_INIT
	m_strArray.SetSize(MAX_RECENT_TEXT_NUM);
}


void TCDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(TCDialog)
	DDX_CBString(pDX, IDC_COMBO_TEXT, m_strComboText);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(TCDialog, CDialog)
	//{{AFX_MSG_MAP(TCDialog)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// TCDialog message handlers

BOOL TCDialog::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	UpdateProfile(TRUE);

	if (m_Rect.Width()==0) {
		GetWindowRect(&m_Rect);
		m_Rect.left=0;
		m_Rect.top=40;
	}
	MoveWindow(&m_Rect, TRUE);


	CComboBox* pCombo = (CComboBox* )GetDlgItem(IDC_COMBO_TEXT);
	pCombo->ResetContent();
	for(int i=0;i<MAX_RECENT_TEXT_NUM;i++) {
		if(!m_strArray[i].IsEmpty())
			pCombo->AddString(m_strArray[i]);
	}

	UpdateData(FALSE);
	pCombo->SetEditSel(0, -1);
	pCombo->SetFocus();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void TCDialog::OnOK()
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	// 배열에 저장
	for(int i=0;i<MAX_RECENT_TEXT_NUM;i++) {
		if(!m_strComboText.IsEmpty() && m_strComboText==m_strArray[i])
			m_strArray.RemoveAt(i);
	}
	m_strArray.InsertAt(0, m_strComboText);
	
	UpdateProfile(FALSE);

	GetWindowRect(&m_Rect);
	CDialog::OnOK();
}

void TCDialog::OnCancel() 
{
	// TODO: Add extra cleanup here

	CDialog::OnCancel();
}

void TCDialog::UpdateProfile(BOOL bGet)
{
	CString file = acpxProductPath(8) + _T("\\") + FUNC_INI_FILE;	 // Unicode 2006.05
	CIni ini(file, _T("TC"), FALSE); // Unicode 2006.05

	CString* RecentStr = &m_strArray[0];
	ini.SER_ARR(bGet, RecentStr, MAX_RECENT_TEXT_NUM);
}

