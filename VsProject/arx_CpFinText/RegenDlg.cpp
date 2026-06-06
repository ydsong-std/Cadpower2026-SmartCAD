// RegenDlg.cpp : implementation file
//

#include "stdafx.h"
#include "textdlg.h"
#include "RegenDlg.h"
//#include <fstream.h>	//-- by iknow... 2006.5.15 --//
#include "utility.h"


/////////////////////////////////////////////////////////////////////////////
// CRegenDlg dialog


CRegenDlg::CRegenDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CRegenDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CRegenDlg)
	m_StaticFolder = _T("");
	//}}AFX_DATA_INIT

	if (!m_BtnDirUp.LoadBitmaps(_T("DIRUP_U"), _T("DIRUP_D"),
		_T("DIRUP_F"), _T("DIRUP_S"))) {
		TRACE0("Failed to load bitmaps for buttons\n");
		AfxThrowResourceException();
	}
}


void CRegenDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CRegenDlg)
	DDX_Control(pDX, IDC_BUTTON_REMOVE, m_RegenDelete);
	DDX_Control(pDX, IDC_BUTTON_ADD, m_RegenAdd);
	DDX_Control(pDX, IDC_BUTTON_DIRUP, m_BtnDirUp);
	DDX_Control(pDX, IDC_LIST_REGEN, m_ListCtrlRegen);
	DDX_Control(pDX, IDC_LIST_FOLDER, m_ListCtrlFolder);
	DDX_Control(pDX, IDC_COMBO_DRIVE, m_ComboDrive);
	DDX_Text(pDX, IDC_STATIC_FOLDER, m_StaticFolder);
	DDX_Control(pDX, IDC_DWGTHUMBNAILCTRL, m_DwgFilePreView);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CRegenDlg, CDialog)
	//{{AFX_MSG_MAP(CRegenDlg)
	ON_WM_PAINT()
	ON_CBN_SELCHANGE(IDC_COMBO_DRIVE, OnSelchangeComboDrive)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_FOLDER, OnDblclkListFolder)
	ON_NOTIFY(NM_CLICK, IDC_LIST_FOLDER, OnClickListFolder)
	ON_BN_CLICKED(IDC_BUTTON_DIRUP, OnButtonDirup)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUTTON_ADD, OnButtonRegenAdd)
	ON_BN_CLICKED(IDC_BUTTON_REMOVE, OnButtonRemove)
	ON_NOTIFY(NM_CLICK, IDC_LIST_REGEN, OnClickListRegen)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRegenDlg message handlers

void CRegenDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	if (m_DwgList.Count() > 0) m_DwgList.FreeAll();
	if (m_RegenList.Count() > 0) m_RegenList.FreeAll();
}

