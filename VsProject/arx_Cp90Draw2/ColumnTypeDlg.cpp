// ColumnTypeDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColumnTypeDlg.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

/////////////////////////////////////////////////////////////////////////////
// CColumnTypeDlg dialog


CColumnTypeDlg::CColumnTypeDlg(CRect rect, CWnd* pParent /*=NULL*/)
	: CDialog(CColumnTypeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CColumnTypeDlg)
	m_type = 0;
	//}}AFX_DATA_INIT
	m_rect = rect;
}

void CColumnTypeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CColumnTypeDlg)
	DDX_Radio(pDX, IDC_RADIO1, m_type);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CColumnTypeDlg, CDialog)
	//{{AFX_MSG_MAP(CColumnTypeDlg)
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CColumnTypeDlg message handlers

BOOL CColumnTypeDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	int rID[5] = {IDB_COLUMN_TYPE_R, IDB_COLUMN_TYPE_RH, IDB_COLUMN_TYPE_C, IDB_COLUMN_TYPE_CH, IDB_COLUMN_TYPE_H};
	int nID[5] = {IDC_RADIO1, IDC_RADIO2, IDC_RADIO3, IDC_RADIO4, IDC_RADIO5};
	for (int i=0; i<5; i++) 
		m_typebtn[i].SetInfo(nID[i], this, rID[i], false);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CColumnTypeDlg::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);

	CRect rect;
	GetWindowRect(&rect);
	
	m_rect.left = m_rect.right;
	m_rect.right = m_rect.left + rect.Width();
	m_rect.bottom = m_rect.top + rect.Height();
	MoveWindow(&m_rect);
}

BOOL CColumnTypeDlg::PreTranslateMessage(MSG* pMsg) 
{
	BOOL status = CDialog::PreTranslateMessage(pMsg);
	CWnd *pWnd = FromHandle(pMsg->hwnd);
	int nID[5] = {IDC_RADIO1, IDC_RADIO2, IDC_RADIO3, IDC_RADIO4, IDC_RADIO5};
	if (pMsg->message == WM_LBUTTONDOWN) {
		for (int i=0; i<5; i++) {
			if (GetDlgItem(nID[i]) == pWnd) {
				m_type = i;
				UpdateData(false);
				CDialog::OnOK();
			}
		}
	}
	
	return status;
}
