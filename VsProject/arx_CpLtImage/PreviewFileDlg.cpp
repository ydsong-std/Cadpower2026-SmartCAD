// PreviewFileDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "PreviewFileDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPreviewFileDlg

IMPLEMENT_DYNAMIC(CPreviewFileDlg, CFileDialog)

CPreviewFileDlg::CPreviewFileDlg(BOOL bOpenFileDialog, LPCTSTR lpszDefExt, LPCTSTR lpszFileName,
		DWORD dwFlags, LPCTSTR lpszFilter, CWnd* pParentWnd) :
#if (_MFC_VER < 0x0900)
		CFileDialog(bOpenFileDialog, lpszDefExt, lpszFileName, dwFlags, lpszFilter, pParentWnd, 0)
#else
		CFileDialog(bOpenFileDialog, lpszDefExt, lpszFileName, dwFlags, lpszFilter, pParentWnd, 0, false)
#endif
{
//-- by iknow... 2006.6.16 --//
	m_ofn.Flags = dwFlags | OFN_EXPLORER | OFN_ENABLETEMPLATE | OFN_ENABLEHOOK;
	//m_ofn.Flags |= (OFN_EXPLORER | OFN_ENABLETEMPLATE);

	m_ofn.hInstance = _hdllInstance;
	m_ofn.lpTemplateName = MAKEINTRESOURCE(IDD_DIALOG_FILEDIA);
}

void CPreviewFileDlg::DoDataExchange(CDataExchange* pDX)
{
	CFileDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CPreviewFileDlg, CFileDialog)
	//{{AFX_MSG_MAP(CPreviewFileDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


BOOL CPreviewFileDlg::OnInitDialog() 
{
	CFileDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
//	CRect rect;
//	GetDlgItem(IDC_PREVIEW)->GetClientRect(&rect);
//	m_ctrlPreview.Create(NULL, "Preview", WS_VISIBLE, rect, this, IDC_PREVIEW);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPreviewFileDlg::OnFileNameChange() 
{
	CFileDialog::OnFileNameChange();

//	m_ctrlPreview.ShowFile(GetPathName(), 1);

	UpdateData(FALSE);
}

void CPreviewFileDlg::OnFolderChange() 
{
	CFileDialog::OnFolderChange();

	UpdateData(FALSE);
}
