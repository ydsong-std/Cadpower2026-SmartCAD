///////////////////////////////////////////////////////////////////////////////
//	CpListCtrlEx2.cpp
//
//	(C) KYS CAD Laboratory. 1998. All rights reserved.

#include "stdafx.h"				//-- by iknow... 2004.01.28 --//
#include "CpListCtrlEx2.h"


//#ifdef _DEBUG
//#define new DEBUG_NEW
//#undef THIS_FILE
//static char THIS_FILE[] = __FILE__;
//#endif

/////////////////////////////////////////////////////////////////////////////
// CpListCtrlEx2

IMPLEMENT_DYNCREATE(CpListCtrlEx2, CListCtrl)

CpListCtrlEx2::CpListCtrlEx2()
{
	m_bFullRowSel = TRUE;
	m_bClientWidthSel = TRUE;

	m_bIsNumeric = FALSE;

	m_nItem = -1;

	m_cxClient = 0;
	m_cxStateImageOffset = 0;

	m_crTextColor = ::GetSysColor(COLOR_WINDOWTEXT);
	m_crTextBackColor = ::GetSysColor(COLOR_WINDOW);
	m_crBackGroundColor = ::GetSysColor(COLOR_WINDOW);
}

CpListCtrlEx2& CpListCtrlEx2::operator=(CpListCtrlEx2& obj)
{
	return *this;
}

CpListCtrlEx2::~CpListCtrlEx2()
{
}


BEGIN_MESSAGE_MAP(CpListCtrlEx2, CListCtrl)
	//{{AFX_MSG_MAP(CpListCtrlEx2)
	ON_WM_SIZE()
	ON_WM_PAINT()
	ON_WM_SETFOCUS()
	ON_WM_KILLFOCUS()
	ON_WM_HSCROLL()
	ON_WM_VSCROLL()
	ON_WM_DRAWITEM()
	ON_NOTIFY_REFLECT(LVN_COLUMNCLICK, OnColumnclick)
	//}}AFX_MSG_MAP
	ON_MESSAGE(LVM_SETTEXTCOLOR, OnSetTextColor)
	ON_MESSAGE(LVM_SETTEXTBKCOLOR, OnSetTextBkColor)
	ON_MESSAGE(LVM_SETBKCOLOR, OnSetBkColor)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpListCtrlEx2 message handlers

#define OFFSET_FIRST		2
#define OFFSET_OTHER		6

BOOL CpListCtrlEx2::PreCreateWindow(CREATESTRUCT& cs) 
{
	// TODO: Add your specialized code here and/or call the base class
	cs.style &= ~LVS_TYPEMASK;
	cs.style &= ~LVS_SHOWSELALWAYS;
	cs.style |= LVS_REPORT | LVS_OWNERDRAWFIXED;
	
	return CListCtrl::PreCreateWindow(cs);
}

BOOL CpListCtrlEx2::SetFullRowSel(BOOL bFullRowSel) 
{
	LockWindowUpdate();

	m_bFullRowSel = bFullRowSel;

	BOOL bRet;

	if (m_bFullRowSel)
		bRet = ModifyStyle(0L, LVS_OWNERDRAWFIXED);
	else
		bRet = ModifyStyle(LVS_OWNERDRAWFIXED, 0L);

	// Repaint window if we are not changing view type
	if (bRet && (GetStyle() & LVS_TYPEMASK) == LVS_REPORT)
		Invalidate();

	// Repaint changes
	UnlockWindowUpdate();

	return (bRet);
}

BOOL CpListCtrlEx2::GetFullRowSel() const
{
	return (m_bFullRowSel);
}

void CpListCtrlEx2::SetIsNumeric(BOOL bIsNumeric)
{
	m_bIsNumeric = bIsNumeric;
}

int CpListCtrlEx2::HitTestEx(CPoint& point, int* nCol)
{
	int column = 0;
	int row = HitTest(point, NULL);

	if (nCol)
		*nCol = 0;

	if ((GetWindowLongPtr(m_hWnd, GWL_STYLE) & LVS_TYPEMASK) != LVS_REPORT) {	//-- by iknow... 2007.5.2 --// x64 Migration
		m_nItem = row;

		return row;
	}

	row = GetTopIndex();
	int bottom = row + GetCountPerPage();
	if (bottom > GetItemCount())
		bottom = GetItemCount();

	CHeaderCtrl* pHeader = (CHeaderCtrl*)GetDlgItem(0);
	int nColumnCount = pHeader->GetItemCount();

	for( ;row <= bottom;row++) {
		CRect rect;
		GetItemRect(row, &rect, LVIR_BOUNDS);
		if (rect.PtInRect(point)) {
			for(column = 0;column < nColumnCount;column++) {
				int colwidth = GetColumnWidth(column);
				if (point.x >= rect.left && point.x <= (rect.left + colwidth)) {
					if (nCol) {
						*nCol = column;
					}

					m_nItem = row;

					return row;					
				}
				rect.left += colwidth;
			}			
		}
	}

	return -1;
}