BOOL CRegenDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	VERIFY(m_BtnDirUp.SubclassDlgItem(IDC_BUTTON_DIRUP, this));
	m_BtnDirUp.SizeToContent();

	m_ImageList = new CImageList;
	m_ImageList->Create(16, 16, ILC_COLOR32, 2, 2); 
	CBitmap cBit;
	cBit.LoadBitmap(_T("FOLDERCLOSE"));	
	m_ImageList->Add(&cBit, RGB(0, 0, 0));
	cBit.DeleteObject();
	cBit.LoadBitmap(_T("FILEDWG"));	
	m_ImageList->Add(&cBit, RGB(0, 0, 0));
	cBit.DeleteObject();

	m_ListCtrlFolder.SetImageList(m_ImageList, LVSIL_SMALL);
	m_ListCtrlFolder.SetFullRowSel(TRUE);

	m_ListCtrlRegen.SetImageList(m_ImageList, LVSIL_SMALL);
	m_ListCtrlRegen.SetFullRowSel(TRUE);

	PutListColumnTitle();

	CString dwgpath;
	dwgpath = getSysVarString(_T("DWGPREFIX"));	

	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];	
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];	
	_tsplitpath(dwgpath.GetBuffer(dwgpath.GetLength()), drive, dir, fname, ext);	
	
	_stprintf(m_CurrentDirectory, _T("%s%s"), drive, dir);	
	if (m_CurrentDirectory[_tcslen(m_CurrentDirectory)-1] == _T('\\'))	
		m_CurrentDirectory[_tcslen(m_CurrentDirectory)-1] = _T('\0');	
	m_ComboDrive.Initialize(m_CurrentDirectory);
	MakeDwgFileList();
	m_CurIndex = -1;	

	SetDwgPreView(_T(""));	

	m_StaticFolder = m_CurrentDirectory;
	UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CRegenDlg::OnSelchangeComboDrive() 
{
	m_ComboDrive.GetSelectedDir(m_CurrentDirectory);
	m_ComboDrive.Initialize(m_CurrentDirectory);

	if (m_CurrentDirectory[_tcslen(m_CurrentDirectory)-1] == _T('\\'))	
		m_CurrentDirectory[_tcslen(m_CurrentDirectory)-1] = _T('\0');	

	m_StaticFolder = m_CurrentDirectory;
	UpdateData(false);

	SetDwgPreView(_T(""));	
	m_CurIndex = -1;
	MakeDwgFileList();

}
//**************************************************************************
// ListCtrl에 Column Head를 기록한다.
void CRegenDlg::PutListColumnTitle()
{

	LV_COLUMN col;
	col.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH;
	col.fmt = LVCFMT_LEFT;

	col.pszText = _T("이름");	
	col.iSubItem =0;
	col.cx = 90;
	m_ListCtrlFolder.InsertColumn(0, &col);

	col.pszText = _T("도면명");	
	col.iSubItem =1;
	col.cx = 120;
	m_ListCtrlFolder.InsertColumn(1, &col);
	
	col.pszText = _T("건물명");	
	col.iSubItem =2;
	col.cx = 100;
	m_ListCtrlFolder.InsertColumn(2, &col);

	col.pszText = _T("공사명");	
	col.iSubItem =3;
	col.cx = 150;
	m_ListCtrlFolder.InsertColumn(3, &col);

	col.pszText = _T("크기");	
	col.iSubItem =4;
	col.fmt = LVCFMT_RIGHT;
	col.cx = 70;
	m_ListCtrlFolder.InsertColumn(4, &col);

	col.pszText = _T("최종작업일");	
	col.iSubItem =5;
	col.fmt = LVCFMT_LEFT;
	col.cx = 130;
	m_ListCtrlFolder.InsertColumn(5, &col);

	col.pszText = _T("이름");	
	col.iSubItem =0;
	col.cx = 400;
	m_ListCtrlRegen.InsertColumn(0, &col);

}
//**********************************************************************
// sDirectory내의 하위 폴더와 *.DWG 파일의 목록을 만든다.
void CRegenDlg::MakeDwgFileList()
{
	TCHAR sPath[_MAX_PATH];	
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];	
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];	
	
	_stprintf(sPath, _T("%s\\*.*"), m_CurrentDirectory);	

	if (m_DwgList.Count() > 0) m_DwgList.FreeAll();
	tFILEITEM *pItem = (tFILEITEM *)new tFILEITEM;

	WIN32_FIND_DATA ff;
	HANDLE hfile;
	BOOL ok = true;

	hfile = ::FindFirstFile(sPath, &ff);
	while (ok && (hfile != INVALID_HANDLE_VALUE)) {
		if ((ff.dwFileAttributes == FILE_ATTRIBUTE_DIRECTORY) &&
			(ff.cFileName[0] != _T('.'))) {	
			pItem->Type = 0;
			_tcscpy(pItem->Fname, ff.cFileName);	
			_tcscpy(pItem->Folder, m_CurrentDirectory);	
			pItem->FileSize = 0;
//-- by iknow... 2006.5.23 --//
			memset(pItem->DwgTitle, 0, sizeof(pItem->DwgTitle));
			memset(pItem->Building, 0, sizeof(pItem->Building));
			memset(pItem->Project, 0, sizeof(pItem->Project));
			//strset(pItem->DwgTitle, _T('\0'));
			//strset(pItem->Building, _T('\0'));
			//strset(pItem->Project, _T('\0'));
//
			m_DwgList.AddSort(pItem, NULL);
		}
		else {
			_tsplitpath(ff.cFileName, drive, dir, fname, ext);	
			if (_tcsicmp(ext, _T(".dwg")) == 0) {	
				pItem->Type = 1;
				_tcscpy(pItem->Fname, ff.cFileName);	
				_tcscpy(pItem->Folder, m_CurrentDirectory);	

//-- by iknow... 2006.5.23 --//
				memset(pItem->DwgTitle, 0, sizeof(pItem->DwgTitle));
				memset(pItem->Building, 0, sizeof(pItem->Building));
				memset(pItem->Project, 0, sizeof(pItem->Project));
				//strset(pItem->DwgTitle, _T('\0'));
				//strset(pItem->Building, _T('\0'));
				//strset(pItem->Project, _T('\0'));
//
				pItem->FileSize = ff.nFileSizeLow;
				pItem->ftLastWriteTime = ff.ftLastWriteTime;
				ReadDataDwgFileItem(pItem);
				m_DwgList.AddSort(pItem, NULL);
			}
		}
		ok = ::FindNextFile(hfile, &ff);
	}
	::FindClose(hfile);

	PutFileList();

}
//******************************************************************************
// 작업 폴더의 File List를 List box에 기록한다.
void CRegenDlg::PutFileList(void)
{
	m_ListCtrlFolder.DeleteAllItems();
	
	tFILEITEM *pItem = m_DwgList.Top();
	while (pItem) {
		PutDwgListItem(m_DwgList.CurNo(), pItem);
		pItem = m_DwgList.Next();
	}
	
}
//****************************************************************
void CRegenDlg::PutDwgListItem(const int id, tFILEITEM *pItem)
{
	LVITEM item;
	SYSTEMTIME SysTime;
	TCHAR sTime[80], sSize[40];	
	
	item.mask = LVIF_TEXT | LVIF_IMAGE;
	item.iItem = id;
	item.iSubItem = 0;
	item.pszText = pItem->Fname;
	item.iImage = pItem->Type;
	m_ListCtrlFolder.InsertItem(&item);

	if (pItem->Type == 1) {
		item.iSubItem = 1;
		item.pszText = pItem->DwgTitle;
		item.iImage = -1;
		m_ListCtrlFolder.SetItem(&item);
		
		item.iSubItem = 2;
		item.pszText = pItem->Building;
		item.iImage = -1;
		m_ListCtrlFolder.SetItem(&item);

		item.iSubItem = 3;
		item.pszText = pItem->Project;
		item.iImage = -1;
		m_ListCtrlFolder.SetItem(&item);

		_stprintf(sSize, _T("%dKB"), (int)(pItem->FileSize/1000));	
		item.iSubItem = 4;
		item.pszText = sSize;
		item.iImage = -1;
		m_ListCtrlFolder.SetItem(&item);

		::FileTimeToSystemTime(&pItem->ftLastWriteTime, &SysTime);
		wsprintf(sTime, _T("%d-%.2d-%.2d/%.2d:%.2d:%.2d"),	
			SysTime.wYear, SysTime.wMonth, SysTime.wDay,
			SysTime.wHour, SysTime.wMinute, SysTime.wSecond);
		item.iSubItem = 5;
		item.pszText = sTime;
		item.iImage = -1;
		m_ListCtrlFolder.SetItem(&item);
	}

	
}
//******************************************************************
// 최근도면 파일의 정보 파일을 읽어 tFILEITEM에 복사한다.
//-- by iknow... 2006.6.16 --// unicode 지원...
void CRegenDlg::ReadDataDwgFileItem (tFILEITEM* pItem)
{
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];	
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];		
	_tsplitpath(pItem->Fname, drive, dir, fname, ext);	

	TCHAR Path[_MAX_PATH];
	_stprintf(Path, _T("%s\\%s.dcp"), pItem->Folder, fname);	

	memset(pItem->DwgTitle, 0, sizeof(pItem->DwgTitle));
	memset(pItem->Building, 0, sizeof(pItem->Building));
	memset(pItem->Project, 0, sizeof(pItem->Project));

	ifstream fin(Path, ios::in); //-- by iknow... 2006.5.15 --// | ios::nocreate
	if (!fin.good()) return;

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
	USES_CONVERSION;
	char ch, szProject[_MAX_PATH] = {0}, szBuilding[_MAX_PATH] = {0}, szDwgTitle[_MAX_PATH] = {0};
	fin.get(szProject, 80).get(ch);
	_tcscpy(pItem->Project, CA2T(szProject));
	fin.get(szBuilding, 80).get(ch);
	_tcscpy(pItem->Building, CA2T(szBuilding));
    fin.get(szDwgTitle, 80).get(ch);
	_tcscpy(pItem->DwgTitle, CA2T(szDwgTitle));
    fin.close();
