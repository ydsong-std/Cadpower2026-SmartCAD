#include "stdafx.h"

BOOL	ExtractBlockIcon(const AcDbBlockTableRecord* pBTR,CImageList& imageList);

BOOL ExtractBlockIcon(const AcDbBlockTableRecord* pBTR,CImageList& imageList)
{	
	if (pBTR->hasPreviewIcon())
	{
		AcDbBlockTableRecord::PreviewIcon icon;
		pBTR->getPreviewIcon(icon);

		HDC hDC;
		BITMAPINFOHEADER ih;

		hDC = GetDC(NULL);
		memcpy(&ih, icon.asArrayPtr(), sizeof(ih));

		size_t memsize = sizeof(BITMAPINFOHEADER) + ((1<<ih.biBitCount) * sizeof(RGBQUAD));

		LPBITMAPINFO bi = (LPBITMAPINFO)malloc(memsize);

		memcpy(bi, icon.asArrayPtr(), memsize);

		HBITMAP hBitmap = CreateDIBitmap(hDC, &ih, CBM_INIT, icon.asArrayPtr() + memsize, bi, DIB_RGB_COLORS);

		if(hBitmap) {
			imageList.Add(CBitmap::FromHandle(hBitmap), RGB(255,0,0));
			::DeleteObject(hBitmap);
		}

		ReleaseDC(NULL,hDC);

		free(bi);	
		
		return TRUE;
	}
	
	return FALSE;
}
