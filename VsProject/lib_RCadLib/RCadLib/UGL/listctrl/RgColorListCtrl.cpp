// ColorListCtrl.cpp : implementation file
//

#include "stdafx.h"
//#include "RgColorListCtrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// NsColorListCtrl

RgColorListCtrl::RgColorListCtrl()
{
	m_BackColor = ::GetSysColor(COLOR_WINDOW);
	m_LineColor = 0Xfffaf0;
	m_HighColor = 0Xffe4bb;
	m_bSelectable = false;
	m_RowAddheight = 6;
	m_SubImageItem = -1;
	m_bMakeShortPath = false;	// true 이면 짧은패스로 만든다.
}

RgColorListCtrl::~RgColorListCtrl()
{
}


BEGIN_MESSAGE_MAP(RgColorListCtrl, CListCtrl)
	//{{AFX_MSG_MAP(RgColorListCtrl)
	ON_WM_MEASUREITEM_REFLECT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// NsColorListCtrl message handlers

BOOL RgColorListCtrl::DeleteAllItems()
{
	m_SubImageIndexList.RemoveAll();
	return CListCtrl::DeleteAllItems();
}

void RgColorListCtrl::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{

	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	CRect rcItem(lpDrawItemStruct->rcItem);
	int nItem = lpDrawItemStruct->itemID;
	CImageList* pImageList;

	// Save dc state
	int nSavedDC = pDC->SaveDC();

	// Get item image and state info
	LV_ITEM lvi;
	lvi.mask = LVIF_IMAGE | LVIF_STATE;
	lvi.iItem = nItem;
	lvi.iSubItem = 0;
	lvi.stateMask = 0xFFFF;		// get all state flags
	GetItem(&lvi);

	// Should the item be highlighted
	BOOL bHighlight =((lvi.state & LVIS_DROPHILITED)
				|| ( (lvi.state & LVIS_SELECTED)
					&& ((GetFocus() == this)
						|| (GetStyle() & LVS_SHOWSELALWAYS)
						)
					)
				);
	bHighlight *= m_bSelectable;


	// Get rectangles for drawing
	CRect rcBounds, rcLabel, rcIcon;
	GetItemRect(nItem, rcBounds, LVIR_BOUNDS);
	GetItemRect(nItem, rcLabel, LVIR_LABEL);
	GetItemRect(nItem, rcIcon, LVIR_ICON);
	CRect rcCol( rcBounds ); 


	CString sLabel  = GetItemText( nItem, 0 );
	CString sLabel2 = GetItemText( nItem, 1 );

	// Labels are offset by a certain amount  
	// This offset is related to the width of a space character
	int offset = pDC->GetTextExtent(_T(" "), 1 ).cx*2;

    int m_nHighlight = 1;

	CRect rcHighlight;
	CRect rcWnd;
	int nExt;
	switch( m_nHighlight )
	{
	case 0: 
		nExt = pDC->GetOutputTextExtent(sLabel).cx + offset;
		rcHighlight = rcLabel;
		if( rcLabel.left + nExt < rcLabel.right )
			rcHighlight.right = rcLabel.left + nExt;
		break;
	case 1:
		rcHighlight = rcBounds;
// 좌측의 이미지 부분을 포함하려고 수정...
//		rcHighlight.left = rcLabel.left;
		break;
	case 2:
		GetClientRect(&rcWnd);
		rcHighlight = rcBounds;
		rcHighlight.left = rcLabel.left;
		rcHighlight.right = rcWnd.right;
		break;
	default:
		rcHighlight = rcLabel;
	}


	// Draw the background color
	if( bHighlight )
	{
		pDC->SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));
		pDC->SetBkColor(::GetSysColor(COLOR_HIGHLIGHT));
        pDC->FillRect(rcHighlight, &CBrush(::GetSysColor(COLOR_HIGHLIGHT)));
	}
	else
	{
		CRect rcClient, rcRow = rcItem;
		GetClientRect(&rcClient);
		rcRow.right = rcClient.right;

		COLORREF color = nItem%2 ? m_BackColor : m_LineColor;
		if (m_strHighTag.Contains(sLabel))
			color = m_HighColor;
		pDC->FillRect(rcRow, &CBrush(color));
	}

	// Set clip region
	rcCol.right = rcCol.left + GetColumnWidth(0);
	CRgn rgn;
	rgn.CreateRectRgnIndirect(&rcCol);
	pDC->SelectClipRgn(&rgn);
	rgn.DeleteObject();

	// Draw state icon
	if (lvi.state & LVIS_STATEIMAGEMASK)
	{
		int nImage = ((lvi.state & LVIS_STATEIMAGEMASK)>>12) - 1;
		pImageList = GetImageList(LVSIL_STATE);
		if (pImageList)
		{
			pImageList->Draw(pDC, nImage,
				CPoint(rcCol.left, rcCol.top), ILD_TRANSPARENT);
		}
	}
	
	// Draw normal and overlay icon
	pImageList = GetImageList(LVSIL_SMALL);
	if (pImageList)
	{
		UINT nOvlImageMask=lvi.state & LVIS_OVERLAYMASK;
		pImageList->Draw(pDC, lvi.iImage, 
			CPoint(rcIcon.left, rcIcon.top),
			(bHighlight?ILD_BLEND50:0) | ILD_TRANSPARENT | nOvlImageMask );
	}


	// Draw item label - Column 0
	rcLabel.left += offset/2;
	rcLabel.right -= offset;

	if (m_bMakeShortPath)
	{
		sLabel = rg_makeFilePathShortString(pDC, sLabel, rcLabel.Width());
	}
	pDC->DrawText(sLabel,-1,rcLabel,DT_LEFT | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP 
				| DT_VCENTER | DT_END_ELLIPSIS);


	// Draw labels for remaining columns
	LV_COLUMN lvc;
	lvc.mask = LVCF_FMT | LVCF_WIDTH;

	if( m_nHighlight == 0 )		// Highlight only first column
	{
		pDC->SetTextColor(::GetSysColor(COLOR_WINDOWTEXT));
		pDC->SetBkColor(::GetSysColor(COLOR_WINDOW));
	}
	
	rcBounds.right = rcHighlight.right > rcBounds.right ? rcHighlight.right :
							rcBounds.right;
	rgn.CreateRectRgnIndirect(&rcBounds);
	pDC->SelectClipRgn(&rgn);
				   
	for(int nColumn = 1; GetColumn(nColumn, &lvc); nColumn++)
	{
		rcCol.left = rcCol.right;
		rcCol.right += lvc.cx;

//		Draw the background if needed
//		if( m_nHighlight == HIGHLIGHT_NORMAL )
//			pDC->FillRect(rcCol, &CBrush(::GetSysColor(COLOR_WINDOW)));

		sLabel = GetItemText(nItem, nColumn);
		if (sLabel.GetLength() == 0)
			continue;

		// Get the text justification
		UINT nJustify = DT_LEFT;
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

		rcLabel = rcCol;
		if (nColumn==m_SubImageItem && pImageList)
		{
			int image = (m_SubImageIndexList.Length()>nItem ? m_SubImageIndexList[nItem] : 0);

			UINT nOvlImageMask=lvi.state & LVIS_OVERLAYMASK;
			pImageList->Draw(pDC, image, CPoint(rcLabel.left+offset, rcLabel.top),
									(bHighlight?ILD_BLEND50:0) | ILD_TRANSPARENT | nOvlImageMask );
			
			rcLabel.left += (long)(16+offset/2.0);
		}
		rcLabel.left += offset;
		rcLabel.right -= offset;

		if (m_bMakeShortPath)
		{
			sLabel = rg_makeFilePathShortString(pDC, sLabel, rcLabel.Width());
		}

		pDC->DrawText(sLabel, -1, rcLabel, nJustify | DT_SINGLELINE | 
					DT_NOPREFIX | DT_VCENTER | DT_END_ELLIPSIS);
	}

	// Draw focus rectangle if item has focus
	if (lvi.state & LVIS_FOCUSED && (GetFocus() == this))
		pDC->DrawFocusRect(rcHighlight);

	
	// Restore dc
	pDC->RestoreDC( nSavedDC );

}

