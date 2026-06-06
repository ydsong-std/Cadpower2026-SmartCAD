/////////////////////////////////////////////////////////////////////////////
//
//	DataTreeCtrl.cpp - implementation of class 'CDataTreeCtrl'
//		- made by lado - 2003/04/30
//
/////////////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include "DataTreeCtrl.h"
#include "acestext.h" // acadErrorStatusText();
#include "dblayout.h"
#include "DIBFunc.h"
#include "CopySymTBFunc.h"
#include "acedxref.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDataTreeCtrl

CDataTreeCtrl::CDataTreeCtrl()
{
	m_pDatabase = NULL;
}

CDataTreeCtrl::~CDataTreeCtrl()
{
	if (m_pDatabase && m_pDatabase != acdbCurDwg())
		delete m_pDatabase;
}


BEGIN_MESSAGE_MAP(CDataTreeCtrl, CTreeCtrl)
	//{{AFX_MSG_MAP(CDataTreeCtrl)
	ON_WM_LBUTTONDOWN()
	ON_WM_KEYDOWN()
	ON_NOTIFY_REFLECT(TVN_SELCHANGED, OnSelchanged)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDataTreeCtrl message handlers

BOOL CDataTreeCtrl::Init(LPCTSTR lpszFile)
{
	InitImageList();

	SetImageList(&m_ilNormal, LVSIL_NORMAL);
	SetImageList(&m_ilState, TVSIL_STATE);

	InitCatagory();

	if (lpszFile) {
		TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];	
		TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];	
		_tsplitpath(lpszFile, drive, dir, fname, ext);	

		TCHAR buf[_MAX_FNAME+10];	
		_stprintf(buf, _T("'%s%s' Drawing"), fname, ext);	
		SetItemText(GetRootItem(), buf);
		if (!GetData(lpszFile)) return FALSE;
	}
	else if (!GetData(NULL)) return FALSE;

	Expand(GetRootItem(), TVE_EXPAND);

	return TRUE;
}

void CDataTreeCtrl::InitImageList()
{
	m_ilState.Create(IDB_STATEICON, 16, 2, RGB(255, 0, 0));
	m_ilNormal.Create(16, 16, ILC_COLOR32, 0, 1);
	m_ilNormal.SetBkColor(::GetSysColor(COLOR_WINDOW));
	HICON hIcon;
	//hIcon = acedGetAcadWinApp()->LoadIcon(6);
	hIcon = ::LoadIcon(AfxGetInstanceHandle(), MAKEINTRESOURCE(6));
	m_ilNormal.Add(hIcon);
	::DeleteObject(hIcon);
	hIcon = ::LoadIcon(_hdllInstance, MAKEINTRESOURCE(IDI_BLOCK));
	m_ilNormal.Add(hIcon);
	::DeleteObject(hIcon);
	hIcon = ::LoadIcon(_hdllInstance, MAKEINTRESOURCE(IDI_DIMSTYLE));
	m_ilNormal.Add(hIcon);
	::DeleteObject(hIcon);
	hIcon = ::LoadIcon(_hdllInstance, MAKEINTRESOURCE(IDI_LAYER));
	m_ilNormal.Add(hIcon);
	::DeleteObject(hIcon);
	hIcon = ::LoadIcon(_hdllInstance, MAKEINTRESOURCE(IDI_LAYOUT));
	m_ilNormal.Add(hIcon);
	::DeleteObject(hIcon);
	hIcon = ::LoadIcon(_hdllInstance, MAKEINTRESOURCE(IDI_LINETYPE));
	m_ilNormal.Add(hIcon);
	::DeleteObject(hIcon);
	hIcon = ::LoadIcon(_hdllInstance, MAKEINTRESOURCE(IDI_TEXTSTYLE));
	m_ilNormal.Add(hIcon);
	::DeleteObject(hIcon);
	hIcon = ::LoadIcon(_hdllInstance, MAKEINTRESOURCE(IDI_XREF));
	m_ilNormal.Add(hIcon);
	::DeleteObject(hIcon);
}

void CDataTreeCtrl::TermImageList()
{
	m_ilNormal.DeleteImageList();
	m_ilState.DeleteImageList();
}

void CDataTreeCtrl::InitCatagory()
{
	TV_INSERTSTRUCT tvis;
	memset(&tvis, 0, sizeof(TV_INSERTSTRUCT));
	tvis.hParent = NULL;
	tvis.hInsertAfter = NULL;
	tvis.item.mask = TVIF_STATE | TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE;
	// !!! DO NOT USE Index 0 for Statusimage 
	tvis.item.state = INDEXTOSTATEIMAGEMASK (1);
	tvis.item.stateMask = TVIS_STATEIMAGEMASK;
	tvis.item.pszText = _T("Current Drawing");	
	tvis.item.cchTextMax = 32;
	tvis.item.iImage = 0;
	tvis.item.iSelectedImage = 0;

	InsertItem(&tvis);

	TCHAR szIndex[][16] = {	
		_T("Blocks"),	
		_T("DimStyles"),	
		_T("Layers"),	
		_T("Layouts"),	
		_T("Linetypes"),	
		_T("TextStyles"),	
		_T("Xrefs"),	
		_T("@")	
	};

	int i=0;
	while (_tcsicmp(szIndex[i], _T("@"))) {	
		if (i==0 || i==3 || i==6) { i++; continue; } // block, layout, xref 제외...

		memset(&tvis, 0, sizeof(TV_INSERTSTRUCT));
		tvis.hParent = GetRootItem();
		tvis.hInsertAfter = TVI_LAST;
		tvis.item.mask = TVIF_STATE | TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE;
		// !!! DO NOT USE Index 0 for Statusimage 
		tvis.item.state = INDEXTOSTATEIMAGEMASK (1);
		tvis.item.stateMask = TVIS_STATEIMAGEMASK;
		tvis.item.pszText = szIndex[i];
		tvis.item.cchTextMax = 16;
		tvis.item.iImage = i+1;
		tvis.item.iSelectedImage = i+1;

		InsertItem(&tvis);
		i++;
	}
}

