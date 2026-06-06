// ProjDlg.cpp : implementation file
//

#include "stdafx.h"
#include "textdlg.h"
#include "ProjDlg.h"

//#include "cpReg.h"
//#include "CpVersion.h" // modified by lado

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern TCHAR *m_DataFileExtention;	

/////////////////////////////////////////////////////////////////////////////
// CProjDlg dialog


CProjDlg::CProjDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CProjDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CProjDlg)
	//}}AFX_DATA_INIT
}


void CProjDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CProjDlg)
	DDX_Control(pDX, IDC_STATIC_CURPROJ, m_CurProj);
	DDX_Control(pDX, IDC_LIST1, m_ListBox);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CProjDlg, CDialog)
	//{{AFX_MSG_MAP(CProjDlg)
	ON_LBN_SELCHANGE(IDC_LIST1, OnSelchangeList1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CProjDlg message handlers

BOOL CProjDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_CurProj.SetWindowText(m_Project);
	m_Project = _T("");	
	InitListBox();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CProjDlg::InitListBox()
{
	TCHAR path[_MAX_PATH];	
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];	
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];		
#if defined(_ACR23)
	CString appFileName = acedGetAppName();    
    _tsplitpath_s(appFileName, drive, _MAX_DRIVE, dir, _MAX_DIR, fname, _MAX_FNAME, ext, _MAX_EXT);
#else
	TCHAR *appname = ads_getappname();  
	_tsplitpath(appname, drive, dir, fname, ext); 
#endif


//	sprintf(path, "%sInfo\\*%s", acpxDataLocation(), m_DataFileExtention);
	_stprintf(path, _T("%s\\*%s"), acpxDataLocation(8), m_DataFileExtention);	

	WIN32_FIND_DATA ff;
	HANDLE hfile;
	int ok = true;
	hfile = FindFirstFile(path, &ff);
	while (ok && (hfile != INVALID_HANDLE_VALUE)) {
		if ((ff.dwFileAttributes == FILE_ATTRIBUTE_ARCHIVE) ||
			(ff.dwFileAttributes == FILE_ATTRIBUTE_NORMAL)) {
			_tsplitpath(ff.cFileName, drive, dir, fname, ext);	
			if (_tcsicmp(ext, m_DataFileExtention) == 0) {	
				m_ListBox.AddString(fname);
			}
		}
		ok = FindNextFile(hfile, &ff);
	}
	FindClose(hfile);


}

void CProjDlg::OnSelchangeList1() 
{
	m_ListBox.GetText(m_ListBox.GetCurSel(), m_Project);
}
