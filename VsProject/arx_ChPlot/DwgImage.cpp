// CDwgImage.cpp : implementation file
//

#include "stdafx.h"
#include "DwgImage.h"

//-- by iknow... 2006.4.17 --//
//#include <strstrea.h>


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


//-- by iknow... 2003.12.22 --//
//	CDwgImage - 반복 동작에서 GDI 미해제로 인해 잦은 다운 문제 발생.
//	GDI 해제에 주의를 기울이기를.



#define IS_WIN30_DIB(lpbi) ((*(LPDWORD)(lpbi)) == sizeof(BITMAPINFOHEADER))

/////////////////////////////////////////////////////////////////////////////
// CDwgImage

CDwgImage::CDwgImage()
{
	m_bkcolor = RGB(255, 255, 255);

	m_szDib = NULL;
	m_lpDib = NULL;
}

CDwgImage::~CDwgImage()
{
	m_bitmap.DeleteObject();

	if (m_szDib) {
		::GlobalUnlock(m_szDib);
		::GlobalFree(m_szDib);
	}
}


int CDwgImage::Calc_ImageWidth(int w)
{
	int tmp_width = w*3;
	
	if(tmp_width % 4)
		tmp_width = ((int)(tmp_width/4))*4 + 4;

	return tmp_width;
}

