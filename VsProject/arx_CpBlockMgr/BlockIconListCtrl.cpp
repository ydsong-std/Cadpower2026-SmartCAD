/////////////////////////////////////////////////////////////////////////////
//
//	BlockIconListCtrl.cpp - implementation of class 'BlockIconListCtrl'
//		- made by lado - 2002/08/20
//
/////////////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include "BlockIconListCtrl.h"

#include "DIBFunc.h"
//#include "ImportFunc.h"
#include "acestext.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

bool GetBlkRefIdArray(const AcDbObjectId& idBlkDef, AcDbObjectIdArray& idArray);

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
	ON_NOTIFY_REFLECT(NM_CUSTOMDRAW, OnCustomDraw)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBlockIconListCtrl message handlers

void CBlockIconListCtrl::Init(AcDbDatabase *pDB)
{
	//SetInsertMarkColor(RGB(128, 128, 128)); // for test..
	//SetOutlineColor(RGB(128, 128, 128)); // for test..
	//SetBkColor(RGB(128, 128, 128)); // for test..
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
		//HICON hIcon = IconFromDib(hDib, NULL);
		if (hBitmap) {
		//if (hIcon) {
			//int ret = m_imgList.Add(CBitmap::FromHandle(hBitmap), RGB(255,0,255));
			int ret = m_imgList.Add(CBitmap::FromHandle(hBitmap), RGB(0,0,0));
			//int ret = m_imgList.Add(hIcon);
			::DeleteObject(hBitmap);
		}
		if (hDib) ::GlobalFree(hDib);
	}
	else {
//-- by iknow... 2005.7.9 --//
		HICON		hIconIn			= NULL;	
		HINSTANCE	hInstResource	= NULL;

		// Find correct resource handle
		hInstResource = AfxFindResourceHandle(MAKEINTRESOURCE(IDI_EMPTY), RT_GROUP_ICON);

		// Set icon when the mouse is IN the button
		hIconIn = (HICON)::LoadImage(hInstResource, MAKEINTRESOURCE(IDI_EMPTY), IMAGE_ICON, 32, 32, 0);

		//HICON hIcon = LoadIcon(IDI_EMPTY);
		int ret = m_imgList.Add(hIconIn);
		::DeleteObject(hIconIn);
		//HICON hIcon = ::LoadIcon(NULL, IDI_ICON1);	
		//int ret = m_imgList.Add(hIcon);
		////	::DeleteObject(hIcon);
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
	//m_imgList.SetBkColor(RGB(128, 128, 128)); // for test...
	//set it to the list control
	SetImageList(&m_imgList, LVSIL_NORMAL);
	SetImageList(&m_imgList, LVSIL_SMALL);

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

// R16에서는 이상하게도 선택된 항목의 아이콘이 없어져버리는 현상이 생긴다. 그래서 이 함수를...
void CBlockIconListCtrl::OnCustomDraw(NMHDR* pNMHDR, LRESULT* pResult)
{
	NMLVCUSTOMDRAW* pLVCD = reinterpret_cast<NMLVCUSTOMDRAW*>( pNMHDR );
	*pResult = 0;

	DWORD dwStyle = GetStyle() & LVS_TYPEMASK;

	// Request item-specific notifications if this is the
	// beginning of the paint cycle.

	if ( CDDS_PREPAINT == pLVCD->nmcd.dwDrawStage )
	{
		if (dwStyle == LVS_REPORT) *pResult = CDRF_NOTIFYSUBITEMDRAW;
		else *pResult = CDRF_NOTIFYITEMDRAW;
	}
	else if ( CDDS_ITEMPREPAINT == pLVCD->nmcd.dwDrawStage && dwStyle == LVS_REPORT)
	{
		*pResult = CDRF_NOTIFYSUBITEMDRAW;
	}
	else if ( ((CDDS_ITEMPREPAINT | CDDS_SUBITEM) == pLVCD->nmcd.dwDrawStage && dwStyle == LVS_REPORT) ||
				(CDDS_ITEMPREPAINT == pLVCD->nmcd.dwDrawStage && dwStyle != LVS_REPORT) )
	{
        // This is the beginning of an item's paint cycle.
        LVITEM   rItem;
        int      nItem = static_cast<int>( pLVCD->nmcd.dwItemSpec );
        CDC*     pDC   = CDC::FromHandle ( pLVCD->nmcd.hdc );
        COLORREF crBkgnd;
        BOOL     bListHasFocus;
        CRect    rcItem;
        CRect    rcText;
        CString  sText;
        UINT     uFormat;
		int      nSubItem = pLVCD->iSubItem;
                        
        bListHasFocus = ( GetSafeHwnd() == ::GetFocus() );
        
        // Get the image index and selected/focused state of the
        // item being drawn.
        ZeroMemory ( &rItem, sizeof(LVITEM) );
        rItem.mask  = LVIF_IMAGE | LVIF_STATE;
        rItem.iItem = nItem;
        rItem.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
        GetItem ( &rItem );

        // Get the rect that holds the item's icon.
        //GetItemRect ( nItem, &rcItem, LVIR_ICON );
		GetCellRect(nItem, nSubItem, LVIR_ICON, rcItem);

        // Draw the icon.
        uFormat = ILD_TRANSPARENT;

	//	if ( ( rItem.state & LVIS_SELECTED ) && bListHasFocus )
	//		uFormat |= ILD_FOCUS;

        m_imgList.Draw ( pDC, rItem.iImage, rcItem.TopLeft(), uFormat );


        // Get the rect that bounds the text label.
        //GetItemRect ( nItem, &rcItem, LVIR_LABEL );
		GetCellRect(nItem, nSubItem, LVIR_LABEL, rcItem);

        // Draw the background of the list item.  Colors are selected 
        // according to the item's state.
        if ( rItem.state & LVIS_SELECTED )
		{
            if ( bListHasFocus )
			{
                crBkgnd = GetSysColor ( COLOR_HIGHLIGHT );
                pDC->SetTextColor ( GetSysColor ( COLOR_HIGHLIGHTTEXT ));
			}
            else
			{
                crBkgnd = GetSysColor ( COLOR_BTNFACE );
                pDC->SetTextColor ( GetSysColor ( COLOR_BTNTEXT ));
			}
		}
        else
		{
            crBkgnd = GetSysColor ( COLOR_WINDOW );
            pDC->SetTextColor ( GetSysColor ( COLOR_BTNTEXT ));
		}

        // Draw the background & prep the DC for the text drawing.  Note
        // that the entire item RECT is filled in, so this emulates the full-
        // row selection style of normal lists.
        pDC->FillSolidRect ( rcItem, crBkgnd );
        pDC->SetBkMode ( TRANSPARENT );

        // Tweak the rect a bit for nicer-looking text alignment.
		rcText = rcItem;
		//rcText.left += 3;
		//rcText.top++;	
		UINT nFormat = DT_VCENTER | DT_SINGLELINE;
		{
			LVCOLUMN col;
			col.mask = LVCF_FMT;
			GetColumn(nSubItem, &col);
			switch (col.fmt & LVCFMT_JUSTIFYMASK) {
			case LVCFMT_LEFT:
				nFormat |= DT_LEFT;
				rcText.left += 3;
				break;
			case LVCFMT_CENTER:
				nFormat |= DT_CENTER;
				break;
			case LVCFMT_RIGHT:
				nFormat |= DT_RIGHT;
				rcText.right += 3;
				break;
			}
		}

        // Draw the text.
		//sText = GetItemText ( nItem, 0 );
		sText = GetItemText ( nItem, nSubItem );

        pDC->DrawText ( sText, rcText, nFormat );

        // Draw a focus rect around the item if necessary.
        if ( bListHasFocus && ( rItem.state & LVIS_FOCUSED ) )
		{
            pDC->DrawFocusRect ( rcItem );
		}

        *pResult = CDRF_SKIPDEFAULT;    // We've painted everything.
	}
}

BOOL CBlockIconListCtrl::GetCellRect(int iRow, int iCol, int nArea, CRect &rect)
{
	DWORD dwStyle = GetStyle() & LVS_TYPEMASK;

	if (dwStyle == LVS_REPORT) {
		if (iCol)
			return GetSubItemRect(iRow, iCol, nArea, rect);

		if (GetHeaderCtrl()->GetItemCount() == 1)
			return GetItemRect(iRow, rect, nArea);

		iCol = 1;
		CRect rCol1;
		if (!GetSubItemRect(iRow, iCol, nArea, rCol1))
			return FALSE;

		if (!GetItemRect(iRow, rect, nArea))
			return FALSE;

		rect.right = rCol1.left;
	}
	else {
		CRect temp;
		if (!GetItemRect(iRow, temp, nArea))
			return FALSE;

		rect = temp;
		if (nArea == LVIR_ICON)
			rect.OffsetRect(20, 4);
	}

	return TRUE;
}

