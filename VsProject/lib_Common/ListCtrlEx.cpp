// ListCtrlEx.cpp : implementation file
// m_cxClient 막음 ==> 스크롤바 생긴후 이값이 초기화 되고...
//                     스크롤이 발생시 선택된 개체가 숨겨졌다가 다시 생길때..
//					   리스크 영역의 길이만큼 막대가 생기게 되는데....
//                     다른 아이템을 찍으면 선택바가 잘 지워지지 않음(끝부분)..
//

#include "stdafx.h"
#include "ListCtrlEx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CListCtrlEx

CListCtrlEx::CListCtrlEx()
{
//	m_bFullRowSel = FALSE; // blocked by lado
	m_bClientWidthSel = TRUE;
	m_bStateIcons = FALSE;

	m_cxClient = 0;
	m_cxStateImageOffset = 0;

	m_clrText = ::GetSysColor(COLOR_WINDOWTEXT);
	m_clrTextBk = ::GetSysColor(COLOR_WINDOW);
	m_clrBkgnd = ::GetSysColor(COLOR_WINDOW);

	m_nItem = -1; //셀 초기화
	m_nCol = -1;
}

CListCtrlEx::~CListCtrlEx()
{
//	if (wndToolTip.GetSafeHwnd()) wndToolTip.DestroyWindow(); // blocked by lado
}


BEGIN_MESSAGE_MAP(CListCtrlEx, CListCtrl)
	//{{AFX_MSG_MAP(CListCtrlEx)
	ON_WM_VSCROLL()
	ON_WM_HSCROLL()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_SIZE()
//	ON_WM_PAINT() // blocked by lado
	ON_WM_MOUSEMOVE()
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
//	ON_NOTIFY_REFLECT(LVN_ENDLABELEDIT, OnEndlabeledit) // blocked by lado
	ON_MESSAGE(LVM_SETIMAGELIST, OnSetImageList)
	ON_MESSAGE(LVM_SETTEXTCOLOR, OnSetTextColor)
	ON_MESSAGE(LVM_SETTEXTBKCOLOR, OnSetTextBkColor)
	ON_MESSAGE(LVM_SETBKCOLOR, OnSetBkColor)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CListCtrlEx message handlers

void CListCtrlEx::OnSize(UINT nType, int cx, int cy) 
{
	m_cxClient = cx;

//	if (wndToolTip.GetSafeHwnd() && wndToolTip.IsWindowVisible()) 
//		wndToolTip.ShowWindow(SW_HIDE); // blocked by lado

	CListCtrl::OnSize(nType, cx, cy);
}
/*
void CListCtrlEx::OnPaint() 
{
//	CPaintDC dc(this); // device context for painting
	CListCtrl::OnPaint();	
	// TODO: Add your message handler code here
	// in full row select mode, we need to extend the clipping region
	// so we can paint a selection all the way to the right
	if (m_bClientWidthSel &&
		(GetStyle() & LVS_TYPEMASK) == LVS_REPORT &&
		GetFullRowSel())
	{
		CRect rcAllLabels;
		GetItemRect(0, rcAllLabels, LVIR_BOUNDS); // GetListCtrl() removed

		if(rcAllLabels.right < m_cxClient)
		{
			// need to call BeginPaint (in CPaintDC c-tor)
			// to get correct clipping rect
			CPaintDC dc(this);

			CRect rcClip;
			dc.GetClipBox(rcClip);

			rcClip.left = min(rcAllLabels.right-1, rcClip.left);
			rcClip.right = m_cxClient;

			InvalidateRect(rcClip, FALSE);
			// EndPaint will be called in CPaintDC d-tor
		}
	}

//	CListCtrl::OnPaint();
//	CView::OnPaint();
	
	// Do not call CListCtrl::OnPaint() for painting messages
}
*/
/*void CListCtrlEx::OnSetFocus(CWnd* pOldWnd) 
{
	CListCtrl::OnSetFocus(pOldWnd);
	
	// TODO: Add your message handler code here
	// check if we are getting focus from label edit box
	if(pOldWnd!=NULL && pOldWnd->GetParent()==this)
		return;

	// repaint items that should change appearance
	if(m_bFullRowSel && (GetStyle() & LVS_TYPEMASK)==LVS_REPORT)
		RepaintSelectedItems();
	
}*/

/*void CListCtrlEx::OnKillFocus(CWnd* pNewWnd) 
{
	CListCtrl::OnKillFocus(pNewWnd);
	
	// TODO: Add your message handler code here
	// check if we are losing focus to label edit box
	if(pNewWnd != NULL && pNewWnd->GetParent() == this)
		return;

	// repaint items that should change appearance
	if(m_bFullRowSel && (GetStyle() & LVS_TYPEMASK) == LVS_REPORT)
		RepaintSelectedItems();
	
}*/

BOOL CListCtrlEx::PreCreateWindow(CREATESTRUCT& cs) 
{
	// TODO: Add your specialized code here and/or call the base class
	cs.style &= ~LVS_TYPEMASK;
	//cs.style |= LVS_REPORT | LVS_OWNERDRAWFIXED;
	cs.style |= LVS_REPORT; // modified by lado

//	m_bFullRowSel = TRUE; // blocked by lado
	
	return CListCtrl::PreCreateWindow(cs);
}

