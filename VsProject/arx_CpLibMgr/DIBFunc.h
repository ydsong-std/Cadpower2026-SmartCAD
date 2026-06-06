#ifndef _DIB_FUNC_H_
#define _DIB_FUNC_H_

WORD DibNumColors (VOID FAR * pv);
WORD PaletteSize (VOID FAR * pv);
HANDLE readDibFromMemory(LPVOID pDibSrc);
HBITMAP BitmapFromDib (HANDLE hdib, HPALETTE hpal);
HICON IconFromDib(HANDLE hdib, HPALETTE hpal);

#endif // _DIB_FUNC_H_