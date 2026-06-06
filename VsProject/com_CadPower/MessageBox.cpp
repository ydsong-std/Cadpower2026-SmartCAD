// MessageBox.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MessageBox.h"
#include "afxdialogex.h"



// CMessageBox 대화 상자입니다.

IMPLEMENT_DYNAMIC(CMessageBox, CDialog)

CMessageBox::CMessageBox(CWnd* pParent /*=NULL*/)
	: CDialog(IDD_MSGBOX, pParent)
{

}

CMessageBox::~CMessageBox()
{
}

void CMessageBox::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CMessageBox, CDialog)
	ON_BN_CLICKED(IDOK, &CMessageBox::OnBnClickedOk)
END_MESSAGE_MAP()


// CMessageBox 메시지 처리기입니다.

BOOL CMessageBox::OnInitDialog()
{
	GetDlgItem(IDC_STATIC_MESSAGE)->SetWindowTextW(m_strMsg);

	return TRUE;
}


void CMessageBox::OnBnClickedOk()
{
	CDialog::OnOK();
}