// offsets for first and other columns
#define OFFSET_FIRST	2
#define OFFSET_OTHER	6
/*
void CListCtrlEx::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	// TODO: Add your message handler code here and/or call default
//	CListCtrl& ListCtrl=GetListCtrl();

	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	CRect rcItem(lpDrawItemStruct->rcItem);
	UINT uiFlags = ILD_TRANSPARENT;
	CImageList* pImageList;
	int nItem = lpDrawItemStruct->itemID;
	BOOL bFocus = (GetFocus() == this);
	COLORREF clrTextSave, clrBkSave;
	COLORREF clrImage = m_clrBkgnd;
	static _TCHAR szBuff[MAX_PATH];
	LPCTSTR pszText;

// get item data

	LV_ITEM lvi;
	lvi.mask = LVIF_TEXT | LVIF_IMAGE | LVIF_STATE;
	lvi.iItem = nItem;
	lvi.iSubItem = 0;
	lvi.pszText = szBuff;
	lvi.cchTextMax = sizeof(szBuff);
	lvi.stateMask = 0xFFFF;		// get all state flags
	//ListCtrl.
	GetItem(&lvi);

	BOOL bSelected = (bFocus || (GetStyle() & LVS_SHOWSELALWAYS)) && lvi.state & LVIS_SELECTED;
	bSelected = bSelected || (lvi.state & LVIS_DROPHILITED);

// set colors if item is selected

	CRect rcAllLabels;
	//ListCtrl.
	GetItemRect(nItem, rcAllLabels, LVIR_BOUNDS);

	CRect rcLabel;
	//ListCtrl.
	GetItemRect(nItem, rcLabel, LVIR_LABEL);

	rcAllLabels.left = rcLabel.left;
	if (m_bClientWidthSel && rcAllLabels.right<m_cxClient)
		rcAllLabels.right = m_cxClient;

	if (bSelected)
	{
		clrTextSave = pDC->SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));
		clrBkSave = pDC->SetBkColor(::GetSysColor(COLOR_HIGHLIGHT));

		pDC->FillRect(rcAllLabels, &CBrush(::GetSysColor(COLOR_HIGHLIGHT)));
	}
	else {
		pDC->FillRect(rcAllLabels, &CBrush(m_clrTextBk));
	}

// set color and mask for the icon

	if (lvi.state & LVIS_CUT)
	{
		clrImage = m_clrBkgnd;
		uiFlags |= ILD_BLEND50;
	}
	else if (bSelected)
	{
		clrImage = ::GetSysColor(COLOR_HIGHLIGHT);
		uiFlags |= ILD_BLEND50;
	}

// draw state icon

	UINT nStateImageMask = lvi.state & LVIS_STATEIMAGEMASK;
	if (nStateImageMask)
	{
		int nImage = (nStateImageMask>>12) - 1;
		//pImageList = ListCtrl.GetImageList(LVSIL_STATE);
		pImageList = GetImageList(LVSIL_STATE);
		if (pImageList)
		{
			pImageList->Draw(pDC, nImage,
				CPoint(rcItem.left, rcItem.top), ILD_TRANSPARENT);
		}
	}

// draw normal and overlay icon

	CRect rcIcon;
	//ListCtrl.
	GetItemRect(nItem, rcIcon, LVIR_ICON);

	//pImageList = ListCtrl.GetImageList(LVSIL_SMALL);
	pImageList = GetImageList(LVSIL_SMALL);
	if (pImageList)
	{
		UINT nOvlImageMask=lvi.state & LVIS_OVERLAYMASK;
		if (rcItem.left<rcItem.right-1)
		{
			ImageList_DrawEx(pImageList->m_hImageList, lvi.iImage,
					pDC->m_hDC,rcIcon.left,rcIcon.top, 16, 16,
					m_clrBkgnd, clrImage, uiFlags | nOvlImageMask);
		}
	}

// draw item label

	//ListCtrl.
	GetItemRect(nItem, rcItem, LVIR_LABEL);
	rcItem.right -= m_cxStateImageOffset;

	pszText = MakeShortString(pDC, szBuff,
				rcItem.right-rcItem.left, 2*OFFSET_FIRST);

	rcLabel = rcItem;
	rcLabel.left += OFFSET_FIRST;
	rcLabel.right -= OFFSET_FIRST;

	pDC->DrawText(pszText,-1,rcLabel,DT_LEFT | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP | DT_VCENTER);

// draw labels for extra columns

	LV_COLUMN lvc;
	lvc.mask = LVCF_FMT | LVCF_WIDTH;
				   
//	for(int nColumn = 1; ListCtrl.GetColumn(nColumn, &lvc); nColumn++)
	for(int nColumn = 1; GetColumn(nColumn, &lvc); nColumn++)
	{
		rcItem.left = rcItem.right;
		rcItem.right += lvc.cx;

//		int nRetLen = ListCtrl.GetItemText(nItem, nColumn,
//						szBuff, sizeof(szBuff));
		int nRetLen = GetItemText(nItem, nColumn, szBuff, sizeof(szBuff));
		if (nRetLen == 0)
			continue;

		pszText = MakeShortString(pDC, szBuff,
			rcItem.right - rcItem.left, 2*OFFSET_OTHER);

		UINT nJustify = DT_LEFT;

		if(pszText == szBuff)
		{
			switch(lvc.fmt & LVCFMT_JUSTIFYMASK)
			{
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

		pDC->DrawText(pszText, -1, rcLabel,
			nJustify | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP | DT_VCENTER);
	}

// draw focus rectangle if item has focus

	if (lvi.state & LVIS_FOCUSED && bFocus) {
		
		pDC->DrawFocusRect(rcAllLabels);
	}

// set original colors if item was selected

	if (bSelected)
	{
        pDC->SetTextColor(clrTextSave);
		pDC->SetBkColor(clrBkSave);
	}
	
//	CListCtrl::OnDrawItem(nIDCtl, lpDrawItemStruct);
}
*/ // blocked by lado
LRESULT CListCtrlEx::OnSetImageList(WPARAM wParam, LPARAM lParam)
{
	if( (int) wParam == LVSIL_STATE)
	{
		int cx, cy;

		if(::ImageList_GetIconSize((HIMAGELIST)lParam, &cx, &cy))
			m_cxStateImageOffset = cx;
		else
			m_cxStateImageOffset = 0;
	}

	return(Default());
}

LRESULT CListCtrlEx::OnSetTextColor(WPARAM wParam, LPARAM lParam)
{
	m_clrText = (COLORREF)lParam;
	return(Default());
}