BOOL CDataTreeCtrl::Update(LPCTSTR lpszFile)
{
	DeleteAllData();

	if (lpszFile) {
		TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];	
		TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];	
		_tsplitpath(lpszFile, drive, dir, fname, ext);	

		TCHAR buf[_MAX_FNAME+10];	
		_stprintf(buf, _T("'%s%s' Drawing"), fname, ext);	
		SetItemText(GetRootItem(), buf);
		if (!GetData(lpszFile)) return FALSE;
	}
	else {
		SetItemText(GetRootItem(), _T("Current Drawing"));	
		if (!GetData(NULL)) return FALSE;
	}

	Expand(GetRootItem(), TVE_EXPAND);
	SetCheck(GetRootItem(), REFRESH);

	return TRUE;
}

void CDataTreeCtrl::DeleteAllData()
{
	HTREEITEM hItem = GetChildItem(GetRootItem());
	while (hItem) {
		HTREEITEM hSubItem = GetChildItem(hItem);
		while (hSubItem) {
			HTREEITEM hTemp = hSubItem;
			hSubItem = GetNextItem(hSubItem, TVGN_NEXT);
			DeleteItem(hTemp);
		}
		hItem = GetNextItem(hItem, TVGN_NEXT);
	}
}

void CDataTreeCtrl::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	UINT uFlags = 0;
	HTREEITEM hItem = HitTest(point, &uFlags);

	if (uFlags & TVHT_ONITEMSTATEICON) {
		SetCheck(hItem, TOGGLE);
		return;
	}

	CTreeCtrl::OnLButtonDown(nFlags, point);
}

void CDataTreeCtrl::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	if (nChar == VK_SPACE) {
		HTREEITEM hItem = GetSelectedItem();
		SetCheck(hItem, TOGGLE);
		return;
	}

	CTreeCtrl::OnKeyDown(nChar, nRepCnt, nFlags);
}

CDataTreeCtrl::CheckState CDataTreeCtrl::GetCheck(HTREEITEM hItem)
{
	return (CheckState)(GetItemState(hItem, TVIS_STATEIMAGEMASK) >> 12);
}