//

}
//***********************************************************************

void CRegenDlg::OnDblclkListFolder(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	int id = pNMListView->iItem;
	if (id < 0) return;

	tFILEITEM *pItem = m_DwgList.Goto(id);

	if (pItem->Type == 0) {
		// Folder를 Double Click한 경우.
		_tcscat(m_CurrentDirectory, _T("\\"));	
		_tcscat(m_CurrentDirectory, pItem->Fname);	
		m_StaticFolder = m_CurrentDirectory;
		UpdateData(false);
		m_ComboDrive.Initialize(m_CurrentDirectory);
		MakeDwgFileList();
		m_CurIndex = -1;
		SetDwgPreView(_T(""));	
		
	}
	else {
		m_CurIndex = id;
		TCHAR path[_MAX_PATH];	
		_stprintf(path, _T("%s\\%s"), pItem->Folder, pItem->Fname);	
		SetDwgPreView(path);
	}
	
	*pResult = 0;

}

void CRegenDlg::OnClickListFolder(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	int id = pNMListView->iItem;
	if (id < 0) return;
	m_CurIndex = id;

	tFILEITEM *pItem = m_DwgList.Goto(id);

	if (pItem->Type == 0) {
		// Folder를 Double Click한 경우.
		SetDwgPreView(_T(""));	
	}
	else {
		TCHAR path[_MAX_PATH];	
		_stprintf(path, _T("%s\\%s"), pItem->Folder, pItem->Fname);	
		SetDwgPreView(path);
	}

	*pResult = 0;
}