LRESULT CListCtrlEx::OnSetTextBkColor(WPARAM wParam, LPARAM lParam)
{
	m_clrTextBk = (COLORREF)lParam;
	return(Default());
}

LRESULT CListCtrlEx::OnSetBkColor(WPARAM wParam, LPARAM lParam)
{
	m_clrBkgnd = (COLORREF)lParam;
	return(Default());
}

LPCTSTR CListCtrlEx::MakeShortString(CDC* pDC, LPCTSTR lpszLong, int nColumnLen, int nOffset)
{
	static const _TCHAR szThreeDots[] = _T("...");

	int nStringLen = lstrlen(lpszLong);

	if(nStringLen == 0 ||
		(pDC->GetTextExtent(lpszLong, nStringLen).cx + nOffset) <= nColumnLen)
	{
		return(lpszLong);
	}

	static _TCHAR szShort[MAX_PATH];

	lstrcpy(szShort,lpszLong);
	int nAddLen = pDC->GetTextExtent(szThreeDots,sizeof(szThreeDots)).cx;

	for(int i = nStringLen-1; i > 0; i--)
	{
		szShort[i] = 0;
		if((pDC->GetTextExtent(szShort, i).cx + nOffset + nAddLen)
			<= nColumnLen)
		{
			break;
		}
	}

	lstrcat(szShort, szThreeDots);
	return(szShort);
}

void CListCtrlEx::RepaintSelectedItems()
{
//	CListCtrl& ListCtrl = GetListCtrl();
	CRect rcItem, rcLabel;

// invalidate focused item so it can repaint properly

//	int nItem = ListCtrl.GetNextItem(-1, LVNI_FOCUSED);
	int nItem = GetNextItem(-1, LVNI_FOCUSED);

	if(nItem != -1)
	{
		//ListCtrl.
		GetItemRect(nItem, rcItem, LVIR_BOUNDS);
		//ListCtrl.
		GetItemRect(nItem, rcLabel, LVIR_LABEL);
		rcItem.left = rcLabel.left;

		InvalidateRect(rcItem, FALSE);
	}

// if selected items should not be preserved, invalidate them

	if(!(GetStyle() & LVS_SHOWSELALWAYS))
	{
//		for(nItem = ListCtrl.GetNextItem(-1, LVNI_SELECTED);
//			nItem != -1; nItem = ListCtrl.GetNextItem(nItem, LVNI_SELECTED))
		for(nItem = GetNextItem(-1, LVNI_SELECTED);
			nItem != -1; nItem = GetNextItem(nItem, LVNI_SELECTED))
		{
			//ListCtrl.
			GetItemRect(nItem, rcItem, LVIR_BOUNDS);
			//ListCtrl.
			GetItemRect(nItem, rcLabel, LVIR_LABEL);
			rcItem.left = rcLabel.left;

			InvalidateRect(rcItem, FALSE);
		}
	}

// update changes 

	UpdateWindow();
}
/*
BOOL CListCtrlEx::SetFullRowSel(BOOL bFullRowSel)
{
	// no painting during change
	LockWindowUpdate();

	m_bFullRowSel = bFullRowSel;

	BOOL bRet;

	if (m_bFullRowSel)
		bRet = ModifyStyle(0L, LVS_OWNERDRAWFIXED);
	else
		bRet = ModifyStyle(LVS_OWNERDRAWFIXED, 0L);

	// repaint window if we are not changing view type
	if (bRet && (GetStyle() & LVS_TYPEMASK) == LVS_REPORT)
		Invalidate();

	// repaint changes
	UnlockWindowUpdate();

	return(bRet);
}

BOOL CListCtrlEx::GetFullRowSel()
{
	return(m_bFullRowSel);
}
*/
BOOL CListCtrlEx::SetViewType(DWORD dwViewType)
{
	return(ModifyStyle(LVS_TYPEMASK,dwViewType & LVS_TYPEMASK));
}

DWORD CListCtrlEx::GetViewType()
{
	return(GetStyle() & LVS_TYPEMASK);
}

int CListCtrlEx::HitTestEx(CPoint &point, int *col) const
{
	int colnum = 0;
	int row = HitTest(point, NULL);

	if(col)		*col = 0;

	if((GetWindowLongPtr(m_hWnd, GWL_STYLE) & LVS_TYPEMASK) != LVS_REPORT)	//-- by iknow... 2007.5.2 --// x64 Migration
		return row;

	row = GetTopIndex();
	int bottom = row + GetCountPerPage();
	if(bottom > GetItemCount())
		bottom = GetItemCount();

	CHeaderCtrl *pHeader = (CHeaderCtrl *)GetDlgItem(0);
	int nColumnCount = pHeader->GetItemCount();

	for(;row <= bottom; row++)   {
		CRect rect;
		GetItemRect(row, &rect, LVIR_BOUNDS);
		if(rect.PtInRect(point))   {
			for(colnum = 0; colnum < nColumnCount; colnum++)   {
				int colwidth = GetColumnWidth(colnum);
				if(point.x >= rect.left && point.x <= (rect.left + colwidth))   {
					if(col) *col = colnum;
					return row;
				}
				rect.left += colwidth;
			}
		}
	}
	return -1;
}