// SetCheck	- Check, uncheck, toggle or refresh an item
// hItem	- Item that is to be updated
// nCheck	- UNCHECK, CHECK, TOGGLE OR REFRESH 
BOOL CDataTreeCtrl::SetCheck(HTREEITEM hItem, CheckType nCheck)
{
	if (hItem == NULL) return FALSE;

	UINT nState = GetItemState(hItem, TVIS_STATEIMAGEMASK) >> 12;

	// Determine the new check state
	if (nCheck == CHECK) {
		//if (nState == CHECKED || nState == SELF_AND_CHILD_CHECKED)
		if (nState == CHECKED || nState == CHILD_CHECKED)
			return TRUE;

		//switch (nState) {
		//case UNCHECKED: nState = CHECKED; break;
		//case CHILD_CHECKED: nState = SELF_AND_CHILD_CHECKED; break;
		//}
		nState = CHECKED;
	}
	else if (nCheck == UNCHECK) {
		//if (nState == UNCHECKED || nState == CHILD_CHECKED)
		if (nState == UNCHECKED)
			return TRUE;

		//switch (nState) {
		//case CHECKED: nState = UNCHECKED; break;
		//case SELF_AND_CHILD_CHECKED: nState = CHILD_CHECKED; break;
		//}
		nState = UNCHECKED;
	}
	else if (nCheck == TOGGLE) {
		switch (nState) {
		case UNCHECKED: nState = CHECKED; break;
		case CHECKED: nState = UNCHECKED; break;
		//case CHILD_CHECKED: nState = SELF_AND_CHILD_CHECKED; break;
		case CHILD_CHECKED: nState = UNCHECKED; break;
	//	case SELF_AND_CHILD_CHECKED: nState = CHILD_CHECKED; break;
		}
	}
	else if (nCheck == REFRESH) {
		// Scan children to determine new state
		BOOL bChildSelected = FALSE;
		HTREEITEM htiChild = GetChildItem(hItem);

		// Scan children
		while (htiChild) {
			UINT nChildState = GetItemState(htiChild, TVIS_STATEIMAGEMASK) >> 12;
			//if (nChildState != UNCHECKED && nChildState != NOSTATE) {
			if (nChildState == CHECKED) {
				bChildSelected = TRUE;
				break;
			}
			else if (nChildState == CHILD_CHECKED) SetCheck(htiChild, nCheck);

			htiChild = GetNextItem(htiChild, TVGN_NEXT);
		}

		if (bChildSelected) {
			//if (nState == CHECKED) nState = SELF_AND_CHILD_CHECKED;
			//else if (nState == UNCHECKED) nState = CHILD_CHECKED;
			nState = CHILD_CHECKED;
		}
		else {
			//if (nState == SELF_AND_CHILD_CHECKED) nState = CHECKED;
			//else if (nState == CHILD_CHECKED) nState = UNCHECKED;
			nState = UNCHECKED;
		}
	}

	SetItemState(hItem, INDEXTOSTATEIMAGEMASK(nState), TVIS_STATEIMAGEMASK);

	if (nState == CHECKED) {
		// Mark all the children.
		HTREEITEM htiChild = GetChildItem(hItem);
		while (htiChild) {
			nState = GetItemState(htiChild, TVIS_STATEIMAGEMASK) >> 12;
			SetCheck(htiChild, CHECK);

			htiChild = GetNextItem(htiChild, TVGN_NEXT);
		}

		// Mark the parents to indicate that a child item is selected.
		while ((hItem = GetParentItem(hItem)) != NULL) {
			nState = GetItemState(hItem, TVIS_STATEIMAGEMASK) >> 12;
			if (nState == UNCHECKED)
				SetItemState(hItem, INDEXTOSTATEIMAGEMASK(CHILD_CHECKED), 
					TVIS_STATEIMAGEMASK);
			else if (nState == CHILD_CHECKED) {
				BOOL bAllSelect = TRUE;
				htiChild = GetChildItem(hItem);
				while (htiChild) {
					UINT nChildState = GetItemState(htiChild, TVIS_STATEIMAGEMASK) >> 12;
					if (nChildState == UNCHECKED) bAllSelect = FALSE;
					htiChild = GetNextItem(htiChild, TVGN_NEXT);
				}

				if (bAllSelect)
					SetItemState(hItem, INDEXTOSTATEIMAGEMASK(CHECKED), 
						TVIS_STATEIMAGEMASK);
			}
		}
	}
	else if (nState == UNCHECKED) {
		// Mark all the children.
		HTREEITEM htiChild = GetChildItem(hItem);
		while (htiChild) {
			nState = GetItemState(htiChild, TVIS_STATEIMAGEMASK) >> 12;
			SetCheck(htiChild, UNCHECK);

			htiChild = GetNextItem(htiChild, TVGN_NEXT);
		}

		// Maybe the parent ( ancestors ) state needs to be adjusted if
		// no more children selected.
		while ((hItem = GetParentItem(hItem)) != NULL) {
			BOOL bChildSelected = FALSE;
			HTREEITEM htiChild = GetChildItem(hItem);

			// Scan children
			while (htiChild) {
				UINT nChildState = GetItemState(htiChild, TVIS_STATEIMAGEMASK) >> 12;
				if (nChildState != UNCHECKED && nChildState != NOSTATE) {
					bChildSelected = TRUE;
					break;
				}
				htiChild = GetNextItem(htiChild, TVGN_NEXT);
			}

			UINT nParentState = GetItemState(hItem, TVIS_STATEIMAGEMASK) >> 12;
			if (bChildSelected) {
				if (nParentState != CHILD_CHECKED)
					SetItemState(hItem, 
						INDEXTOSTATEIMAGEMASK(CHILD_CHECKED), 
						TVIS_STATEIMAGEMASK);
			}
			else {
				// The parent item has no more children selected. 
				if (nParentState != UNCHECKED)
					SetItemState(hItem, 
						INDEXTOSTATEIMAGEMASK(UNCHECKED), 
						TVIS_STATEIMAGEMASK);
			}
		}
	}
/*
	if (nState == CHECKED ||
		(REFRESH 
			&& (nState == SELF_AND_CHILD_CHECKED 
				|| nState == CHILD_CHECKED))
		) {
		// Mark the parents to indicate that a child item is selected.
		while ((hItem = GetParentItem(hItem)) != NULL) {
			nState = GetItemState(hItem, TVIS_STATEIMAGEMASK) >> 12;
			if (nState == UNCHECKED)
				SetItemState(hItem, INDEXTOSTATEIMAGEMASK(CHILD_CHECKED), 
					TVIS_STATEIMAGEMASK);
			else if (nState == CHECKED)
				SetItemState(hItem,
					INDEXTOSTATEIMAGEMASK(SELF_AND_CHILD_CHECKED), 
					TVIS_STATEIMAGEMASK);
		}
	}
	else if (nState == UNCHECKED) {
		// Maybe the parent ( ancestors ) state needs to be adjusted if
		// no more children selected.
		while ((hItem = GetParentItem(hItem)) != NULL) {
			BOOL bChildSelected = FALSE;
			HTREEITEM htiChild = GetChildItem(hItem);

			// Scan children
			while (htiChild) {
				UINT nChildState = GetItemState(htiChild, TVIS_STATEIMAGEMASK) >> 12;
				if (nChildState != UNCHECKED && nChildState != NOSTATE) {
					bChildSelected = TRUE;
					break;
				}
				htiChild = GetNextItem(htiChild, TVGN_NEXT);
			}

			if (bChildSelected) {
				// The parent does not need to be updated
				// since there are other children still selected
				break;
			}
			else {
				// The parent item has no more children selected. 
				// Mark accordingly
				UINT nParentState = GetItemState(hItem, TVIS_STATEIMAGEMASK) >> 12;
				if (nParentState == CHILD_CHECKED)
					SetItemState(hItem, 
						INDEXTOSTATEIMAGEMASK(UNCHECKED), 
						TVIS_STATEIMAGEMASK);
				else if (nParentState == SELF_AND_CHILD_CHECKED)
					SetItemState(hItem, INDEXTOSTATEIMAGEMASK(CHECKED), 
							TVIS_STATEIMAGEMASK);
			}
		}
 	}
*/
	return TRUE;
}

