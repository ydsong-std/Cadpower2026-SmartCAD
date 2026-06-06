// made by lado

#include "stdafx.h"
#include "DIBFunc.h"

int Calc_ImageWidth(int w);
void Image_ColorChange(COLORREF OrgColor1, COLORREF TarColor1,
					   COLORREF OrgColor2, COLORREF TarColor2,
					   int WX, int WY, BYTE* pData);
void Image_ColorChange(COLORREF OrgColor1, COLORREF TarColor1,
					   COLORREF OrgColor2, COLORREF TarColor2,
					   int WX, int WY, LPVOID pData)
{
	Image_ColorChange(OrgColor1, TarColor1, OrgColor2, TarColor2,
					   WX, WY, (BYTE*)pData);
}

int Calc_ImageWidth(int w)
{
	int tmp_width = w*3;
	
	if(tmp_width % 4)
		tmp_width = ((int)(tmp_width/4))*4 + 4;

	return tmp_width;
}

void Image_ColorChange(COLORREF OrgColor1, COLORREF TarColor1,
					   COLORREF OrgColor2, COLORREF TarColor2,
					   int WX, int WY, BYTE* pData)
{
	COLORREF color;
	BYTE r, g, b;
	BYTE* pDataTmp = pData;
	UINT ImageSize = Calc_ImageWidth(WX);
	
	for(int i=0; i<WY;i++)
	{
      int Size = ImageSize;
      int rem = abs((int)(ImageSize - WX*3));	//-- by iknow... 2006.5.25 --// (int)
		while(Size > rem)
		{
			b = *pDataTmp;
			pDataTmp++;
			g = *pDataTmp;
			pDataTmp++;
			r = *pDataTmp;
			pDataTmp++;
			
			color = RGB(r,g,b);

			if(color == OrgColor1)
			{
				*pData = GetBValue(TarColor1);
				pData++;
				*pData = GetGValue(TarColor1);
				pData++;
				*pData = GetRValue(TarColor1);
				pData++;
			}
			else if(color == OrgColor2)
			{
				*pData = GetBValue(TarColor2);
				pData++;
				*pData = GetGValue(TarColor2);
				pData++;
				*pData = GetRValue(TarColor2);
				pData++;
			}
			else
				pData += 3;
		
			Size -= 3;
		}
		pDataTmp += rem;
		pData += rem;
	}
}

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

//	Image_ColorChange(
//		RGB(0,0,0),RGB(255,255,255), RGB(255,255,255),RGB(0,0,0),
//		lpbi->biWidth, lpbi->biHeight, (LPSTR)(lpbi + lpbi->biSize + PaletteSize(lpbi))
//		); // 안된다...

    hbm = CreateDIBitmap(hdc,
                (LPBITMAPINFOHEADER)lpbi,
                (LONG)CBM_INIT,
				(LPBYTE)lpbi + lpbi->biSize + PaletteSize(lpbi), //-- by iknow... 2006.6.16 --// 명시.. LPSTR -> LPBYTE
                (LPBITMAPINFO)lpbi,
                DIB_RGB_COLORS );
/*
	BYTE *pData = NULL;
	::GetDIBits(hdc, hbm, 0, lpbi->biHeight, pData, (LPBITMAPINFO)lpbi, DIB_RGB_COLORS);

	HDC hMemDC = ::CreateCompatibleDC(hdc);

	BYTE *pData = NULL;
	hbm = ::CreateDIBSection(hMemDC, (LPBITMAPINFO)lpbi, DIB_RGB_COLORS, (VOID **)&pData, 0, 0);
	::SelectObject(hMemDC, hbm);

	::StretchDIBits(hMemDC, 
		0, 0, lpbi->biWidth, lpbi->biHeight,
		0, //SRC X
		0, //SRC Y
		lpbi->biWidth, //
		lpbi->biHeight, //
		(LPSTR)lpbi + lpbi->biSize + PaletteSize(lpbi),
		(LPBITMAPINFO)lpbi,
		DIB_RGB_COLORS,
		SRCCOPY);

	if (pData)
		Image_ColorChange(RGB(0,0,0),RGB(255,255,255),RGB(255,255,255),RGB(0,0,0),
			lpbi->biWidth, lpbi->biHeight, pData);

	::DeleteDC(hMemDC);
*/ // 되긴 데는데 그림이 깨진다.
    if (hpal)
        SelectPalette(hdc,hpalT,FALSE);

    ReleaseDC(NULL,hdc);
    GlobalUnlock(hdib);
    return hbm;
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