CEdit *CListCtrlEx::ShowInPlaceEdit(int nItem, int nCol)
{
	if(!EnsureVisible(nItem, true))return NULL;

	CHeaderCtrl *pHeader = (CHeaderCtrl *)GetDlgItem(0);
	int nColumnCount = pHeader->GetItemCount();
	if(nCol >= nColumnCount || GetColumnWidth(nCol) < 5)
		return NULL;

	int offset = 0;
	for(int i = 0; i < nCol; i++)
		offset += GetColumnWidth(i);

	CRect rect;
	GetItemRect(nItem, &rect, LVIR_BOUNDS);

	CRect rcClient;
	GetClientRect(&rcClient);
	if(offset + rect.left < 0 || offset + rect.left > rcClient.right)   {
		CSize size;
		size.cx = offset + rect.left;
		size.cy = 0;
		Scroll(size);
		rect.left -= size.cx;
	}

	LV_COLUMN lvcol;
	lvcol.mask = LVCF_FMT;
	GetColumn(nCol, &lvcol);

	DWORD dwStyle;
	if((lvcol.fmt&LVCFMT_JUSTIFYMASK) == LVCFMT_LEFT)
		dwStyle = ES_LEFT;
	else if((lvcol.fmt&LVCFMT_JUSTIFYMASK) == LVCFMT_RIGHT)
		dwStyle = ES_RIGHT;
	else dwStyle = ES_CENTER;

	rect.left += offset+4;
	rect.right = rect.left + GetColumnWidth(nCol) - 3;
	if(rect.right > rcClient.right) rect.right = rcClient.right;

	dwStyle |= WS_BORDER | WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL;
	CEdit *pEdit = new CInPlaceEdit(nItem, nCol, GetItemText(nItem, nCol));
	pEdit->Create(dwStyle, rect, this, 701);

	return pEdit;
}

CComboBox *CListCtrlEx::ShowInPlaceCombo(int nItem, int nCol,
										CStringList &lstItems, int nSel)
{
	// The returned pointer should not be saved

	// Make sure that the item is visible
	if( !EnsureVisible( nItem, TRUE ) ) return NULL;

	// Make sure that nCol is valid 
	CHeaderCtrl* pHeader = (CHeaderCtrl*)GetDlgItem(0);
	int nColumnCount = pHeader->GetItemCount();
	if( nCol >= nColumnCount || GetColumnWidth(nCol) < 10 ) 
		return NULL;

	// Get the column offset
	int offset = 0;
	for( int i = 0; i < nCol; i++ )
		offset += GetColumnWidth( i );

	CRect rect;
	GetItemRect( nItem, &rect, LVIR_BOUNDS );

	// Now scroll if we need to expose the column
	CRect rcClient;
	GetClientRect( &rcClient );
	if( offset + rect.left < 0 || offset + rect.left > rcClient.right )
	{
		CSize size;
		size.cx = offset + rect.left;
		size.cy = 0;
		Scroll( size );
		rect.left -= size.cx;
	}

	//rect.left += offset+4;
	rect.left += offset+1;
	//rect.right = rect.left + GetColumnWidth( nCol ) - 3 ;
	rect.right = rect.left + GetColumnWidth( nCol );
	//int height = rect.bottom-rect.top;
	int height = rect.bottom-rect.top-1;
	rect.top -= 3;
	rect.bottom += 5*height;
	if( rect.right > rcClient.right) rect.right = rcClient.right;

	DWORD dwStyle = WS_CHILD|WS_VISIBLE//|WS_BORDER|WS_VSCROLL|WS_HSCROLL
					|CBS_DROPDOWNLIST|CBS_DISABLENOSCROLL;
	CComboBox *pCombo = new CInPlaceCombo(nItem, nCol, &lstItems, nSel);
	pCombo->Create( dwStyle, rect, this, 702 );
	pCombo->SetItemHeight( -1, height);
	pCombo->SetHorizontalExtent( GetColumnWidth( nCol ));

	return pCombo;
}