void CDataTreeCtrl::OnSelchanged(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	// TODO: Add your control notification handler code here
	UINT uOld = pNMTreeView->itemOld.state;
	UINT uNew = pNMTreeView->itemNew.state;

	if (!(uOld&TVIS_SELECTED) && (uNew&TVIS_SELECTED)) {
		HTREEITEM hItem = pNMTreeView->itemNew.hItem;

		GetParent()->SendMessage(WM_DATATREE_SELCHANGE, (WPARAM)GetDlgCtrlID(),
								(LPARAM)hItem);
	}

	*pResult = 0;
}

HTREEITEM CDataTreeCtrl::GetHTREEITEM(LPCTSTR lpszText)
{
	HTREEITEM hItem = GetChildItem(GetRootItem());
	while (hItem) {
		if (GetItemText(hItem).CompareNoCase(lpszText)==0) return hItem;
		hItem = GetNextItem(hItem, TVGN_NEXT);
	}

	return NULL;
}

BOOL CDataTreeCtrl::GetDataIdArray(AcDbObjectIdArray& idArr)
{
	TCHAR szIndex[][16] = {	
		_T("Layouts"),	
		_T("DimStyles"),	
		_T("Xrefs"),	
		_T("Blocks"),	
		_T("Layers"),	
		_T("Linetypes"),	
		_T("TextStyles"),	
		_T("@")	
	}; // 순서를 바꾼 데는 이유가 있다...

	int i=0;
	while (_tcsicmp(szIndex[i], _T("@"))) {	
		if (i==0 || i==2 || i==3) { i++; continue; } // block, layout, xref 제외...

		HTREEITEM hItem;
		hItem = GetHTREEITEM(szIndex[i]);
		UINT nState = GetCheck(hItem);
		if (nState != UNCHECKED && nState != NOSTATE) {
			HTREEITEM htiChild = GetChildItem(hItem);
			while (htiChild) {
				UINT nChildState = GetCheck(htiChild);
				if (nChildState == CHECKED) {
					AcDbObjectId idTemp;
					idTemp.setFromOldId((LONG_PTR)GetItemData(htiChild)); // 2007.1 x64 Migration
					idArr.append(idTemp);
				}
				htiChild = GetNextItem(htiChild, TVGN_NEXT);
			}
		}
		i++;
	}

	if (idArr.length() < 1) return FALSE;
	return TRUE;
}

BOOL CDataTreeCtrl::GetDataIdArray(LPCTSTR lpszCategory, AcDbObjectIdArray& idArr)
{
	HTREEITEM hItem = GetHTREEITEM(lpszCategory);
	if (hItem) {
		UINT nState = GetCheck(hItem);
		if (nState != UNCHECKED && nState != NOSTATE) {
			HTREEITEM htiChild = GetChildItem(hItem);
			while (htiChild) {
				UINT nChildState = GetCheck(htiChild);
				if (nChildState == CHECKED) {
					AcDbObjectId idTemp;
					idTemp.setFromOldId((LONG_PTR)GetItemData(htiChild)); // 2007.1 x64 Migration
					idArr.append(idTemp);
				}
				htiChild = GetNextItem(htiChild, TVGN_NEXT);
			}
		}
	}

	if (idArr.length() < 1) return FALSE;
	return TRUE;
}

HICON CDataTreeCtrl::GetDataIcon(HTREEITEM hItem)
{
	HICON hIcon;
	HTREEITEM htiParent = GetParentItem(hItem);
	if (GetItemText(htiParent).CompareNoCase(_T("Blocks"))==0) {	
		AcDbObjectId idTemp;
		idTemp.setFromOldId((LONG_PTR)GetItemData(hItem)); // 2007.1 x64 Migration

		AcDbBlockTableRecord* pBTR;
		acdbOpenObject(pBTR, idTemp, AcDb::kForRead);
		if (pBTR->hasPreviewIcon()) {
			AcDbBlockTableRecord::PreviewIcon previewIcon;
			pBTR->getPreviewIcon(previewIcon);
			HANDLE hDib = readDibFromMemory((LPVOID)previewIcon.asArrayPtr());
			hIcon = IconFromDib(hDib, NULL);
			if (hDib) ::GlobalFree(hDib);
		} else {
			hIcon = ::LoadIcon(NULL, IDI_HAND);
		}
		
	} else {
		int nImage, nSelectedImage;
		if (htiParent == GetRootItem())
			GetItemImage(hItem, nImage, nSelectedImage);
		else GetItemImage(htiParent, nImage, nSelectedImage);
		//hIcon = m_ilNormal.ExtractIcon(nImage);
		switch (nImage) {
		case 0:
			break;
		case 1:
			hIcon = ::LoadIcon(_hdllInstance, MAKEINTRESOURCE(IDI_BLOCK));
			break;
		case 2:
			hIcon = ::LoadIcon(_hdllInstance, MAKEINTRESOURCE(IDI_DIMSTYLE));
			break;
		case 3:
			hIcon = ::LoadIcon(_hdllInstance, MAKEINTRESOURCE(IDI_LAYER));
			break;
		case 4:
			hIcon = ::LoadIcon(_hdllInstance, MAKEINTRESOURCE(IDI_LAYOUT));
			break;
		case 5:
			hIcon = ::LoadIcon(_hdllInstance, MAKEINTRESOURCE(IDI_LINETYPE));
			break;
		case 6:
			hIcon = ::LoadIcon(_hdllInstance, MAKEINTRESOURCE(IDI_TEXTSTYLE));
			break;
		case 7:
			hIcon = ::LoadIcon(_hdllInstance, MAKEINTRESOURCE(IDI_XREF));
			break;
		}
	}
	
	return hIcon;
}

