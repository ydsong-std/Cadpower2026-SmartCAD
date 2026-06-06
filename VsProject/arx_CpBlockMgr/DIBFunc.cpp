#include "stdafx.h"
#include "DIBFunc.h"

//utility functions
WORD DibNumColors (VOID FAR * pv)
{
    INT                 bits;
    LPBITMAPINFOHEADER  lpbi;

    lpbi = ((LPBITMAPINFOHEADER)pv);

	if (lpbi->biClrUsed != 0)
		return (WORD)lpbi->biClrUsed;
    bits = lpbi->biBitCount;

    switch (bits){
        case 1:
                return 2;
        case 4:
                return 16;
        case 8:
                return 256;
        default:
                /* A 24 bitcount DIB has no color table */
                return 0;
    }
}

WORD PaletteSize (VOID FAR * pv)
{
    LPBITMAPINFOHEADER lpbi;
    WORD               NumColors;

    lpbi      = (LPBITMAPINFOHEADER)pv;
    NumColors = DibNumColors(lpbi);

    return (WORD)(NumColors * sizeof(RGBQUAD));
}

HANDLE readDibFromMemory(LPVOID pDibSrc)
{
    LPBITMAPINFOHEADER pbmih = (LPBITMAPINFOHEADER)pDibSrc;

    DWORD totalSize = pbmih->biSize 
                        + pbmih->biSizeImage
                            + (DWORD)PaletteSize(pbmih);

    HANDLE hdib = GlobalAlloc(GHND, totalSize);
    LPVOID pDibDst = GlobalLock(hdib);

    CopyMemory(pDibDst, pDibSrc, totalSize);

    GlobalUnlock(hdib);
    return hdib;
}

HBITMAP BitmapFromDib (
    HANDLE         hdib,
    HPALETTE   hpal)
{
    LPBITMAPINFOHEADER  lpbi;
    HPALETTE            hpalT;
    HDC                 hdc;
    HBITMAP             hbm;


    if (!hdib)
        return NULL;

    lpbi = (LPBITMAPINFOHEADER)GlobalLock(hdib);

    if (!lpbi)
        return NULL;

    hdc = GetDC(NULL);

    if (hpal){
        hpalT = SelectPalette(hdc,hpal,FALSE);
        RealizePalette(hdc);     // GDI Bug...????
    }

    hbm = CreateDIBitmap(hdc,
                (LPBITMAPINFOHEADER)lpbi,
                (LONG)CBM_INIT,
                (LPBYTE)lpbi + lpbi->biSize + PaletteSize(lpbi), //-- by iknow... 2006.6.16 --// 명시.. LPSTR -> LPBYTE
                (LPBITMAPINFO)lpbi,
                DIB_RGB_COLORS );

    if (hpal)
        SelectPalette(hdc,hpalT,FALSE);

    ReleaseDC(NULL,hdc);
    GlobalUnlock(hdib);
    return hbm;
}

HICON IconFromDib(HANDLE hdib, HPALETTE hpal)
{
	HICON hIcon = NULL;
	LPBITMAPINFOHEADER lpbi;
    HPALETTE hpalT;

	if (!hdib) return NULL;

	lpbi = (LPBITMAPINFOHEADER)::GlobalLock(hdib);

	if (!lpbi) return NULL;

	HDC hClientDC = ::GetDC(NULL);
	
	if (hpal) {
        hpalT = ::SelectPalette(hClientDC, hpal, FALSE);
        ::RealizePalette(hClientDC); // GDI Bug...????
    }

	HBITMAP hDDB = ::CreateDIBitmap(hClientDC,
									(LPBITMAPINFOHEADER)lpbi,
									(LONG)CBM_INIT,
									(LPBYTE)lpbi + lpbi->biSize + PaletteSize(lpbi), //-- by iknow... 2006.6.16 --// 명시.. LPSTR -> LPBYTE
									(LPBITMAPINFO)lpbi,
									DIB_RGB_COLORS );
	
	if (hpal) ::SelectPalette(hClientDC, hpalT, FALSE);

	::GlobalUnlock(hdib);

	HDC hDCImage = ::CreateCompatibleDC(hClientDC);
	HDC hDCAnd = ::CreateCompatibleDC(hClientDC);
	HDC hDCXOr = ::CreateCompatibleDC(hClientDC);

	HBITMAP hXOrBitmap = ::CreateCompatibleBitmap(hClientDC, lpbi->biWidth, lpbi->biHeight);
	HBITMAP hAndBitmap = ::CreateBitmap(lpbi->biWidth, lpbi->biHeight, 1, 1, NULL);

	// Create the AND Mask bitmap
	HBITMAP hOldAndBitmap = (HBITMAP)::SelectObject(hDCAnd, hAndBitmap);
	HBITMAP hOldImageBitmap = (HBITMAP)::SelectObject(hDCImage, hDDB);
	HBITMAP hOldXorBitmap = (HBITMAP)::SelectObject(hDCXOr, hXOrBitmap);

	// Create the monochrome mask bitmap from the source image using the background color
	//COLORREF crOld = ::SetBkColor(hDCImage, RGB(255, 0, 255));
	COLORREF crOld = ::SetBkColor(hDCImage, RGB(64, 64, 64));
	::BitBlt(hDCAnd, 0, 0, lpbi->biWidth, lpbi->biHeight, hDCImage, 0, 0, SRCCOPY);
	::SetBkColor(hDCImage, crOld);

	// Create the XOR color bitmap
	::BitBlt(hDCXOr, 0, 0, lpbi->biWidth, lpbi->biHeight, hDCImage, 0, 0, SRCCOPY);

	::BitBlt(hDCXOr, 0, 0, lpbi->biWidth, lpbi->biHeight, hDCAnd, 0, 0, 0x220326);

	::SelectObject(hDCImage, hOldImageBitmap);
	::SelectObject(hDCAnd, hOldAndBitmap);
	::SelectObject(hDCXOr, hOldXorBitmap);

	::DeleteDC(hDCXOr);
	::DeleteDC(hDCImage);
	::DeleteDC(hDCAnd);

	::ReleaseDC(NULL, hClientDC);

	ICONINFO iconinfo;
	iconinfo.fIcon = TRUE;
	iconinfo.xHotspot = 0L;
	iconinfo.yHotspot = 0L;
	iconinfo.hbmMask = hAndBitmap;
	iconinfo.hbmColor = hXOrBitmap;

	hIcon = ::CreateIconIndirect(&iconinfo);

	::DeleteObject(hDDB);
	::DeleteObject(hAndBitmap);
	::DeleteObject(hXOrBitmap); 

	return hIcon;
}