void CListCtrlEx::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar *pScrollBar)
{
	if(GetFocus() != this)	SetFocus();
//	if (wndToolTip.GetSafeHwnd() && wndToolTip.IsWindowVisible()) 
//		wndToolTip.ShowWindow(SW_HIDE); // blocked by lado
	CListCtrl::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CListCtrlEx::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar *pScrollBar)
{
	if(GetFocus() != this)	SetFocus();
//	if (wndToolTip.GetSafeHwnd() && wndToolTip.IsWindowVisible()) 
//		wndToolTip.ShowWindow(SW_HIDE); // blocked by lado
	CListCtrl::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CListCtrlEx::OnEndlabeledit(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO *plvDispInfo = (LV_DISPINFO *)pNMHDR;
	LV_ITEM *plvItem = &plvDispInfo->item;

	if(plvItem->pszText != NULL)
		SetItemText(plvItem->iItem, plvItem->iSubItem, plvItem->pszText);
	m_nItem = -1;
	m_nCol = -1;

	*pResult = false;
}

CImageList* CListCtrlEx::SetImageList(CImageList* pImageList, int nImageList)
{
	if (nImageList == LVSIL_STATE) m_bStateIcons = TRUE;
	return CListCtrl::SetImageList(pImageList, nImageList);
}

void CListCtrlEx::SelectItem(int index)
{
	if (index < 0) return;
	if (index+1 > GetItemCount()) return;
	SetItem(index, 0, LVIF_STATE, NULL, 0, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED, 0);
	EnsureVisible(index, FALSE);
}

void CListCtrlEx::OnLButtonDown(UINT nFlags, CPoint point)
{
	CListCtrl::OnLButtonDown(nFlags, point);
	/*// begin-lado
	static int nLastItem = -1;
	UINT uFlags = 0;
	int nHitItem = HitTest(point, &uFlags);
	if (nLastItem != nHitItem) {
		CListCtrl::OnLButtonDown(nFlags, point);
		nLastItem = nHitItem;
	}
	*/// end-lado - 첫번째 column에 Edit Control이 생기는 것을 막기 위함.

	if ((GetStyle() & LVS_TYPEMASK) == LVS_REPORT) {
		UINT uFlags = 0;
		int nHitItem = HitTest(point, &uFlags);
		if (uFlags == LVHT_ONITEM && m_bStateIcons) {
			CheckToggleItem(nHitItem);
		}
	}
//	int index;
//	int colnum;
//	if((index = HitTestEx(point, &colnum)) != -1)   {
//		UINT flag = LVIS_FOCUSED;
//		SetItemState(index, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
//		if((GetItemState(index, flag) & flag) == flag && colnum > 0)   {
//			if(GetWindowLongPtr(m_hWnd, GWL_STYLE) & LVS_EDITLABELS)	//-- by iknow... 2007.5.2 --// x64 Migration
//				ShowInPlaceEdit(index, colnum);
//		}
//		else   
//			SetItemState(index, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
//	}
}

void CListCtrlEx::CheckToggleItem(int iItem)
{
	if (!m_bStateIcons) return;
	UINT itemState = GetItemState(iItem, LVIS_STATEIMAGEMASK);
	UINT item1 = INDEXTOSTATEIMAGEMASK(1); 
	UINT item2 = INDEXTOSTATEIMAGEMASK(2); 
	if (itemState == item1) //UnChecked -> Check
		SetItemState(iItem, INDEXTOSTATEIMAGEMASK(2), LVIS_STATEIMAGEMASK);
	else if (itemState == item2) //Checked ->UnChecked
		SetItemState(iItem, INDEXTOSTATEIMAGEMASK(1), LVIS_STATEIMAGEMASK);
}

void CListCtrlEx::CheckItem(int iItem)
{
	SetItemState(iItem, INDEXTOSTATEIMAGEMASK(2), LVIS_STATEIMAGEMASK);
}

void CListCtrlEx::UnCheckItem(int iItem)
{
	SetItemState(iItem, INDEXTOSTATEIMAGEMASK(1), LVIS_STATEIMAGEMASK);
}

int CListCtrlEx::GetNextCheckedItem(int iItem)
{
	if (!m_bStateIcons) return -1;
	int count = GetItemCount();
	if (!count) return -1;
	if (iItem == -1) iItem = 0;
	else iItem++;
	UINT itemState; 
	UINT checked = INDEXTOSTATEIMAGEMASK(2); 
	for (int i=iItem; i<count; i++) {
		itemState = GetItemState(i, LVIS_STATEIMAGEMASK);
		if (itemState == checked) {
			return i;
		}
	}
	return -1;
}

void CListCtrlEx::CheckAll()
{
	int count = GetItemCount();
	if (!count) return;
	if (!m_bStateIcons) return;
	for (int i=0; i<count; i++)
		SetItemState(i, INDEXTOSTATEIMAGEMASK(2), LVIS_STATEIMAGEMASK);
}

void CListCtrlEx::UnCheckAll()
{
	int count = GetItemCount();
	if (!count) return;
	if (!m_bStateIcons) return;
	for (int i=0; i<count; i++)
		SetItemState(i, INDEXTOSTATEIMAGEMASK(1), LVIS_STATEIMAGEMASK);
}

void CListCtrlEx::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	int index;
		CListCtrl::OnLButtonDblClk(nFlags, point);

	int colnum;
	if((index = HitTestEx(point, &colnum)) != -1)   {
		UINT flag = LVIS_FOCUSED;
		if((GetItemState(index, flag) & flag) == flag && colnum != 1)   {
			if(GetWindowLongPtr(m_hWnd, GWL_STYLE) & LVS_EDITLABELS) {	//-- by iknow... 2007.5.2 --// x64 Migration
				if (GetItemText(index, 1) == _T("On/Off")) { // added by lado
					int nSel = (GetItemText(index, colnum) == _T("On")) ? 0 : 1;
					CStringList lstTemp;
					lstTemp.AddTail(_T("On"));
					lstTemp.AddTail(_T("Off"));

					ShowInPlaceCombo(index, colnum, lstTemp, nSel);
				}
				else ShowInPlaceEdit(index, colnum);
			}
		}
//		else   
//			SetItemState(index, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
	}
}

void CListCtrlEx::OnMouseMove(UINT nFlags, CPoint point) 
{
	CListCtrl::OnMouseMove(nFlags, point);
	int nItem, nCol;
//	if (wndToolTip.GetSafeHwnd() == NULL) InitToolTip(); // blocked by lado
//	if (!wndToolTip.GetSafeHwnd()) return; // blocked by lado
	if ((nItem = HitTestEx(point, &nCol)) != -1) {
		if (m_nItem == nItem && m_nCol == nCol) return;
	//	if(!EnsureVisible(nItem, true)) return; // blocked by lado - true를 false로 해도 똑같다.
		
		CHeaderCtrl *pHeader = (CHeaderCtrl *)GetDlgItem(0);
		int nColumnCount = pHeader->GetItemCount();
		if(nCol >= nColumnCount || GetColumnWidth(nCol) < 5) return;
			int offset = 0;
		for(int i = 0; i < nCol; i++)
			offset += GetColumnWidth(i);

		CRect rect;
		GetItemRect(nItem, &rect, LVIR_BOUNDS);

		CRect rcClient;
		GetClientRect(&rcClient);
		if(offset + rect.left < 0 || offset + rect.left > rcClient.right)   {
			CSize size;
			size.cx = offset + rect.left;
			size.cy = 0;
			Scroll(size);
			rect.left -= size.cx;
		}

		LV_COLUMN lvcol;
		lvcol.mask = LVCF_FMT;
		GetColumn(nCol, &lvcol);

		DWORD dwStyle;
		if((lvcol.fmt&LVCFMT_JUSTIFYMASK) == LVCFMT_LEFT)
			dwStyle = ES_LEFT;
		else if((lvcol.fmt&LVCFMT_JUSTIFYMASK) == LVCFMT_RIGHT)
			dwStyle = ES_RIGHT;
		else dwStyle = ES_CENTER;

		CRect rectTip;

		rect.left += offset+4;
		rect.right = rect.left + GetColumnWidth(nCol) - 3;
		if(rect.right > rcClient.right) rect.right = rcClient.right;

		rectTip.left = rect.left+rect.Width()/3;
		rectTip.right = rect.right+rect.Width()/3;
		if (m_bStateIcons) rectTip.right -= (m_cxStateImageOffset+2*OFFSET_FIRST);
		rectTip.top = rect.bottom;
		rectTip.bottom = rect.bottom + rect.Height();

		CString csItem;
		csItem = GetItemText(nItem, nCol);

//		wndToolTip.Show(rect, rectTip, csItem, 0); // blocked by lado
		m_nItem = nItem;
		m_nCol = nCol;
	} else {
//		wndToolTip.Hide(); // blocked by lado
		m_nItem = -1;
		m_nCol = -1;
	}
}

