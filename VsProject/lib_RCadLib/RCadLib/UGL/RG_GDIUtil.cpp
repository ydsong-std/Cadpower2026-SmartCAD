#include "stdafx.h"
//#include "RG_GDIUtil.h"

//--- 화일로 부터 Image를 Load해서 bmp에 저장한다.
//    filename : load할 bitmap file
//	  tWidth   : bitmap width, -1이면 실제값
//	  tHeight   : bitmap height, -1이면 실제값
//

BOOL rg_loadBitmap(CString filename, CBitmap& bmp, int tWidth, int tHeight)
{
	HBITMAP hbitmap;
	hbitmap = (HBITMAP)::LoadImage(AfxGetInstanceHandle(), filename,
		IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE|LR_CREATEDIBSECTION);
	if (hbitmap == NULL)
		return false;


	BITMAP bm;
	::GetObject(hbitmap, sizeof(BITMAP), &bm);
	int nWidth = bm.bmWidth;
	int nHeight = bm.bmHeight;
	if (tWidth==-1) tWidth = nWidth;
	if (tHeight==-1) tHeight = nHeight;


	CDC dc, dcMem1, dcMem2;
	CWindowDC screenDC(NULL);
	if (!bmp.CreateCompatibleBitmap(&screenDC, nWidth, nHeight) || !dc.CreateCompatibleDC(NULL)
		|| !dcMem1.CreateCompatibleDC(&dc) || !dcMem2.CreateCompatibleDC(&dc))
	{
		::DeleteObject(hbitmap);
		return false;
	}

	::SelectObject(dcMem1.m_hDC, hbitmap);
	dcMem2.SelectObject(&bmp);
	dcMem2.StretchBlt(0, 0, tWidth, tHeight,			// target size
					  &dcMem1, 
					  0, 0, bm.bmWidth, bm.bmHeight,	// source size
					  SRCCOPY);

	dcMem1.DeleteDC();
	dcMem2.DeleteDC();
	::DeleteObject(hbitmap);

	return true;
}

// bitmap Load 간단한 방법
//
//BOOL LoadFileBitmap(CBitmap* pBmp, LPCTSTR szFilename)
//{
//   pBmp->DeleteObject();
//   return pBmp->Attach(LoadImage(NULL, szFilename, IMAGE_BITMAP, 0, 0,
//                      LR_LOADFROMFILE | LR_DEFAULTSIZE));
//}

//--- ImageList로 부터 Bimap을 읽어서 bmp에 저장한다.
//    imglist  : ImageList pointer
//	  nIndex   : Image index
//    width	   : 읽어들일 width
//	  height   : 읽어들일 height
//

BOOL rg_getBitmapFromImageList(CDC* pDC, CImageList *imglist, int nIndex, int width, int height, CBitmap &bmp)
{
	HICON hIcon = imglist->ExtractIcon(nIndex);
	COLORREF bkColor = GetSysColor(COLOR_3DFACE);
	BOOL ret = rg_getBitmapFromIcon(pDC, hIcon, width, height, bkColor, bmp);
	::DestroyIcon(hIcon);
	return ret;
}


//--- 아이콘을 이용해서 비트맵을 만든다.
// bkColor : GetSysColor(COLOR_3DFACE)
//

BOOL rg_getBitmapFromIcon(CDC* pDC, HICON hIcon, int width, int height, COLORREF bkColor, CBitmap &bmp)
{
	CDC dc;
	dc.CreateCompatibleDC(pDC);
	bmp.CreateCompatibleBitmap(pDC,width,height);
	CBitmap* pOldBmp = dc.SelectObject(&bmp);
	CBrush brush ;
	brush.CreateSolidBrush(bkColor);	// GetSysColor(COLOR_3DFACE);
	::DrawIconEx(
		dc.GetSafeHdc(),
		0,
		0,
		hIcon,
		width,
		height,
		0,
		(HBRUSH)brush,
		DI_NORMAL
		);
	dc.SelectObject( pOldBmp );
	dc.DeleteDC();
	return(TRUE);
}


//--- ImageList로 부터 이미지를 읽어서 pButton에 SetBitmap(..)을 한다.
//    pImageList : ImageList pointer
//    width	     : 읽어들일 width
//	  height     : 읽어들일 height
//    bmp		 : 읽어들인 bitmap
//

BOOL rg_setBitmap(CButton* pButton, CImageList* pImageList, int index, int width, int height, CBitmap& bmp)
{
	if (!pButton)
		return false;
	BOOL ret = false;
	CDC *pDC = pButton->GetDC();
	if (rg_getBitmapFromImageList(pDC, pImageList, index, width, height, bmp))
	{
		pButton->SetBitmap((HBITMAP)bmp);
		ret = true;
	}
	pButton->ReleaseDC(pDC);
	return ret;
}