BOOL CDataTreeCtrl::CopyData(AcDbDatabase* pTargetDB)
{
	TCHAR szIndex[][16] = {	
		_T("TextStyles"),	
		_T("Linetypes"),	
		_T("Layers"),	
		_T("Blocks"),	
		_T("Xrefs"),	
		_T("DimStyles"),	
		_T("Layouts"),	
		_T("@")	
	}; // 순서를 바꾼 데는 이유가 있다...

	int i=0;
	Acad::ErrorStatus es;
	while (_tcsicmp(szIndex[i], _T("@"))) {	
		if (i==3 || i==4 || i==6) { i++; continue; } // block, layout, xref 제외...

		AcDbSymbolTable* pTable;
		AcDbObjectIdArray idArr;
		AcDbObjectId idTable;

		switch (i) {
		case 0:
			es = pTargetDB->getTextStyleTable(pTable, AcDb::kForRead);
			break;
		case 1:
			es = pTargetDB->getLinetypeTable(pTable, AcDb::kForRead);
			break;
		case 2:
			es = pTargetDB->getLayerTable(pTable, AcDb::kForRead);
			break;
		case 3:
			es = pTargetDB->getBlockTable(pTable, AcDb::kForRead);
			break;
		case 4:
			es = pTargetDB->getBlockTable(pTable, AcDb::kForRead);
			break;
		case 5:
			es = pTargetDB->getDimStyleTable(pTable, AcDb::kForRead);
			break;
		case 6:
			es = pTargetDB->getBlockTable(pTable, AcDb::kForRead);
			break;
		}
		
		if (es != Acad::eOk) { i++; continue; }

		idTable = pTable->objectId();
		pTable->close();

		if (!GetDataIdArray(szIndex[i], idArr)) { i++; continue; }

		if (i!=3 && i!=4 && i!=6)
			DealDuplicate(idArr, idTable);

		AcDbIdMapping idMap;
		if (i==4) {// Xref...
			if (!DealXref(idArr, idTable))
				MessageBox(_T("지원되지 않는 기능입니다."), _T("CpDataMgr"));	
			es = pTargetDB->wblockCloneObjects(idArr, idTable, idMap, AcDb::kDrcUnmangleName);
		}
		else
			es = pTargetDB->wblockCloneObjects(idArr, idTable, idMap, AcDb::kDrcReplace);
		//es = pTargetDB->deepCloneObjects(idArr, idTable, idMap); // 이거 안된다.
		if (es != Acad::eOk) return FALSE;

		if (i==6) { // Layout...
			AcDbIdPair idPair;
			AcDbBlockTableRecord* pBTR;
			AcDbObjectId idLayout;
			AcDbLayout* pLayout;
			for (int j=0; j<idArr.length(); j++) {
				idPair.setKey(idArr[j]);
				idMap.compute(idPair);
				if (acdbOpenObject(pBTR, idPair.value(), AcDb::kForRead) != Acad::eOk)
					continue;
				idLayout = pBTR->getLayoutId();
				pBTR->close();

				if (acdbOpenObject(pLayout, idLayout, AcDb::kForWrite) != Acad::eOk)
					continue;
				pLayout->addToLayoutDict(pTargetDB, idPair.value());
				pLayout->close();
			}
		}

		i++;
	}

	return TRUE;
}

// wblockCloneObjects()이 duplicate의 경우 overwrite시키지 못해서 이 함수를...
BOOL CDataTreeCtrl::DealDuplicate(AcDbObjectIdArray& idArr, const AcDbObjectId& idTable)
{
	Acad::ErrorStatus es;
	AcDbSymbolTable* pTargetTbl;
	es = acdbOpenObject(pTargetTbl, idTable, AcDb::kForRead);
	if (es != Acad::eOk) return FALSE;

	for (int i=0; i<idArr.length(); i++) {
		AcDbSymbolTableRecord* pSourceRcd;
		es = acdbOpenObject(pSourceRcd, idArr[i], AcDb::kForRead);
		if (es != Acad::eOk) continue;

		TCHAR* name;	
		pSourceRcd->getName(name);
		if (pTargetTbl->has(name)) {
			AcDbSymbolTableRecord* pTargetRcd;
			es = pTargetTbl->getAt(name, pTargetRcd, AcDb::kForWrite);
			if (es != Acad::eOk) {
				pTargetRcd->close();
				pSourceRcd->close();
				free(name);
				continue;
			}

			es = copySymbolTableRecord(pTargetRcd, pSourceRcd);

			pTargetRcd->close();	
		}

		pSourceRcd->close();
		free(name);
	}

	pTargetTbl->close();

	return TRUE;
}

