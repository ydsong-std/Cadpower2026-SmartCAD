// FileExtSetDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "FileExtSetDlg.h"


// FileExtSetDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(FileExtSetDlg, CDialog)

FileExtSetDlg::FileExtSetDlg(CWnd* pParent /*=NULL*/)
	: CDialog(FileExtSetDlg::IDD, pParent)
{

}

FileExtSetDlg::~FileExtSetDlg()
{
}

void FileExtSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(FileExtSetDlg, CDialog)
END_MESSAGE_MAP()

// FileExtSetDlg 메시지 처리기입니다.

BOOL FileExtSetDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
