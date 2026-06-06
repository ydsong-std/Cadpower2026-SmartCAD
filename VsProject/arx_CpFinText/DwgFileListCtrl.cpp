// DwgFileListCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "textdlg.h"
#include "DwgFileListCtrl.h"
//#include <fstream.h>	//-- by iknow... 2006.5.15 --//

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDwgFileListCtrl

CDwgFileListCtrl::CDwgFileListCtrl()
{
}

CDwgFileListCtrl::~CDwgFileListCtrl()
{
	while (!m_DwgList.IsEmpty()) {
		delete m_DwgList.RemoveHead();
	}
}


BEGIN_MESSAGE_MAP(CDwgFileListCtrl, CListCtrlEx)
	//{{AFX_MSG_MAP(CDwgFileListCtrl)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDwgFileListCtrl message handlers

void CDwgFileListCtrl::Initialize(const TCHAR *CurrentDirectory)	
{
	m_ImageList = new CImageList;
	m_ImageList->Create(16, 16, ILC_COLOR32, 2, 2); 
	CBitmap cBit;
	cBit.LoadBitmap(_T("FOLDERCLOSE"));	
	m_ImageList->Add(&cBit, RGB(0, 0, 0));
	cBit.DeleteObject();
	cBit.LoadBitmap(_T("FILEDWG"));	
	m_ImageList->Add(&cBit, RGB(0, 0, 0));
	cBit.DeleteObject();

	SetImageList(m_ImageList, LVSIL_SMALL);
	SetFullRowSel(TRUE);

	PutListColumnTitle();
	SetCurrentDirectory(CurrentDirectory);
	
}