void CListCtrlEx::InitToolTip() 
{
	if ((GetStyle() & LVS_TYPEMASK) == LVS_REPORT) 	{
//		wndToolTip.Create(this); // blocked by lado
//		wndToolTip.ShowWindow(SW_HIDE); // blocked by lado
		ModifyStyle(0, WS_CLIPSIBLINGS|WS_CLIPCHILDREN);
	}
}

/********************************************************************************/
/********************************************************************************/
/////////////////////////////////////////////////////////////////////////////
// CInPlaceEdit
/**********************************************************************************/

CInPlaceEdit::CInPlaceEdit(int iItem, int iSubItem, CString sInitText) : m_sInitText(sInitText)
{
	m_iItem = iItem;
	m_iSubItem = iSubItem;
	m_uChar = 0;
}

CInPlaceEdit::~CInPlaceEdit()
{
}


BEGIN_MESSAGE_MAP(CInPlaceEdit, CEdit)
	//{{AFX_MSG_MAP(CInPlaceEdit)
		ON_WM_KILLFOCUS()
		ON_WM_NCDESTROY()
		ON_WM_CHAR()
		ON_WM_CREATE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CInPlaceEdit message handlers
BOOL CInPlaceEdit::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN)   {
		if(pMsg->wParam == VK_RETURN 
			|| pMsg->wParam == VK_DELETE
			|| pMsg->wParam == VK_ESCAPE
			|| GetKeyState(VK_CONTROL))   {
			::TranslateMessage(pMsg);
			::DispatchMessage(pMsg);
			return true;
		}
	}
	return CEdit::PreTranslateMessage(pMsg);
}

void CInPlaceEdit::OnNcDestroy()
{
	CEdit::OnNcDestroy();
	delete this;
}

int CInPlaceEdit::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if(CEdit::OnCreate(lpCreateStruct) == -1)
		return -1;

	CFont *font = GetParent()->GetFont();
	SetFont(font);

	SetWindowText(m_sInitText);
	SetFocus();
	SetSel(0, -1);
	return 0;
}

void CInPlaceEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if(nChar == VK_ESCAPE || nChar == VK_RETURN)   {
		if (nChar == VK_RETURN) m_uChar = NM_RETURN;
		GetParent()->SetFocus();
		return;
	}

	CEdit::OnChar(nChar, nRepCnt, nFlags);
}

void CInPlaceEdit::OnKillFocus(CWnd *pNewWnd)
{
	CEdit::OnKillFocus(pNewWnd);

	m_uChar = NM_KILLFOCUS;
	CString str;
	GetWindowText(str);

	LV_DISPINFO dispinfo;
	dispinfo.hdr.hwndFrom = GetParent()->m_hWnd;
	dispinfo.hdr.idFrom = GetDlgCtrlID();
	dispinfo.hdr.code = LVN_ENDLABELEDIT;

	dispinfo.item.mask = LVIF_TEXT;
	dispinfo.item.iItem = m_iItem;
	dispinfo.item.state = m_uChar;
	dispinfo.item.iSubItem = m_iSubItem;
	dispinfo.item.pszText = LPTSTR((LPCTSTR)str);
	dispinfo.item.cchTextMax = str.GetLength();

	//GetParent()->SendMessage(LVN_ENDLABELEDIT, NULL, (LPARAM)&dispinfo);
	GetParent()->GetParent()->SendMessage(WM_NOTIFY, GetParent()->GetDlgCtrlID(), (LPARAM)&dispinfo);

	DestroyWindow();
}

/**********************************************************************************/
/**********************************************************************************/
/////////////////////////////////////////////////////////////////////////////
// CInPlaceList
/**********************************************************************************/

CInPlaceCombo::CInPlaceCombo(int iItem, int iSubItem, CStringList *plstItems, int nSel)
{
	m_iItem = iItem;
	m_iSubItem = iSubItem;

	m_lstItems.AddTail( plstItems );
	m_nSel = nSel;
	m_bESC = FALSE;
}

CInPlaceCombo::~CInPlaceCombo()
{
}


BEGIN_MESSAGE_MAP(CInPlaceCombo, CComboBox)
	//{{AFX_MSG_MAP(CInPlaceCombo)
	ON_WM_CREATE()
	ON_WM_KILLFOCUS()
	ON_WM_CHAR()
	ON_WM_NCDESTROY()
	ON_CONTROL_REFLECT(CBN_CLOSEUP, OnCloseup)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CInPlaceCombo message handlers

int CInPlaceCombo::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CComboBox::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	// Set the proper font
	CFont* font = GetParent()->GetFont();
	SetFont(font);

	for( POSITION pos = m_lstItems.GetHeadPosition(); pos != NULL; )
	{
		AddString( (LPCTSTR) (m_lstItems.GetNext( pos )) );
	}
	SetCurSel( m_nSel );
	SetFocus();
	return 0;
}

BOOL CInPlaceCombo::PreTranslateMessage(MSG* pMsg) 
{
	if( pMsg->message == WM_KEYDOWN )
	{
		if (pMsg->wParam == VK_RETURN 
			|| pMsg->wParam == VK_ESCAPE)
		{
			::TranslateMessage(pMsg);
			::DispatchMessage(pMsg);
			return TRUE;				// DO NOT process further
		}
	}
	
	return CComboBox::PreTranslateMessage(pMsg);
}