int CpListCtrlEx2::GetCurSel() const
{
	return (m_nItem);
}

void CpListCtrlEx2::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	// TODO: Add your message handler code here and/or call default
	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	CRect rcItem(lpDrawItemStruct->rcItem);
	UINT uiFlags = ILD_TRANSPARENT;
	CImageList* pImageList;
	int nItem = lpDrawItemStruct->itemID;
	BOOL bFocus = (GetFocus() == this);
	COLORREF crTextSave, crBkSave;
	COLORREF crImage = m_crBackGroundColor;
	static _TCHAR szBuff[MAX_PATH];
	LPCTSTR pszText;

	// Get image data
	LV_ITEM lvi;
	lvi.mask = LVIF_TEXT | LVIF_IMAGE | LVIF_STATE;
	lvi.iItem = nItem;
	lvi.iSubItem = 0;
	lvi.pszText = szBuff;
	lvi.cchTextMax = sizeof(szBuff);
	lvi.stateMask = 0xFFFF;
	GetItem(&lvi);

	BOOL bSelected = (bFocus || (GetStyle() & LVS_SHOWSELALWAYS)) && lvi.state & LVIS_SELECTED;
	bSelected = bSelected || (lvi.state & LVIS_DROPHILITED);

	// Set colors if item is selected
	CRect rcAllLabels;
	GetItemRect(nItem, rcAllLabels, LVIR_BOUNDS);
	CRect rcLabel;
	GetItemRect(nItem, rcLabel, LVIR_LABEL);
	//rcAllLabels.left = rcLabel.left;
	if (m_bClientWidthSel && rcAllLabels.right < m_cxClient)
		rcAllLabels.right = m_cxClient;

	if (bSelected) {
		crTextSave = pDC->SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));
		crBkSave = pDC->SetBkColor(::GetSysColor(COLOR_HIGHLIGHT));

		pDC->FillRect(rcAllLabels, &CBrush(::GetSysColor(COLOR_HIGHLIGHT)));
	}
	else
		pDC->FillRect(rcAllLabels, &CBrush(m_crTextBackColor));

	// Set color and mask for the icon
	if (lvi.state & LVIS_CUT) {
		crImage = m_crBackGroundColor;
		uiFlags |= ILD_BLEND50;
	}
	else if (bSelected) {
		crImage = ::GetSysColor(COLOR_HIGHLIGHT);
		uiFlags |= ILD_BLEND50;
	}

	// Draw state icon
	UINT nStateImageMask = lvi.state & LVIS_STATEIMAGEMASK;
	if (nStateImageMask) {
		int nImage = (nStateImageMask >> 12) - 1;
		pImageList = GetImageList(LVSIL_STATE);
		if (pImageList)
			pImageList->Draw(pDC, nImage, CPoint(rcItem.left, rcItem.top), ILD_TRANSPARENT);
	}

	// Draw normal and overlay icon
	CRect rcIcon;
	GetItemRect(nItem, rcIcon, LVIR_ICON);

	pImageList = GetImageList(LVSIL_SMALL);
	if (pImageList) {
		UINT nOvlImageMask = lvi.state & LVIS_OVERLAYMASK;
		if (rcItem.left < rcItem.right - 1) {
			ImageList_DrawEx(pImageList->m_hImageList, lvi.iImage, pDC->m_hDC,
				rcIcon.left, rcIcon.top, 16, 16, m_crBackGroundColor, crImage, 
				uiFlags | nOvlImageMask);
		}		
	}

	// Draw item label
	GetItemRect(nItem, rcItem, LVIR_LABEL);
	rcItem.right -= m_cxStateImageOffset;

	pszText = MakeShortString(pDC, szBuff, rcItem.right - rcItem.left, 2 * OFFSET_FIRST);

	rcLabel = rcItem;
	rcLabel.left += OFFSET_FIRST;
	rcLabel.right -= OFFSET_FIRST;

	pDC->DrawText(pszText, -1, rcLabel, DT_LEFT | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP);

	// Draw labels for extra columns
	LV_COLUMN lvc;
	lvc.mask = LVCF_FMT | LVCF_WIDTH;

	for(int nColumn = 1;GetColumn(nColumn, &lvc);nColumn++) {
		rcItem.left = rcItem.right;
		rcItem.right += lvc.cx;

		int nRetLen = GetItemText(nItem, nColumn, szBuff, sizeof(szBuff));
		if (nRetLen == 0) continue;

		pszText = MakeShortString(pDC, szBuff, rcItem.right - rcItem.left, 2 * OFFSET_OTHER);

		UINT nJustify = DT_LEFT;

		if (pszText == szBuff) {
			switch(lvc.fmt & LVCFMT_JUSTIFYMASK) {
			case LVCFMT_RIGHT:
				nJustify = DT_RIGHT;
				break;
			case LVCFMT_CENTER:
				nJustify = DT_CENTER;
				break;
			default:
				break;
			}
		}

		rcLabel = rcItem;
		rcLabel.left += OFFSET_OTHER;
		rcLabel.right -= OFFSET_OTHER;

		pDC->DrawText(pszText, -1, rcLabel, nJustify | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP | DT_VCENTER);
	}

	// Draw focus rectangle if item has focus
	if (lvi.state & LVIS_FOCUSED && bFocus)
		pDC->DrawFocusRect(rcAllLabels);

	// Set original colors if item was selected
	if (bSelected) {
		pDC->SetTextColor(crTextSave);
		pDC->SetBkColor(crBkSave);
	}
}

