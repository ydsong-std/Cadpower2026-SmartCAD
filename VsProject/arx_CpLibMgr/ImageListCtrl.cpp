//Zewoang.................(ChangKeun Ahn)

#include "stdafx.h"
#include "ImageListCtrl.h"
#include "DWGImage.h"

HBITMAP ShrinkBitmap (HBITMAP a,WORD bx,WORD by);

CImageListCtrl::CImageListCtrl()
{
	m_bkColor = RGB(128,128,128);
	m_ox = 0;
	m_oy = 0;
	IMAGEHSIZE = 128;
	IMAGEVSIZE = 128;
	IMAGEGAP = 14;
	TEXTHEIGHT = 12;
	MARGIN = 5;
	m_selectIndex = -1;
	H_ITEMCOUNT = 2;
	V_ITEMCOUNT = 2;
	VSCROLLSIZE = 4; // == H_ITEMCOUNT * V_ITEMCOUNT
	m_ItemRect = new CRect[VSCROLLSIZE]; // added by lado
}

CImageListCtrl::~CImageListCtrl()
{
	POSITION POS = m_list.GetHeadPosition();
	while (POS) {
		LISTDATA *LD = m_list.GetNext(POS);
		delete LD;
	}
	if(m_memDC.GetSafeHdc() != NULL) {
		m_memDC.SelectObject(m_pOldBitmap);
		if(m_pBitmap != NULL)
			delete m_pBitmap;
	}
	m_memDC.DeleteDC();

	delete [] m_ItemRect; // added by lado
}

BEGIN_MESSAGE_MAP(CImageListCtrl, CWnd)
	//{{AFX_MSG_MAP(CImageListCtrl)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_HSCROLL()
	ON_WM_VSCROLL()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_MOUSEWHEEL()
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_UPDATELIST_MSG, OnUpdateListMSG)	//-- by iknow... 2003.09.02 --//
END_MESSAGE_MAP()


//-- by iknow... 2003.09.02 --//
LRESULT CImageListCtrl::OnUpdateListMSG(WPARAM wParam, LPARAM lParam)
{
	this->Draw();
	this->Update();
	this->Select(0);
	return 1L;
}

BOOL CImageListCtrl::Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd) 
{
	BARWIDTH = GetSystemMetrics(SM_CXVSCROLL);
	
	// create window
	BOOL ret;
	//static CString className = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW,AfxGetApp()->LoadStandardCursor(IDC_ARROW));
	static CString className = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS,
		AfxGetApp()->LoadStandardCursor(IDC_ARROW)); // modified by lado - for DoubleClick
	ret = CWnd::CreateEx(WS_EX_CLIENTEDGE,className,NULL,dwStyle, 
		rect.left,rect.top,rect.right - rect.left,rect.bottom - rect.top,
		pParentWnd->GetSafeHwnd(),0);
	// init virtual screen
	GetClientRect(m_rcClient);
	CClientDC dc(this);
	if(m_memDC.GetSafeHdc() == NULL) {
		m_memDC.CreateCompatibleDC(&dc);
		if((m_pBitmap = new CBitmap()) == NULL) return FALSE;
		m_pBitmap->CreateCompatibleBitmap(&dc,m_rcClient.Width(),m_rcClient.Height());
		m_pOldBitmap = m_memDC.SelectObject(m_pBitmap);
		//m_memDC.SetBkMode(TRANSPARENT);
	}
	m_memDC.FillSolidRect(&m_rcClient, m_bkColor);

	{ //Set Scroll Info
		ShowScrollBar(SB_VERT);
		SCROLLINFO si;
		si.fMask = SIF_ALL;
		si.nMin = 0;
		si.nMax = 1000;
		si.nPage = 1000;
		si.nPos = 0;
		SetScrollInfo(SB_VERT, &si, TRUE);
	}

	//Calculate Image Size
	//세로 길이에 여백을 빼고 2분을 한다. 
	//문자의 높이와 세로의 이미지 사이의 여백을 뺀다.
	IMAGEVSIZE = (int)(((m_rcClient.Height()-MARGIN*2) / H_ITEMCOUNT) - TEXTHEIGHT - MARGIN/2);
	IMAGEHSIZE = (int)(((m_rcClient.Width()-MARGIN*2) / V_ITEMCOUNT) - MARGIN) - BARWIDTH;
	//////////////////////////////////////////////////////////////
	
	return ret;
}