void CDwgImage::Image_ColorChange(COLORREF OrgColor1, COLORREF TarColor1,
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
      int rem = abs( (int) (ImageSize - WX*3));	//-- by iknow... 2006.5.9 --//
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

CRect CDwgImage::Image_Boundary(COLORREF bkColor, int WX, int WY, BYTE* pData)
{
	COLORREF color;
	BYTE r, g, b;
	BYTE* pDataTmp = pData;
	UINT ImageSize = Calc_ImageWidth(WX);
	int minX, minY, maxX, maxY; //Image Boundary
	CRect rRect;
	
	minX = WX; minY = WY;
	maxX = maxY = 0;
	for(int i=0; i<WY;i++) {
      int Size = ImageSize;
      int rem = abs( (int) (ImageSize - WX*3));	//-- by iknow... 2006.5.9 --//
		while(Size > rem) {
			b = *pDataTmp;
			pDataTmp++;
			g = *pDataTmp;
			pDataTmp++;
			r = *pDataTmp;
			pDataTmp++;
			
			color = RGB(r,g,b);

			if(color != bkColor) { //배경색과 틀리다면..
				if (minX > Size/3) minX = Size/3;
				if (maxX < Size/3) maxX = Size/3;
				if (minY > i) minY = i;
				if (maxY < i) maxY = i;
			} else pData += 3;
		
			Size -= 3;
		}
		pDataTmp += rem;
		pData += rem;
	}
	rRect.left = minX;
	rRect.top = minY;
	rRect.right = maxX;
	rRect.bottom = maxY;

	return rRect;
}

//-- by iknow... 2006.5.4 --// 썸네일 이미지는 아스키...
bool CDwgImage::LoadDwgBitmap(CString filename, HBITMAP& hBitmap, CRect IMAGERECT)
{
	DeleteObject();

	// begin-lado
	if (filename.Right(4).CompareNoCase(_T(".bmp"))==0) {
		hBitmap = (HBITMAP)::LoadImage(NULL, filename, IMAGE_BITMAP,
							//	0, 0, LR_DEFAULTSIZE | LR_LOADFROMFILE);
								IMAGERECT.Width(), IMAGERECT.Height(), LR_LOADFROMFILE);
		if (hBitmap) return true;
		else return false;
	}
	else if (filename.CompareNoCase(_T("(none)"))==0) {
		hBitmap = (HBITMAP)::LoadBitmap(_hdllInstance, _T("NONE"));
		if (hBitmap) return true;
		else return false;
	}
	// end-lado

	//Bitmap 이미지를 파일로 부터 읽어 들인다.
	CFile file;
	CFileException e;
	if (!file.Open((LPCTSTR)filename, CFile::modeRead | CFile::shareDenyNone, &e)) {
		return false;
	}

	//-- by iknow... 2006.6.16 --// R17버전 비트맵 추가..
	char verID15[6] = "AC150", verID16[6] = "AC101", verID17[6] = "AC102";
	char readID[6];
	file.Read(readID, 5);
	readID[5] = _T('\0');
	if (stricmp(verID15, readID) && stricmp(verID16, readID) && stricmp(verID17, readID))
	{
		file.Close();
		NotBitmapSet(IMAGERECT, hBitmap);
		return false;
	}
	long int startAddr = 0x000D;
	unsigned char startSentinel[16] = {0x1F, 0x25, 0x6D, 0x07, 0xD4, 0x36, 0x28, 0x28,
		0x9D, 0x57, 0xCA, 0x3F, 0x9D, 0x44, 0x10, 0x2B};
	unsigned char endSentinel[16] = {0xE0, 0xDA, 0x92, 0xF8, 0x2B, 0xC9, 0xD7, 0xD7,
		0x62, 0xA8, 0x35, 0xC0, 0x62, 0xBB, 0xEF, 0xD4};
	unsigned char rSentinel[16];

	long int offset;
	file.Seek(startAddr, CFile::begin);
	file.Read(&offset, sizeof(offset)); //Image 시작 주소를 가져온다.
	file.Seek(offset, CFile::begin);
	file.Read(rSentinel, sizeof(startSentinel));
	if (memcmp(startSentinel, rSentinel, sizeof(startSentinel))) {
		file.Close();
		return false;
	}
	unsigned int OverallSize;
	unsigned char ImgPresent, ImgCode;
	unsigned int DataStart, DataSize, DataSkip;
	bool DataExist = false;
	file.Read(&OverallSize, sizeof(OverallSize));
	file.Read(&ImgPresent, sizeof(ImgPresent));
	if (ImgPresent < 1) {
		file.Close();
		return false;
	}
	for (int i=0; i<ImgPresent; i++) {
		file.Read(&ImgCode, sizeof(ImgCode));
		if (ImgCode == 2 || ImgCode == 3) {
			file.Read(&DataStart, sizeof(DataStart));
			file.Read(&DataSize, sizeof(DataSize));
			DataExist = true;
			break;
		} else {
			file.Read(&DataSkip, sizeof(DataSkip));
			file.Read(&DataSkip, sizeof(DataSkip));
		}
	}
	if (!DataExist) {
		file.Close();
		return false;
	}
	m_imgsize = DataSize;
	file.Seek(DataStart, CFile::begin);
	//char *ImgBuf = (char *)malloc(DataSize);
	//file.Read(ImgBuf, DataSize);
	m_szDib = ::GlobalAlloc(GHND, DataSize);
	if (m_szDib == NULL) {
		file.Close();
		return false;
	}
	//-- by iknow... 2006.6.11 --// unicode 지원
	m_lpDib = (LPBYTE)::GlobalLock(m_szDib);
	file.Read(m_lpDib, DataSize);
	file.Close();
	m_bmpinfoheader = (LPBITMAPINFOHEADER)m_lpDib;
	m_bmcinfoheader = (LPBITMAPCOREHEADER)m_lpDib;
	m_bmpinfo = (LPBITMAPINFO)m_lpDib;
	m_bmcinfo = (LPBITMAPCOREINFO)m_lpDib;
	///////////////////////////////////////////////////////////////
	CPalette Pal;
	BOOL isPal;
	isPal = CreatePalette(Pal); //Palette 생성
	///////////////////////////////////////////////////////////////
	LPBYTE lpDIBBits;	//-- by iknow... 2006.6.11 --//
	
	CClientDC dc(AfxGetMainWnd());

	CDC dcMem1;
	if (!dcMem1.CreateCompatibleDC(&dc)) {
		file.Close();
		if (m_szDib) {
			::GlobalUnlock(m_szDib);
			::GlobalFree(m_szDib);
		}
		return false;
	}
	
	BYTE *pData;
	BITMAPINFO BmpInfo;
	BmpInfo.bmiHeader.biSize          = sizeof(BITMAPINFOHEADER);
	BmpInfo.bmiHeader.biWidth         = IMAGERECT.Width();
	BmpInfo.bmiHeader.biHeight        = IMAGERECT.Height();
	BmpInfo.bmiHeader.biPlanes        = 1;
	BmpInfo.bmiHeader.biBitCount      = 24;
	BmpInfo.bmiHeader.biCompression   = BI_RGB;
	BmpInfo.bmiHeader.biSizeImage     = 0;
	BmpInfo.bmiHeader.biXPelsPerMeter = 0;
	BmpInfo.bmiHeader.biYPelsPerMeter = 0;
	BmpInfo.bmiHeader.biClrUsed    = 0;
	BmpInfo.bmiHeader.biClrImportant  = 0;

	HBITMAP hBmp = ::CreateDIBSection(dcMem1.m_hDC, &BmpInfo, DIB_RGB_COLORS, (VOID **)&pData, 0, 0);
	::SelectObject(dcMem1.m_hDC, hBmp);

	if (m_lpDib == NULL) {
		file.Close();
		if (m_szDib) {
			::GlobalUnlock(m_szDib);
			::GlobalFree(m_szDib);
		}
		return false;
	}
	lpDIBBits = FindDib();
	
//-- by iknow... 2003.12.22 --//
//	CDwgImage - 반복 동작에서 GDI 미해제로 인해 잦은 다운 문제 발생 2-1
//	CPalette *OldPal=NULL;
//	if (isPal) {
//		OldPal = dcMem1.SelectPalette(&Pal, TRUE);
//		dcMem1.RealizePalette();
//		Pal.DeleteObject();
//	}
	dcMem1.SetStretchBltMode(COLORONCOLOR);
	dcMem1.FillSolidRect(IMAGERECT, m_bkcolor);

	CRect realImage;
	{
		/*int xPos=0, yPos=0; //이미지의 내용을 고스란히 뿌린다.
		if (IMAGERECT.Width() > m_nWidthX) 
			xPos = (int)((IMAGERECT.Width() - m_nWidthX) / 2);
		if (IMAGERECT.Height() > m_nWidthY)
			yPos = (int)((IMAGERECT.Height() - m_nWidthY) / 2);
		::StretchDIBits(dcMem1.m_hDC, 
			xPos, yPos, m_nWidthX, m_nWidthY,
		0, //SRC X
		0, //SRC Y
		m_nWidthX, //
		m_nWidthY, //
		lpDIBBits,
		m_bmpinfo,
		DIB_RGB_COLORS, SRCCOPY);*/

		// 이미지를 버튼의 사이즈에 맞게 조절한다. 단, 이미지의 비율을 유지한다.
		long value1, value2;
		double scale;
		CSize bsize;

		//Scale
		bsize.cx = m_nWidthX;
		bsize.cy = m_nWidthY;
		if (bsize.cx > bsize.cy) {
			value1 = IMAGERECT.Width();
			value2 = bsize.cx;
		} else {
			value1 = IMAGERECT.Height();
			value2 = bsize.cy;
		}
		if (value2)
			scale = (double)value1 / (double)value2;
		else scale = 1;
		bsize.cx = (int)(bsize.cx * scale)-1;
		bsize.cy = (int)(bsize.cy * scale)-1;
		
		::StretchDIBits(dcMem1.m_hDC, 
			(IMAGERECT.Width()-bsize.cx) / 2, 
			(IMAGERECT.Height()-bsize.cy) / 2, bsize.cx, bsize.cy, 
		0, //SRC X
		0, //SRC Y
		m_nWidthX, //
		m_nWidthY, //
		lpDIBBits,
		m_bmpinfo,
		DIB_RGB_COLORS, SRCCOPY);
	}
	realImage = Image_Boundary(RGB(255, 255, 255), BmpInfo.bmiHeader.biWidth, BmpInfo.bmiHeader.biHeight, pData);
	realImage.InflateRect(10, 10);
	/*{ //실제 그림 영역에 대해서 확대한다.
		dcMem1.StretchBlt(0, 0, IMAGERECT.Width(), IMAGERECT.Height(),
			&dcMem1, 
		realImage.left, //SRC X
		realImage.top, //SRC Y
		realImage.Width(), //
		realImage.Height(), //
		SRCCOPY);
	}*/
	
	Image_ColorChange(RGB(255,255,255),RGB(0,0,0),RGB(0,0,0),RGB(255,255,255),
		BmpInfo.bmiHeader.biWidth, BmpInfo.bmiHeader.biHeight, pData);

	//m_bitmap.Attach(hBmp);
	hBitmap = hBmp;
	//::DeleteObject(hBmp);

//-- by iknow... 2003.12.22 --//
//	CDwgImage - 반복 동작에서 GDI 미해제로 인해 잦은 다운 문제 발생.2-2
	Pal.DeleteObject();
//	CPalette *OldPal  = dcMem1.GetCurrentPalette();
//	if (OldPal) dcMem1.SelectObject(OldPal);
	if (m_szDib) {
		::GlobalUnlock(m_szDib);
		::GlobalFree(m_szDib);
		m_szDib = NULL;
	}
	dcMem1.DeleteDC();
	return true;
}

void CDwgImage::DeleteObject()
{
	m_bitmap.DeleteObject();

	if (m_szDib) {
		::GlobalUnlock(m_szDib);
		::GlobalFree(m_szDib);
	}
	m_szDib = NULL;
}

BOOL CDwgImage::CreatePalette(CPalette& Pal)
{
	m_nColorNums = GetColorNums();
	
	//Default Colors를 사용한다.
	static RGBQUAD colors[256];
	CWindowDC dc(NULL);
	CDC memdc;
	memdc.CreateCompatibleDC(&dc);
	memdc.SelectObject(this);
	int nColors = ::GetDIBColorTable(memdc, 0, 256, colors);

	BOOL bRet = FALSE;
	if (nColors > 0) {
		int len = sizeof(LOGPALETTE) + sizeof(PALETTEENTRY) + m_nColorNums;
		LOGPALETTE* pLogPal = (LOGPALETTE *)new BYTE[len];	//-- by iknow... 2006.6.11 --//
		if (!pLogPal) return false;		
		pLogPal->palVersion = 0x300;
		pLogPal->palNumEntries = nColors;
		for (int i=0; i<nColors; i++) {
			pLogPal->palPalEntry[i].peRed = colors[i].rgbRed;
			pLogPal->palPalEntry[i].peGreen = colors[i].rgbGreen;
			pLogPal->palPalEntry[i].peBlue = colors[i].rgbBlue;
			pLogPal->palPalEntry[i].peFlags = 0;
		}
		bRet = Pal.CreatePalette(pLogPal);
		delete [] (BYTE *)pLogPal;	//-- by iknow... 2006.6.11 --//
	} else {
		bRet = Pal.CreateHalftonePalette(&dc);
	}
	return bRet;
}

int CDwgImage::GetColorNums()
{
	//3.0 버전의 비트맵이면...
	if (IS_WIN30_DIB(m_lpDib)) {
		m_nDibStyle = TRUE; //3.0 bitmap version으로 셋팅
		m_nWidthX = m_bmpinfoheader->biWidth;
		m_nWidthY = m_bmpinfoheader->biHeight;
		m_Planes = m_bmpinfoheader->biPlanes;
		m_BitCount = m_bmpinfoheader->biBitCount;
		DWORD dwClrUsed;
		dwClrUsed = m_bmpinfoheader->biClrUsed;
		if (dwClrUsed != 0) return (int)dwClrUsed;
	} else {
		m_nDibStyle = FALSE;
		m_nWidthX = m_bmcinfoheader->bcWidth;
		m_nWidthY = m_bmcinfoheader->bcHeight;
		m_Planes = m_bmcinfoheader->bcPlanes;
		m_BitCount = m_bmcinfoheader->bcBitCount;
	}

	WORD wBitCount;
	if (IS_WIN30_DIB(m_lpDib))
		wBitCount = m_bmpinfoheader->biBitCount;
	else wBitCount = m_bmcinfoheader->bcBitCount;

	switch (wBitCount) {
	case 1 : return 2; //모노
	case 4 : return 16; //16 color
	case 8 : return 256; //256 color
	}
	return 0; //true color
}

LPBYTE CDwgImage::FindDib()	//-- by iknow... 2006.6.11 --//
{
	return (m_lpDib + *(LPDWORD)m_lpDib+PaletteSize());
}

WORD CDwgImage::PaletteSize()
{
	if (m_nDibStyle)
		return (WORD)(m_nColorNums * sizeof(RGBQUAD));
	return (WORD)(m_nColorNums * sizeof(RGBTRIPLE));
}

void CDwgImage::SaveImage(LPTSTR filename)
{
	//int OffBits;
	HFILE bmpFile;
	//OffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + 
	//	sizeof(RGBQUAD) * m_nColorNums;

//-- by iknow... 2006.5.9 --//
	USES_CONVERSION;
	bmpFile = _lcreat(T2A(filename), 0);	//bmpFile = _lcreat(filename, 0);	
//
	BITMAPFILEHEADER BFH;

	BFH.bfType = 0x4d42;
	BFH.bfSize = 14 + m_imgsize;
	BFH.bfReserved1 = 0;
	BFH.bfReserved2 = 0;
	BFH.bfOffBits = 0x00000436;
	
	//-- by iknow... 2006.5.9 --// unicode 예외..
	_lwrite(bmpFile, (LPCCH)&BFH,sizeof(BITMAPFILEHEADER));	
	_lwrite(bmpFile, (LPCCH)m_lpDib, m_imgsize);
	_lclose(bmpFile);

}

void CDwgImage::SetBkColor(COLORREF color)
{
	m_bkcolor = color;	
}

void CDwgImage::NotBitmapSet(CRect IMAGERECT, HBITMAP& hBitmap)
{
	CRect rect=IMAGERECT;
	CClientDC dc(AfxGetMainWnd());

	CFont font, *oldfont;
	font.CreateFont(-12, 0, 0, 0, 400, 0, 0, 0, 129, 0, 0, 0, 2, _T("굴림"));
	CDC dcMem1;
	if (!dcMem1.CreateCompatibleDC(&dc)) return;
	BYTE *pData;
	BITMAPINFO BmpInfo;
	BmpInfo.bmiHeader.biSize          = sizeof(BITMAPINFOHEADER);
	BmpInfo.bmiHeader.biWidth         = m_nWidthX;
	BmpInfo.bmiHeader.biHeight        = m_nWidthY;
	BmpInfo.bmiHeader.biPlanes        = 1;
	BmpInfo.bmiHeader.biBitCount      = 24;
	BmpInfo.bmiHeader.biCompression   = BI_RGB;
	BmpInfo.bmiHeader.biSizeImage     = 0;
	BmpInfo.bmiHeader.biXPelsPerMeter = 0;
	BmpInfo.bmiHeader.biYPelsPerMeter = 0;
	BmpInfo.bmiHeader.biClrUsed    = 0;
	BmpInfo.bmiHeader.biClrImportant  = 0;
	HBITMAP hBmp = ::CreateDIBSection(dcMem1.m_hDC, &BmpInfo, DIB_RGB_COLORS, (VOID **)&pData, 0, 0);
	::SelectObject(dcMem1.m_hDC, hBmp);
	oldfont = dcMem1.SelectObject(&font);
	//if (SetSystemPalette(&dcMem1))
	//	dcMem1.RealizePalette();
	COLORREF bkcolor(RGB(0, 0, 0));
	dcMem1.FillSolidRect(rect, bkcolor);
	// Draw text
	dcMem1.SetTextColor(~bkcolor);
	dcMem1.SetBkColor(bkcolor);
	dcMem1.DrawText(_T("`R13 이상만 보임"), &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	dcMem1.SelectObject(oldfont);
	font.DeleteObject();
	dcMem1.DeleteDC();

	hBitmap = hBmp;
}

void CDwgImage::Image_AddColor(COLORREF COLOR, int WX, int WY, BYTE * pData)
{
	COLORREF color;
	BYTE r, g, b;
	BYTE* pDataTmp = pData;
	UINT ImageSize = Calc_ImageWidth(WX);
	
	for(int i=0; i<WY;i++) {
      int Size = ImageSize;
      int rem = abs( (int) (ImageSize - WX*3));		//-- by iknow... 2006.5.9 --//
		while(Size > rem) {
			b = *pDataTmp;
			pDataTmp++;
			g = *pDataTmp;
			pDataTmp++;
			r = *pDataTmp;
			pDataTmp++;
			
			color = RGB(r,g,b);

			*pData = GetBValue(COLOR) | GetBValue(color);
			pData++;
			*pData = GetGValue(COLOR) | GetGValue(color);
			pData++;
			*pData = GetRValue(COLOR) | GetRValue(color);
			pData++;
		
			Size -= 3;
		}
		pDataTmp += rem;
		pData += rem;
	}
}
