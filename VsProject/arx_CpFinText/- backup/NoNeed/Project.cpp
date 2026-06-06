// Project.cpp : implementation file
//

#include "stdafx.h"
#include "textdlg.h"
#include "Project.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// CProject dialog


CProject::CProject(CWnd* pParent /*=NULL*/)
	: CDialog(CProject::IDD, pParent)
{
	//{{AFX_DATA_INIT(CProject)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CProject::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CProject)
	DDX_Control(pDX, IDC_LIST_BUILDING, m_ListCtrlBuilding);
	DDX_Control(pDX, IDC_LIST_PROJ, m_ListCtrlProject);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CProject, CDialog)
	//{{AFX_MSG_MAP(CProject)
	ON_BN_CLICKED(IDC_BTN_PROJ_ADD, OnBtnProjAdd)
	ON_BN_CLICKED(IDC_BTN_PROJ_DELETE, OnBtnProjDelete)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CProject message handlers

BOOL CProject::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	//이미지 리스트를 컨트롤 클래스에 등록
	//글자 줄 간격을 13에서 16으로 하기위한 편법
	m_ImageList = new CImageList;
	m_ImageList->Create(1, 16, ILC_COLOR32, 2, 2); 
	CBitmap cBit;
	cBit.LoadBitmap("DUMMY");
	m_ImageList->Add(&cBit, RGB(0, 0, 0));
	cBit.DeleteObject();
	m_ListCtrlProject.SetImageList(m_ImageList, LVSIL_SMALL);
	m_ListCtrlBuilding.SetImageList(m_ImageList, LVSIL_SMALL);

	// List control Head Title
	LV_COLUMN col;
	col.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH;
	col.fmt = LVCFMT_LEFT;
	col.pszText = "공사명";
	col.iSubItem =0;
	col.cx = 200;
	m_ListCtrlProject.InsertColumn(0, &col);
	col.pszText = "건물명";
	col.iSubItem =0;
	col.cx = 200;
	m_ListCtrlBuilding.InsertColumn(0, &col);

	MakeProjectList();

	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
