// CDwgButton.cpp : implementation file
//

#include "stdafx.h"
#include "stdafx.h"
#include "DwgButton.h"
//#include <strstrea.h>	//-- by iknow... 2006.5.16 --//

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


//-- by iknow... 2003.12.24 --//
//	CDwgButton - 반복 동작에서 GDI 미해제로 인해 잦은 다운 문제 발생.
//	GDI 해제에 주의를 기울이기를.



#define IS_WIN30_DIB(lpbi) ((*(LPDWORD)(lpbi)) == sizeof(BITMAPINFOHEADER))

/////////////////////////////////////////////////////////////////////////////
// CDwgButton

CDwgButton::CDwgButton()
{
	m_ToolTip = NULL;
	m_ID = 0;
	m_bkcolor = RGB(0, 0, 0);

	m_szDib = NULL;
	m_lpDib = NULL;
}

CDwgButton::~CDwgButton()
{
	m_bitmap.DeleteObject();
	if (m_ToolTip) delete m_ToolTip;
	m_ToolTip = NULL;

	if (m_szDib) {
		::GlobalUnlock(m_szDib);
		::GlobalFree(m_szDib);
	}
}


BEGIN_MESSAGE_MAP(CDwgButton, CButton)
	//{{AFX_MSG_MAP(CDwgButton)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDwgButton message handlers

bool CDwgButton::SetInfo(UINT btnID, CWnd * pParent, CString filename, bool stretch)
{
	if (!Attach(btnID, pParent))
		return false;

	if (!LoadDwgBitmap(filename, stretch)) return false;
	return true;
}