BOOL CDataTreeCtrl::DealXref(AcDbObjectIdArray& idArr, const AcDbObjectId& idTable)
{
	if (idTable.database() != acdbCurDwg()) return FALSE;

	Acad::ErrorStatus es;
	for (int i=0; i<idArr.length(); i++) {
		AcDbBlockTableRecord* pSourceRcd;
		es = acdbOpenObject(pSourceRcd, idArr[i], AcDb::kForRead);
		if (es != Acad::eOk) continue;

		if (!pSourceRcd->isFromExternalReference()) { pSourceRcd->close(); continue; }

		pSourceRcd->upgradeOpen();
		pSourceRcd->setIsUnloaded(1);
		pSourceRcd->close();
	/*	char* name, * path;
		pSourceRcd->getName(name);
		pSourceRcd->pathName(path);
		if (pSourceRcd->isFromOverlayReference())
			es = acedXrefOverlay(path, name); // 이거도 에러 나긴 마찬가지...
		else
			es = acedXrefAttach(path, name); // 이거도 에러 나긴 마찬가지...

		pSourceRcd->close();
		free(name); free(path);

		if (es != Acad::eOk) return FALSE;*/
	}

	return TRUE;
}

BOOL CDataTreeCtrl::GetData(LPCTSTR lpszFile)
{
	try {
		Acad::ErrorStatus es;

		if (m_pDatabase && m_pDatabase != acdbCurDwg())
			delete m_pDatabase;

		if (lpszFile) {
			//m_pDatabase = new AcDbDatabase(Adesk::kFalse); // for R14
			m_pDatabase = new AcDbDatabase(false, true); // for R15

			es = m_pDatabase->readDwgFile(lpszFile);
			if (es != Acad::eOk) throw es;
		}
		else m_pDatabase = acdbCurDwg();

		// block, layout, xref 제외...
	//	if (!GetBlockData(m_pDatabase)) return FALSE;
		if (!GetDimStyleData(m_pDatabase)) return FALSE;
		if (!GetLayerData(m_pDatabase)) return FALSE;
	//	if (!GetLayoutData(m_pDatabase)) return FALSE;
		if (!GetLinetypeData(m_pDatabase)) return FALSE;
		if (!GetTextStyleData(m_pDatabase)) return FALSE;
	//	if (!GetXrefData(m_pDatabase)) return FALSE;

		return TRUE;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생!! 'CDataTreeCtrl::GetData' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return FALSE;
	}
}

BOOL CDataTreeCtrl::GetBlockData(AcDbDatabase* pDatabase)
{
	try {
		Acad::ErrorStatus es;

		AcDbBlockTable* pTable;
		es = pDatabase->getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbBlockTableIterator* pIter;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) { pTable->close(); throw es; }

		AcDbBlockTableRecord* pRecord;
		for (pIter->start(); !pIter->done(); pIter->step()) {
			es = pIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			if (pRecord->isFromExternalReference()) {
				pRecord->close();
				continue;
			}

			TCHAR* name;	
			es = pRecord->getName(name);
			AcDbObjectId idObj = pRecord->objectId();
			pRecord->close();
			if (es != Acad::eOk) continue;

			if (name[0] == _T('*') || _tcschr(name, _T('|')) != NULL) {	
				free(name);
				continue;
			}

			TV_INSERTSTRUCT tvis;
			memset(&tvis, 0, sizeof(TV_INSERTSTRUCT));
			tvis.hParent = GetHTREEITEM(_T("Blocks"));	
			tvis.hInsertAfter = TVI_LAST;
			tvis.item.mask = TVIF_STATE | TVIF_TEXT 
				| TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_PARAM;
			// !!! DO NOT USE Index 0 for Statusimage 
			tvis.item.state = INDEXTOSTATEIMAGEMASK (1);
			tvis.item.stateMask = TVIS_STATEIMAGEMASK;
			tvis.item.pszText = name;
			tvis.item.cchTextMax = _tcslen(name)+1;	
			tvis.item.iImage = 1;
			tvis.item.iSelectedImage = 1;
			tvis.item.lParam = (LPARAM)idObj.asOldId();

			InsertItem(&tvis);
			free(name);
		}

		delete pIter;
		pTable->close();

		return TRUE;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생!! 'CDataTreeCtrl::GetBlockData' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return FALSE;
	}
}

BOOL CDataTreeCtrl::GetDimStyleData(AcDbDatabase* pDatabase)
{
	try {
		Acad::ErrorStatus es;

		AcDbObjectId idCur = pDatabase->dimstyle();
		if (idCur != AcDbObjectId::kNull)
			SetItemData(GetHTREEITEM(_T("DimStyles")), (DWORD_PTR)idCur.asOldId());	// 2007.1 x64 Migration

		AcDbDimStyleTable* pTable;
		es = pDatabase->getDimStyleTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbDimStyleTableIterator* pIter;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) { pTable->close(); throw es; }

		AcDbDimStyleTableRecord* pRecord;
		for (pIter->start(); !pIter->done(); pIter->step()) {
			es = pIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			TCHAR* name;	
			es = pRecord->getName(name);
			AcDbObjectId idObj = pRecord->objectId();
			pRecord->close();
			if (es != Acad::eOk) continue;

			TV_INSERTSTRUCT tvis;
			memset(&tvis, 0, sizeof(TV_INSERTSTRUCT));
			tvis.hParent = GetHTREEITEM(_T("DimStyles"));	
			tvis.hInsertAfter = TVI_LAST;
			tvis.item.mask = TVIF_STATE | TVIF_TEXT 
				| TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_PARAM;
			// !!! DO NOT USE Index 0 for Statusimage 
			tvis.item.state = INDEXTOSTATEIMAGEMASK (1);
			tvis.item.stateMask = TVIS_STATEIMAGEMASK;
			tvis.item.pszText = name;
			tvis.item.cchTextMax = _tcslen(name)+1;	
			tvis.item.iImage = 2;
			tvis.item.iSelectedImage = 2;
			tvis.item.lParam = (LPARAM)idObj.asOldId();

			InsertItem(&tvis);
			free(name);
		}

		delete pIter;
		pTable->close();

		return TRUE;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생!! 'CDataTreeCtrl::GetDimStyleData' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return FALSE;
	}
}

