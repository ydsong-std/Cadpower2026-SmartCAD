#ifndef __RG_GDIUTIL_h__
#define __RG_GDIUTIL_h__


BOOL rg_getBitmapFromImageList(CDC* pDC, CImageList *imglist, int nIndex, int width, int height, CBitmap &bmp);

BOOL rg_loadBitmap(CString filename, CBitmap& bmp, int tWidth=-1, int tHeight=-1);

BOOL rg_setBitmap(CButton* pButton, CImageList* pImageList, int index, int width, int height, CBitmap& bmp);

BOOL rg_setBitmap(CStatic* pStatic, CImageList* pImageList, int index, int width, int height, CBitmap& bmp);

BOOL rg_getBitmapFromIcon(CDC* pDC, HICON hIcon, int width, int height, COLORREF bkColor, CBitmap &bmp);

BOOL rg_getBitmapSize(CBitmap& bmp, int& width, int& height);

BOOL rg_drawBitmap(CDC* pDC, HBITMAP hBmp, int x, int y, int width=-1, int height=-1);

void rg_drawTransparent(CDC * pDC, HBITMAP hBmp, int x, int y, int nWidth, int nHeight, COLORREF crColour);


BOOL rg_setWndSelected(CWnd* pParent, CWnd* pWnd, BOOL bHigh=true);


CMenu* rg_GetSubMenu(CMenu& menu, LPCTSTR lpsName);

BOOL rg_MakeToolBar(CToolBar* pToolBar, CWnd* pMainWnd, int idRMenu);

BOOL rg_MakeHotToolBar(CToolBar* pToolBar, CWnd* pParent, int idRMenu, int bx, int by, int idHotbmp, int idColdbmp, COLORREF maskColr=RGB(255,0,255));

BOOL rg_MakeHotToolBar(CToolBar* pToolBar, int bx, int by, CBitmap* pBmpHot, CBitmap* pBmpCold, COLORREF maskColr=RGB(255,0,255));


void rg_DrawGradient(CDC* pDC, CRect rect, COLORREF start, COLORREF end, BOOL bHorz, int nShift);

void rg_DrawRect(CDC* pDC, CPoint min, CPoint max, COLORREF color);

void rg_DrawLine(CDC* pDC, CPoint ps, CPoint pe, COLORREF color);

void rg_FillRgn(CDC* pDC, CPoint p1, CPoint p2, CPoint p3, COLORREF color);

void rg_DrawRoundPixel(CDC* pDC, COLORREF col, CPoint p1, CPoint p2, CPoint p3, CPoint p4);

void rg_DrawRoundPixel(CDC* pDC, COLORREF col, CRect rc);

#endif
