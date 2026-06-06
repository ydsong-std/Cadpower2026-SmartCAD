// NsShellListCtrl.cpp : implementation file
//

#include "stdafx.h"
//#include "RgShellListCtrl.h"
//#include "SHFileInfo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// NsShellListCtrl

RgShellListCtrl::RgShellListCtrl()
{
	SetLineColor(m_BackColor);
	SetHighColor(m_BackColor);
	SetSelectable(true);
}

RgShellListCtrl::~RgShellListCtrl()
{
	m_smallImage.Detach();
	m_largeImage.Detach();
}


BEGIN_MESSAGE_MAP(RgShellListCtrl, CListCtrl)
	//{{AFX_MSG_MAP(RgShellListCtrl)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// RgShellListCtrl message handlers

//--- 타입에 맞게 imageList에 image생성
//    type = TVSIL_NORMAL, LVSIL_SMALL
//
BOOL RgShellListCtrl::SetImgList(CImageList& imageList, int type)
{
	if ( GetImageList( type ) )
		imageList.Detach();

	int iconType = SHGFI_SYSICONINDEX | SHGFI_ICON;
	if (type==LVSIL_SMALL)
		iconType = SHGFI_SYSICONINDEX | SHGFI_SMALLICON;


	SHFILEINFO  shFinfo;
	HIMAGELIST hSystemSmallImageList = (HIMAGELIST)
					::SHGetFileInfo((LPCTSTR)_T("C:\\"), 0, &shFinfo,
					sizeof(SHFILEINFO), iconType);
	if (!hSystemSmallImageList)
		return false;

	// Attach it to the small image list 
	// DON'T FORGET TO PUT pSmallList->Detach(); in your destructor
 	imageList.Attach(hSystemSmallImageList);
	return true;
}

void RgShellListCtrl::EnableImgList(int type)
{
	if ((type==-1 || type==LVSIL_SMALL) && SetImgList(m_smallImage, LVSIL_SMALL))
		SetImageList(&m_smallImage, LVSIL_SMALL);

	if ((type==-1 || type==TVSIL_NORMAL) && SetImgList(m_largeImage, TVSIL_NORMAL))
		SetImageList(&m_largeImage, TVSIL_NORMAL);
}

int RgShellListCtrl::GetImageIndex(LPCTSTR sfName)
{
    CString strTemp;
	strTemp.Format(_T("%s%s"), m_spath, sfName);
	return GetFileImageIndex(strTemp);
}

int RgShellListCtrl::GetFileImageIndex(LPCTSTR sFilePath)
{
	CString sfPath = rg_getFilePathNoEnd(sFilePath);

	SHFILEINFO sfi;
	::SHGetFileInfo(sfPath, 0, &sfi,	sizeof(SHFILEINFO), 
		SHGFI_SYSICONINDEX | SHGFI_SMALLICON );
	return sfi.iIcon;

/*
	CString sExt = uds_getFileExt(sFilePath);

	int image =0;
	if (sExt.CompareNoCase(".dwg")==0) image=2;
	else if (sExt.CompareNoCase(".bsw")==0) image=3;
	return image;
*/

/*
	CString strTemp = sFilePath;
	if ( strTemp.Right(1) != '\\' )
		 strTemp += "\\";

	int iconType = SHGFI_ICON;
	DWORD dwStyle = GetStyle() & LVS_TYPEMASK;
	if (dwStyle==LVS_SMALLICON)
		iconType |= SHGFI_SMALLICON;

	SHFILEINFO shFinfo;
	if ( !SHGetFileInfo(strTemp,
						0,
						&shFinfo,
						sizeof( shFinfo ),
						iconType ) )
	{
		return -1;
	}

	int index = m_smallImage.GetExtPos(shFinfo.iIcon);
	if (index==-1)
	{
		index = m_smallImage.AddIcon(shFinfo.hIcon, shFinfo.iIcon);
	}
*/

//	int index = m_smallImage.GetExtPos(shFinfo.iIcon);
//	if (index==-1)
//		index = m_smallImage.AddFileIcon(strTemp, true, RGB(255,255,255));

//	int icon = shFinfo.iIcon;
//	DestroyIcon( shFinfo.hIcon );

//	return index;
}