BOOL CDataTreeCtrl::GetLayerData(AcDbDatabase* pDatabase)
{
	try {
		Acad::ErrorStatus es;

		AcDbObjectId idCur = pDatabase->clayer();
		if (idCur != AcDbObjectId::kNull)
			SetItemData(GetHTREEITEM(_T("Layers")), (DWORD_PTR)idCur.asOldId());	// 2007.1 x64 Migration

		AcDbLayerTable* pTable;
		es = pDatabase->getLayerTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbLayerTableIterator* pIter;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) { pTable->close(); throw es; }

		AcDbLayerTableRecord* pRecord;
		for (pIter->start(); !pIter->done(); pIter->step()) {
			es = pIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			TCHAR* name;	
			es = pRecord->getName(name);
			AcDbObjectId idObj = pRecord->objectId();
			pRecord->close();
			if (es != Acad::eOk) continue;

			TV_INSERTSTRUCT tvis;
			memset(&tvis, 0, sizeof(TV_INSERTSTRUCT));
			tvis.hParent = GetHTREEITEM(_T("Layers"));	
			tvis.hInsertAfter = TVI_LAST;
			tvis.item.mask = TVIF_STATE | TVIF_TEXT 
				| TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_PARAM;
			// !!! DO NOT USE Index 0 for Statusimage 
			tvis.item.state = INDEXTOSTATEIMAGEMASK (1);
			tvis.item.stateMask = TVIS_STATEIMAGEMASK;
			tvis.item.pszText = name;
			tvis.item.cchTextMax = _tcslen(name)+1;	
			tvis.item.iImage = 3;
			tvis.item.iSelectedImage = 3;
			tvis.item.lParam = (LPARAM)idObj.asOldId();

			InsertItem(&tvis);
			free(name);
		}

		delete pIter;
		pTable->close();

		return TRUE;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생!! 'CDataTreeCtrl::GetLayerData' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return FALSE;
	}
}

BOOL CDataTreeCtrl::GetLayoutData(AcDbDatabase* pDatabase)
{
	try {
		Acad::ErrorStatus es;

		AcDbBlockTable* pTable;
		es = pDatabase->getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbBlockTableIterator* pIter;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) { pTable->close(); throw es; }

		AcDbBlockTableRecord* pRecord;
		for (pIter->start(); !pIter->done(); pIter->step()) {
			es = pIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			if (pRecord->isFromExternalReference()) {
				pRecord->close();
				continue;
			}

			TCHAR* name;	
			es = pRecord->getName(name);
			AcDbObjectId idObj = pRecord->objectId();
			AcDbObjectId idLayout = pRecord->getLayoutId();
			pRecord->close();
			if (es != Acad::eOk) continue;

			if (_tcsstr(name, _T("*Paper_Space")) == NULL) {	
				free(name);
				continue;
			}

			free(name);

			{
				AcDbLayout* pLayout;
				es = acdbOpenObject(pLayout, idLayout, AcDb::kForRead);
				//es = acdbOpenObject(pLayout, idLayout, AcDb::kForWrite);
				if (es != Acad::eOk) throw es;

			//	pLayout->upgradeOpen();
			//	pLayout->addToLayoutDict(pDatabase, idObj);
			//	pLayout->downgradeOpen();

				es = pLayout->getLayoutName(name);
				pLayout->close();
				if (es != Acad::eOk) continue;
			}

			TV_INSERTSTRUCT tvis;
			memset(&tvis, 0, sizeof(TV_INSERTSTRUCT));
			tvis.hParent = GetHTREEITEM(_T("Layouts"));	
			tvis.hInsertAfter = TVI_LAST;
			tvis.item.mask = TVIF_STATE | TVIF_TEXT 
				| TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_PARAM;
			// !!! DO NOT USE Index 0 for Statusimage 
			tvis.item.state = INDEXTOSTATEIMAGEMASK (1);
			tvis.item.stateMask = TVIS_STATEIMAGEMASK;
			tvis.item.pszText = name;
			tvis.item.cchTextMax = _tcslen(name)+1;	
			tvis.item.iImage = 4;
			tvis.item.iSelectedImage = 4;
			tvis.item.lParam = (LPARAM)idObj.asOldId();

			InsertItem(&tvis);
			free(name);
		}

		delete pIter;
		pTable->close();

		return TRUE;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생!! 'CDataTreeCtrl::GetLayoutData' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return FALSE;
	}
}