void CInPlaceCombo::OnKillFocus(CWnd* pNewWnd) 
{
	CComboBox::OnKillFocus(pNewWnd);
	
	CString str;
	GetWindowText(str);

	// Send Notification to parent of ListView ctrl
	LV_DISPINFO dispinfo;
	dispinfo.hdr.hwndFrom = GetParent()->m_hWnd;
	dispinfo.hdr.idFrom = GetDlgCtrlID();
	dispinfo.hdr.code = LVN_ENDLABELEDIT;

	dispinfo.item.mask = LVIF_TEXT;
	dispinfo.item.iItem = m_iItem;
	dispinfo.item.iSubItem = m_iSubItem;
	dispinfo.item.pszText = m_bESC ? NULL : LPTSTR((LPCTSTR)str);
	dispinfo.item.cchTextMax = str.GetLength();

	GetParent()->GetParent()->SendMessage( WM_NOTIFY, GetParent()->GetDlgCtrlID(), (LPARAM)&dispinfo );

	PostMessage( WM_CLOSE );
}

void CInPlaceCombo::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if( nChar == VK_ESCAPE || nChar == VK_RETURN)
	{
		if( nChar == VK_ESCAPE )
			m_bESC = TRUE;
		GetParent()->SetFocus();
		return;
	}
	
	CComboBox::OnChar(nChar, nRepCnt, nFlags);
}

void CInPlaceCombo::OnNcDestroy() 
{
	CComboBox::OnNcDestroy();
	
	delete this;
}

void CInPlaceCombo::OnCloseup() 
{
	GetParent()->SetFocus();
}

/**********************************************************************************/
/**********************************************************************************/
/////////////////////////////////////////////////////////////////////////////
// CTitleTip
/**********************************************************************************/

CTitleTip::CTitleTip()
{
	m_iHorzSpace = 2;
	m_brshBackground = (HBRUSH)0;

	m_clrBackground = ::GetSysColor(COLOR_HIGHLIGHT);
	m_clrText = ::GetSysColor(COLOR_HIGHLIGHTTEXT);

	RegisterWindowClass();										// Register window class if not already registered.
	m_rectOrgPos.SetRectEmpty();
	m_font.CreateFont(-12, 0, 0, 0, 400, 0, 0, 0, 129, 0, 0, 0, 2, _T("굴림"));
}

CTitleTip::~CTitleTip()
{
	m_font.DeleteObject();
}

// static
void
CTitleTip::RegisterWindowClass()
{
	WNDCLASS wndcls;
	HINSTANCE hInst = AfxGetInstanceHandle();
	if(!(::GetClassInfo(hInst, TITLETIP_CLASSNAME, &wndcls)))
	{
		// otherwise we need to register a new class
		wndcls.style = CS_SAVEBITS | CS_DBLCLKS;
		wndcls.lpfnWndProc = ::DefWindowProc;
		wndcls.cbClsExtra = wndcls.cbWndExtra = 0;
		wndcls.hInstance = hInst;
		wndcls.hIcon = NULL;
		wndcls.hCursor = LoadCursor( hInst, IDC_ARROW );
		wndcls.hbrBackground = (HBRUSH)(COLOR_INFOBK + 1); 
		wndcls.lpszMenuName = NULL;
		wndcls.lpszClassName = TITLETIP_CLASSNAME;
		if (!AfxRegisterClass(&wndcls))
			AfxThrowResourceException();
	}
}


BEGIN_MESSAGE_MAP(CTitleTip, CWnd)
	//{{AFX_MSG_MAP(CTitleTip)
	ON_WM_MOUSEMOVE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

void CTitleTip::SetBackground(HBRUSH brshBackground)
{
	m_brshBackground = brshBackground;
}

void CTitleTip::SetBkColor(COLORREF crColor)
{
	m_clrBackground = crColor;
}

void CTitleTip::SetTextColor(COLORREF crColor)
{
	m_clrText = crColor;
}

/////////////////////////////////////////////////////////////////////////////
// CTitleTip message handlers

/*
* styles:
* <UL>
*   <LI>WS_BORDER: draws a border around the titletip window
*   <LI>WS_POPUP:  needed so that the TitleTip window is able to extend
*     beyond the boundary of the control
*   <LI>WS_EX_TOOLWINDOW: stops the window from appearing in the task bar
*   <LI>WS_EX_TOPMOST:    ensures the titletip is visible
*   <LI>COLOR_INFOBK:     the same color used by ToolTip
* </UL>
*/

BOOL CTitleTip::Create(CWnd * pParentWnd)
{
	ASSERT_VALID(pParentWnd);
	
	DWORD dwStyle = WS_BORDER | WS_POPUP; 
	DWORD dwExStyle = WS_EX_TOOLWINDOW | WS_EX_TOPMOST;
	m_pParentWnd = pParentWnd;
	return CreateEx( dwExStyle, TITLETIP_CLASSNAME, NULL, dwStyle, 0, 0, 0, 0, 
		NULL, NULL, NULL );
}

/**
* This gets called repeatedly by its parent control.
* Determines whether the text extent of pszTitleText is too big for the
* original rectangle (rectTitle) and displays a TitleTip if required.
*
* @memo Displays the titletip if required.
*
* @param rectTitle  rectangle for the original title - in client coordinates
* @param sTitleText text to be displayed
* @param xoffset    number of pixel the text is offset from left border of the cell
*/

