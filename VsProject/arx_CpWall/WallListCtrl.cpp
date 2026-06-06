// Wall Type & Information 전용 
// WallListCtrl.cpp : implementation file
// m_cxClient 막음 ==> 스크롤바 생긴후 이값이 초기화 되고...
//                     스크롤이 발생시 선택된 개체가 숨겨졌다가 다시 생길때..
//					   리스크 영역의 길이만큼 막대가 생기게 되는데....
//                     다른 아이템을 찍으면 선택바가 잘 지워지지 않음(끝부분)..
//

#include "stdafx.h"
#include "WallListCtrl.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadColor.h"
//#include "extDxfLib.h" // modified by lado
//#include "CpVersion.h"	//-- by iknow... 2003.08.20 --//


//#include "getAppPath.h"
#include <ctype.h>
//#include "cpreg.h" // blocked by lado



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWallListCtrl

CWallListCtrl::CWallListCtrl()
{
	m_bFullRowSel = FALSE;
	m_bClientWidthSel = TRUE;
	m_bStateIcons = FALSE;
	m_bType = FALSE;

	m_cxClient = 0;
	m_cxStateImageOffset = 0;

	m_clrText = ::GetSysColor(COLOR_WINDOWTEXT);
	m_clrTextBk = ::GetSysColor(COLOR_WINDOW);
	m_clrBkgnd = ::GetSysColor(COLOR_WINDOW);

	m_nItem = -1; //셀 초기화
	m_nCol = -1;
}

CWallListCtrl::~CWallListCtrl()
{
	if (wndToolTip.GetSafeHwnd()) wndToolTip.DestroyWindow();
}


BEGIN_MESSAGE_MAP(CWallListCtrl, CListCtrl)
	//{{AFX_MSG_MAP(CWallListCtrl)
	ON_WM_VSCROLL()
	ON_WM_HSCROLL()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_SIZE()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_CREATE()
	ON_NOTIFY_REFLECT(LVN_ENDLABELEDIT, OnEndlabeledit)
	//}}AFX_MSG_MAP
	ON_MESSAGE(LVM_SETIMAGELIST, OnSetImageList)
	ON_MESSAGE(LVM_SETTEXTCOLOR, OnSetTextColor)
	ON_MESSAGE(LVM_SETTEXTBKCOLOR, OnSetTextBkColor)
	ON_MESSAGE(LVM_SETBKCOLOR, OnSetBkColor)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWallListCtrl message handlers

void CWallListCtrl::OnSize(UINT nType, int cx, int cy) 
{
	m_cxClient = cx;

	if (wndToolTip.GetSafeHwnd() && wndToolTip.IsWindowVisible()) 
		wndToolTip.ShowWindow(SW_HIDE);

	CListCtrl::OnSize(nType, cx, cy);
}

void CWallListCtrl::OnPaint() 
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