BOOL CDataTreeCtrl::GetLinetypeData(AcDbDatabase* pDatabase)
{
	try {
		Acad::ErrorStatus es;

		AcDbObjectId idCur = pDatabase->celtype();
		if (idCur != AcDbObjectId::kNull)
			SetItemData(GetHTREEITEM(_T("Linetypes")), (DWORD_PTR)idCur.asOldId());	// 2007.1 x64 Migration

		AcDbLinetypeTable* pTable;
		es = pDatabase->getLinetypeTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbLinetypeTableIterator* pIter;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) { pTable->close(); throw es; }

		AcDbLinetypeTableRecord* pRecord;
		for (pIter->start(); !pIter->done(); pIter->step()) {
			es = pIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			TCHAR* name;	
			es = pRecord->getName(name);
			AcDbObjectId idObj = pRecord->objectId();
			pRecord->close();
			if (es != Acad::eOk) continue;

			TV_INSERTSTRUCT tvis;
			memset(&tvis, 0, sizeof(TV_INSERTSTRUCT));
			tvis.hParent = GetHTREEITEM(_T("Linetypes"));	
			tvis.hInsertAfter = TVI_LAST;
			tvis.item.mask = TVIF_STATE | TVIF_TEXT 
				| TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_PARAM;
			// !!! DO NOT USE Index 0 for Statusimage 
			tvis.item.state = INDEXTOSTATEIMAGEMASK (1);
			tvis.item.stateMask = TVIS_STATEIMAGEMASK;
			tvis.item.pszText = name;
			tvis.item.cchTextMax = _tcslen(name)+1;	
			tvis.item.iImage = 5;
			tvis.item.iSelectedImage = 5;
			tvis.item.lParam = (LPARAM)idObj.asOldId();

			InsertItem(&tvis);
			free(name);
		}

		delete pIter;
		pTable->close();

		return TRUE;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생!! 'CDataTreeCtrl::GetLinetypeData' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return FALSE;
	}
}

BOOL CDataTreeCtrl::GetTextStyleData(AcDbDatabase* pDatabase)
{
	try {
		Acad::ErrorStatus es;

		AcDbObjectId idCur = pDatabase->textstyle();
		if (idCur != AcDbObjectId::kNull)
			SetItemData(GetHTREEITEM(_T("TextStyles")), (DWORD_PTR)idCur.asOldId());	// 2007.1 x64 Migration

		AcDbTextStyleTable* pTable;
		es = pDatabase->getTextStyleTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbTextStyleTableIterator* pIter;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) { pTable->close(); throw es; }

		AcDbTextStyleTableRecord* pRecord;
		for (pIter->start(); !pIter->done(); pIter->step()) {
			es = pIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			TCHAR* name;	
			es = pRecord->getName(name);
			AcDbObjectId idObj = pRecord->objectId();
			pRecord->close();
			if (es != Acad::eOk) continue;

			TV_INSERTSTRUCT tvis;
			memset(&tvis, 0, sizeof(TV_INSERTSTRUCT));
			tvis.hParent = GetHTREEITEM(_T("TextStyles"));	
			tvis.hInsertAfter = TVI_LAST;
			tvis.item.mask = TVIF_STATE | TVIF_TEXT 
				| TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_PARAM;
			// !!! DO NOT USE Index 0 for Statusimage 
			tvis.item.state = INDEXTOSTATEIMAGEMASK (1);
			tvis.item.stateMask = TVIS_STATEIMAGEMASK;
			tvis.item.pszText = name;
			tvis.item.cchTextMax = _tcslen(name)+1;	
			tvis.item.iImage = 6;
			tvis.item.iSelectedImage = 6;
			tvis.item.lParam = (LPARAM)idObj.asOldId();

			InsertItem(&tvis);
			free(name);
		}

		delete pIter;
		pTable->close();

		return TRUE;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생!! 'CDataTreeCtrl::GetTextstyleData' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return FALSE;
	}
}

BOOL CDataTreeCtrl::GetXrefData(AcDbDatabase* pDatabase)
{
	try {
		Acad::ErrorStatus es;

		AcDbBlockTable* pTable;
		es = pDatabase->getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbBlockTableIterator* pIter;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) { pTable->close(); throw es; }

		AcDbBlockTableRecord* pRecord;
		for (pIter->start(); !pIter->done(); pIter->step()) {
			es = pIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			if (!pRecord->isFromExternalReference()) {
				pRecord->close();
				continue;
			}

			TCHAR* name;	
			es = pRecord->getName(name);
			AcDbObjectId idObj = pRecord->objectId();
			pRecord->close();
			if (es != Acad::eOk) continue;

		//	if (name[0] == '*' || strchr(name, '|') != NULL) {
		//		free(name);
		//		continue;
		//	}

			TV_INSERTSTRUCT tvis;
			memset(&tvis, 0, sizeof(TV_INSERTSTRUCT));
			tvis.hParent = GetHTREEITEM(_T("Xrefs"));	
			tvis.hInsertAfter = TVI_LAST;
			tvis.item.mask = TVIF_STATE | TVIF_TEXT 
				| TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_PARAM;
			// !!! DO NOT USE Index 0 for Statusimage 
			tvis.item.state = INDEXTOSTATEIMAGEMASK (1);
			tvis.item.stateMask = TVIS_STATEIMAGEMASK;
			tvis.item.pszText = name;
			tvis.item.cchTextMax = _tcslen(name)+1;	
			tvis.item.iImage = 7;
			tvis.item.iSelectedImage = 7;
			tvis.item.lParam = (LPARAM)idObj.asOldId();

			InsertItem(&tvis);
			free(name);
		}

		delete pIter;
		pTable->close();

		return TRUE;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생!! 'CDataTreeCtrl::GetXrefData' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return FALSE;
	}
}
