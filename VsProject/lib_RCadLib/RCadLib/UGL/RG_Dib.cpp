// dib.cpp : implementation file
//

#include "stdafx.h"
//#include "RG_Dib.h"

RgDIB::RgDIB()
{
	m_pDIB = NULL;
	m_hDrawDib = NULL;
	m_bFreeAble = true;
}

RgDIB::RgDIB(BYTE* pDIB, HDRAWDIB hDrawDib)
{
	m_pDIB = pDIB;
	m_hDrawDib = hDrawDib;
	m_bFreeAble = false;
}

RgDIB::RgDIB(struct _HSDIB_& SDIB)
{
	m_pDIB = SDIB.pDIB;
	m_hDrawDib = SDIB.hDrawDib;
	m_bFreeAble = false;
}

RgDIB::~RgDIB()
{
	if (m_bFreeAble)
	{
		Close();
		if (m_pDIB != NULL)
			delete m_pDIB;
	}
}

void RgDIB::Draw(CDC* pDC, int nWidth, int nHeight, int left, int top)
{
	ASSERT(IsValid());

	DrawDibRealize(m_hDrawDib, pDC->GetSafeHdc(), TRUE); 
	int Width=nWidth;
	int Height=nHeight;

	if (Width==0)  Width = ((BITMAPINFOHEADER*) m_pDIB)->biWidth;;
	if (Height==0) Height= ((BITMAPINFOHEADER*) m_pDIB)->biHeight;

	DrawDibDraw (m_hDrawDib, pDC->GetSafeHdc(),
		left,			// dest left
		top,			// dest top
		Width,
		Height,
		(BITMAPINFOHEADER*) m_pDIB,
		(LPVOID) GetBits(),
		0, 			// source left
		0,			// source top
		((BITMAPINFOHEADER*) m_pDIB)->biWidth,
		((BITMAPINFOHEADER*) m_pDIB)->biHeight,
		DDF_BACKGROUNDPAL);
}

CSize RgDIB::GetSize()
{
	return CSize( ((BITMAPINFOHEADER*) m_pDIB)->biWidth,
		((BITMAPINFOHEADER*) m_pDIB)->biHeight);
}

void RgDIB::Close()
{
	if (m_hDrawDib != NULL)
	{
		DrawDibClose(m_hDrawDib);
		m_hDrawDib = NULL;
	}		
}

BOOL RgDIB::Open(const TCHAR* pzFileName)
{
	BITMAPFILEHEADER bmpfh;
	CFile file;
	int nHeaderSize;

	Close();

	// DrawDibOpen initializes the DrawDib library and
	// returns a handle for all DrawDib operations
	if (!(m_hDrawDib = DrawDibOpen()))
		goto bail;

	// Open and read the DIB file header
	nHeaderSize = sizeof(BITMAPFILEHEADER);

	if (!file.Open(pzFileName, CFile::modeRead | CFile::typeBinary))
		goto bail;

	if (file.Read((void *) &bmpfh, nHeaderSize) != (UINT) nHeaderSize)
		goto bail;

	// Validate the DIB file header by checking the first
	// two characters for the signature "BM"
	if (bmpfh.bfType != *((WORD*) "BM"))
		goto bail;

	// Allocate a big chunk of global memory to store the DIB
	m_pDIB = (BYTE *) new char[bmpfh.bfSize - nHeaderSize];

	if (!m_pDIB)
		goto bail;

	// Read the DIB into the buffer 32K at a time using ReadHuge
	file.Read(m_pDIB, bmpfh.bfSize - nHeaderSize);

	if (((BITMAPINFOHEADER *) m_pDIB)->biSizeImage == 0)
	{
		// The application that created this bitmap didn't fill in
		// the biSizeImage field (Photoshop 3.0x does this). Let's
		// fill it in even though the DrawDib* functions don't need it.
		BITMAPINFOHEADER* pDib = (BITMAPINFOHEADER*) m_pDIB;

		// Scan lines must be DWORD aligned, hence the strange bit stuff
      	pDib->biSizeImage = 
      		((((pDib->biWidth * pDib->biBitCount) + 31) & ~31) >> 3) * pDib->biHeight;
	}

	file.Close();
	return TRUE;

bail:
	Close();
	return FALSE;
}												

BYTE* RgDIB::GetBits()
{
	// The size of the color map is determined by the number of
	// RGBQUAD structures present.  It also depends on the bit-depth
	// of the DIB.

	DWORD dwNumColors, dwColorTableSize;
	BITMAPINFOHEADER* lpDib = (BITMAPINFOHEADER *) m_pDIB;

	WORD wBitCount = lpDib->biBitCount;

	if (lpDib->biSize >= 36)
		dwNumColors = lpDib->biClrUsed;
	else
		dwNumColors = 0;

	if (dwNumColors == 0)
	{
		if (wBitCount != 24)
		    dwNumColors = 1L << wBitCount;
		else
		    dwNumColors = 0;
	}

	dwColorTableSize = dwNumColors * sizeof (RGBQUAD);

	return m_pDIB + lpDib->biSize + dwColorTableSize;
}