/*void CWallListCtrl::OnSetFocus(CWnd* pOldWnd) 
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

/*void CWallListCtrl::OnKillFocus(CWnd* pNewWnd) 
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

BOOL CWallListCtrl::PreCreateWindow(CREATESTRUCT& cs) 
{
	// TODO: Add your specialized code here and/or call the base class
	cs.style &= ~LVS_TYPEMASK;
	cs.style |= LVS_REPORT | LVS_OWNERDRAWFIXED;
	m_bFullRowSel = TRUE;
	
	return CListCtrl::PreCreateWindow(cs);
}

// offsets for first and other columns
#define OFFSET_FIRST	2
#define OFFSET_OTHER	6

void CWallListCtrl::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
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
	static TCHAR szBuff[MAX_PATH] = {0};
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

		//////////////////////////////////////////////////////////////////////////
		//캐드 색상 표현하기.... 
		///////////////////////////////////////
		if (!m_bType && nColumn == 2) { //Color 표현
			CRect colorRect = rcLabel;
			colorRect.top += 2;
			colorRect.bottom -= 2;
			colorRect.right = colorRect.left + colorRect.Height();
			CString layer = GetItemText(nItem, nColumn-1);
			pDC->Rectangle(colorRect);
			colorRect.DeflateRect(1, 1);
			pDC->SaveDC();
			//오토캐드 색상 값을 적절히 바꾸어 표현한다.
			int index = _ttoi(szBuff); 
			//CString Data = acadColorTextMake(index, FALSE);
			CString Data;
//-- by iknow... //-- by iknow... 2003.08.20 --//2003.08.20 --//	색상값이 검정색으로 나오는 버그수정.
			AcadColorText(index, TRUE, Data.GetBuffer(16));
//			AcadColorText(index, FALSE, Data.GetBuffer(16));// modified by lado
			pszText = MakeShortString(pDC, Data.GetBuffer(0),
				rcItem.right - rcItem.left, 2*OFFSET_OTHER);
			//pDC->FillSolidRect(colorRect, colorFromAcadString(layer, szBuff));
			COLORREF rgb;
//-- by iknow... 2003.08.20 --//
			if (index == 0)			index = 7;
			else if (index == 256)	getLayerColor(layer, index);
//			if (index == 256) 
//				getLayerColor(layer, index);
			rgb = AcadRgb(index);
			pDC->FillSolidRect(colorRect, rgb);
			pDC->RestoreDC(-1);
			
			rcLabel.left = colorRect.right += 3;
			nJustify = DT_LEFT;
		}
		//////////////////////////////////////////////////////////////////////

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

LRESULT CWallListCtrl::OnSetImageList(WPARAM wParam, LPARAM lParam)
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

LRESULT CWallListCtrl::OnSetTextColor(WPARAM wParam, LPARAM lParam)
{
	m_clrText = (COLORREF)lParam;
	return(Default());
}

LRESULT CWallListCtrl::OnSetTextBkColor(WPARAM wParam, LPARAM lParam)
{
	m_clrTextBk = (COLORREF)lParam;
	return(Default());
}

LRESULT CWallListCtrl::OnSetBkColor(WPARAM wParam, LPARAM lParam)
{
	m_clrBkgnd = (COLORREF)lParam;
	return(Default());
}

LPCTSTR CWallListCtrl::MakeShortString(CDC* pDC, LPCTSTR lpszLong, int nColumnLen, int nOffset)
{
	static const TCHAR szThreeDots[] = _T("...");

	int nStringLen = _tcslen(lpszLong);

	if(nStringLen == 0 ||
		(pDC->GetTextExtent(lpszLong, nStringLen).cx + nOffset) <= nColumnLen)
	{
		return(lpszLong);
	}

	static TCHAR szShort[MAX_PATH] = {0};

	_tcscpy(szShort,lpszLong);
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

	_tcscat(szShort, szThreeDots);
	return(szShort);
}

void CWallListCtrl::RepaintSelectedItems()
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

BOOL CWallListCtrl::SetFullRowSel(BOOL bFullRowSel)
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

BOOL CWallListCtrl::GetFullRowSel()
{
	return(m_bFullRowSel);
}

BOOL CWallListCtrl::SetViewType(DWORD dwViewType)
{
	return(ModifyStyle(LVS_TYPEMASK,dwViewType & LVS_TYPEMASK));
}

DWORD CWallListCtrl::GetViewType()
{
	return(GetStyle() & LVS_TYPEMASK);
}

int CWallListCtrl::HitTestEx(CPoint &point, int *col) const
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

CEdit *CWallListCtrl::EditSubLabel(int nItem, int nCol)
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
	pEdit->SetParent(this);
	pEdit->Create(dwStyle, rect, this, 101);

	return pEdit;
}

void CWallListCtrl::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar *pScrollBar)
{
	if(GetFocus() != this)	SetFocus();
	if (wndToolTip.GetSafeHwnd() && wndToolTip.IsWindowVisible()) 
		wndToolTip.ShowWindow(SW_HIDE);
	CListCtrl::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CWallListCtrl::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar *pScrollBar)
{
	if(GetFocus() != this)	SetFocus();
	if (wndToolTip.GetSafeHwnd() && wndToolTip.IsWindowVisible()) 
		wndToolTip.ShowWindow(SW_HIDE);
	CListCtrl::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CWallListCtrl::OnEndlabeledit(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO *plvDispInfo = (LV_DISPINFO *)pNMHDR;
	LV_ITEM *plvItem = &plvDispInfo->item;

	if (plvItem->state == ITEM_ENTER || plvItem->state == ITEM_KILLFOCUS) {
		int iItem, iSubItem;
		iItem = plvItem->iItem;
		iSubItem = plvItem->iSubItem;
		CString OldData = GetItemText(iItem, iSubItem);
		if (plvItem->pszText != NULL) {
			if (m_bType) { //Wall Type으로 사용중이라면..
				//들어온 문자열은 중복될수 없다.
				//중복 여부 검사
				if (IsExistString(iItem, iSubItem, plvItem->pszText)) {
					//다시 편집기 가동
					SelectItem(iItem);
					EditSubLabel(iItem, iSubItem);
				} else SetItemText(iItem, iSubItem, plvItem->pszText);
				///////////////////////////////////////////////
			} else { //Wall Type Info로 사용중이라면..
				//들어온 문자열은 숫자여야 한다.
				//음수값은 허용하지 않는다.
				CString data = plvItem->pszText;
				BOOL bDigit = TRUE;
				int len = data.GetLength();
				for (int i=0; i<len; i++) {
					if (!_istdigit(data.GetAt(i))) { 
						bDigit = FALSE;
						break;
					}
				}
				if (bDigit)  //숫자라면.
					SetItemText(iItem, iSubItem, plvItem->pszText);
				else {
					SelectItem(iItem);
					EditSubLabel(iItem, iSubItem); //편집기 재가동.
				}
			}
			//부모에게 변경된 정보를 알려준다.
			if (GetParent()) {
//				COPYDATASTRUCT CDS;
//				CDS.dwData = 2000;
//				CDS.cbData = (DWORD)OldData.GetBuffer(0);
//				CDS.lpData = (VOID *)pNMHDR;
////-- by iknow... 2003.08.20 --//
//				GetParent()->SendMessage(WM_ITEM_UPDATE, (WPARAM)GetDlgCtrlID(), (LPARAM)&CDS);
//				GetParent()->SendMessage(WM_COPYDATA, (WPARAM)m_hWnd, (LPARAM)&CDS);

				// 20191223 ydsong COPYDATASTRUCT의 cbData로 문자열을 넘기면 오류남
				T_ITEM_UPDATE tItemUpdate;
				tItemUpdate.dwData = 2000;
				tItemUpdate.cbData = &OldData;
				tItemUpdate.lpData = pNMHDR;

				GetParent()->SendMessage(WM_ITEM_UPDATE, (WPARAM)GetDlgCtrlID(), (LPARAM)&tItemUpdate);
			}
		}
	}
	m_nItem = -1;
	m_nCol = -1;

	*pResult = false;
}

CImageList* CWallListCtrl::SetImageList(CImageList* pImageList, int nImageList)
{
	if (nImageList == LVSIL_STATE) m_bStateIcons = TRUE;
	return CListCtrl::SetImageList(pImageList, nImageList);
}

void CWallListCtrl::SelectItem(int index)
{
	if (index < 0) return;
	if (index+1 > GetItemCount()) return;
	SetItem(index, 0, LVIF_STATE, NULL, 0, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED, 0);
	EnsureVisible(index, FALSE);
}

void CWallListCtrl::OnLButtonDown(UINT nFlags, CPoint point)
{
//	int index;
	CListCtrl::OnLButtonDown(nFlags, point);

	if ((GetStyle() & LVS_TYPEMASK) == LVS_REPORT) {
		UINT uFlags = 0;
		int nHitItem = HitTest(point, &uFlags);
		if (uFlags == LVHT_ONITEM && m_bStateIcons) {
			CheckToggleItem(nHitItem);
		}
	}
//	int colnum;
//	if((index = HitTestEx(point, &colnum)) != -1)   {
//		UINT flag = LVIS_FOCUSED;
//		SetItemState(index, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
//		if((GetItemState(index, flag) & flag) == flag && colnum > 0)   {
//			if(GetWindowLongPtr(m_hWnd, GWL_STYLE) & LVS_EDITLABELS)	//-- by iknow... 2007.5.2 --// x64 Migration
//				EditSubLabel(index, colnum);
//		}
//		else   
//			SetItemState(index, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
//	}
}

void CWallListCtrl::CheckToggleItem(int iItem)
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

void CWallListCtrl::CheckItem(int iItem)
{
	SetItemState(iItem, INDEXTOSTATEIMAGEMASK(2), LVIS_STATEIMAGEMASK);
}

void CWallListCtrl::UnCheckItem(int iItem)
{
	SetItemState(iItem, INDEXTOSTATEIMAGEMASK(1), LVIS_STATEIMAGEMASK);
}

int CWallListCtrl::GetNextCheckedItem(int iItem)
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

void CWallListCtrl::CheckAll()
{
	int count = GetItemCount();
	if (!count) return;
	if (!m_bStateIcons) return;
	for (int i=0; i<count; i++)
		SetItemState(i, INDEXTOSTATEIMAGEMASK(2), LVIS_STATEIMAGEMASK);
}

void CWallListCtrl::UnCheckAll()
{
	int count = GetItemCount();
	if (!count) return;
	if (!m_bStateIcons) return;
	for (int i=0; i<count; i++)
		SetItemState(i, INDEXTOSTATEIMAGEMASK(1), LVIS_STATEIMAGEMASK);
}

void CWallListCtrl::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	CListCtrl::OnLButtonDblClk(nFlags, point);
	
	int index;
	int colnum;
	if((index = HitTestEx(point, &colnum)) != -1)   {
		UINT flag = LVIS_FOCUSED;
		if(GetWindowLongPtr(m_hWnd, GWL_STYLE) & LVS_EDITLABELS) {	//-- by iknow... 2007.5.2 --// x64 Migration
			if (m_bType) { //WallType인 경우..
				if (colnum == 0) EditSubLabel(index, colnum);
			} else { //WallInfo인 경우...
				switch (colnum) {
				case 0 : EditSubLabel(index, colnum); break;
				case 1 : 
					{
						typedef BOOL (*CallFunc)(AcDbDatabase*pDB, TCHAR *curLayer, TCHAR *layer); 
						HINSTANCE hDll;
//-- by iknow... 2003.08.20 --//
						CString strPath = acpxDataLocation(3) + _T("\\SelLayer.irx");

						hDll = LoadLibrary(strPath);
//						hDll = LoadLibrary(getAppPath("CPWALL.irx")+"SelLayer.Dll");
						if (hDll) {
							CallFunc lpCallFunc;
							lpCallFunc = (CallFunc)GetProcAddress(hDll, "CallSelLayerDlg");
							CString curLayer = GetItemText(index, colnum);
							TCHAR Layer[256]; 
							if (lpCallFunc(acdbCurDwg(), curLayer.GetBuffer(0), Layer)) {
								SetItemText(index, colnum, Layer);
								Invalidate();
								//부모에게 변경된 정보를 알려준다.
								if (GetParent()) {
									LV_DISPINFO dispinfo;
									dispinfo.hdr.hwndFrom = m_hWnd;
									dispinfo.hdr.idFrom = GetDlgCtrlID();
									dispinfo.hdr.code = LVN_ENDLABELEDIT;

									dispinfo.item.mask = LVIF_TEXT;
									dispinfo.item.iItem = index;
									dispinfo.item.iSubItem = colnum;
									dispinfo.item.pszText = NULL;
									dispinfo.item.cchTextMax = 0;
									COPYDATASTRUCT CDS;
									CDS.dwData = 2000;
									CDS.lpData = (VOID *)&dispinfo;
//-- by iknow... 2003.08.20 --//
									GetParent()->SendMessage(WM_ITEM_UPDATE, (WPARAM)GetDlgCtrlID(), (LPARAM)&CDS);
//									GetParent()->SendMessage(WM_COPYDATA, (WPARAM)m_hWnd, (LPARAM)&CDS);
								}
							}
							FreeLibrary(hDll);
						}
					}
					break;
				case 2 : 
					{ //Color Setting
						CString layer = GetItemText(index, colnum-1);
						CString str = GetItemText(index, colnum);
						int color = colorFromAcadString(layer, str);
						int layercolor;
						getLayerColor(layer, layercolor);
						if (acedSetColorDialog(color, TRUE, layercolor) == Adesk::kTrue) {
							str.Format(_T("%d"), color); 
							//SetItemText(index, colnum, acadColorTextMake(color, TRUE));
							SetItemText(index, colnum, str);
							//부모에게 변경된 정보를 알려준다.
							if (GetParent()) {
								LV_DISPINFO dispinfo;
								dispinfo.hdr.hwndFrom = m_hWnd;
								dispinfo.hdr.idFrom = GetDlgCtrlID();
								dispinfo.hdr.code = LVN_ENDLABELEDIT;

								dispinfo.item.mask = LVIF_TEXT;
								dispinfo.item.iItem = index;
								dispinfo.item.iSubItem = colnum;
								dispinfo.item.pszText = NULL;
								dispinfo.item.cchTextMax = 0;
								COPYDATASTRUCT CDS;
								CDS.dwData = 2000;
								CDS.lpData = (VOID *)&dispinfo;
//-- by iknow... 2003.08.20 --//
								GetParent()->SendMessage(WM_ITEM_UPDATE, (WPARAM)GetDlgCtrlID(), (LPARAM)&CDS);
//								GetParent()->SendMessage(WM_COPYDATA, (WPARAM)m_hWnd, (LPARAM)&CDS);
							}
						}
					}
					break;
				}
			}
		}
	}
}

void CWallListCtrl::OnMouseMove(UINT nFlags, CPoint point) 
{
	CListCtrl::OnMouseMove(nFlags, point);
	int nItem, nCol;
	if (wndToolTip.GetSafeHwnd() == NULL) InitToolTip();
	if (!wndToolTip.GetSafeHwnd()) return;
	if ((nItem = HitTestEx(point, &nCol)) != -1) {
		if (m_nItem == nItem && m_nCol == nCol) return;
		if(!EnsureVisible(nItem, true)) return;
		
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

		wndToolTip.Show(rect, rectTip, csItem, 0);
		m_nItem = nItem;
		m_nCol = nCol;
	} else {
		wndToolTip.Hide();
		m_nItem = -1;
		m_nCol = -1;
	}
}

void CWallListCtrl::InitToolTip() 
{
	if ((GetStyle() & LVS_TYPEMASK) == LVS_REPORT) 	{
		wndToolTip.Create(this);
		wndToolTip.ShowWindow(SW_HIDE);
		ModifyStyle(0, WS_CLIPSIBLINGS|WS_CLIPCHILDREN);
	}
}

//다음은 해당 아이템이 중복 존재하는지 검색해 주는 함수이다.
BOOL CWallListCtrl::IsExistString(int iItem, int iSubItem, CString str)
{
	int nCount = GetItemCount();
	CString data;
	for (int i=0; i<nCount; i++) {
		if (i == iItem) continue; //해당 아이템 제외
		data = GetItemText(i, iSubItem);
		if (data.CompareNoCase(str) == 0) return TRUE;
	}
	return FALSE;
}