void RgColorListCtrl::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct) 
{
	// Get the LOGFONT for the current font.
	LOGFONT lf;
	::ZeroMemory(&lf, sizeof(lf));

	CFont* pFont = GetFont();
	ASSERT_VALID(pFont);
	
	if (pFont) 
		VERIFY(pFont->GetLogFont(&lf));


	int nAdj(m_RowAddheight);
	if (lf.lfHeight < 0) 
		lpMeasureItemStruct->itemHeight = ((-lf.lfHeight+nAdj));
	else 
		lpMeasureItemStruct->itemHeight = ((lf.lfHeight+nAdj));
	m_RowHeight = lpMeasureItemStruct->itemHeight;
}

void RgColorListCtrl::SetColorFullRect(int height)
{
	if (height==-1)
		height=m_RowHeight;

	CRect rc;
	GetClientRect(&rc);
	int iLineCNT = (rc.Height()-height)/height;

	int CNT = this->GetItemCount();
	for (int in=0; in<iLineCNT-CNT; in++)
		InsertItem(CNT+in,_T(""),-1);
}

int RgColorListCtrl::SetListCtrl(int index, RgStringArray& slist, int image)
{
	if (slist.Length()==0)
		return -1;

	int ret;
	int CNT = GetItemCount();
	if (index > CNT-1)
		ret = InsertItem(index, slist[0], image);
	else
	{
		ret = index;
		SetItemText(index, 0, slist[0]);
	}

	for (int in=1; in<slist.Length(); in++)
	{
		SetItemText(index, in, slist[in]);
	}

	return ret;
}

/*
CString NsColorListCtrl::MakeShortString(CDC* pDC, LPCTSTR lpszLong, int nColumnLen)
{
	UcStringArray slist;
	uds_strsplit(lpszLong, slist, '\\');

	int CNT = slist.Length();
	if (CNT<3)
	{
		return uds_makeFilePathShortString(pDC, lpszLong, nColumnLen);
	}
	else
	{
		CString sHead = (slist[0] + "\\");
		CString sTail = (CString("\\") + slist[CNT-1]);
		CString sMid, str;
		for (int in=1; in<CNT-1; in++)
			sMid += ("\\"+slist[in]);

		int head = pDC->GetTextExtent(sHead).cx;
		int tail = pDC->GetTextExtent(sTail).cx;
		str.Format("%s%s%s", sHead, uds_makeFilePathShortString(pDC, sMid.Mid(1), nColumnLen-head-tail), sTail);
		return str;
	}
}
*/