void CImageListCtrl::ChangeSetting(int nHItemCount, int nVItemCount)
{
	H_ITEMCOUNT = nHItemCount;
	V_ITEMCOUNT = nVItemCount;
	VSCROLLSIZE = nHItemCount * nVItemCount;
	if (m_ItemRect) delete m_ItemRect;
	m_ItemRect = new CRect[VSCROLLSIZE];

	//Calculate Image Size
	//세로 길이에 여백을 빼고 2분을 한다. 
	//문자의 높이와 세로의 이미지 사이의 여백을 뺀다.
	IMAGEVSIZE = (int)(((m_rcClient.Height()-MARGIN*2) / H_ITEMCOUNT) - TEXTHEIGHT - MARGIN/2);
	IMAGEHSIZE = (int)(((m_rcClient.Width()-MARGIN*2) / V_ITEMCOUNT) - MARGIN) - BARWIDTH;
}

void CImageListCtrl::OnPaint() 
{
	CPaintDC dc(this);
	Draw();
	if(m_memDC.GetSafeHdc() != NULL && m_list.GetCount())
		dc.BitBlt(0,0,m_rcClient.Width(),m_rcClient.Height(),&m_memDC,0,0,SRCCOPY);
}

void CImageListCtrl::Draw()
{
	//CPoint point(-m_ox,-m_oy);
	m_memDC.FillSolidRect(&m_rcClient, m_bkColor);
	
	CFont font, *oldfont;
	font.CreateFont(-TEXTHEIGHT, 0, 0, 0, 400, 0, 0, 0, 129, 0, 0, 0, 2, _T("굴림"));	
	m_memDC.SetTextColor(RGB(0, 0, 0));
	m_memDC.SetBkColor(m_bkColor);
	oldfont = m_memDC.SelectObject(&font);
	CGdiObject* oldobj = m_memDC.SelectStockObject(NULL_BRUSH);

	int xIndex = 0, yIndex = 0;
	int xpos, ypos;
	POSITION POS = m_list.GetHeadPosition();
	//int skip = m_startIndex * 2;
	int skip = m_startIndex * H_ITEMCOUNT; // modified by lado

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; i<skip && POS; i++) m_list.GetNext(POS);
	CRect selRect;
	selRect.SetRectEmpty();
	//for (i=0; i<4; i++) m_ItemRect[i].SetRectEmpty();
	for (i=0; i<VSCROLLSIZE; i++) m_ItemRect[i].SetRectEmpty(); // modified by lado
	while (POS) {
		LISTDATA *LD = m_list.GetNext(POS);
		xpos = MARGIN + IMAGEGAP * xIndex + IMAGEHSIZE * xIndex ;
		ypos = MARGIN + IMAGEGAP * yIndex + IMAGEVSIZE * yIndex ; //- m_oy;
		if (yIndex) ypos += (int)(MARGIN/2);
		DWORD dwFormat = DT_END_ELLIPSIS | DT_CENTER | DT_VCENTER | DT_SINGLELINE;
	
		CRect rect;
		m_ItemRect[xIndex + yIndex*H_ITEMCOUNT].SetRect(xpos, ypos, xpos+IMAGEHSIZE, ypos+IMAGEVSIZE);
		//rect.SetRect(xpos, ypos, xpos+IMAGEHSIZE, ypos+IMAGEVSIZE);
		//m_memDC.Rectangle(rect);

		CRect ImageRect;
		//ImageRect.SetRect(0, 0, IMAGEHSIZE, IMAGEVSIZE);
		// begin-lado
		if (IMAGEHSIZE < 180) ImageRect.SetRect(0, 0, 180, 180);
		else ImageRect.SetRect(0, 0, IMAGEHSIZE, IMAGEVSIZE);
		// end-lado
		CDwgImage DWG;
		HBITMAP hBitmap=NULL;
		DWG.LoadDwgBitmap(LD->ImageName, hBitmap, ImageRect);
		if (hBitmap) {
//-- by iknow... 2003.12.22 --//
//	CDwgImage - 반복 동작에서 GDI 미해제로 인해 잦은 다운 문제 발생 1
			CPoint pt(xpos, ypos);
			CSize size(IMAGEHSIZE, IMAGEVSIZE);
			if (IMAGEHSIZE < 180) {
				HBITMAP hNewBmp = ShrinkBitmap (hBitmap, IMAGEHSIZE, IMAGEVSIZE);
				::DeleteObject(hBitmap);
				m_memDC.DrawState(pt, size, hNewBmp, DST_BITMAP|DSS_NORMAL);
				::DeleteObject(hNewBmp);
			} else {
				hBitmap = ShrinkBitmap (hBitmap, IMAGEHSIZE, IMAGEVSIZE);
				m_memDC.DrawState(pt, size, hBitmap, DST_BITMAP|DSS_NORMAL);
				::DeleteObject(hBitmap);
			}
//			if (IMAGEHSIZE < 180)
//				hBitmap = ShrinkBitmap (hBitmap, IMAGEHSIZE, IMAGEVSIZE); // added by lado
//			CPoint pt(xpos, ypos);
//			CSize size(IMAGEHSIZE, IMAGEVSIZE);
//			m_memDC.DrawState(pt, size, hBitmap, DST_BITMAP|DSS_NORMAL);
//			::DeleteObject(hBitmap);
		}

		//선택된 영역의 계산
		if (m_selectIndex == (xIndex + yIndex*H_ITEMCOUNT))
			selRect = m_ItemRect[xIndex + yIndex*H_ITEMCOUNT];

		//Calculate Text Area
		rect.SetRect(xpos, ypos+IMAGEVSIZE, xpos+IMAGEHSIZE, ypos+IMAGEVSIZE+TEXTHEIGHT);
		
		if (m_selectIndex == (xIndex + yIndex*H_ITEMCOUNT)) 
			selRect.bottom = rect.bottom; 

	//	CString TITLE = GetTitleName(LD->ImageName);
		CString TITLE = LD->ImageTitle; // modified by lado
		m_memDC.DrawText(TITLE,	TITLE.GetLength(),	&rect, dwFormat);
		xIndex++;
		if (xIndex == H_ITEMCOUNT) {
			xIndex = 0;
			yIndex++;
			if (yIndex == V_ITEMCOUNT) break; 
		}
	}

	//선택 효과 ........... 색상을 더한다.
	if (!selRect.IsRectEmpty()) {
		//그릴 메모리를 준비한다.
		CDC dc;
		dc.CreateCompatibleDC(&m_memDC);

		BYTE *pData;
		BITMAPINFO BmpInfo;
		BmpInfo.bmiHeader.biSize          = sizeof(BITMAPINFOHEADER);
		BmpInfo.bmiHeader.biWidth         = selRect.Width();
		BmpInfo.bmiHeader.biHeight        = selRect.Height();
		BmpInfo.bmiHeader.biPlanes        = 1;
		BmpInfo.bmiHeader.biBitCount      = 24;
		BmpInfo.bmiHeader.biCompression   = BI_RGB;
		BmpInfo.bmiHeader.biSizeImage     = 0;
		BmpInfo.bmiHeader.biXPelsPerMeter = 0;
		BmpInfo.bmiHeader.biYPelsPerMeter = 0;
		BmpInfo.bmiHeader.biClrUsed    = 0;
		BmpInfo.bmiHeader.biClrImportant  = 0;

		//그리기 위한 Bitmap를 준비한다.
		HBITMAP hBmp = ::CreateDIBSection(dc.m_hDC, &BmpInfo, DIB_RGB_COLORS, (VOID **)&pData, 0, 0);
		HGDIOBJ OldObj = ::SelectObject(dc.m_hDC, hBmp);

		//원판에서 해당 영역을 복사한다.
		dc.BitBlt(0, 0, selRect.Width(), selRect.Height(), 
			&m_memDC, selRect.left, selRect.top, SRCCOPY); 

		//원판 이미지에 옅은 파란색을 더한다.
		CDwgImage img;
		img.Image_AddColor(RGB(64, 64, 128), selRect.Width(), selRect.Height(), pData);

		//다시 원판에 입힌다.
		m_memDC.BitBlt(selRect.left, selRect.top, selRect.Width(), selRect.Height(), 
			&dc, 0, 0, SRCCOPY); 

		::SelectObject(dc.m_hDC, OldObj);
		dc.DeleteDC();
		::DeleteObject(hBmp);
	}

	m_memDC.SelectObject(oldobj);
	m_memDC.SelectObject(oldfont);
	font.DeleteObject();
}