void CRegenDlg::OnButtonDirup() 
{
	TCHAR path[_MAX_PATH];	
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];	
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];		

	_tsplitpath(m_CurrentDirectory, drive, dir, fname, ext);	
	
	_tcscpy(path, drive);	
	if (_tcslen(dir) > 0) _tcscat(path, dir);	

	if (_tcsicmp(path, m_CurrentDirectory) == 0) return;	
	_tcscpy(m_CurrentDirectory, path);	

	m_StaticFolder = m_CurrentDirectory;
	UpdateData(false);
	m_ComboDrive.Initialize(m_CurrentDirectory);
	MakeDwgFileList();
	SetDwgPreView(_T(""));	
	
	m_CurIndex = -1;
	
}


void CRegenDlg::OnButtonRegenAdd() 
{
	int count = m_ListCtrlFolder.GetSelectedCount();
	if (count == 0) {
		AfxMessageBox(_T("도면 목록에서 선택하신 것이 없습니다."));	
		return;
	}

	tFILEITEM *pItem, *pR;
	int start = -1;
	int id, check;
	count = 0;
	for (;;) {
		id = m_ListCtrlFolder.GetNextItem(start, LVNI_SELECTED);
		if (id == -1) break;
		pItem = m_DwgList.Goto(id);
		if (pItem) {
			check = 0;
			pR = m_RegenList.Top();
			while (pR) {
				if ((_tcsicmp(pItem->Fname, pR->Fname) == 0) &&	
					(_tcsicmp(pItem->Folder, pR->Folder) == 0)) {	
					check = 1;
					break;
				}
				pR = m_RegenList.Next();
			}
			if (check == 0) {
				m_RegenList.AddSort(pItem, NULL);
				count++;
			}
		}
		start = id;
	}

	if (count) PutRegenFileList();
	
}
//******************************************************************************
// 작업 폴더의 File List를 List box에 기록한다.
void CRegenDlg::PutRegenFileList()
{
	m_ListCtrlRegen.DeleteAllItems();
	
	TCHAR path[_MAX_PATH];	
	LVITEM item;
	tFILEITEM *pItem = m_RegenList.Top();
	while (pItem) {
		_stprintf(path, _T("%s\\%s"), pItem->Folder, pItem->Fname);	

		item.mask = LVIF_TEXT | LVIF_IMAGE;
		item.iItem = m_RegenList.CurNo();
		item.iSubItem = 0;
		item.pszText = path;
		item.iImage = pItem->Type;
		m_ListCtrlRegen.InsertItem(&item);

		pItem = m_RegenList.Next();
	}
	
}
//****************************************************************
void CRegenDlg::OnButtonRemove() 
{
	int count = m_ListCtrlRegen.GetSelectedCount();
	if (count == 0) {
		AfxMessageBox(_T("갱신도면 목록에서 선택하신 것이 없습니다."));	
		return;
	}

	tFILEITEM *pItem;
	int start = -1;
	int id;
	count = 0;
	for (;;) {
		id = m_ListCtrlRegen.GetNextItem(start, LVNI_SELECTED);
		if (id == -1) break;
		pItem = m_RegenList.Goto(id);
		if (pItem) {
			m_RegenList.SetMark(1);
			count++;
		}
		start = id;
	}
	
	if (count) {
		m_RegenList.DeleteMarkedAll(1);
		PutRegenFileList();
	}
	
}

void CRegenDlg::OnClickListRegen(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	int id = pNMListView->iItem;
	if (id < 0) return;

	tFILEITEM *pItem = m_RegenList.Goto(id);
	if (pItem == NULL) return;

	if (pItem->Type == 0) {
		// Folder를 Click한 경우.
		SetDwgPreView(_T(""));	
	}
	else {
		TCHAR path[_MAX_PATH];	
		_stprintf(path, _T("%s\\%s"), pItem->Folder, pItem->Fname);	
		SetDwgPreView(path);
	}
	
	*pResult = 0;
}
//************************************************************************

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
int CRegenDlg::MakeScriptFileRegen()
{
    // return count number of the drawing files

	if (m_RegenList.Count() == 0) return(0);

	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];	