//**************************************************************************
void CDwgFileListCtrl::SetCurrentDirectory(const TCHAR *CurrentDirectory)	
{
	_tcscpy(m_CurrentDirectory, CurrentDirectory);	
	MakeDwgFileList();
	PutFileList();
}
//**********************************************************************
// sDirectory내의 하위 폴더와 *.DWG 파일의 목록을 만든다.
void CDwgFileListCtrl::MakeDwgFileList()
{
	TCHAR sPath[_MAX_PATH];	
	TCHAR fname[_MAX_FNAME];	
	_stprintf(sPath, _T("%s\\*.*"), m_CurrentDirectory);	

	while (!m_DwgList.IsEmpty()) {
		delete m_DwgList.RemoveHead();
	}

	WIN32_FIND_DATA ff;
	HANDLE hfile;
	BOOL ok = true;

	hfile = ::FindFirstFile(sPath, &ff);
	while (ok && (hfile != INVALID_HANDLE_VALUE)) {
		if ((ff.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
			(ff.cFileName[0] != _T('.'))) {	
			CDwgFileItem *pItem = new CDwgFileItem;
			pItem->Type = 0;
			pItem->Fname = ff.cFileName;
			pItem->Folder = m_CurrentDirectory;
			pItem->FileSize = 0;
			pItem->DwgTitle.Empty();
			pItem->Building.Empty();
			pItem->Project.Empty();
			m_DwgList.AddTail(pItem);
		}
		else {
			if (_tcsstr(fname, _T(".DWG")) != NULL) {	
				CDwgFileItem *pItem = new CDwgFileItem;
				pItem->Type = 1;
				pItem->Fname = ff.cFileName;
				pItem->Folder = m_CurrentDirectory;
				pItem->DwgTitle.Empty();
				pItem->Building.Empty();
				pItem->Project.Empty();
				pItem->FileSize = ff.nFileSizeLow;
				pItem->ftLastWriteTime = ff.ftLastWriteTime;
				ReadDataDwgFileItem(pItem);
				m_DwgList.AddTail(pItem);
			}
		}
		ok = ::FindNextFile(hfile, &ff);
	}
	::FindClose(hfile);
	
}

//**************************************************************************
// ListBox에 Column Head를 기록한다.
void CDwgFileListCtrl::PutListColumnTitle()
{

	LV_COLUMN col;
	col.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH;
	col.fmt = LVCFMT_LEFT;

	col.pszText = _T("이름");	
	col.iSubItem =0;
	col.cx = 90;
	InsertColumn(0, &col);

	col.pszText = _T("도면명");	
	col.iSubItem =1;
	col.cx = 120;
	InsertColumn(1, &col);
	
	col.pszText = _T("건물명");	
	col.iSubItem =2;
	col.cx = 100;
	InsertColumn(2, &col);

	col.pszText = _T("공사명");	
	col.iSubItem =3;
	col.cx = 150;
	InsertColumn(3, &col);

	col.pszText = _T("크기");	
	col.iSubItem =4;
	col.fmt = LVCFMT_RIGHT;
	col.cx = 70;
	InsertColumn(4, &col);

	col.pszText = _T("최종작업일");	
	col.iSubItem =5;
	col.fmt = LVCFMT_LEFT;
	col.cx = 130;
	InsertColumn(5, &col);

}
//******************************************************************************
// 작업 폴더의 File List를 List box에 기록한다.
void CDwgFileListCtrl::PutFileList(void)
{
	int id = 0;
	DeleteAllItems();
	CDwgFileItem *pItem;
	POSITION pos = m_DwgList.GetHeadPosition();
	while (pos != NULL) {
		pItem = (CDwgFileItem *)m_DwgList.GetNext(pos);
		PutDwgListItem(id, pItem, 1);
		id++;
	}
	
}
//****************************************************************
void CDwgFileListCtrl::PutDwgListItem(const int id, 
									  CDwgFileItem *pItem, 
									  const int insertMode)
{
	LVITEM item;
	SYSTEMTIME SysTime;
	TCHAR sTime[80], sSize[40];	
	
	item.mask = LVIF_TEXT | LVIF_IMAGE;
	item.iItem = id;
	item.iSubItem = 0;
	item.pszText = pItem->Fname.GetBuffer(pItem->Fname.GetLength());
	item.iImage = pItem->Type;
	if (insertMode) InsertItem(&item);
	else SetItem(&item);

	if (pItem->Type == 1) {
		item.iSubItem = 1;
		item.pszText = pItem->DwgTitle.GetBuffer(pItem->DwgTitle.GetLength());
		item.iImage = -1;
		SetItem(&item);
		
		item.iSubItem = 2;
		item.pszText = pItem->Building.GetBuffer(pItem->Building.GetLength());
		item.iImage = -1;
		SetItem(&item);

		item.iSubItem = 3;
		item.pszText = pItem->Project.GetBuffer(pItem->Project.GetLength());
		item.iImage = -1;
		SetItem(&item);

		_stprintf(sSize, _T("%dKB"), (int)(pItem->FileSize/1000));	
		item.iSubItem = 4;
		item.pszText = sSize;
		item.iImage = -1;
		SetItem(&item);

		::FileTimeToSystemTime(&pItem->ftLastWriteTime, &SysTime);
		wsprintf(sTime, _T("%d-%.2d-%.2d/%.2d:%.2d:%.2d"),	
			SysTime.wYear, SysTime.wMonth, SysTime.wDay,
			SysTime.wHour, SysTime.wMinute, SysTime.wSecond);
		item.iSubItem = 5;
		item.pszText = sTime;
		item.iImage = -1;
		SetItem(&item);
	}

	
}
//******************************************************************
// 최근도면 파일의 정보 파일을 읽어 tFILENODE에 복사한다.
void CDwgFileListCtrl::ReadDataDwgFileItem (CDwgFileItem*& pItem)
{
	TCHAR Path[_MAX_PATH] = {0};
	_stprintf(Path, _T("%s\\%s.dcp"), pItem->Folder, pItem->Fname);	

	ifstream fin(Path, ios::in);	 //-- by iknow... 2006.5.15 --// | ios::nocreate
	if (!fin.good()) return;

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
	USES_CONVERSION;
	char ch, szProject[_MAX_PATH] = {0}, szBuilding[_MAX_PATH] = {0}, szDwgTitle[_MAX_PATH] = {0};
	fin.get(szProject, 80).get(ch);
	fin.get(szBuilding, 80).get(ch);
	fin.get(szDwgTitle, 80).get(ch);
	pItem->Project = CA2T(szProject);
	pItem->Building = CA2T(szBuilding);
	pItem->DwgTitle = CA2T(szDwgTitle);
	fin.close();
	//fin.get(value, 80).get(ch);
	//pItem->Project = value;
	//fin.get(value, 80).get(ch);
	//pItem->Building = value;
	//fin.get(value, 80).get(ch);
	//pItem->DwgTitle = value;
	//fin.close();
}
//***********************************************************************