bool CDwgButton::Attach(UINT btnID, CWnd * pParent)
{
	m_ID = btnID;
	if (!SubclassDlgItem(btnID, pParent))
		return false;
	return true;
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
      int rem = abs(int(ImageSize - WX*3));	//-- by iknow... 2006.5.23 --//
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

//-- by iknow... 2006.5.4 --// 썸네일 이미지는 아스키...
bool CDwgButton::LoadDwgBitmap(CString filename, bool stretch)
{
	DeleteObject();
	SetToolTip(filename);

	//Bitmap 이미지를 파일로 부터 읽어 들인다.
	CFile file;
	CFileException e;
	if (!file.Open((LPCTSTR)filename, CFile::modeRead | CFile::shareDenyNone, &e)) {
		//ErrorMsg(e);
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
		NotBitmapSet();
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
	CRect rect;
	GetClientRect(rect); //Button Size
	rect.DeflateRect(3, 3);

	LPBYTE lpDIBBits;	//-- by iknow... 2006.6.11 --//
	CClientDC dc(this);

	CDC dcMem1;
	if (!dcMem1.CreateCompatibleDC(&dc)) {
		file.Close();
		if (m_szDib) {
			::GlobalUnlock(m_szDib);
			::GlobalFree(m_szDib);
		}
		return false;
	}
	//m_bitmap.CreateCompatibleBitmap(&dc, rect.Width(),rect.Height());
	//dcMem1.SelectObject(&m_bitmap); //m_bitmap와 dcMem1를 연결한다.
	BYTE *pData;
	BITMAPINFO BmpInfo;
	BmpInfo.bmiHeader.biSize          = sizeof(BITMAPINFOHEADER);
	BmpInfo.bmiHeader.biWidth         = rect.Width();
	BmpInfo.bmiHeader.biHeight        = rect.Height();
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

//-- by iknow... 2003.12.24 --//
//	CDwgButton - 반복 동작에서 GDI 미해제로 인해 잦은 다운 문제 발생.1-1
//	CPalette *OldPal=NULL;
//	if (isPal) {
//		OldPal = dcMem1.SelectPalette(&Pal, TRUE);
//		dcMem1.RealizePalette();
//		Pal.DeleteObject();
//	} else {
//		if (SetSystemPalette(&dcMem1))
//			dcMem1.RealizePalette();
//	}

	dcMem1.SetStretchBltMode(COLORONCOLOR);
	if (stretch) {
		long value1, value2;
		double scale;
		CSize bsize;

		//Scale
		bsize.cx = m_nWidthX;
		bsize.cy = m_nWidthY;
		if (bsize.cx > bsize.cy) {
			value1 = rect.Width();
			value2 = bsize.cx;
		} else {
			value1 = rect.Height();
			value2 = bsize.cy;
		}
		if (value2)
			scale = (double)value1 / (double)value2;
		else scale = 1;
		bsize.cx = (int)(bsize.cx * scale)-1;
		bsize.cy = (int)(bsize.cy * scale)-1;
		//버튼 배경 초기화....
		GetClientRect(rect); //Button Size
		dcMem1.FillSolidRect(rect, m_bkcolor);
		
		::StretchDIBits(dcMem1.m_hDC, 
			(rect.Width()-bsize.cx) / 2, 
			(rect.Height()-bsize.cy) / 2, bsize.cx, bsize.cy, 
		0, //SRC X
		0, //SRC Y
		m_nWidthX, //
		m_nWidthY, //
		lpDIBBits,
		m_bmpinfo,
		DIB_RGB_COLORS, SRCCOPY);
	} else {
		GetClientRect(rect); //Button Size
		int xPos=0, yPos=0;
		if (rect.Width() > m_nWidthX) 
			xPos = (int)((rect.Width() - m_nWidthX) / 2);
		if (rect.Height() > m_nWidthY)
			yPos = (int)((rect.Height() - m_nWidthY) / 2);
		dcMem1.FillSolidRect(rect, m_bkcolor);
		::StretchDIBits(dcMem1.m_hDC, 
			xPos, yPos, m_nWidthX, m_nWidthY,
		0, //SRC X
		0, //SRC Y
		m_nWidthX, //
		m_nWidthY, //
		lpDIBBits,
		m_bmpinfo,
		DIB_RGB_COLORS, SRCCOPY);
	}
	
	Image_ColorChange(RGB(255,255,255),RGB(0,0,0),RGB(0,0,0),RGB(255,255,255),
		BmpInfo.bmiHeader.biWidth, BmpInfo.bmiHeader.biHeight, pData);

	m_bitmap.Attach(hBmp);
	//::DeleteObject(hBmp);

//-- by iknow... 2003.12.24 --//
//	CDwgButton - 반복 동작에서 GDI 미해제로 인해 잦은 다운 문제 발생.1-2
	Pal.DeleteObject();
//	if (OldPal) dcMem1.SelectObject(OldPal);

	CButton::SetBitmap((HBITMAP)m_bitmap);
	if (m_szDib) {
		::GlobalUnlock(m_szDib);
		::GlobalFree(m_szDib);
		m_szDib = NULL;
	}
	dcMem1.DeleteDC();

	return true;
}

void CDwgButton::DeleteObject()
{
	m_bitmap.DeleteObject();
	if (m_ToolTip) delete m_ToolTip;
	m_ToolTip = NULL;

	if (m_szDib) {
		::GlobalUnlock(m_szDib);
		::GlobalFree(m_szDib);
	}
	m_szDib = NULL;
	Invalidate();
}

void CDwgButton::SetToolTip(CString tooltip)
{
	if (m_ToolTip) delete m_ToolTip;
	m_ToolTip = NULL;
	EnableToolTips(true);
	m_ToolTip = new CToolTipCtrl;
	if (m_ToolTip == NULL) return;
	VERIFY(m_ToolTip->Create(this, TTS_ALWAYSTIP));
	CRect rect;
	GetClientRect(rect);
	m_ToolTip->AddTool(this, (LPCTSTR)tooltip, &rect, m_ID);
	m_ToolTip->Activate(TRUE);
}

void CDwgButton::UpdateToolTip(CString tooltip)
{
	if (m_ToolTip) {
		m_ToolTip->Activate(FALSE);
		m_ToolTip->UpdateTipText((LPCTSTR)tooltip, this, m_ID);
		m_ToolTip->Activate(TRUE);
	}
}

bool CDwgButton::ErrorMsg(CFileException& e)
{
	CString msg;
   
	msg.Empty();
	switch (e.m_cause) {
	case CFileException::generic : msg = _T("Unspecified error."); break; 
	case CFileException::fileNotFound : msg = _T("File not found."); break; 
	case CFileException::badPath : msg = _T("Path is invalid."); break; 
	case CFileException::tooManyOpenFiles : msg = _T("Too many opened."); break; 
	case CFileException::accessDenied : msg = _T("Access denied."); break; 
	case CFileException::invalidFile : msg = _T("Invalid file."); break; 
	case CFileException::lockViolation : msg = _T("Lock violation."); break; 
	case CFileException::endOfFile : msg = _T("End of file."); break; 
	case CFileException::badSeek : msg = _T("Bad file."); break; 
	}
	if (!msg.IsEmpty()) {
		MessageBox(msg, _T("화일 에러"), MB_OK | MB_ICONWARNING); 
		return true;
	}
	return false;
}

BOOL CDwgButton::CreatePalette(CPalette& Pal)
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

int CDwgButton::GetColorNums()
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

LPBYTE CDwgButton::FindDib()	//-- by iknow... 2006.6.11 --//
{
	return (m_lpDib + *(LPDWORD)m_lpDib+PaletteSize());
}

WORD CDwgButton::PaletteSize()
{
	if (m_nDibStyle)
		return (WORD)(m_nColorNums * sizeof(RGBQUAD));
	return (WORD)(m_nColorNums * sizeof(RGBTRIPLE));
}

int CDwgButton::SetSystemPalette(CDC *pDC)
{
/*	if (m_nColorNums != 0) return FALSE;
	int code = !pDC->GetDeviceCaps(RASTERCAPS);
	if (code & RC_PALETTE) return FALSE;
	int nSysColors = pDC->GetDeviceCaps(NUMCOLORS);
	int nPalEntries = pDC->GetDeviceCaps(SIZEPALETTE);
	int nEntries = (nPalEntries == 0) ? nSysColors : nPalEntries;

	LPLOGPALETTE pLogPal = (LPLOGPALETTE) new char[2*sizeof(WORD)+
					nEntries+sizeof(PALETTEENTRY)];
	pLogPal->palVersion = 0x300;
	pLogPal->palNumEntries = nEntries;
	GetSystemPaletteEntries(pDC->m_hDC, 0, nEntries, 
		(LPPALETTEENTRY)((LPBYTE)pLogPal + 2 * sizeof(WORD)));
	CPalette pal;
	pal.CreatePalette(pLogPal);
	pDC->SelectPalette(&pal, TRUE);
	delete pLogPal;*/
	return TRUE;
}

void CDwgButton::SaveImage(LPTSTR filename)		//-- by iknow... 2006.6.11 --//
{
	//int OffBits;
	HFILE bmpFile;
	//OffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + 
	//	sizeof(RGBQUAD) * m_nColorNums;

//-- by iknow... 2006.5.9 --//
	USES_CONVERSION;
	bmpFile = _lcreat(CT2A(filename), 0);	//bmpFile = _lcreat(filename, 0);	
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

void CDwgButton::SetBkColor(COLORREF color)
{
	m_bkcolor = color;	
}

LRESULT CDwgButton::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	LRESULT result;

	switch (message)
	{
	case WM_LBUTTONDOWN:
	case WM_RBUTTONDOWN:
	case WM_MBUTTONDOWN:
	case WM_LBUTTONUP:
	case WM_MBUTTONUP:
	case WM_RBUTTONUP:
	case WM_MOUSEMOVE:
		{
			if (m_ToolTip) {
				MSG msg;
				msg.hwnd = this->m_hWnd;
				msg.message = message;
				msg.wParam = wParam;
				msg.lParam = lParam;
				m_ToolTip->Activate(TRUE);
				m_ToolTip->RelayEvent(&msg);
			}
		}
	}
	
	result = CButton::WindowProc(message, wParam, lParam);
	if (message == WM_RBUTTONDOWN) 
		GetParent()->SendMessage(WM_DWGBTN_RBUTTONDOWN, (WPARAM)this, NULL);
	return result;
}

void CDwgButton::NotBitmapSet()
{
	CRect rect;
	GetClientRect(rect); //Button Size
	CClientDC dc(this);

	CFont font, *oldfont;
	font.CreateFont(-12, 0, 0, 0, 400, 0, 0, 0, 129, 0, 0, 0, 2, _T("굴림")); 
	CDC dcMem1;
	if (!dcMem1.CreateCompatibleDC(&dc)) return;
	m_bitmap.CreateCompatibleBitmap(&dc, rect.Width(),rect.Height());
	CBitmap *oldbmp = dcMem1.SelectObject(&m_bitmap); //m_bitmap와 dcMem1를 연결한다.
	oldfont = dcMem1.SelectObject(&font);
	if (SetSystemPalette(&dcMem1))
		dcMem1.RealizePalette();
	COLORREF bkcolor(RGB(0, 0, 0));
	dcMem1.FillSolidRect(rect, bkcolor);
	// Draw text
	dcMem1.SetTextColor(~bkcolor);
	dcMem1.SetBkColor(bkcolor);
	dcMem1.DrawText(_T("`R13 이상만 보임"), &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE); 
	dcMem1.SelectObject(oldbmp);
	dcMem1.SelectObject(oldfont);
	font.DeleteObject();
	dcMem1.DeleteDC();

	CButton::SetBitmap((HBITMAP)m_bitmap);
}