//--- ImageList로 부터 이미지를 읽어서 pStatic SetBitmap(..)을 한다.
//

BOOL rg_setBitmap(CStatic* pStatic, CImageList* pImageList, int index, int width, int height, CBitmap& bmp)
{
	if (!pStatic)
		return false;
	BOOL ret = false;
	CDC *pDC = pStatic->GetDC();
	if (rg_getBitmapFromImageList(pDC, pImageList, index, width, height, bmp))
	{
		pStatic->SetBitmap((HBITMAP)bmp);
		ret = true;
	}
	pStatic->ReleaseDC(pDC);
	return ret;
}

//--- Bitmap의 크기를 구한다.
//

BOOL rg_getBitmapSize(CBitmap& bmp, int& width, int& height)
{
	BITMAP bitmap;
	bmp.GetBitmap(&bitmap);
	width = bitmap.bmWidth;
	height = bitmap.bmHeight;
	return true;
}


BOOL rg_drawBitmap(CDC* pDC, HBITMAP hBmp, int x, int y, int width, int height)
{
	BITMAP bm;
	GetObject(hBmp, sizeof(bm), &bm);
	HDC hMemdc=CreateCompatibleDC(pDC->m_hDC);
	if (!hMemdc)
		return false;

	HBITMAP hOldBmp=(HBITMAP)SelectObject(hMemdc,hBmp);
	if (hOldBmp)
	{
		if (width==-1 && height==-1)
		{
			BitBlt(pDC->m_hDC,x,y,bm.bmWidth,bm.bmHeight,hMemdc,0,0,SRCCOPY);
		}
		else
		{
			width  = (width==-1  ? bm.bmHeight : width);
			height = (height==-1 ? bm.bmHeight : height);

			StretchBlt(pDC->m_hDC, x, y, width, height,		// target size
					   hMemdc,
					   0, 0, bm.bmWidth, bm.bmHeight,		// source size
					   SRCCOPY); 
		}

		SelectObject(hMemdc,hOldBmp);
		DeleteDC(hMemdc);
		DeleteObject(hOldBmp);
		return TRUE;
	}
	else
		DeleteDC(hMemdc);
	return false;
}



void rg_drawTransparent(CDC * pDC, HBITMAP hBmp, int x, int y, int nWidth, int nHeight, COLORREF crColour)
{
	COLORREF crOldBack = pDC->SetBkColor(RGB(255,255,255));
	COLORREF crOldText = pDC->SetTextColor(RGB(0,0,0));
	CDC dcImage, dcTrans;

	if (nWidth==-1 || nHeight==-1)
	{
		BITMAP bm;
		GetObject(hBmp, sizeof(bm), &bm);
		nWidth  = (nWidth==-1  ? bm.bmWidth : nWidth);
		nHeight = (nHeight==-1 ? bm.bmHeight : nHeight);
	}

	// Create two memory dcs for the image and the mask
	dcImage.CreateCompatibleDC(pDC);
	dcTrans.CreateCompatibleDC(pDC);

	// Select the image into the appropriate dc
	HBITMAP hOldBmp=(HBITMAP)SelectObject(dcImage.m_hDC, hBmp);

	// Create the mask bitmap
	CBitmap bitmapTrans;
	bitmapTrans.CreateBitmap(nWidth, nHeight, 1, 1, NULL);

	// Select the mask bitmap into the appropriate dc
	CBitmap* pOldBitmapTrans = dcTrans.SelectObject(&bitmapTrans);

	// Build mask based on transparent colour
	dcImage.SetBkColor(crColour);
	dcTrans.BitBlt(0, 0, nWidth, nHeight, &dcImage, 0, 0, SRCCOPY);

	// Do the work - True Mask method - cool if not actual display
	pDC->BitBlt(x, y, nWidth, nHeight, &dcImage, 0, 0, SRCINVERT);
	pDC->BitBlt(x, y, nWidth, nHeight, &dcTrans, 0, 0, SRCAND);
	pDC->BitBlt(x, y, nWidth, nHeight, &dcImage, 0, 0, SRCINVERT);

	// Restore settings
	SelectObject(dcImage.m_hDC, hOldBmp);
	dcTrans.SelectObject(pOldBitmapTrans);
	pDC->SetBkColor(crOldBack);
	pDC->SetTextColor(crOldText);
}


