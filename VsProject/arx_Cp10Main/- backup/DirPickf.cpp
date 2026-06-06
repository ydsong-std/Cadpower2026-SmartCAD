/****************************************************************************
* This Program was developed by Venkata Gopal.T								*
* This file contains inplementation of CDirPick class						*
*****************************************************************************/

#include "stdafx.h"
#include <commdlg.h>
#include <dlgs.h> 
#include "resource.h"
#include "DirPickf.h"
#include "direct.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

int CDirPick::SelectDirectory(HWND hWnd,LPTSTR lpTitle,LPTSTR lpDirPath)  //Unicode 2006.05
{
	TCHAR         szFile[MAX_PATH + 1]      = _T("\0");  //Unicode 2006.05
    _tcscpy( szFile, _T(""));  //Unicode 2006.05
	if( ! lpTitle)
	    m_ofn.lpstrTitle        = _T("Select A Directory");  //Unicode 2006.05
	else
	    m_ofn.lpstrTitle        = lpTitle;

	// Fill in the OPENFILENAME structure to support a template and hook.
	m_ofn.lStructSize       = sizeof(OPENFILENAME);
    m_ofn.hwndOwner         = hWnd;
    m_ofn.hInstance         = AfxGetResourceHandle();
    m_ofn.lpstrFilter       = NULL;
    m_ofn.lpstrCustomFilter = NULL;
    m_ofn.nMaxCustFilter    = 0;
    m_ofn.nFilterIndex      = 0;
    m_ofn.lpstrFile         = szFile;
    m_ofn.nMaxFile          = sizeof(szFile);
	m_ofn.lpstrInitialDir   = lpDirPath;
    m_ofn.lpTemplateName    = MAKEINTRESOURCE(IDD_DIRPICK);
    m_ofn.Flags             = OFN_NONETWORKBUTTON | OFN_HIDEREADONLY | OFN_PATHMUSTEXIST  
							  |OFN_NOVALIDATE |OFN_ENABLEHOOK| OFN_ENABLETEMPLATE;
	int nValue =  DoModal();
	GetCurrentDirectory(_MAX_PATH, lpDirPath);

	return nValue;
}

/////////////////////////////////////////////////////////////////////////////
// CDirPick

IMPLEMENT_DYNAMIC(CDirPick, CFileDialog)

CDirPick::CDirPick(BOOL bOpenFileDialog, LPCTSTR lpszDefExt, LPCTSTR lpszFileName,
		DWORD dwFlags, LPCTSTR lpszFilter, CWnd* pParentWnd) :
		CFileDialog(bOpenFileDialog, lpszDefExt, lpszFileName, dwFlags, lpszFilter, pParentWnd)
{
}


BEGIN_MESSAGE_MAP(CDirPick, CFileDialog)
	//{{AFX_MSG_MAP(CDirPick)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


BOOL CDirPick::OnInitDialog() 
{
	CFileDialog::OnInitDialog();
	CWnd *pEditWnd = GetDlgItem(1152);
	pEditWnd->SetWindowText(_T("XXX"));  //Unicode 2006.05
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

/*void CDirPick::OnNewfolder() 
{
	CString DirPath;
	char PATH[_MAX_PATH]="";
	GetCurrentDirectory(_MAX_PATH, (LPSTR)PATH);

	DirPath = PATH;
	if (DirPath.Right(1) != "\\") DirPath += "\\";
	DirPath += "»õÆú´õ";
	CreateDirectory(DirPath, NULL);
	SetCurrentDirectory(DirPath);
}
*/