#include <stdafx.h>
//#include "RG_GDIUtil.h"
//#include "RG_Bitmap.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#ifdef __cplusplus
	extern "C" {
#endif // __cplusplus


#ifdef __cplusplus
	}
#endif // __cplusplus

inline int Grey( int r, int g, int b )
{
    return ((( b * 11 ) + ( g * 59 ) + ( r * 30 )) / 100 );
}


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

RgBitmap::RgBitmap()
{
	m_crBlack = RGB(0,0,0);
	m_crWhite = RGB(255,255,255);
	m_BackColor = RGB(255,255,255);
	m_pOldBmp = NULL;
}

RgBitmap::~RgBitmap()
{
	ReleaseDC();
}

void RgBitmap::GetRectSize(CSize& sz)
{
	BITMAP bm;
	GetBitmap(&bm);

	sz.cx = bm.bmWidth;
	sz.cy = bm.bmHeight;
}

CDC* RgBitmap::PrepareDC(CDC* pDC, int width, int height)
{
	if (!m_MemDc.CreateCompatibleDC(pDC) || !CreateCompatibleBitmap(pDC, width, height))
		return NULL;
	m_pOldBmp = m_MemDc.SelectObject(this);
	m_width = width;
	m_height = height;
	return &m_MemDc;
}

BOOL RgBitmap::ReleaseDC()
{
	if (m_pOldBmp && m_MemDc.m_hDC)
	{
		m_MemDc.SelectObject(m_pOldBmp);
		m_MemDc.DeleteDC();
		m_pOldBmp = NULL;
	}
	return true;
}

BOOL RgBitmap::isPreparedDC()
{
	return (m_pOldBmp && m_MemDc.m_hDC);
}

CDC* RgBitmap::GetDC()
{
	if (!isPreparedDC())
		return NULL;
	return &m_MemDc;
}



//////////////////////////////////////////////////////////////////////////////////
///

//	CClientDC dc(NULL);
BOOL RgBitmap::Draw_FillColor(int x, int y, int width, int height, COLORREF color)
{
	CDC* pDC = GetDC();
	if (!pDC)
		return false;

	CRect rect;
	width = (width==-1 ? m_width : width);
	height = (height==-1 ? m_height : height);
	rect.SetRect(x,y,width,height);

	pDC->FillSolidRect(rect, color);
	return true;
}


//--- 아이콘을 이용해서 Bitmap에 적용한다.
//    x,y = 시작위치
//    width,height = 아이콘 픽셀크기 16x16
//    backColor = 바탕색상 : GetSysColor(COLOR_BTNFACE)
//
BOOL RgBitmap::Draw_Icon(HICON hIcon, int x, int y, int width, int height, COLORREF backColor)
{
	CDC* pDC = GetDC();
	if (!pDC)
		return false;

	CBrush brush;
	brush.CreateSolidBrush(backColor);
	::DrawIconEx(
		pDC->GetSafeHdc(),
		x,
		y,
		hIcon,
		width,
		height,
		0,
		(HBRUSH)brush,
		DI_NORMAL
		);
	return true;
}

//--- HBITMAP을 이용해서 Bitmap을 적용한다.
//    x,y = 시작위치
//    width,height = HBITMAP크기, -1 : 원래크기로 적용
//    maskClr = transparent 적용색상 -1 : 적용안함
//
BOOL RgBitmap::Draw_Bitmap(HBITMAP hBitmap, int x, int y, int width, int height, COLORREF maskClr)
{
	CDC* pDC = GetDC();
	if (!pDC)
		return false;

	if (maskClr==-1)
		rg_drawBitmap(pDC, hBitmap, x, y, width, height);
	else
		rg_drawTransparent(pDC, hBitmap, x, y, width, height, maskClr);
	return true;
}






//--- 아이콘을 이용해서 비트맵을 만든다.
BOOL RgBitmap::SetBitmap(CDC* pDC, HICON hIcon, int width, int height, COLORREF bkColor)
{
	return rg_getBitmapFromIcon(pDC, hIcon, width, height, bkColor, *this);
}

void RgBitmap::DrawTransparent(CDC* pDC, int x, int y, COLORREF crColour)
{
	CSize sz;
	GetRectSize(sz);
	rg_drawTransparent(pDC, (HBITMAP)*this, x, y, sz.cx, sz.cy, crColour);

/*
	COLORREF crOldBack = pDC->SetBkColor(m_crWhite);
	COLORREF crOldText = pDC->SetTextColor(m_crBlack);
	CDC dcImage, dcTrans;

	// Create two memory dcs for the image and the mask
	dcImage.CreateCompatibleDC(pDC);
	dcTrans.CreateCompatibleDC(pDC);

	// Select the image into the appropriate dc
	CBitmap* pOldBitmapImage = dcImage.SelectObject(this);

	// Create the mask bitmap
	CBitmap bitmapTrans;
	int nWidth = Width();
	int nHeight = Height();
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
	dcImage.SelectObject(pOldBitmapImage);
	dcTrans.SelectObject(pOldBitmapTrans);
	pDC->SetBkColor(crOldBack);
	pDC->SetTextColor(crOldText);
*/
}

void RgBitmap::Draw(CDC* pDC, int x, int y, COLORREF maskColor)
{
	CSize sz;
	GetRectSize(sz);

	if (pDC->IsPrinting())
	{
		CImageList imageList;
		imageList.Create(sz.cx,sz.cy,ILC_COLOR,0,0);
		imageList.SetBkColor(RGB(255,255,255));
		imageList.Add(this, maskColor);
		imageList.Draw(pDC, 0, CPoint(x,y), ILC_COLOR);
	}
	else
	{
		rg_drawBitmap(pDC, (HBITMAP)*this, x, y, sz.cx,sz.cy);
	}
}