//--- Static의 Rect에 선택했다는 표시를 한다.

BOOL rg_setWndSelected(CWnd* pParent, CWnd* pWnd, BOOL bHigh)
{
	if (!pWnd || !pParent || !pParent->m_hWnd)
		return false;

	CRect rc;
	pWnd->GetWindowRect(&rc);
	pParent->ScreenToClient(&rc);

	if (bHigh)
	{
		CDC* pDC = pParent->GetDC();

		CPen pen;
		pen.CreatePen(PS_SOLID, 1, RGB(255,0,0));
		CPen *oldPen = pDC->SelectObject(&pen);

		rc.InflateRect(1,1);
		pDC->MoveTo(rc.left, rc.top);
		pDC->LineTo(rc.right, rc.top);
		pDC->LineTo(rc.right, rc.bottom);
		pDC->LineTo(rc.left, rc.bottom);
		pDC->LineTo(rc.left, rc.top);

		pDC->SelectObject(oldPen);
		oldPen->DeleteObject();

		pParent->ReleaseDC(pDC);
	}
	else
	{
		rc.InflateRect(2,2);
		pParent->InvalidateRect(rc);
	}

	return true;
}


//--- 해당하는 서브메뉴를 찾는다.

CMenu* rg_GetSubMenu(CMenu& menu, LPCTSTR lpsName)
{
	CString str;
	int CNT = menu.GetMenuItemCount();
	CMenu* pPopup = NULL;
	for (int in=0; in<CNT; in++)
	{
		menu.GetMenuString(in, str, MF_BYPOSITION);
		if (str.CompareNoCase(lpsName)==0)
		{
			pPopup = menu.GetSubMenu(in);
			return pPopup;
		}
	}
	return NULL;
}

//--- ToolBar를 만든다.

BOOL rg_MakeToolBar(CToolBar* pToolBar, CWnd* pMainWnd, int idRMenu)
{
	if (!pToolBar->CreateEx(pMainWnd, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
						| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC,CRect(2,2,2,2))  ||
		!pToolBar->LoadToolBar(idRMenu))
	{
		TRACE0(_T("Failed to create toolbar\n"));
		return false;
	}
	pToolBar->EnableDocking(CBRS_ALIGN_ANY);
	return true;
}

//--- True color ToolBar를 만든다.
//    idRMenu : ToolBar Id
//    idHotbmp : TrueColor Bitmap Id
//

BOOL rg_MakeHotToolBar(CToolBar* pToolBar, CWnd* pMainWnd, int idRMenu, int bx, int by, int idHotbmp, int idColdbmp, COLORREF maskColr)
{
	if (!rg_MakeToolBar(pToolBar, pMainWnd, idRMenu))
		return false;
	if (idHotbmp==-1)
		return true;

	CBitmap	bmpHot, bmpCold, *pCold=NULL;
	bmpHot.LoadBitmap(idHotbmp);
	if (idColdbmp!=-1)
	{
		bmpCold.LoadBitmap(idColdbmp);
		pCold = &bmpCold;
	}
	return rg_MakeHotToolBar(pToolBar, bx, by, &bmpHot, pCold, maskColr);
}

//--- True color ToolBar를 만든다.
//

BOOL rg_MakeHotToolBar(CToolBar* pToolBar, int bx, int by, CBitmap* pBmpHot, CBitmap* pBmpCold, COLORREF maskColr)
{
	// HotToolBar에 사용되는 image를 관리한다.
	ASSERT(pBmpHot);

	int width, height, num;
	rg_getBitmapSize(*pBmpHot, width, height);
	num = width/bx;

	CImageList	imageList;
	imageList.Create(bx, by, ILC_COLORDDB|ILC_MASK, num, 1);
	imageList.Add(pBmpHot, maskColr);
	pToolBar->SendMessage(TB_SETHOTIMAGELIST, 0, (LPARAM)imageList.m_hImageList);

	if (pBmpCold==NULL)
	{
		pToolBar->SendMessage(TB_SETIMAGELIST, 0, (LPARAM)imageList.m_hImageList);
//		pBmpHot->Detach();
	}
	else
	{
//		bitmap.Detach();
//		bitmap.LoadBitmap(idColdbmp);

		imageList.Detach();
		imageList.Create(bx, by, ILC_COLORDDB|ILC_MASK, num, 1);
		imageList.Add(pBmpCold, maskColr);
		pToolBar->SendMessage(TB_SETIMAGELIST, 0, (LPARAM)imageList.m_hImageList);
//		bitmap.Detach();
	}
	imageList.Detach();

	return true;
}