LPCTSTR CpListCtrlEx2::MakeShortString(CDC* pDC, LPCTSTR lpszLong, int nColumnLen, int nOffset)
{
	static const _TCHAR szThreeDots[] = _T("...");

	int nStringLen = lstrlen(lpszLong);

	if (nStringLen == 0 || pDC->GetTextExtent(lpszLong, nStringLen).cx + nOffset <= nColumnLen)
		return (lpszLong);

	static _TCHAR szShort[MAX_PATH];

	lstrcpy(szShort, lpszLong);
	int nAddLen = pDC->GetTextExtent(szThreeDots, sizeof(szThreeDots)).cx;

	for(int i = nStringLen - 1;i > 0;i--) {
		szShort[i] = 0;
		if (pDC->GetTextExtent(szShort, i).cx + nOffset + nAddLen <= nColumnLen)
			break;
	}

	lstrcat(szShort, szThreeDots);

	return (szShort);
}

void CpListCtrlEx2::RepaintSelectedItems()
{
	CRect rcItem, rcLabel;

	// Invalidate focused item so it can repaint properly
	int nItem = GetNextItem(01, LVNI_FOCUSED);
	if (nItem != -1) {
		GetItemRect(nItem, rcItem, LVIR_BOUNDS);
		GetItemRect(nItem, rcLabel, LVIR_LABEL);
		rcItem.left = rcLabel.left;

		InvalidateRect(rcItem, FALSE);
	}

	// If selected items should not be preserved, invalidate them
	if (!(GetStyle() & LVS_SHOWSELALWAYS)) {
		for(nItem = GetNextItem(-1, LVNI_SELECTED);nItem != -1;nItem = GetNextItem(nItem, LVNI_SELECTED)) {
			GetItemRect(nItem, rcItem, LVIR_BOUNDS);
			GetItemRect(nItem, rcLabel, LVIR_LABEL);
			rcItem.left = rcLabel.left;

			InvalidateRect(rcItem, FALSE);
		}
	}

	// Update changes
	UpdateWindow();
}

LRESULT CpListCtrlEx2::OnSetImageList(WPARAM wParam, LPARAM lParam)
{
	if ((int)wParam == LVSIL_STATE) {
		int cx, cy;

		if (::ImageList_GetIconSize((HIMAGELIST)lParam, &cx, &cy))
			m_cxStateImageOffset = cx;
		else
			m_cxStateImageOffset = 0;
	}

	return (Default());
}

LRESULT CpListCtrlEx2::OnSetTextColor(WPARAM wParam, LPARAM lParam)
{
	m_crTextColor = (COLORREF)lParam;
	return (Default());
}

LRESULT CpListCtrlEx2::OnSetTextBkColor(WPARAM wParam, LPARAM lParam)
{
	m_crTextBackColor = (COLORREF)lParam;
	return (Default());
}

LRESULT CpListCtrlEx2::OnSetBkColor(WPARAM wParam, LPARAM lParam)
{
	m_crBackGroundColor = (COLORREF)lParam;
	return (Default());
}

void CpListCtrlEx2::OnSize(UINT nType, int cx, int cy) 
{
	m_cxClient = cx;

	CListCtrl::OnSize(nType, cx, cy);
}


