#if !defined(__RG_BITMAP_H__)
#define __RG_BITMAP_H__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

class  RgBitmap : public CBitmap  
{
public:
	RgBitmap();
	virtual ~RgBitmap();

	// Size
	void GetRectSize(CSize& sz);
	int Height() { CSize sz; GetRectSize(sz); return sz.cy; }
	int Width() { CSize sz; GetRectSize(sz); return sz.cx; }

	// DC
	CDC			m_MemDc;
	CBitmap*	m_pOldBmp;
	CDC*		PrepareDC(CDC* pDC, int width, int height);
	BOOL		ReleaseDC();
	BOOL		isPreparedDC();
	CDC*		GetDC();

	// Bitmap에 Draw
	//      : 먼저 PrepareDC(..)를 실행한 다음에 해야함.
	//
	BOOL		Draw_FillColor(int x=0, int y=0, int width=-1, int height=-1, COLORREF color=RGB(255,255,255));

	BOOL Draw_Icon(HICON hIcon, int x, int y, int width, int height, COLORREF backColor=RGB(255,255,255));
	BOOL Draw_Bitmap(HBITMAP hBitmap, int x, int y, int width=-1, int height=-1, COLORREF maskClr=-1);

	BOOL SetBitmap(CDC* pDC, HICON hIcon, int width, int height, COLORREF bkColor);
	void DrawTransparent(CDC* pDC, int x, int y, COLORREF crColour);
	void Draw(CDC* pDC, int x, int y, COLORREF maskColor);


	// Save Bitmap file -------------------------------------------------------
public:
	BOOL	SaveAsFile(CString szFile);
	BOOL	SaveAsFile(CString szFile, CBitmap& bitmap, CPalette* pPal=NULL);
	BOOL	SaveWindowAsFile(CString szFile, CWnd *pWnd);

private:
	BOOL	WriteDIB( LPTSTR szFile, HANDLE hDIB);
	HANDLE	DDBToDIB( CBitmap& bitmap, DWORD dwCompression, CPalette* pPal );
	void	DrawGreyScale( CDC *pDC, HANDLE hDIB );

	BOOL	JpegFromDib(HANDLE     hDib,     //Handle to DIB
						int        nQuality, //JPEG quality (0-100)
						CString    csJpeg,   //Pathname to target jpeg file
						CString*   pcsMsg);  //Error msg to return

private:
	int			m_width;
	int			m_height;
	COLORREF	m_crBlack;
	COLORREF	m_crWhite;
	COLORREF	m_BackColor;
};

#endif // !defined(AFX_CISBITMAP_H__08BA6EB3_DB4C_11D1_8A89_0040052E2D91__INCLUDED_)