void rg_DrawGradient(CDC* pDC, CRect rect, COLORREF start, COLORREF end, BOOL bHorz, int nShift)
{
    int nSteps = 1 << nShift;
	COLORREF clrCptnLeft = start;
	COLORREF clrCptnRight = end;

    for (int i = 0; i < nSteps; i++)
    {
        // do a little alpha blending
        int nR = (GetRValue(clrCptnLeft) * (nSteps - i) +
                  GetRValue(clrCptnRight) * i) >> nShift;
        int nG = (GetGValue(clrCptnLeft) * (nSteps - i) +
                  GetGValue(clrCptnRight) * i) >> nShift;
        int nB = (GetBValue(clrCptnLeft) * (nSteps - i) +
                  GetBValue(clrCptnRight) * i) >> nShift;

        COLORREF cr = RGB(nR, nG, nB);

        // then paint with the resulting color
        CRect r2 = rect;
        if (bHorz)
        {
            r2.bottom = rect.bottom - 
                ((i * rect.Height()) >> nShift);
            r2.top = rect.bottom - 
                (((i + 1) * rect.Height()) >> nShift);
            if (r2.Height() > 0)
                pDC->FillSolidRect(r2, cr);
        }
        else
        {
            r2.left = rect.left + 
                ((i * rect.Width()) >> nShift);
            r2.right = rect.left + 
                (((i + 1) * rect.Width()) >> nShift);
            if (r2.Width() > 0)
                pDC->FillSolidRect(r2, cr);
        }
    }
}


void rg_DrawRect(CDC* pDC, CPoint min, CPoint max, COLORREF color)
{
	CPoint p1 = min;
	CPoint p2 = CPoint(max.x, min.y);
	CPoint p3 = max;
	CPoint p4 = CPoint(min.x, max.y);

	CPen newPen;
	newPen.CreatePen(PS_SOLID, 1, color);
	CPen *oPen = pDC->SelectObject(&newPen);

    pDC->MoveTo(p1);
    pDC->LineTo(p2);
    pDC->LineTo(p3);
    pDC->LineTo(p4);
    pDC->LineTo(p1);

    pDC->SelectObject(oPen);
}


void rg_DrawLine(CDC* pDC, CPoint ps, CPoint pe, COLORREF color)
{
	CPen newPen;
	newPen.CreatePen(PS_SOLID, 1, color);
	CPen *oPen = pDC->SelectObject(&newPen);

    pDC->MoveTo(ps);
    pDC->LineTo(pe);

    pDC->SelectObject(oPen);
}


void rg_FillRgn(CDC* pDC, CPoint p1, CPoint p2, CPoint p3, COLORREF color)
{
	CPoint points[3];
	points[0] = p1;
	points[1] = p2;
	points[2] = p3;

	CRgn rgn;
	if (rgn.CreatePolygonRgn(points, 3, WINDING))
	{
		pDC->FillRgn(&rgn, &CBrush(color));
	}
}

/*--- 외곽부분 모서리 둥글게 처리 
        p4       p3
          +------+       -------
          |      |  =>  |       |
          +------+       -------
        p1       p2 
*/

void rg_DrawRoundPixel(CDC* pDC, COLORREF col, CPoint p1, CPoint p2, CPoint p3, CPoint p4)
{
	pDC->SetPixel(p1.x, p1.y-1, col);
	pDC->SetPixel(p1.x, p1.y-2, col);
	pDC->SetPixel(p1.x+1, p1.y-1, col);
	//
	pDC->SetPixel(p2.x-1, p2.y-1, col);
	pDC->SetPixel(p2.x-1, p2.y-2, col);
	pDC->SetPixel(p2.x-2, p2.y-1, col);
	//
	pDC->SetPixel(p3.x-1, p4.y, col);
	pDC->SetPixel(p3.x-1, p4.y+1, col);
	pDC->SetPixel(p3.x-2, p4.y, col);
	//
	pDC->SetPixel(p4.x, p4.y, col);
	pDC->SetPixel(p4.x, p4.y+1, col);
	pDC->SetPixel(p4.x+1, p4.y, col);
}


void rg_DrawRoundPixel(CDC* pDC, COLORREF col, CRect rc)
{
	CPoint p1 = CPoint(rc.left, rc.bottom);
	CPoint p2 = CPoint(rc.right, rc.bottom);
	CPoint p3 = CPoint(rc.right, rc.top);
	CPoint p4 = CPoint(rc.left, rc.top);
	rg_DrawRoundPixel(pDC, col, p1,p2,p3,p4);
}


