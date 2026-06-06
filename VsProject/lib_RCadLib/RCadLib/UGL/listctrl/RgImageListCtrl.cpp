// NsImageListCtrl.cpp : implementation file
//

#include "stdafx.h"
//#include "RgImageListCtrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// NsImageListCtrl

RgImageListCtrl::RgImageListCtrl()
{
	m_imgszX = 32;
	m_imgszY = 32;
}

RgImageListCtrl::~RgImageListCtrl()
{
}


BEGIN_MESSAGE_MAP(RgImageListCtrl, CListCtrl)
	//{{AFX_MSG_MAP(RgImageListCtrl)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// NsImageListCtrl message handlers


//-- imgSize  16 / 32 / 64 / 80 ....
void RgImageListCtrl::SetSize(int imgszX, int imgszY)
{
	this->DeleteAllItems();

	//--- 이미지 리스트
	m_imgszX = imgszX;
	m_imgszY = imgszY;
	m_imageList.Create(m_imgszX,m_imgszY,ILC_COLOR,0,0);
}



//--- 이미지 리스트 생성
void RgImageListCtrl::AddImageListCtrl(LPCTSTR lpsFile, COLORREF defcol)
{
	m_bmp.DeleteObject();
	if (rg_loadBitmap(lpsFile, m_bmp))
	{
		m_imageList.Add(&m_bmp, defcol);
	}
}


BOOL LoadColorBitmap(CBitmap& bmp, LPCTSTR lpszName)
{
	// Table used to map default system colors onto the system color identifiers.
	static const DWORD sysColorMap[][2] =
	//	      b     g     r
	{{ RGB(0x00, 0x00, 0x00), COLOR_BTNTEXT },
	 { RGB(0x80, 0x80, 0x80), COLOR_BTNSHADOW },
	 { RGB(0xc0, 0xc0, 0xc0), COLOR_BTNFACE },
	 { RGB(0xff, 0xff, 0xff), COLOR_BTNHIGHLIGHT }};

	// Loads the bitmap changing the color table for the current color scheme
	ASSERT(bmp.m_hObject == NULL);

	HINSTANCE hInst = AfxGetResourceHandle();

	HRSRC hRsrc = ::FindResource(hInst, lpszName, RT_BITMAP);
	if(hRsrc == NULL)
		return FALSE;

	HGLOBAL hGlb = ::LoadResource(hInst, hRsrc);
	if(hGlb == NULL)
		return FALSE;

	LPBITMAPINFOHEADER lpBitmap = (LPBITMAPINFOHEADER)::LockResource(hGlb);
	if(lpBitmap == NULL)
	{
		::FreeResource(hGlb);
		return FALSE;
	}

	// Take a copy of the BITMAPINFOHEADER structure
	int nColorTableSize = 1 << lpBitmap->biBitCount;
	UINT nSize = (UINT)(lpBitmap->biSize + nColorTableSize * sizeof(RGBQUAD));
	LPBITMAPINFOHEADER lpBitmapInfo = (LPBITMAPINFOHEADER) new TCHAR[nSize];
	if(lpBitmapInfo == NULL)
	{
		::FreeResource(hGlb);
		return FALSE;
	}

	memcpy(lpBitmapInfo, lpBitmap, nSize);

	// Modifiy the color table for the current system colors.
	DWORD* pColorTable = (DWORD*)(((LPBYTE)lpBitmapInfo) + (UINT)lpBitmapInfo->biSize);
	for (int i=0; i < nColorTableSize; i++)
	{
		for(int j=0; j<ENTS(sysColorMap); j++)
		{
			if(pColorTable[i] == sysColorMap[j][0])
			{
				COLORREF newColor = ::GetSysColor((int)sysColorMap[j][1]);
				pColorTable[i] = RGB(GetBValue(newColor),
									 GetGValue(newColor),
									 GetRValue(newColor));
				break;
			}
		}
	}

	int nWidth  = (int)lpBitmapInfo->biWidth;		// Width of bitmap
	int nHeight = (int)lpBitmapInfo->biHeight;		// Height of bitmap

	// Create a new a bitmap and copy the bitmap over with the new color table.
	CWindowDC screenDC(NULL);
	CDC dc;
	if(!bmp.CreateCompatibleBitmap(&screenDC, nWidth, nHeight) ||
	   !dc.CreateCompatibleDC(NULL))
	{
		::FreeResource(hGlb);
		delete (TCHAR*)lpBitmapInfo;
		return FALSE;
	}
	
	CBitmap* pBmpOld = (CBitmap*)dc.SelectObject(&bmp);

	LPBYTE lpBits = LPBYTE(lpBitmap+1);
	lpBits += (1 << (lpBitmapInfo->biBitCount)) * sizeof(RGBQUAD);

	StretchDIBits(dc.m_hDC, 0, 0, nWidth, nHeight, 0, 0, nWidth, nHeight, 
				  lpBits, (LPBITMAPINFO)lpBitmapInfo, DIB_RGB_COLORS, SRCCOPY);

	dc.SelectObject(pBmpOld);

	::FreeResource(hGlb);
	delete (TCHAR*)lpBitmapInfo;

	return TRUE;
}


//-- imgType  LVSIL_NORMAL / LVSIL_SMALL
//            콘트롤 타입이 Report 이면 LVSIL_SMALL 
//                          Icon   이면 LVSIL_NORMAL 로 설정한다.
void RgImageListCtrl::SetImageListCtrl(int imgType, CImageList* pImageList, RgStringArray& sNameList)
{
	m_imgType = imgType;
	SetImageList(pImageList, imgType);

	//--- Item 
	int iMax = sNameList.Length();
	for (int in=0; in<iMax; in++)
	{
		if (imgType==LVSIL_NORMAL) 
			InsertItem(in, sNameList[in], in);
		else
		{
			InsertItem(in, _T(""), in);
			SetItemText(in, 1, sNameList[in]);
		}
	}
}

void RgImageListCtrl::SetImageListCtrl(int imgType, RgStringArray& sNameList)
{
	SetImageListCtrl(imgType, &m_imageList, sNameList);
}