void CImageListCtrl::Add(CString ImageName, CString ImageTitle, const HBITMAP hBitmap)
{
	m_startIndex = 0;

	LISTDATA *LD=NULL;
	LD = new LISTDATA;
	LD->ImageName = ImageName;
	LD->ImageTitle = ImageTitle;
	LD->hBmp = hBitmap;
	m_list.AddTail(LD);

	SetScrollBarInfo();
}

void CImageListCtrl::SetBkColor(COLORREF color)
{
	m_bkColor = color;
}

BOOL CImageListCtrl::OnEraseBkgnd(CDC* pDC) 
{
	CRect rect;
	GetClientRect(rect);
	pDC->SetBkColor(m_bkColor);
	pDC->FillSolidRect(&rect, m_bkColor);
	return CWnd::OnEraseBkgnd(pDC);
}
/*
CString CImageListCtrl::GetTitleName(CString filename)
{
	char Drive[_MAX_DRIVE];
	char Path[_MAX_PATH];
	char Filename[_MAX_FNAME];
	char Ext[_MAX_EXT];
	_splitpath(filename, Drive, Path, Filename, Ext);
	return Filename;
}
*/
void CImageListCtrl::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	/*int nSmall = 1;
	int nLarge = 20;

	if(pScrollBar == GetScrollBarCtrl(SB_HORZ))
	{
		if(nSBCode == SB_LEFT || nSBCode == SB_LINELEFT)
			m_ox -= nSmall;
		if(nSBCode == SB_PAGELEFT)
			m_ox -= nLarge;
		if(nSBCode == SB_RIGHT || nSBCode == SB_LINERIGHT)
			m_ox += nSmall;
		if(nSBCode == SB_PAGERIGHT)
			m_ox += nLarge;
		if(nSBCode == SB_THUMBPOSITION)
			m_ox = (int)nPos;
		if(nSBCode == SB_THUMBTRACK)
			m_ox = (int)nPos;
		if (m_ox<0)
			m_ox = 0;
		//if (m_ox>image_size.cx - m_rcClient.Width())
		//	m_ox = image_size.cx - m_rcClient.Width();
		SetScrollPos(SB_HORZ, m_ox, TRUE);
		Draw();
	}*/
}

