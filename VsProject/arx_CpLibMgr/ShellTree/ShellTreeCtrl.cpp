// ShellTreeCtrl.cpp : implementation file
//
/////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) 2000-2001 by Paolo Messina
// (http://www.geocities.com/ppescher - ppescher@yahoo.com)
//
// The contents of this file are subject to the Artistic License (the "License").
// You may not use this file except in compliance with the License. 
// You may obtain a copy of the License at:
// http://www.opensource.org/licenses/artistic-license.html
//
// If you find this code useful, credits would be nice!
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ShellTreeCtrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CShellTreeCtrl

CShellTreeCtrl::CShellTreeCtrl()
{
	m_nCallbackMask = 0;
}

CShellTreeCtrl::~CShellTreeCtrl()
{
}


BEGIN_MESSAGE_MAP(CShellTreeCtrl, CWaitingTreeCtrl)
	//{{AFX_MSG_MAP(CShellTreeCtrl)
	ON_NOTIFY_REFLECT(TVN_DELETEITEM, OnDeleteItem)
	ON_NOTIFY_REFLECT(TVN_GETDISPINFO, OnGetDispInfo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CShellTreeCtrl message handlers

BOOL CShellTreeCtrl::PopulateItem(HTREEITEM hParent)
{
	if (hParent == TVI_ROOT)
	{
		// not handled yet, do nothing in Release builds
		ASSERT(FALSE);
		return TRUE;
	}

	TVITEMDATA* pData = (TVITEMDATA*)GetItemData(hParent);
	if (pData == NULL)
		return TRUE;	// invalid shell item, ignore it silently

	// get parent pidl
	ASSERT(pData->IsValid());
	CShellPidl& pidlParent = pData->pidlAbs;

	if (!EnumFolderItems(hParent, pidlParent, pData->nFlags))
		return TRUE;	// failed, won't try anymore!

// TODO: change this method!!

	// do not check for children if parent is a removable media
	// (just try: if it's a filesystem object, it has a path)
	TCHAR path[MAX_PATH];
	if (SHGetPathFromIDList(pidlParent, path))
	{
		path[3] = 0;
		UINT type = GetDriveType(path);
		if (type != DRIVE_FIXED)
			return FALSE;
	}

	return TRUE;
}

void CShellTreeCtrl::PreSubclassWindow() 
{
	InitializeControl();

	CWaitingTreeCtrl::PreSubclassWindow();
}

void CShellTreeCtrl::InitializeControl()
{
    // Attach to the system image list
	CShellPidl pidl((UINT)CSIDL_DESKTOP, m_hWnd);
    
    SHFILEINFO sfi;
	ZeroMemory(&sfi, sizeof(SHFILEINFO));
	HIMAGELIST hSysImageList = (HIMAGELIST) SHGetFileInfo((LPCTSTR)(LPCITEMIDLIST)pidl,
		0, &sfi, sizeof(SHFILEINFO), SHGFI_PIDL | SHGFI_SYSICONINDEX | SHGFI_SMALLICON);

	//TreeView_SetImageList(m_hWnd, hSysImageList, TVSIL_NORMAL);
	// postpone imagelist attaching
	// (seems it doesn't like a sendmessage when dynamically created
	// maybe because it has not received the WM_CREATE message yet?)
	PostMessage(TVM_SETIMAGELIST, TVSIL_NORMAL, (LPARAM)hSysImageList);
}

void CShellTreeCtrl::AddRootFolderContent(LPCITEMIDLIST pidlFolder, UINT nFlags)
{
	if (pidlFolder == NULL)
	{
		CShellPidl pidl((UINT)CSIDL_DESKTOP, m_hWnd);
		InsertSubItem(TVI_ROOT, m_pDesktopFolder, NULL, pidl, nFlags);
		return;
	}

	SetRedraw(FALSE);
	EnumFolderItems(TVI_ROOT, pidlFolder, nFlags);
	SetRedraw(TRUE);
}


int CALLBACK CShellTreeCtrl::CompareFunc(LPARAM lParam1,
		LPARAM lParam2, LPARAM /*lParamSort*/)
{
	TVITEMDATA* pData1 = (TVITEMDATA*)lParam1;
	TVITEMDATA* pData2 = (TVITEMDATA*)lParam2;
	ASSERT(pData1->IsValid() && pData2->IsValid());

	// TODO: parent folders should be checked some day
	SShellFolderPtr pParentFolder = pData2->pParentFolder;

	HRESULT hr = pParentFolder->CompareIDs(0,
		pData1->pidlAbs.GetLastChild(),
		pData2->pidlAbs.GetLastChild() );
	if (FAILED(hr))
		return 0;	// error, don't sort
	
	short ret = (short)HRESULT_CODE(hr);
	if (ret < 0)
		return -1;
	if (ret > 0)
		return 1;
	return 0;
}

void CShellTreeCtrl::FillItem(TVITEM& item)
{
	DWORD dwAttributes;

	// get item data
	TVITEMDATA* pData = (TVITEMDATA*)item.lParam;
	ASSERT(pData->IsValid());

	// get a relative pidl
	LPCITEMIDLIST pidlRel = pData->pidlAbs.GetLastChild();

	if (item.mask & TVIF_TEXT)
	{
		// get display name
		CString sName;
		CShellString str;

		if (pData->nFlags & STCF_SHOWPATH)
		{
			// use an absolute or relative path, if possible
			sName = pData->pidlAbs.GetPath();
			if (!sName.IsEmpty() && !(pData->nFlags & STCF_SHOWFULLNAME))
				sName = sName.Right(sName.ReverseFind(_T('\\')));
		}
		if (sName.IsEmpty())
		{
			// use a global or contextual displayname
			DWORD uDisplayFlags = SHGDN_INFOLDER;
			if (pData->nFlags & STCF_SHOWFULLNAME)
				uDisplayFlags = SHGDN_NORMAL;

			//pData->pParentFolder->GetDisplayNameOf(pidlRel, uDisplayFlags
			//	| SHGDN_INCLUDE_NONFILESYS, str.GetPointer(pidlRel));
			pData->pParentFolder->GetDisplayNameOf(pidlRel, uDisplayFlags
				, str.GetPointer(pidlRel)); // modified by lado - for R16..
			sName = str;	// copy to string
		}
		// set item text
		lstrcpyn(item.pszText, (LPCTSTR)sName, item.cchTextMax);
	}

	if (item.mask & (TVIF_IMAGE | TVIF_SELECTEDIMAGE))
	{
		// get some attributes
		dwAttributes = SFGAO_FOLDER | SFGAO_LINK | SFGAO_SHARE | SFGAO_GHOSTED;
		pData->pParentFolder->GetAttributesOf(1, &pidlRel, &dwAttributes);

		// set correct icon
		if (dwAttributes & SFGAO_GHOSTED)
		{
			item.mask |= LVIF_STATE;
			item.stateMask |= LVIS_CUT;
			item.state |= LVIS_CUT;
		}
		if (dwAttributes & SFGAO_SHARE)
		{
			item.mask |= LVIF_STATE;
			item.state &= ~LVIS_OVERLAYMASK;
			item.state |= INDEXTOOVERLAYMASK(1);
			item.stateMask |= LVIS_OVERLAYMASK;
		}
		else if (dwAttributes & SFGAO_LINK)
		{
			item.mask |= LVIF_STATE;
			item.state &= ~LVIS_OVERLAYMASK;
			item.state |= INDEXTOOVERLAYMASK(2);
			item.stateMask |= LVIS_OVERLAYMASK;
		}

		if (item.mask & TVIF_IMAGE)
		{
			item.iImage = pData->pidlAbs.GetIconIndex(SHGFI_SMALLICON);
			item.iSelectedImage = item.iImage;
		}
		if ((item.mask & TVIF_SELECTEDIMAGE)
			&& (dwAttributes & SFGAO_FOLDER))
		{
			item.iSelectedImage = pData->pidlAbs.GetIconIndex(SHGFI_SMALLICON
				|SHGFI_OPENICON);
		}
	}

	if (item.mask & TVIF_CHILDREN)
	{
		// get some attributes
		dwAttributes = SFGAO_FOLDER;
		pData->pParentFolder->GetAttributesOf(1, &pidlRel, &dwAttributes);

		// get children
		item.cChildren = 0;
		if (dwAttributes & SFGAO_FOLDER)
		{
			if (pData->nFlags & STCF_INCLUDEFILES)
				item.cChildren = 1;
			else if (dwAttributes & SFGAO_REMOVABLE)
				item.cChildren = 1;
			else
			{
				dwAttributes = SFGAO_HASSUBFOLDER;
				pData->pParentFolder->GetAttributesOf(1, &pidlRel, &dwAttributes);

				item.cChildren = (dwAttributes & SFGAO_HASSUBFOLDER) ? 1 : 0;
			}
		}
	}

}

void CShellTreeCtrl::OnDeleteItem(NMHDR* pNMHDR, LRESULT* pResult) 
{
	TVITEM& item = ((LPNMTREEVIEW)pNMHDR)->itemOld;

	// free item data, ignore invalid shell items
	if (item.lParam != 0)
		delete (TVITEMDATA*)item.lParam;

	*pResult = 0;
}

void CShellTreeCtrl::OnGetDispInfo(NMHDR* pNMHDR, LRESULT* pResult) 
{
	TVITEM& item = ((LPNMTVDISPINFO)pNMHDR)->item;

	// use the provided buffer for text
	FillItem(item);

	*pResult = 0;
}

CShellPidl CShellTreeCtrl::GetItemIDList(HTREEITEM hItem)
{
	TVITEMDATA* pData = (TVITEMDATA*)GetItemData(hItem);
	if (pData != NULL)
	{
		ASSERT(pData->IsValid());
		return pData->pidlAbs;
	}
	return CShellPidl();	// invalid pidl
}

void CShellTreeCtrl::InsertSubItem(HTREEITEM hParent, LPSHELLFOLDER pParentFolder, LPCITEMIDLIST pidlParent, LPCITEMIDLIST pidl, UINT nFlags)
{
	TVINSERTSTRUCT tvis;
	ZeroMemory(&tvis, sizeof(TVINSERTSTRUCT));
	tvis.hParent = hParent;
	tvis.hInsertAfter = TVI_LAST;

	// provide a buffer for the item text
	TCHAR szText[MAX_PATH];
	tvis.item.pszText = szText;
	tvis.item.cchTextMax = MAX_PATH;

	// used fields
	const UINT nTVIFlags = TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE
		| TVIF_CHILDREN | TVIF_PARAM;

	// prepare item data
	TVITEMDATA* pData = new TVITEMDATA;
	pData->pidlAbs.Combine(pidlParent, pidl);
	pData->pParentFolder = pParentFolder;
	pData->nFlags = nFlags;

	// set item data
	ASSERT(pData->IsValid());
	tvis.item.lParam = (LPARAM)pData;

	// fill with pidl, text, icons and children - handle callbacks
	tvis.item.mask = nTVIFlags & ~m_nCallbackMask;
	FillItem(tvis.item);

	if (m_nCallbackMask & TVIF_IMAGE)
		tvis.item.iImage = I_IMAGECALLBACK;
	if (m_nCallbackMask & TVIF_SELECTEDIMAGE)
		tvis.item.iSelectedImage = I_IMAGECALLBACK;
	if (m_nCallbackMask & TVIF_TEXT)
		tvis.item.pszText = LPSTR_TEXTCALLBACK;
	if (m_nCallbackMask & TVIF_CHILDREN)
		tvis.item.cChildren = I_CHILDRENCALLBACK;
	tvis.item.mask |= nTVIFlags;

	// then insert new item
	InsertItem(&tvis);
}

void CShellTreeCtrl::AddRootItem(LPCITEMIDLIST pidlRoot, UINT nFlags)
{
	// not needed if pParentFolder is an argument
	CShellPidl pidlParent;
	pidlParent.CloneLastParent(pidlRoot);
	SShellFolderPtr pParentFolder(m_pDesktopFolder, pidlParent);
	
	InsertSubItem(TVI_ROOT, pParentFolder, NULL, pidlRoot, nFlags);
}

BOOL CShellTreeCtrl::EnumFolderItems(HTREEITEM hParent, LPCITEMIDLIST pidlParent, UINT nFlags)
{
	// get parent shell folder
	SShellFolderPtr pParentFolder(m_pDesktopFolder, pidlParent);

	// not a valid folder object
	if (!pParentFolder.IsValid())
		return FALSE;	//  failed!

	// enum child pidls
	SEnumIDListPtr pEnumIDList(pParentFolder, SHCONTF_FOLDERS
		| ((nFlags & STCF_INCLUDEFILES) ? SHCONTF_NONFOLDERS : 0)
		| ((nFlags & STCF_INCLUDEHIDDEN) ? SHCONTF_INCLUDEHIDDEN : 0), m_hWnd);

	if (pEnumIDList.IsValid())
	{
		SetPopulationCount(0);

		CShellPidl pidl;
		while (NOERROR == pEnumIDList->Next(1, pidl.GetPointer(), NULL))
		{
			// add child item, inherit some flags (inclusion)
			InsertSubItem(hParent, pParentFolder, pidlParent, pidl,
				nFlags & STCF_INCLUDEMASK);

			// notify progress
			IncreasePopulation();
		}
	}

	if (GetPopulationCount() > 0)
	{
		// sort items
		TVSORTCB tvscb;
		tvscb.hParent = hParent;
		tvscb.lpfnCompare = CompareFunc;
		// tvscb.lParam = 0;	// not meaningful yet
		SortChildrenCB(&tvscb);
	}

	// notify progress
	SetPopulationCount(1,1);

	// success!
	return TRUE;
}

BOOL CShellTreeCtrl::GetItemContextMenu(HTREEITEM hItem, CShellContextMenu& rCtxMenu)
{
	TVITEMDATA* pData = (TVITEMDATA*)GetItemData(hItem);
	if (!pData->IsValid())
		return FALSE;

	return rCtxMenu.Create(pData->pParentFolder,
		pData->pidlAbs.GetLastChild());
}

void CShellTreeCtrl::SetCallbackMask(UINT nMask)
{
	m_nCallbackMask = nMask &
		(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_CHILDREN);
}

UINT CShellTreeCtrl::GetCallbackMask()
{
	return m_nCallbackMask;
}
/*
BOOL CShellTreeCtrl::SetSelPath(LPCTSTR lpszPath)
{
	CShellPidl pidl(lpszPath);

//	LPITEMIDLIST *ppidl1, *ppidl2;
//	SHGetSpecialFolderLocation(NULL, CSIDL_DESKTOP, ppidl1);
//	SHGetSpecialFolderLocation(NULL, CSIDL_DRIVES, ppidl2);
//	CShellPidl pidlDesktop((UINT)CSIDL_DESKTOP);
//	CShellPidl pidlDrivers(CSIDL_DRIVES);
//	CShellPidl pidlTemp;
//	pidlTemp.Combine(pidlDrivers, pidl);
//	pidlTemp.Combine(pidlDesktop, pidlTemp);
//	SMallocPtr pMalloc;
//	pMalloc->Free(ppidl1);
//	pMalloc->Free(ppidl2);

//	CShellPidl pidlTemp = pidl;
//	pidlTemp.CloneFirstParent(pidl);

//	if (pidlTemp != ((TVITEMDATA*)GetItemData(GetRootItem()))->pidlAbs)
//		AfxMessageBox("haha");
//	if (pidlDesktop != ((TVITEMDATA*)GetItemData(GetRootItem()))->pidlAbs)
//		AfxMessageBox("hoho");

//	while (pidlTemp.IsValid() && !pidlTemp.IsRoot()) {
//		pidlTemp = pidlTemp.GetFirstChild();
//	}

	return TRUE;
}
*/
BOOL CShellTreeCtrl::IsValidPath(LPCTSTR strPath)
{
	// This function check the Pathname
	
	HTREEITEM hChild;
	CString   strItem;
	CString   strTempPath = strPath;
	BOOL      bFound = FALSE;
	CFileFind find;

	hChild = GetChildItem( TVI_ROOT );
	strTempPath.MakeUpper();
//	strTempPath.TrimRight('\\');
	if (strTempPath.Right(1) == _T("\\")) strTempPath = strTempPath.Left(strTempPath.GetLength()-1); // for VC 5.0

	while ( hChild )
	{
		strItem = GetItemText( hChild );
		strItem.MakeUpper();
		if ( strItem == strTempPath.Mid( 0, strItem.GetLength() ) )
		{
			bFound = TRUE;
			break;
		}
		hChild = GetNextItem( hChild, TVGN_NEXT );
	}
    
	if ( !bFound )
		return FALSE;

	strTempPath += _T("\\nul");
	if ( find.FindFile( strTempPath ) )
		return TRUE;
     
	return FALSE;
}

HTREEITEM CShellTreeCtrl::SearchSiblingItem( HTREEITEM hItem, LPCTSTR strText)
{
	HTREEITEM hFound = GetChildItem( hItem );
	CString   strTemp;
	while ( hFound )
	{
		strTemp = GetItemText( hFound );
        strTemp.MakeUpper();
		int index = strTemp.Find(_T(':'));
		if (index > 0) strTemp = strTemp.Mid(index-1, 2);

		if ( strTemp == strText )
		//if (strTemp.Find(strText) != -1);
			return hFound;

		hFound = GetNextItem( hFound, TVGN_NEXT );
	}

	return NULL;
}

//-- by iknow... 2003.09.01 --//
BOOL CShellTreeCtrl::SetSelPartPath(LPCTSTR lpszPath)
{
	if (!lpszPath || ::lstrlen(lpszPath) < 1) return FALSE;

	// Setting the Selection in the Tree
	HTREEITEM hParent  = TVI_ROOT;
	int       iLen    = _tcslen(lpszPath) + 2;
	TCHAR*     pszPath = new TCHAR[iLen+32];
	TCHAR*     pPath   = pszPath;
	BOOL      bRet    = FALSE;

	_stprintf(pszPath, _T("%s\\"), lpszPath);
	_tcsupr(pszPath);

	SetRedraw(FALSE);
	TCHAR* token;
	token = _tcstok(pszPath, _T("\\"));
	while(token!=NULL) {
		hParent = SearchSiblingItem(hParent, token);
		if ( !hParent )
			break;
		else
			Expand(hParent, TVE_EXPAND);
		token = _tcstok(NULL, _T("\\"));
	}

	delete [] pszPath;
	
	if ( hParent )  {// Ok the last subpath was found
		SelectItem( hParent ); // select the last expanded item
		bRet = TRUE;
	} else {
		bRet = FALSE;
	}	
	SetRedraw( TRUE );

    return bRet;
}


CString CShellTreeCtrl::FolderNameofSpecialFolderID(UINT nSpecialFolder)
{
	CString sName;
	LPITEMIDLIST pidlExceptFolder;
	LPSHELLFOLDER pExceptFolder;
	STRRET str;

	::SHGetDesktopFolder(&pExceptFolder);
	::SHGetSpecialFolderLocation(NULL, nSpecialFolder, &pidlExceptFolder);
	HRESULT hr = pExceptFolder->GetDisplayNameOf(pidlExceptFolder, 0, &str);
	
	TCHAR szFolderName[1024]={0};
	switch(str.uType)
	{
	case STRRET_WSTR:
		
		#ifdef _UNICODE
			lstrcpy(szFolderName, str.pOleStr);
		#else
			WideCharToMultiByte(CP_ACP, 0, str.pOleStr, -1, szFolderName, MAX_PATH,NULL, NULL);
		#endif

		break;
	case STRRET_OFFSET:

		#ifdef _UNICODE
			lstrcpy(szFolderName, (LPTSTR)pidlExceptFolder + str.uOffset);
		#else
			lstrcpy(szFolderName, (LPSTR)pidlExceptFolder + str.uOffset);
		#endif

		break;
	case STRRET_CSTR:
		
		#ifdef _UNICODE
			int wlen = MultiByteToWideChar(CP_ACP, 0, str.cStr, -1, NULL, 0);
			MultiByteToWideChar(CP_ACP, 0, str.cStr, -1, szFolderName, wlen);
		#else
			lstrcpy(szFolderName, str.cStr);
		#endif

		break;
	}

	sName = szFolderName;

	return sName;
}

BOOL CShellTreeCtrl::SetSelPath(LPCTSTR lpszPath)
{
	if (!lpszPath || ::lstrlen(lpszPath) < 1) return FALSE;

	// Setting the Selection in the Tree
	HTREEITEM hParent  = TVI_ROOT;
	int       iLen    = _tcslen(lpszPath) + 2;
	TCHAR*     pszPath = new TCHAR[iLen+32];
	TCHAR*     pPath   = pszPath;
	BOOL      bRet    = FALSE;

//	if ( !IsValidPath( lpszPath ) )
//	{
//		delete [] pszPath; // this must be added 29.03.99
//		return FALSE;
//	}

	//strcpy( pszPath, lpszPath );

//-- by iknow... 2006.5.9 --//
	const TCHAR *pos = _tcsrchr(lpszPath, _T('\\'));	//	const *pos = _tcsrchr(lpszPath, _T('\\'));
//
//-- ryu code
	CString sDesktop, sMyDocument, sDrives;
	sDesktop = FolderNameofSpecialFolderID(CSIDL_DESKTOP);
	sMyDocument = FolderNameofSpecialFolderID(CSIDL_PERSONAL);
	sDrives = FolderNameofSpecialFolderID(CSIDL_DRIVES);
	if (_tcsicmp(pos, sDesktop)==0)
		_tcscpy(pszPath, sDesktop);
	else if (_tcsicmp(pos, sMyDocument)==0)
		_tcscpy(pszPath, sMyDocument);
	else
		_stprintf( pszPath, _T("%s\\%s\\%s"), sDesktop, sDrives, lpszPath);
	_tcsupr( pszPath );

	//if (_tcsicmp(pos, _T("바탕 화면"))==0)
	//	_tcscpy(pszPath, _T("바탕 화면"));
	//else if (_tcsicmp(pos, _T("My Documents"))==0)
	//	_tcscpy(pszPath, _T("내 문서"));
	//else
	//	_stprintf( pszPath, _T("바탕 화면\\내 컴퓨터\\%s"), lpszPath);
	//_tcsupr( pszPath );
	
	if ( pszPath[_tcslen(pszPath)-1] != _T('\\') )
		_tcscat( pszPath, _T("\\") );

//-- by iknow... 2003.09.01 --//
	SetRedraw(FALSE);
	TCHAR* token;
	token = _tcstok(pszPath, _T("\\"));
	while(token!=NULL) {
		hParent = SearchSiblingItem(hParent, token);
		if ( !hParent )
			break;
		else
			Expand(hParent, TVE_EXPAND);
		token = _tcstok(NULL, _T("\\"));
	}    
//	int iLen2 = strlen( pszPath );
//	
//	for (WORD i = 0; i < iLen2; i++ )
//	{
//		if ( pszPath[i] == '\\' )
//		{
//			SetRedraw( FALSE );
//			pszPath[i] = '\0';
//			hParent = SearchSiblingItem( hParent, pPath );
//			if ( !hParent )  // Not found!
//				break;
//			else
//			{				
//				// Info:
//				// the notification OnItemExpanded 
//				// will not called every time 
//				// after the call Expand. 
//				// You must call Expand with TVE_COLLAPSE | TVE_COLLAPSERESET
//				// to Reset the TVIS_EXPANDEDONCE Flag
//				
//			//	UINT uState;
//			//	uState = GetItemState( hParent, TVIS_EXPANDEDONCE );
//			//	if ( uState )
//			//	{
//			//		Expand( hParent, TVE_EXPAND );
//			//		Expand( hParent, TVE_COLLAPSE | TVE_COLLAPSERESET );
//			//		InsertItem("", hParent ); // insert a blank child-item
//			//		Expand( hParent, TVE_EXPAND ); // now, expand send a notification
//			//	}
//			//	else // blocked by lado - 공유 폴더에서 이상한 현상을 일으켜서 막았다.
//					Expand( hParent, TVE_EXPAND );
//			}
//			pPath += strlen(pPath) + 1;
//		}
//	}

	delete [] pszPath;
	
	if ( hParent ) // Ok the last subpath was found
	{		
		SelectItem( hParent ); // select the last expanded item
		bRet = TRUE;
	}
	else
	{
		bRet = FALSE;
	}
	
	SetRedraw( TRUE );

    return bRet;
} // added by lado

/*
HRESULT SHPathToPidlEx(LPCTSTR szPath, LPITEMIDLIST* ppidl, LPSHELLFOLDER pFolder)
{
	OLECHAR wszPath[MAX_PATH] = {0};
	ULONG nCharsParsed = 0;
	LPSHELLFOLDER pShellFolder = NULL;
	BOOL bFreeOnExit = FALSE;

	::MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, szPath, -1, wszPath, MAX_PATH);

	if (pFolder == NULL)
	{
		::SHGetDesktopFolder(&pShellFolder);
		bFreeOnExit = TRUE;
	}
	else
		pShellFolder = pFolder;

	HRESULT hr = pShellFolder->ParseDisplayName(NULL, NULL, wszPath, &nCharsParsed, ppidl, NULL);

	if (bFreeOnExit)
		pShellFolder->Release();

	return hr;
}
*/ // added by lado




//-- by iknow... 2006.1.31 --// drag test...

#define ID_TIMER_AUTOEXPAND     1000	// 오토 익스팬드를 위한 타이머 ID이자 시간
#define ID_TIMER_AUTOSCROLL     50		// 오토 스크롤을 위한 타이머 ID이자 시간


HTREEITEM CShellTreeCtrl::DragItem(HTREEITEM hDragItem, CPoint point)
{
	if(GetCapture() != NULL) return NULL;
	AfxLockTempMaps();
	SetCapture();

	Invalidate(FALSE);

	CImageList* pDragImage = CreateDragImage(hDragItem);
	if(pDragImage == NULL) return NULL;

	CRect rect;
	GetItemRect(hDragItem, &rect, TRUE);
	rect.left -= GetIndent();
	pDragImage->BeginDrag(0, point - rect.TopLeft());
	pDragImage->DragEnter(this, point);

	SelectDropTarget(NULL);

	HTREEITEM hDropTargetItem = NULL;
	MSG msg;
	while(GetMessage(&msg, NULL, 0, 0))
	{
		if(GetCapture() != this) break;
		switch(msg.message)
		{
		case WM_LBUTTONDOWN:
		case WM_LBUTTONUP:
			goto ExitDrag; 
		case WM_MOUSEMOVE:
			point.x = (short)LOWORD(msg.lParam);
			point.y = (short)HIWORD(msg.lParam);
			hDropTargetItem = HitTest(point);

			//-- by iknow... 2006.1.31 --// 일단 보류...
			if((hDropTargetItem == hDragItem) || (hDropTargetItem == GetParentItem(hDragItem)))
			{
				hDropTargetItem = NULL;
			}
			else
			{
				HTREEITEM hItem = hDropTargetItem;
				while((hItem = GetParentItem(hItem)) != NULL)
				{
					if(hItem == hDragItem)
					{
						hDropTargetItem = NULL;
						break;
					}
				}
			}
			if(hDropTargetItem != GetDropHilightItem())
			{
				SetCursor(AfxGetApp()->LoadStandardCursor((hDropTargetItem == NULL) ? IDC_NO : IDC_ARROW));

				pDragImage->DragShowNolock(FALSE);
				SelectDropTarget(hDropTargetItem);
				pDragImage->DragShowNolock(TRUE); 

				SetTimer(ID_TIMER_AUTOEXPAND, ID_TIMER_AUTOEXPAND, NULL);
			}
			GetClientRect(&rect);

			if(((point.x >= rect.left) && (point.x <= rect.right))
				&& ((point.y < rect.top + 10) || (point.y > rect.bottom)))
			{
				SetTimer(ID_TIMER_AUTOSCROLL, ID_TIMER_AUTOSCROLL, NULL);
			}
			pDragImage->DragMove(point);
			break;
		case WM_TIMER:
			if(msg.wParam == ID_TIMER_AUTOEXPAND)
			{
				hDropTargetItem = GetDropHilightItem();
				if(hDropTargetItem != NULL)
				{
					pDragImage->DragShowNolock(FALSE);
					Expand(hDropTargetItem, TVE_EXPAND);
					pDragImage->DragShowNolock(TRUE);
				}
				KillTimer(ID_TIMER_AUTOEXPAND);
			}

			else if(msg.wParam == ID_TIMER_AUTOSCROLL)
			{
				GetCursorPos(&point);
				ScreenToClient(&point);
				GetClientRect(&rect);
				BOOL bTestX = (point.x >= rect.left) && (point.x <= rect.right);
				if(bTestX && (point.y < rect.top))
				{
					SendMessage(WM_VSCROLL, SB_LINEUP);
				}

				else if(bTestX && (point.y > rect.bottom))
				{
					SendMessage(WM_VSCROLL, SB_LINEDOWN);
				}
				else
				{
					KillTimer(ID_TIMER_AUTOSCROLL);
				}
			}
			break;

		case WM_KEYDOWN:
			if(msg.wParam == VK_ESCAPE)
			{
				SelectDropTarget(NULL);
				goto ExitDrag;
			}
			break;
		default:
			TranslateMessage(&msg);
			DispatchMessage(&msg);
			break;
		}
	} 

ExitDrag:
	KillTimer(ID_TIMER_AUTOSCROLL);
	KillTimer(ID_TIMER_AUTOEXPAND);

	pDragImage->DragLeave(this);
	pDragImage->EndDrag();
	delete pDragImage;


	Invalidate(FALSE);
	ReleaseCapture();
	AfxUnlockTempMaps(FALSE);

	hDropTargetItem = GetDropHilightItem();
	SelectDropTarget(NULL); 

	return hDropTargetItem;
}
