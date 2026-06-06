#ifndef _DIB_FUNC_H_
#define _DIB_FUNC_H_

WORD DibNumColors (VOID FAR * pv);
WORD PaletteSize (VOID FAR * pv);
HBITMAP BitmapFromDib (HANDLE hdib, HPALETTE hpal);
HANDLE readDibFromMemory(LPVOID pDibSrc);
void Image_ColorChange(COLORREF OrgColor1, COLORREF TarColor1,
					   COLORREF OrgColor2, COLORREF TarColor2,
					   int WX, int WY, BYTE* pData);

#endif // _DIB_FUNC_H_