void CImageListCtrl::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	if (m_list.GetCount() < (H_ITEMCOUNT*V_ITEMCOUNT+1)) return;
	int nSmall = 1;
	int nLarge = V_ITEMCOUNT;

	int oldIndex = m_startIndex;
	if(pScrollBar == GetScrollBarCtrl(SB_VERT)) {
		SCROLLINFO si;
		GetScrollInfo(SB_VERT, &si);

		if(nSBCode == SB_TOP || nSBCode == SB_LINEUP) 
			m_startIndex -= nSmall;
		if(nSBCode == SB_PAGEUP) 
			m_startIndex -= nLarge;
		
		if(nSBCode == SB_BOTTOM || nSBCode == SB_LINEDOWN) 
			m_startIndex += nSmall;
		if(nSBCode == SB_PAGEDOWN)
			m_startIndex += nLarge;
		if(nSBCode == SB_THUMBPOSITION)
			m_startIndex = (int)nPos;
		if(nSBCode == SB_THUMBTRACK)
			m_startIndex = (int)nPos;
		if (m_startIndex<0)	m_startIndex = 0;
		if (m_startIndex > si.nMax) m_startIndex = si.nMax;
		if (oldIndex != m_startIndex) {
			SetScrollPos(SB_VERT, m_startIndex, TRUE);
			//Invalidate();
			Draw();
			Update();
			NMHDR hdr;
			hdr.hwndFrom = m_hWnd;
			hdr.idFrom = m_selectIndex;
			hdr.code = NM_CLICK;
			GetParent()->SendMessage(WM_NOTIFY, 0, (LPARAM)&hdr);
		}
	}
}

