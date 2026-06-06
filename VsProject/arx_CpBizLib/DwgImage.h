#if !defined(AFX_CDwgImage_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_)
#define AFX_CDwgImage_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// CDwgImage.h : header file
//
/////////////////////////////////////////////////////////////////////////////
// CDwgImage window



//-- by iknow... 2003.12.22 --//
//	CDwgImage - 반복 동작에서 GDI 미해제로 인해 잦은 다운 문제 발생.
//	GDI 해제에 주의를 기울이기를.



class CDwgImage
{
// Construction
public:
	CDwgImage();
	~CDwgImage();
// Attributes
public:
	CBitmap m_bitmap;

	//Bitmap Information
	LPBYTE m_lpDib; //-- by iknow... 2006.6.11 --//
	long m_nWidthX; //bmp의 가로 크기
	long m_nWidthY; //bmp의 세로 크기
	WORD m_Planes;
	WORD m_BitCount;
	LPBITMAPINFOHEADER m_bmpinfoheader;
	LPBITMAPCOREHEADER m_bmcinfoheader;
	LPBITMAPINFO m_bmpinfo;
	LPBITMAPCOREINFO m_bmcinfo;
	HANDLE m_szDib;
	int m_nColorNums;
	int m_nDibStyle;
	unsigned int m_imgsize;
// Operations
public:
	void Image_AddColor(COLORREF COLOR, int WX, int WY, BYTE* pData);

	int Calc_ImageWidth(int w);
	CRect Image_Boundary(COLORREF bkColor, int WX, int WY, BYTE* pData);
	void Image_ColorChange(COLORREF OrgColor1, COLORREF TarColor1,
					   COLORREF OrgColor2, COLORREF TarColor2,
					   int WX, int WY, BYTE* pData);
	void NotBitmapSet(CRect IMAGERECT, HBITMAP& hBitmap);
	COLORREF m_bkcolor;
	void SetBkColor(COLORREF color);
	void SaveImage(LPTSTR filename);
	WORD PaletteSize();
	LPBYTE FindDib();	//-- by iknow... 2006.6.11 --//
	int GetColorNums();
	BOOL CreatePalette(CPalette& Pal);
	void DeleteObject();
	bool LoadDwgBitmap(CString filename, HBITMAP& hBitmap, CRect IMAGERECT);

	// Generated message map functions
protected:
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CBBUTTON_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_)
