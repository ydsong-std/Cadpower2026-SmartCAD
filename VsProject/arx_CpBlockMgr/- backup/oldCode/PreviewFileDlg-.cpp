/////////////////////////////////////////////////////////////////////////////
// Copyright (C) 1998 by Jorge Lodos
// All rights reserved
//
// Distribute and use freely, except:
// 1. Don't alter or remove this notice.
// 2. Mark the changes you made
//
// Send bug reports, bug fixes, enhancements, requests, etc. to:
//    lodos@cigb.edu.cu
/////////////////////////////////////////////////////////////////////////////

// PreviewFileDlg.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "PreviewFileDlg.h"
#include "DwgButton.h"

#include <dlgs.h>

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
		CFileDialog(bOpenFileDialog, lpszDefExt, lpszFileName, dwFlags, lpszFilter, pParentWnd)
{
	m_ofn.Flags |= (OFN_EXPLORER | OFN_ENABLETEMPLATE);
	m_ofn.hInstance = _hdllInstance; // added by lado
	m_ofn.lpTemplateName = MAKEINTRESOURCE(IDD_DIALOG_FILEDIA);
}


BEGIN_MESSAGE_MAP(CPreviewFileDlg, CFileDialog)
	//{{AFX_MSG_MAP(CPreviewFileDlg)
	ON_WM_SETFOCUS()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


BOOL CPreviewFileDlg::OnInitDialog() 
{
	CFileDialog::OnInitDialog();

	m_preview.Attach(IDC_DWG_PREVIEW, this);
	m_preview.SetBkColor(RGB(255, 255, 255));

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPreviewFileDlg::OnFileNameChange() 
{
	CFileDialog::OnFileNameChange();

	m_preview.LoadDwgBitmap(GetPathName(), false);
//	GetDlgItem(IDC_SYMBOL_NAME)->SetWindowText(GetFileTitle());
	m_strBlockName.Empty();
}

void CPreviewFileDlg::OnFolderChange() 
{
	CFileDialog::OnFolderChange();
//	GetDlgItem(IDC_SYMBOL_NAME)->SetWindowText(_T(""));
	m_strBlockName.Empty();
}

void CPreviewFileDlg::OnSetFocus(CWnd* pOldWnd) 
{
	CFileDialog::OnSetFocus(pOldWnd);
}
/*
CString CPreviewFileDlg::GetComment()
{
	return m_strComment;
}

CString CPreviewFileDlg::GetEngName()
{
	return m_strEngName;
}

CString CPreviewFileDlg::GetHanName()
{
	return m_strHanName;
}
*/
BOOL CPreviewFileDlg::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult) 
{
	BOOL status = CFileDialog::OnNotify(wParam, lParam, pResult);
/*	CWnd *pWnd = GetDlgItem(IDC_COMMENT);
	if (pWnd && pWnd->GetSafeHwnd())
		pWnd->GetWindowText(m_strComment);
	pWnd = GetDlgItem(IDC_ENG_NAME);
	if (pWnd && pWnd->GetSafeHwnd())
		pWnd->GetWindowText(m_strEngName);
	pWnd = GetDlgItem(IDC_HAN_NAME);
	if (pWnd && pWnd->GetSafeHwnd())
		pWnd->GetWindowText(m_strHanName);
*/	return status;
}