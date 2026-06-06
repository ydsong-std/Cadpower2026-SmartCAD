// DNChangeDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "DNChangeDlg.h"

// DNChangeDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(DNChangeDlg, CDialog)

DNChangeDlg::DNChangeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(DNChangeDlg::IDD, pParent)
{

}

DNChangeDlg::~DNChangeDlg()
{

}

void DNChangeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DNChangeDlg, CDialog)
END_MESSAGE_MAP()


// DNChangeDlg 메시지 처리기입니다.

BOOL DNChangeDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	if (m_post.x && m_post.y)
	SetWindowPos(NULL, m_post.x, m_post.y, 0,0, SWP_NOZORDER | SWP_NOSIZE);
	rg_SetDlgData(this, IDC_EDIT_ORG, m_sDwgOrg);
	rg_SetDlgData(this, IDC_EDIT_NEW, m_sDwgNew);
	GetDlgItem(IDC_EDIT_NEW)->SetFocus();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void DNChangeDlg::OnOK()
{
	rg_GetDlgData(this, IDC_EDIT_NEW, m_sDwgNew);
	if(rg_getFileExt(m_sDwgNew) != _T(".dwg")){
		AfxMessageBox(_T("확장자는 .dwg로 입력되어야 합니다."));
		return;
	}

	CDialog::OnOK();
}