int CImageListCtrl::GetSelIndex()
{
	return (m_selectIndex + m_startIndex*H_ITEMCOUNT);
} // added by lado

void CImageListCtrl::Select(int index)
{
	//m_selectIndex = index;
	m_startIndex = index/H_ITEMCOUNT;
	m_selectIndex = index%H_ITEMCOUNT; // modified by lado

	SetScrollPos(SB_VERT, m_startIndex, TRUE); // added by lado

	if(m_memDC.GetSafeHdc() != NULL && m_list.GetCount()) {
		Draw();
		Update();

		NMHDR hdr;
		hdr.hwndFrom = m_hWnd;
		hdr.idFrom = m_selectIndex;
		hdr.code = NM_CLICK;
		GetParent()->SendMessage(WM_NOTIFY, 0, (LPARAM)&hdr);
	}
}

BOOL CImageListCtrl::Select(CString Name)
{
	POSITION POS = m_list.GetHeadPosition();
	int count = 0;
	while (POS) {
		LISTDATA *LD = m_list.GetNext(POS);
		if (!Name.CompareNoCase(LD->ImageName)) {
			m_startIndex = count/H_ITEMCOUNT;
			m_selectIndex = count - m_startIndex * H_ITEMCOUNT;

			SetScrollPos(SB_VERT, m_startIndex, TRUE); // added by lado

			Draw();
			Update();
			NMHDR hdr;
			hdr.hwndFrom = m_hWnd;
			hdr.idFrom = m_selectIndex;
			hdr.code = NM_CLICK;
			GetParent()->SendMessage(WM_NOTIFY, 0, (LPARAM)&hdr);
			SCROLLINFO si;
			GetScrollInfo(SB_VERT, &si);
			si.nPos = m_startIndex;
			SetScrollInfo(SB_VERT, &si, TRUE);
			return TRUE;
		}
		count++;
	}
	/*int count = m_list.GetCount();
	POSITION POS = m_list.GetHeadPosition();
	int start = 0, end=H_ITEMCOUNT*V_ITEMCOUNT;
	if (start == end) return FALSE;
	while (start < count && POS) {
		for (int i=start; i<end && POS; i++) {
			LISTDATA *LD = m_list.GetNext(POS);
			if (!Name.CompareNoCase(LD->ImageName)) {
				m_startIndex = start/(H_ITEMCOUNT*V_ITEMCOUNT);
				m_selectIndex = i - start;
				Draw();
				Update();
				NMHDR hdr;
				hdr.hwndFrom = m_hWnd;
				hdr.idFrom = m_selectIndex;
				hdr.code = NM_CLICK;
				GetParent()->SendMessage(WM_NOTIFY, 0, (LPARAM)&hdr);
				SCROLLINFO si;
				GetScrollInfo(SB_VERT, &si);
				si.nPos = m_startIndex;
				SetScrollInfo(SB_VERT, &si, TRUE);
				return TRUE;
			}
		}
		start = end+1;
		end = start+H_ITEMCOUNT*V_ITEMCOUNT;
	}*/
	return FALSE;
}