void CTitleTip::Show(CRect rectPos, CRect rectTitle, CString sTitleText, int xoffset /*=0*/)
{
	if (!::IsWindow(m_hWnd)) return;

	if (m_rectOrgPos.EqualRect(&rectPos)) return;
	
	Hide();
	if (rectTitle.IsRectEmpty()) return;
	
	//if(GetFocus() == NULL)                    // only display titletip if app has focus
	//	return;
	
	m_rectOrgPos = rectPos;

	//마우스 움직임을 검색할 영역을 설정한다.
	/*m_rectPos.top = 0;
	m_rectPos.left = -xoffset;
	m_rectPos.right = rectPos.Width() - xoffset;
	m_rectPos.bottom = rectPos.Height();*/
	// Define the rectangle outside which the titletip will be hidden.
	m_rectTitle.top = 0;
	m_rectTitle.left = -xoffset;
	m_rectTitle.right = rectTitle.Width() - xoffset;
	m_rectTitle.bottom = rectTitle.Height();

	m_pParentWnd->ClientToScreen(rectTitle);  // Determine the width of the text
	
	CClientDC dc(this);
	//int iSavedDC = dc.SaveDC();               // Save DC state

	//dc.SelectObject(m_pParentWnd->GetFont());	// use same font as ctrl
	CFont *oldfont;
	oldfont = dc.SelectObject(&m_font);
	
	CSize size = dc.GetTextExtent(sTitleText);
	CRect rectDisplay = rectTitle;
	rectDisplay.left += xoffset - GetHorzSpace();
	rectDisplay.right = rectDisplay.left + size.cx + 2 + 2*GetHorzSpace();
	
	// Do not display if the text fits within available space
	if(size.cx <= rectTitle.Width()-2*xoffset-2) return;
	
	// Show the titletip
	SetWindowPos(&wndTop, rectDisplay.left, rectDisplay.top, 
		rectDisplay.Width(), rectDisplay.Height(), 
		SWP_SHOWWINDOW|SWP_NOACTIVATE);

	CBrush *oldbrush=NULL;
	if(m_brshBackground) {
		dc.SetTextColor(m_clrText);
		dc.SetBkColor(m_clrBackground);
		dc.SetBkMode(OPAQUE);
		oldbrush = dc.SelectObject(CBrush::FromHandle(m_brshBackground));
		dc.FillSolidRect(0, 0, rectDisplay.Width(), rectDisplay.Height(), m_clrBackground);
	} else {
		dc.SetBkMode(TRANSPARENT);
	}

	//dc.TextOut(GetHorzSpace(), 0, sTitleText);
	CRect wndRect;
	GetClientRect(&wndRect);
	dc.DrawText(sTitleText.GetBuffer(0), sTitleText.GetLength(),
		&wndRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	if (oldbrush) dc.SelectObject(oldbrush);
	dc.SelectObject(oldfont);
	//SetCapture();
}

/*
* Hide if the mouse is outside the original rectangle. Note that this is
* smaller than the actual window rectangle.
*/
void CTitleTip::OnMouseMove(UINT nFlags, CPoint point) 
{
	/*if(!m_rectPos.PtInRect(point))
	{
		ReleaseCapture();
		ShowWindow(SW_HIDE);
		
		m_rectOrgPos.SetRectEmpty();
		// Forward the message
		ClientToScreen(&point);
		CWnd *pWnd = WindowFromPoint(point);
		if(pWnd == this) 
			pWnd = m_pParentWnd;
		int hittest = (int)pWnd->SendMessage(WM_NCHITTEST,0,MAKELONG(point.x,point.y));
		if(hittest == HTCLIENT)
		{
			pWnd->ScreenToClient(&point);
			pWnd->PostMessage(WM_MOUSEMOVE, nFlags, MAKELONG(point.x,point.y));
		}
		else
		{
			pWnd->PostMessage( WM_NCMOUSEMOVE, hittest, MAKELONG(point.x,point.y));
		}
	}*/
	Hide();
}

BOOL CTitleTip::PreTranslateMessage(MSG* pMsg) 
{
	/*CWnd *pWnd;
	int hittest ;
	switch(pMsg->message)
	{
	case WM_LBUTTONDBLCLK:
	case WM_RBUTTONDBLCLK:
	case WM_MBUTTONDBLCLK:
	case WM_LBUTTONUP:
	case WM_RBUTTONUP:
	case WM_MBUTTONUP:
	case WM_LBUTTONDOWN:
	case WM_RBUTTONDOWN:
	case WM_MBUTTONDOWN:
		POINTS pts = MAKEPOINTS(pMsg->lParam);
		POINT  point;
		point.x = pts.x;
		point.y = pts.y;
		ClientToScreen(&point);
		pWnd = WindowFromPoint(point);
		if(pWnd == this) 
			pWnd = m_pParentWnd;
		
		hittest = (int)pWnd->SendMessage(WM_NCHITTEST,0,MAKELONG(point.x,point.y));
		if(hittest == HTCLIENT)
		{
			pWnd->ScreenToClient(&point);
			pMsg->lParam = MAKELONG(point.x,point.y);
		}
		else
		{
			switch(pMsg->message)
			{
			case WM_LBUTTONDOWN: 
				pMsg->message = WM_NCLBUTTONDOWN;
				break;
			case WM_RBUTTONDOWN: 
				pMsg->message = WM_NCRBUTTONDOWN;
				break;
			case WM_MBUTTONDOWN: 
				pMsg->message = WM_NCMBUTTONDOWN;
				break;
			}
			pMsg->wParam = hittest;
			pMsg->lParam = MAKELONG(point.x,point.y);
			ReleaseCapture();
			ShowWindow(SW_HIDE);
			m_rectOrgPos.SetRectEmpty();
		}
		pWnd->SendMessage(pMsg->message,pMsg->wParam,pMsg->lParam);
		//if(GetCapture() == NULL)
		//	SetCapture();
		return TRUE;						
	case WM_KEYDOWN:
	case WM_SYSKEYDOWN:
		ReleaseCapture();
		ShowWindow(SW_HIDE);
		m_rectOrgPos.SetRectEmpty();
		m_pParentWnd->PostMessage(pMsg->message, pMsg->wParam, pMsg->lParam);
		return TRUE;
	}
	
	/*if(GetFocus() == NULL)
	{
		ReleaseCapture();
		ShowWindow(SW_HIDE);
		return TRUE;
	}*/
	
	return CWnd::PreTranslateMessage(pMsg);
}

void CTitleTip::Hide()
{
	ShowWindow(SW_HIDE);
	m_rectOrgPos.SetRectEmpty();
}