//**********************************************************************
// CpFinTex 하위 폴더를 읽고 Project 목록을 만든다.
BOOL CProject::MakeProjectList()
{
	char *appname = ads_getappname();
	char drive[_MAX_DRIVE], dir[_MAX_DIR];
	char fname[_MAX_FNAME], ext[_MAX_EXT];	
	_splitpath(appname, drive, dir, fname, ext);
	_makepath(m_CpFinTexPath, drive, dir, "CpFinTex", "");

	if (!IsExistDir(m_CpFinTexPath)) {
		if (!MakeWorkDir(m_CpFinTexPath)) {
			AfxMessageBox("[ %s ]\n폴더를 생성할 수가 없습니다.!", m_CpFinTexPath);
			return false;
		}
	}

	m_ListCtrlProject.DeleteAllItems();

	LV_ITEM item;
	int count = 0;
	WIN32_FIND_DATA ff;
	HANDLE hfile;
	BOOL ok = true;
	char path[_MAX_PATH];
	sprintf(path, "%s\\*.*", m_CpFinTexPath);

	hfile = ::FindFirstFile(path, &ff);
	while (ok && (hfile != INVALID_HANDLE_VALUE)) {
		if ((ff.dwFileAttributes == FILE_ATTRIBUTE_DIRECTORY) &&
			(ff.cFileName[0] != '.')) {
			
			item.mask = LVIF_TEXT | LVIF_IMAGE;
			item.iItem = count;
			item.iSubItem = 0;
			item.pszText = ff.cFileName;
			item.iImage = 0;

			if (m_Project.CompareNoCase(ff.cFileName) == 0) 
				item.stat = LVIS_SELECTED | LVIS_FOCUSED;
			else item.stat = 0;

			m_ListCtrlProject.InsertItem(&item);
			
			count++;

		}
		ok = ::FindNextFile(hfile, &ff);
	}
	::FindClose(hfile);
	return true;

}
//**********************************************************************
// Project폴더의 Data File을 읽고 Building 목록을 만든다.
BOOL CProject::MakeBuildingList()
{
	m_ListCtrlBuilding.DeleteAllItems();
	if (m_Project.IsEmpty()) return false;

	char path[_MAX_PATH];
	sprintf(path, "%s\\%s\\*%s", m_CpFinTexPath, 
		m_Project.GetBuffer(m_Project.GetLength()),
		m_DataFileExtention);

	LV_ITEM item;
	int count = 0;
	WIN32_FIND_DATA ff;
	HANDLE hfile;
	BOOL ok = true;
	char drive[_MAX_DRIVE], dir[_MAX_DIR];
	char fname[_MAX_FNAME], ext[_MAX_EXT];	

	hfile = ::FindFirstFile(path, &ff);
	while (ok && (hfile != INVALID_HANDLE_VALUE)) {
		if ((ff.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) &&
			(ff.cFileName[0] != '.')) {

			_splitpath(ff.cFileName, drive, dir, fname, ext);

			if (stricmp(ext, m_DataFileExtention) == 0) { 
			
				item.mask = LVIF_TEXT | LVIF_IMAGE;
				item.iItem = count;
				item.iSubItem = 0;
				item.pszText = fname;
				item.iImage = 0;

				if (m_Building.CompareNoCase(fname) == 0) 
					item.stat = LVIS_SELECTED | LVIS_FOCUSED;
				else item.stat = 0;

				m_ListCtrlBuilding.InsertItem(&item);
				
				count++;
			}

		}
		ok = ::FindNextFile(hfile, &ff);
	}
	::FindClose(hfile);
	return true;

}
//*****************************************************************************
BOOL CProject::MakeWorkDir(const char *workpath)
{
	WIN32_FIND_DATA ff;
	HANDLE hfile;
    char path[_MAX_PATH], *ps;
    char drive[_MAX_DRIVE], dir[_MAX_DIR], fname[_MAX_FNAME], ext[_MAX_EXT];

    _splitpath(workpath, drive, dir, fname, ext);
	if (dir[strlen(dir)-1] != '\\') strcat(dir, "\\");

    strcpy(path, drive);
    ps = strtok(dir, "\\");
    while (ps != NULL) {
        strcat(path, "\\");
        strcat(path, ps);
		hfile = FindFirstFile(path, &ff);
		if (hfile == INVALID_HANDLE_VALUE)
			CreateDirectory(path, NULL);
		FindClose(hfile);
        ps = strtok(NULL, "\\");
    }
    return TRUE;
}
//*****************************************************************************
BOOL CProject::IsExistDir(const char *Direcory)
{
	WIN32_FIND_DATA ff;
	HANDLE hfile;
    char path[_MAX_PATH];
    char drive[_MAX_DRIVE], dir[_MAX_DIR], fname[_MAX_FNAME], ext[_MAX_EXT];

    _splitpath(Directory, drive, dir, fname, ext);
	_makepath(path, drive, dir, NULL, NULL);
	if (strlen(ext) == 0) strcat(path, fname);
	if (path[strlen(path)-1] == '\\') path[strlen(path)-1] = '\0';
	
	hfile = FindFirstFile(path, &ff);
	if (hfile == INVALID_HANDLE_VALUE) {
		FindClose(hfile);
		return FALSE;
	}
	FindClose(hfile);
	return TRUE;

}
//*****************************************************************************

void CProject::OnBtnProjAdd() 
{
	LV_ITEM item;
	item.mask = LVIF_TEXT | LVIF_IMAGE;
	item.iItem = m_ListCtrlProject.GetItemCount();
	item.iSubItem = 0;
	item.pszText = "New Project";
	item.iImage = 0;
	int index = m_ListCtrlProject.InsertItem(&iv);

	m_ProjectId = index;
	m_ListCtrlProject.SetFocus();
	m_ListCtrlProject.EditLabel(index);

}

void CProject::OnBtnProjDelete() 
{
	if (m_ProjectId == -1) return;
	CString project;
	project = m_ListCtrlProject.GetItemText(m_ProjectId, 0);

	project += " Project를 지우겠습니까.?";
	if (AfxMessageBox(project, MB_YESNO) == IDNO) return;
	
	//Data File들과 Folder를 지운다.


}