void CImageListCtrl::OnLButtonDown(UINT nFlags, CPoint point) 
{
	CWnd::OnLButtonDown(nFlags, point);
	if(m_memDC.GetSafeHdc() != NULL && m_list.GetCount()) {
		//for (int i=0; i<4; i++) {
		for (int i=0; i<VSCROLLSIZE; i++) { // modified by lado
			if (!m_ItemRect[i].IsRectEmpty() && m_ItemRect[i].PtInRect(point)) {
				m_selectIndex = i;
				Draw();
				Update();
				NMHDR hdr;
				hdr.hwndFrom = m_hWnd;
				hdr.idFrom = m_selectIndex;
				hdr.code = NM_CLICK;
				GetParent()->SendMessage(WM_NOTIFY, 0, (LPARAM)&hdr);
			}
		}
	}
	SetFocus(); // added by lado - 이걸 해야 wheel이 먹는다.
}

void CImageListCtrl::Update()
{
	CClientDC dc(this);
	if(m_memDC.GetSafeHdc() != NULL)
		dc.BitBlt(0,0,m_rcClient.Width(),m_rcClient.Height(),&m_memDC,0,0,SRCCOPY);
}

CString CImageListCtrl::GetFileName(int index)
{
	POSITION POS = m_list.GetHeadPosition();
	//int skip = m_startIndex * 2;
	int skip = m_startIndex * H_ITEMCOUNT; // modified by lado

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; i<skip && POS; i++) m_list.GetNext(POS);
	i = 0;
	CString filename;
	while (POS) {
		LISTDATA *LD = m_list.GetNext(POS);
		if (i == index && !m_ItemRect[i].IsRectEmpty()) {
			filename = LD->ImageName;
			break;
		}
		i++;
	}
	return filename;
}

CString CImageListCtrl::GetTitleName(int index)
{
	POSITION POS = m_list.GetHeadPosition();
	//int skip = m_startIndex * 2;
	int skip = m_startIndex * H_ITEMCOUNT; // modified by lado

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; i<skip && POS; i++) m_list.GetNext(POS);
	i = 0;
	CString titlename;
	while (POS) {
		LISTDATA *LD = m_list.GetNext(POS);
		if (i == index && !m_ItemRect[i].IsRectEmpty()) {
			titlename = LD->ImageTitle;
			break;
		}
		i++;
	}
	return titlename;
}

void CImageListCtrl::RemoveAll()
{
	m_list.RemoveAll();
}

void CImageListCtrl::Sort()
{
	POSITION pos1 = m_list.GetHeadPosition(), pos2, minpos, setpos1, setpos2;
	LISTDATA *LD1, *LD2;
	CString str1, str2;
	while (pos1) {
		setpos1 = pos1;
		LD1 = m_list.GetNext(pos1);
		str1 = LD1->ImageName;
		str1.MakeUpper();
		minpos = setpos1;
		pos2 = pos1;
		while (pos2) {
			setpos2 = pos2;
			LD2 = m_list.GetNext(pos2);
			str2 = LD2->ImageName;
			str2.MakeUpper();
			if (str1.Compare(str2) > 0) {
				str1 = str2;
				minpos = setpos2;
			}
		}
		if (setpos1 == minpos) continue;
		//SWAP
		setpos2 = minpos;
		LD1 = m_list.GetNext(minpos);
		minpos = setpos1;
		LD2 = m_list.GetNext(minpos);

		{
			CString tempString;
			HBITMAP tempBmp;
			tempString = LD1->ImageName;
			tempBmp = LD1->hBmp;
			LD1->ImageName = LD2->ImageName;
			LD1->hBmp = LD2->hBmp;
			LD2->ImageName = tempString;
			LD2->hBmp = tempBmp;
			tempString = LD1->ImageTitle; // added by lado
			LD1->ImageTitle = LD2->ImageTitle; // added by lado
			LD2->ImageTitle = tempString; // added by lado
		}
		//CStringList일 경우 다음이 해당
		//m_list.SetAt(setpos1, LD2);
		//m_list.SetAt(setpos2, LD1);
    }
}

