/////////////////////////////////////////////////////////////////////////////
//
//	BlockIconListCtrl.cpp - implementation of class 'BlockIconListCtrl'
//		- made by lado - 2002/08/20
//
/////////////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include "CpBlockIconListCtrl.h"

#include "DIBFunc.h"
//#include "ImportFunc.h"
#include "acestext.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

bool GetBlkRefIdArray(const AcDbObjectId& idBlkDef, AcDbObjectIdArray& idArray);

bool GetBlkRefIdArray(const AcDbObjectId& idBlkDef, AcDbObjectIdArray& idArray)
{ // for R15..
	try {
		Acad::ErrorStatus es;
		AcDbBlockTableRecord* pRecord;
		es = acdbOpenObject(pRecord, idBlkDef, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbBlockReferenceIdIterator* pIter;
		es = pRecord->newBlockReferenceIdIterator(pIter);
		if (es != Acad::eOk) { pRecord->close(); throw es; }

		for (pIter->start(); !pIter->done(); pIter->step()) {
			AcDbObjectId idBlkRef;
			es = pIter->getBlockReferenceId(idBlkRef);
			if (es != Acad::eOk) {
				delete pIter;
				pRecord->close();
				throw es;
			}

			if (!idArray.contains(idBlkRef)) idArray.append(idBlkRef);
		}

		delete pIter;
		pRecord->close();

		return true;
	}
	catch (Acad::ErrorStatus es) {
	//	acrx_abort("에러 발생 !! 'GetBlkRefIdArray' : %s", acadErrorStatusText(es));
		TCHAR buf[133];  
		_stprintf(buf, _T("에러 발생 !! 'GetBlkRefIdArray' : %s"), acadErrorStatusText(es));  
		ads_alert(buf);
		return false;
	}
}
/////////////////////////////////////////////////////////////////////////////
// CBlockIconListCtrl

CBlockIconListCtrl::CBlockIconListCtrl()
{
	m_pDB = NULL;

	m_bCountMode = FALSE;
}

CBlockIconListCtrl::~CBlockIconListCtrl()
{
	m_imgList.DeleteImageList();
}


BEGIN_MESSAGE_MAP(CBlockIconListCtrl, CListCtrl)
	//{{AFX_MSG_MAP(CBlockIconListCtrl)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBlockIconListCtrl message handlers

void CBlockIconListCtrl::Init(AcDbDatabase *pDB)
{
	m_pDB = pDB;
	UpdateList();
}

CString CBlockIconListCtrl::GetBlockName(int nIndex)
{
	CString strRet(_T(""));
	if (nIndex < 0 || nIndex >= GetItemCount()) return strRet;

	strRet = GetItemText(nIndex, 0);

	return strRet;
}

AcDbObjectId CBlockIconListCtrl::GetBlockId(int nIndex)
{
	AcDbObjectId idRet;
	if (nIndex < 0 || nIndex >= GetItemCount()) return idRet;

	idRet.setFromOldId((LONG_PTR)GetItemData(nIndex)); // 2007.1 x64 Migration

	return idRet;
}

int CBlockIconListCtrl::FindItemWithBlockId(const AcDbObjectId& idBlock)
{
	LVFINDINFO info;
	info.flags = LVFI_PARAM;
	info.lParam = (LPARAM)idBlock.asOldId();
	return FindItem(&info);
}

BOOL CBlockIconListCtrl::DeleteAllItems()
{
	BOOL ret = CListCtrl::DeleteAllItems();
	ret = m_imgList.DeleteImageList();
	return ret;
}

Acad::ErrorStatus CBlockIconListCtrl::extractPreview(const AcDbBlockTableRecord* pBTR)
{
	if (pBTR->hasPreviewIcon())
	{
		AcDbBlockTableRecord::PreviewIcon previewIcon;
		pBTR->getPreviewIcon(previewIcon);
		HANDLE hDib = readDibFromMemory((LPVOID)previewIcon.asArrayPtr());
		HBITMAP hBitmap = BitmapFromDib(hDib, NULL);
		if(hBitmap) {
			int ret = m_imgList.Add(CBitmap::FromHandle(hBitmap), RGB(255,0,255));
			::DeleteObject(hBitmap);
		}
		if(hDib)
			::GlobalFree(hDib);
	} else {
	//	HICON hIcon = ::LoadIcon(NULL, IDI_HAND);
		HICON		hIconIn			= NULL;	
		HINSTANCE	hInstResource	= NULL;

		// Find correct resource handle
		hInstResource = AfxFindResourceHandle(MAKEINTRESOURCE(IDI_EMPTY), RT_GROUP_ICON);

		// Set icon when the mouse is IN the button
		hIconIn = (HICON)::LoadImage(hInstResource, MAKEINTRESOURCE(IDI_EMPTY), IMAGE_ICON, 32, 32, 0);

		//HICON hIcon = LoadIcon(IDI_EMPTY);
		int ret = m_imgList.Add(hIconIn);
		::DeleteObject(hIconIn);
	}

	return Acad::eOk;
}

Acad::ErrorStatus CBlockIconListCtrl::countBlockRef(const AcDbObjectId& idBlkDef,
													int& nCount1, int& nCount2)
{
	Acad::ErrorStatus es;

	AcDbObjectIdArray idarrBlkRef;
	if (!GetBlkRefIdArray(idBlkDef, idarrBlkRef)) return Acad::eInvalidInput;

	AcDbBlockReference* pRef;
	for (int i=0; i<idarrBlkRef.length(); i++) {
		es = acdbOpenObject(pRef, idarrBlkRef[i], AcDb::kForRead);
		if (es != Acad::eOk) return es;

		AcDbObjectId idTable = pRef->blockId();
		if (idTable == idBlkDef) {
			nCount1++;
			pRef->close();
			continue;
		}

		AcDbBlockTableRecord *pTable;
		es = acdbOpenObject(pTable, idTable, AcDb::kForRead);
		if (es == Acad::eNotThatKindOfClass) {
			nCount2++;
			pRef->close();
			continue;
		}
		else if (es != Acad::eOk) {
			pRef->close();
			return es;
		}

		TCHAR *buf;  
		es = pTable->getName(buf);
		if (es != Acad::eOk) {
			pTable->close();
			pRef->close();
			return es;
		}
		if (buf[0] == _T('*')) nCount1++; 
		else nCount2++;
		free(buf);
		pTable->close();

		pRef->close();
	}

//	int nCnt3=0, nCnt4=0;
//	if (countOpen4Block(idBlkDef, nCnt3, nCnt4)) {
//		nCount1 += nCnt3;
//		nCount2 += nCnt4;
//	}

	return Acad::eOk;
}

void CBlockIconListCtrl::UpdateList()
{
	DeleteAllItems();
	//create image list
	m_imgList.Create(32, 32, ILC_COLOR32, 0, 1);
	//set it to the list control
	SetImageList(&m_imgList, LVSIL_NORMAL);
	SetImageList(&m_imgList, LVSIL_SMALL);
	
	SetIconSpacing(32+30,32+25);

	try {
		Acad::ErrorStatus es;

		AcDbDatabase *pDB = m_pDB;
		AcDbBlockTable *pBT;
		if ((es = pDB->getBlockTable(pBT, AcDb::kForRead)) != Acad::eOk)
			throw es;
		AcDbBlockTableIterator* pIter;
		if ((es = pBT->newIterator(pIter)) != Acad::eOk) {
			pBT->close();
			throw es;
		}

		int nItem = 0;
		CString strName;
		AcDbObjectId id;		
		for (pIter->start(); !pIter->done(); pIter->step()) {
			AcDbBlockTableRecord *pBTR;
			if ((es = pIter->getRecord(pBTR, AcDb::kForRead)) != Acad::eOk) {
				delete pIter;
				pBT->close();
				throw es;
			}
			if (pBTR->isFromExternalReference()) { // Xref는 제외...
				pBTR->close();
				continue;
			}
			TCHAR *buf; 
			if ((es = pBTR->getName(buf)) != Acad::eOk) {
				delete pIter;
				pBTR->close();
				pBT->close();
				throw es;
			}
			strName = buf;
			free(buf);
			if (strName[0] == _T('*') || _tcschr(strName, _T('|')) != NULL) { // Xref내 블록 제외.. 
				pBTR->close();
				continue;
			}
			if ((es = extractPreview(pBTR)) != Acad::eOk) {
				delete pIter;
				pBTR->close();
				pBT->close();
				throw es;
			}
			id = pBTR->objectId();
			pBTR->close();

			InsertItem(LVIF_TEXT|LVIF_IMAGE|LVIF_PARAM, nItem, strName,
				0, 0, nItem, (LPARAM)id.asOldId());

			if (m_bCountMode) {
				int nCnt1=0, nCnt2=0;
				es = countBlockRef(id, nCnt1, nCnt2);
				if (es != Acad::eOk) {
					delete pIter;
					pBT->close();
					throw es;
				}

				CString strNumber;
				if (nCnt1==nCnt2) strNumber.Format(_T("%d"), nCnt1); 
				else strNumber.Format(_T("%d/%d"), nCnt1, nCnt2); 
				SetItemText(nItem, 1, strNumber);
			}

			nItem++;
		}

		delete pIter;
		pBT->close();
	}
	catch (const Acad::ErrorStatus es) {
		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생 !! 'CBlockIconListCtrl::UpdateList' : %s"), acadErrorStatusText(es));  
		ads_alert(buf);
		return;
	}
}