#if defined(_ACR23)
	CString appFileName = acedGetAppName();    
    _tsplitpath_s(appFileName, drive, _MAX_DRIVE, dir, _MAX_DIR, fname, _MAX_FNAME, ext, _MAX_EXT);
#else
	TCHAR *appname = ads_getappname();  
	_tsplitpath(appname, drive, dir, fname, ext); 
#endif

	TCHAR RgnPath[_MAX_PATH];
	_tmakepath(RgnPath, drive, dir, fname, _T(".rgn"));

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지... 
	char szBuf[_MAX_PATH]={0};
	ofstream fout(RgnPath, ios::out);
	if (fout.fail()) {
		ads_alert(_T("재생 도면목록 파일 생성 실패.!"));
		return(0);
	}

	TCHAR path[_MAX_PATH], fullpath[_MAX_PATH];
	int count = 0;
	WIN32_FIND_DATA ff;
	HANDLE hfile;
	BOOL ok;

	tFILEITEM *pItem = m_RegenList.Top();
	while (pItem) 
	{
		if (pItem->Type == 0) 
		{
			ok = true;
			_stprintf(path, _T("%s\\%s\\*.dwg"), pItem->Folder, pItem->Fname);
			hfile = ::FindFirstFile(path, &ff);
			while (ok && (hfile != INVALID_HANDLE_VALUE)) 
			{				
				_stprintf(fullpath, _T("%s\\%s\\%s"), pItem->Folder, pItem->Fname, ff.cFileName);				
//-- by iknow... 2006.6.19 --//
				strcpy(szBuf, CT2A(fullpath));				
				fout << szBuf << "\n";	// fout << fullpath << _T("\n");	

				count++;
				ok = ::FindNextFile(hfile, &ff);
			}
			::FindClose(hfile);

		}
		else 
		{
			_stprintf(fullpath, _T("%s\\%s"), pItem->Folder, pItem->Fname);
			//-- by iknow... 2006.6.19 --//
			strcpy(szBuf, CT2A(fullpath));				
			fout << szBuf << "\n";	// fout << fullpath << _T("\n");	
			count++;
		}
		pItem = m_RegenList.Next();
	}

	fout.close();

    return (count);
}

void CRegenDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.

	COLORREF clr = RGB(0,0,0);
	acdbDisplayPreviewFromDwg(m_strDwgPath, (void*)m_DwgFilePreView.m_hWnd, (const uint32_t*)&clr);
}


void CRegenDlg::OnOK() 
{
	int count = MakeScriptFileRegen();
	if (count == 0) CDialog::OnCancel();
	else CDialog::OnOK();

}

//////////////////////////////////////////////////////////////////
// AcadCAD file의 head를 읽어 v13.0버전이상이면 PreView에 display하고,
// 아니면 PreView에 display하지 않고 Control을 Hide한다..
// AC1009 = AutoCAD v12.0 // preview할수없음.
// AC1012 = AutoCAD v13.0
// AC1013 = AutoCAD v13.0
// AC1014 = AutoCAD v14.0
void CRegenDlg::SetDwgPreView(CString DwgPath)
{
//-- by iknow... 2007.5.4 --// 컨트롤 대체...
	m_strDwgPath = DwgPath;
	m_DwgFilePreView.ShowWindow(SW_HIDE);
	m_DwgFilePreView.ShowWindow(SW_SHOW);
	//if (DwgPath.IsEmpty()) {
	//	m_DwgFilePreView.ShowWindow(SW_HIDE);
	//	return;
	//}
	////AutoCAD dwg file header를 파일로 부터 읽어 들인다.
	//CFile file;
	//CFileException e;
	//if (!file.Open((LPCTSTR)DwgPath, CFile::modeRead | CFile::shareDenyNone, &e)) {
	//	m_DwgFilePreView.ShowWindow(SW_HIDE);
	//	return;
	//}
	//char verID15[6] = "AC150", verID16[6] = "AC101", verID17[6] = "AC102";
	//char readID[6];
	//file.Read(readID, 5);
	//readID[5] = _T('\0');
	//if (stricmp(verID15, readID) && stricmp(verID16, readID) && stricmp(verID17, readID))
	//{
	//	file.Close();
	//	m_DwgFilePreView.ShowWindow(SW_HIDE);
	//	return;
	//}
	//m_DwgFilePreView.ShowWindow(SW_SHOW);
	//m_DwgFilePreView.SetDwgFileName(DwgPath);
}