void CImageListCtrl::Remove(CString ImageName)
{
	POSITION POS = m_list.GetHeadPosition(), rPOS;
	LISTDATA *LD=NULL;
	while (POS) {
		rPOS = POS;
		LD = m_list.GetNext(POS);
		if (!ImageName.CompareNoCase(LD->ImageName)) {
			m_list.RemoveAt(rPOS);
			delete LD;
			break;
		}
	}
	SetScrollBarInfo();
	if (POS) m_list.GetPrev(POS);
	else POS = m_list.GetTailPosition();
	if (!POS) POS = m_list.GetHeadPosition();
	if (!POS) {//아이템이 없다면.
		Draw();
		Update();
		return;
	}
	
	LD = m_list.GetNext(POS);
	Select(LD->ImageName);
}

void CImageListCtrl::SetScrollBarInfo()
{
	int ItemCount;
	SCROLLINFO si;
	si.fMask = SIF_ALL;
	si.nPos = 0;
	si.nMin = 0;
	if ((ItemCount = m_list.GetCount()) > H_ITEMCOUNT * V_ITEMCOUNT) {
		int nPos = 0;
		int rem=0,mod=0;//초기화작업 
		mod=ItemCount/H_ITEMCOUNT;
		rem=ItemCount%H_ITEMCOUNT;//나머지구하기..
		if (ItemCount > H_ITEMCOUNT) mod -= 1;
		if (rem) mod++;
		si.nMax = mod;
		si.nPage = V_ITEMCOUNT;
	} else {
		si.nMax = 1000;
		si.nPage = 1000;
	}
	SetScrollInfo(SB_VERT, &si, TRUE);
}

void CImageListCtrl::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	CWnd::OnLButtonDblClk(nFlags, point);

	if(m_memDC.GetSafeHdc() != NULL && m_list.GetCount()) {
		for (int i=0; i<VSCROLLSIZE; i++) {
			if (!m_ItemRect[i].IsRectEmpty() && m_ItemRect[i].PtInRect(point)) {
				m_selectIndex = i;

				Draw();
				Update();
				break;
			}
		}

		NMHDR hdr;
		hdr.hwndFrom = m_hWnd;
		hdr.idFrom = m_selectIndex;
		hdr.code = NM_DBLCLK;
		GetParent()->SendMessage(WM_NOTIFY, 0, (LPARAM)&hdr);
	}

	SetFocus();
} // added by lado

BOOL CImageListCtrl::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	BOOL bUp = TRUE;
    int nDelta = zDelta;

    if (zDelta < 0) {
        bUp = FALSE;
        nDelta = -nDelta;
    }

    UINT nWheelScrollLines;
    ::SystemParametersInfo(SPI_GETWHEELSCROLLLINES, 0, &nWheelScrollLines, 0);

    if (nWheelScrollLines == WHEEL_PAGESCROLL) {
        SendMessage(WM_VSCROLL, MAKEWPARAM (bUp ? SB_PAGEUP : SB_PAGEDOWN, 0), 0);
    }
    else {
        int nLines = (nDelta * nWheelScrollLines) / WHEEL_DELTA;
        while (nLines--)
            SendMessage(WM_VSCROLL, MAKEWPARAM (bUp ? SB_LINEUP : SB_LINEDOWN, 0), 0);
    }

	return TRUE;
} // added by lado