void RgShellListCtrl::SetListFromPath(LPCTSTR lpsPath)
{
	DeleteAllItems();
	m_DirCount = 0;

	m_spath = lpsPath;
	if (m_spath.IsEmpty())
		return;
	if (m_spath.Right(1)!=_T("\\"))
		m_spath += _T("\\");

    CFileFind finder;
	BOOL bWorking = finder.FindFile(m_spath+_T("*.*"));
	while (bWorking)
	{
		bWorking = finder.FindNextFile();
		if (finder.IsDirectory())
			AddFolder(finder);
		else if (isMatchType(finder.GetFilePath()))
			AddFile(finder);
		// virtual 함수
		DefaultSelet(finder);
	}
}

void RgShellListCtrl::UpdateFromPath(LPCTSTR lpsPath, BOOL bSort)
{
	CString sName;
    CFileFind finder;
	BOOL bWorking = finder.FindFile(m_spath+_T("*.*"));
	while (bWorking)
	{
		bWorking = finder.FindNextFile();
		sName = finder.GetFileName();
		if (finder.IsDirectory())
		{
			if (finder.IsDots() || GetTextItem(sName)!=-1)
				continue;
			AddFolder(finder, bSort);
		}
		else if (isMatchType(finder.GetFilePath()))
		{
			if (GetTextItem(sName)==-1)
				AddFile(finder, bSort);
		}
	}
}


//--- 이름에 의한 정렬위치
int RgShellListCtrl::GetIndexBySort(CString sfName, int start, int end)
{
	CString sname;
	sfName.MakeLower();
	int in=0;
	for (in=start; in<end; in++)
	{
		sname = this->GetItemText(in, 0);
		sname.MakeLower();
		if (sfName<sname)
			break;
	}
	return in;
}

//--- 주어진 Folder 이름의 Sort Index
int RgShellListCtrl::GetFolderSortIndex(LPCTSTR sName)
{
	int start = 0;
	int end = m_DirCount;
	return GetIndexBySort(sName, start, end);
}

//--- 주어진 File 이름의 Sort Index
int RgShellListCtrl::GetFileSortIndex(LPCTSTR sName)
{
	int start = m_DirCount;
	int end = GetItemCount();
	return GetIndexBySort(sName, start, end);
}

int RgShellListCtrl::AddFolder(CFileFind& finder, BOOL bSort)
{
	if (finder.IsDots())
		return -1;

	CString sName = finder.GetFileName();
	int index = GetItemCount();
	if (bSort)
		index = GetFolderSortIndex(sName);

	CStringArray slist;
	slist.Add(sName);

	InsertList(index, slist, true);
	m_DirCount++;
	return index;
}

int RgShellListCtrl::AddFile(CFileFind& finder, BOOL bSort)
{
	CSHFileInfo finfo(&finder);
	CString sName = finfo.GetFileName();
	CString sSize = finfo.GetFileSize();
	CString sType = finfo.GetDescription();
	CString sDate = finfo.GetLastWriteTime();

	int index = GetItemCount();
	if (bSort)
		index = GetFileSortIndex(sName);

	CStringArray slist;
	slist.Add(sName);
	slist.Add(sSize);
	slist.Add(sType);
	slist.Add(sDate);
	InsertList(index, slist, false);
	return index;
}

void RgShellListCtrl::InsertList(int index, CStringArray& slist, BOOL bFolder)
{
	return;
}

void RgShellListCtrl::DefaultSelet(CFileFind& finder)
{
	return;
}

BOOL RgShellListCtrl::isMatchType(CString sFilepath)
{
	CString sExt = sFilepath.Right(4);

	for (int in=0; in<m_MatchList.GetSize(); in++)
	{
		if (sExt.CompareNoCase(m_MatchList.GetAt(in))==0)
			return true;
	}
	return false;
}