void CpListCtrlEx2::OnPaint() 
{
	// TODO: Add your message handler code here
/*
	if (m_bClientWidthSel && (GetStyle() & LVS_TYPEMASK) == LVS_REPORT && GetFullRowSel()) {
		CRect rcAllLabels;
		GetItemRect(0, rcAllLabels, LVIR_BOUNDS);

		if (rcAllLabels.right < m_cxClient) {
			CPaintDC dc(this);

			CRect rcClip;
			dc.GetClipBox(rcClip);

			rcClip.left = min(rcAllLabels.right - 1, rcClip.left);
			rcClip.right = m_cxClient;

			InvalidateRect(rcClip, FALSE);
		}
	}
	
	CListCtrl::OnPaint();
*/
	const MSG *msg = GetCurrentMessage();
	DefWindowProc( msg->message, msg->wParam, msg->lParam );
	
	// Draw the lines only for LVS_REPORT mode
	if( (GetStyle() & LVS_TYPEMASK) == LVS_REPORT )	{		// Get the number of columns
		CClientDC dc(this );		
		CHeaderCtrl* pHeader = (CHeaderCtrl*)GetDlgItem(0);
		
		int nColumnCount = pHeader->GetItemCount();
		
		// The bottom of the header corresponds to the top of the line 		
		RECT rect;
		pHeader->GetClientRect( &rect );		
		int top = rect.bottom;
		
		// Now get the client rect so we know the line length and		
		// when to stop
		
		GetClientRect( &rect );
		
		// The border of the column is offset by the horz scroll
		int borderx = 0 - GetScrollPos( SB_HORZ );

		CPen newPen(PS_SOLID,1,RGB(190,190,190));
		CPen* pOldPen=dc.SelectObject(&newPen);

		int i;	//-- by iknow... 2006.5.22 --// vc8 for scope º¯°æ...
		for( i = 0; i < nColumnCount; i++ ){			// Get the next border
			borderx += GetColumnWidth( i );
			
			// if next border is outside client area, break out
			if( borderx >= rect.right ) break;			// Draw the line.
			dc.MoveTo( borderx-1, top);			
			dc.LineTo( borderx-1, rect.bottom );		
		}
		// Draw the horizontal grid lines		
		// First get the height
		if( !GetItemRect( 0, &rect, LVIR_BOUNDS )){
			dc.SelectObject(pOldPen);
			return;
		}
		int height = rect.bottom - rect.top;		
		GetClientRect( &rect );
		int width = rect.right;		
		for( i = 1; i <= GetCountPerPage(); i++ ){
			dc.MoveTo( 0, top + height*i-2);			
			dc.LineTo( width, top + height*i-2 );		
		}	
		dc.SelectObject(pOldPen);
	}
}

void CpListCtrlEx2::OnSetFocus(CWnd* pOldWnd) 
{
	CListCtrl::OnSetFocus(pOldWnd);
	
	// Check if we are getting focus from label edit box
	if (pOldWnd != NULL && pOldWnd->GetParent() == this)
		return;
	
	// Repaint items that should change appearance
	if (m_bFullRowSel && (GetStyle() & LVS_TYPEMASK) == LVS_REPORT)
		RepaintSelectedItems();
}

void CpListCtrlEx2::OnKillFocus(CWnd* pNewWnd) 
{
	CListCtrl::OnKillFocus(pNewWnd);
	
	// Check if we are losing focus to label edit box
	if (pNewWnd != NULL && pNewWnd->GetParent() == this)
		return;

	// Repaint items that should change appearance
	if (m_bFullRowSel && (GetStyle() & LVS_TYPEMASK) == LVS_REPORT)
		RepaintSelectedItems();
	
}

void CpListCtrlEx2::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	if (GetFocus() != this)
		SetFocus();
	
	CListCtrl::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CpListCtrlEx2::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	if (GetFocus() != this)
		SetFocus();
	
	CListCtrl::OnVScroll(nSBCode, nPos, pScrollBar);
}

BOOL CpListCtrlEx2::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult) 
{
	HD_NOTIFY *pHD = (HD_NOTIFY*)lParam;

  if ((pHD->hdr.code == HDN_ITEMCHANGINGA || pHD->hdr.code == HDN_ITEMCHANGINGW) && (GetStyle() & LVS_TYPEMASK) == LVS_REPORT)
  { // Invalidate empty bottom part of control to force erase the previous position of column
    int nBottom,nLastItem=GetItemCount()-1;
    if (nLastItem<0)
      nBottom=0; // List is empty : invalidate whole client rect
    else
    { // Get Y position of bottom of list (last item)
      RECT ItemRect;
      GetItemRect(nLastItem,&ItemRect,LVIR_BOUNDS);
      nBottom=ItemRect.bottom;
    }
    
    RECT rect;
    GetClientRect(&rect);
    if (nBottom<rect.bottom)
    { // Set top of rect as bottom of list (last item) : rect = empty part of list
      rect.top=nBottom;
      InvalidateRect(&rect);
    }

    // NB: We must to on with default processing.
  }

  *pResult = 0;
  return CListCtrl::OnNotify(wParam, lParam, pResult);
}


void CpListCtrlEx2::OnColumnclick(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;

	// TODO: Add your control notification handler code here
	BOOL bAscending = TRUE;

	//;KcSortClass csc(this, pNMListView->iSubItem, m_bIsNumeric);
	//csc.Sort(bAscending);
	
	*pResult = 0;
}
