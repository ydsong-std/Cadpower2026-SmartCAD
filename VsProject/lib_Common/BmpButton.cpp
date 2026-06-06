// BmpButton.cpp : implementation file
//

#include "stdafx.h"
#include "BmpButton.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CBmpButton

CBmpButton::CBmpButton()
{
	m_ToolTip = NULL;
	m_bkcolor = ::GetSysColor(COLOR_BTNFACE);
	m_transcolor = ::GetSysColor(COLOR_BTNFACE);
}

CBmpButton::~CBmpButton()
{
	m_bitmap.DeleteObject();
	if (m_ToolTip) delete m_ToolTip;
}


BEGIN_MESSAGE_MAP(CBmpButton, CButton)
	//{{AFX_MSG_MAP(CBmpButton)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBmpButton message handlers

bool CBmpButton::SetInfo(UINT btnID, CWnd * pParent, UINT resourceID, bool stretch)
{
	if (!Attach(btnID, pParent))
		return false;

	if (!LoadBitmap(resourceID, stretch)) return false;
	return true;
}

bool CBmpButton::Attach(UINT btnID, CWnd * pParent)
{
	if (!SubclassDlgItem(btnID, pParent))
		return false;
	return true;
}

bool CBmpButton::LoadBitmap(UINT resourceID, bool stretch)
{
//-- by iknow... 2007.4.20 --// vista bmp 
	if (IsVistaLater())
	{
		m_bitmap.DeleteObject();
		m_bitmap.LoadBitmap(resourceID);
		CButton::SetBitmap((HBITMAP)m_bitmap);
		return true;
	}

	m_bitmap.DeleteObject();
	//Bitmap Size와 버튼 크기를 고려해서 Bitmap 원형이 깨지지 않게 만든다.
	CBitmap BMP;
	BMP.LoadBitmap(resourceID);
	BITMAP bm;
	BMP.GetBitmap(&bm);
	//Bitmap Size와 버튼 크기를 고려해서 Bitmap 원형이 깨지지 않게 만든다.
	CSize bsize;
	CRect rect;
	GetClientRect(rect); //Button Size

	//rect.DeflateRect(3, 3);
	if (stretch) { //Bitmap 크기를 Button에 맞춘다.
		long value1, value2;
		double scale;

		//Scale
		bsize.cx = bm.bmWidth;
		bsize.cy = bm.bmHeight;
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
	} else {
		bsize.cx = bm.bmWidth;
		bsize.cy = bm.bmHeight;
	} 	

	CClientDC dc(this);

	CDC dcMem1, dcMem2;
	if (!dcMem1.CreateCompatibleDC(&dc)) return false;
	if (!dcMem2.CreateCompatibleDC(&dc)) return false;

	CBitmap *oldbmp, tmpBMP;
	tmpBMP.CreateCompatibleBitmap(&dc, bm.bmWidth, bm.bmHeight);
	oldbmp = dcMem1.SelectObject(&tmpBMP);
	//버튼 배경 초기화....
	dcMem1.FillSolidRect(0, 0, bm.bmWidth, bm.bmHeight, m_bkcolor);
	DrawTransparent(&dcMem1, 0, 0, BMP, m_transcolor);

	m_bitmap.CreateCompatibleBitmap(&dc, rect.Width(),rect.Height());
	dcMem2.SelectObject(&m_bitmap); //m_bitmap와 dcMem2를 연결한다.

	//버튼 배경 초기화....
	CRect btnRect;
	GetClientRect(&btnRect);
	dcMem2.FillSolidRect(btnRect, m_bkcolor);
	dcMem2.StretchBlt((rect.Width() - bsize.cx) / 2, (rect.Height() - bsize.cy) / 2, 
		bsize.cx, bsize.cy,//rect.Width(), rect.Height(), 
		&dcMem1, 0, 0, bm.bmWidth, bm.bmHeight,
		SRCCOPY); //m_bitmap로 stretch되어서 들어간다.
	CButton::SetBitmap((HBITMAP)m_bitmap);
	dcMem1.SelectObject(oldbmp);
	dcMem1.DeleteDC();
	dcMem2.DeleteDC();
	BMP.DeleteObject();
	tmpBMP.DeleteObject();
	return true;

}

bool CBmpButton::LoadBitmap(CString filename, bool stretch)
{
	HBITMAP hbitmap;

	hbitmap = (HBITMAP)::LoadImage(NULL, filename,
		IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE|LR_CREATEDIBSECTION);
	if (hbitmap == NULL) {
		Invalidate();
		return false;
	}
	
	if (!LoadBitmap(hbitmap, stretch)) return false;

	::DeleteObject(hbitmap);

	return true;
}

bool CBmpButton::LoadBitmap(HBITMAP hBitmap, bool stretch)
{
//-- by iknow... 2007.4.20 --// vista bmp 
	if (IsVistaLater())
	{
		CButton::SetBitmap(hBitmap);
		return true;
	}

	m_bitmap.DeleteObject();

	BITMAP bm;
	::GetObject(hBitmap, sizeof(BITMAP), &bm);
	//Bitmap Size와 버튼 크기를 고려해서 Bitmap 원형이 깨지지 않게 만든다.
	CSize bsize;
	CRect rect;
	GetClientRect(rect); //Button Size
	rect.DeflateRect(3, 3);
	if (stretch) { //Bitmap 크기를 Button에 맞춘다.
		long value1, value2;
		double scale;

		//Scale
		bsize.cx = bm.bmWidth;
		bsize.cy = bm.bmHeight;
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
	} else {
		bsize.cx = bm.bmWidth;
		bsize.cy = bm.bmHeight;
	}

	CClientDC dc(this);

	CDC dcMem1, dcMem2;
	if (!dcMem1.CreateCompatibleDC(&dc)) return false;
	if (!dcMem2.CreateCompatibleDC(&dc)) return false;
	
	CBitmap *oldbmp, tmpBMP, *orgBMP;
	orgBMP = CBitmap::FromHandle(hBitmap);
	tmpBMP.CreateCompatibleBitmap(&dc, bm.bmWidth, bm.bmHeight);
	oldbmp = dcMem1.SelectObject(&tmpBMP);
	//버튼 배경 초기화....
	dcMem1.FillSolidRect(0, 0, bm.bmWidth, bm.bmHeight, m_bkcolor);
	DrawTransparent(&dcMem1, 0, 0, *orgBMP, m_transcolor);

	m_bitmap.CreateCompatibleBitmap(&dc, rect.Width(),rect.Height());
	dcMem2.SelectObject(&m_bitmap); //m_bitmap와 dcMem2를 연결한다.
	

	//버튼 배경 초기화....
	CRect btnRect;
	GetClientRect(&btnRect);
	dcMem2.FillSolidRect(btnRect, m_bkcolor);
	dcMem2.StretchBlt((rect.Width() - bsize.cx) / 2, (rect.Height() - bsize.cy) / 2, 
					 bsize.cx, bsize.cy,//rect.Width(), rect.Height(), 
					 &dcMem1, 0, 0, bm.bmWidth, bm.bmHeight,
					 SRCCOPY); //m_bitmap로 stretch되어서 들어간다.
	CButton::SetBitmap((HBITMAP)m_bitmap);
	dcMem1.DeleteDC();
	dcMem2.DeleteDC();
//	orgBMP->DeleteObject(); // 지우면 안되지...

	return true;
}

void CBmpButton::DeleteObject()
{
	m_bitmap.DeleteObject();
	Invalidate();
}

LRESULT CBmpButton::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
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
	
	return CButton::WindowProc(message, wParam, lParam);
}

void CBmpButton::SetToolTip(CString tooltip)
{
	if (m_ToolTip) delete m_ToolTip;
	m_ToolTip = NULL;
	EnableToolTips(true);
	m_ToolTip = new CToolTipCtrl;
	if (m_ToolTip == NULL) return;
	VERIFY(m_ToolTip->Create(this, TTS_ALWAYSTIP));
	CRect rect;
	GetClientRect(rect);
	m_ToolTip->AddTool(this, (LPCTSTR)tooltip, &rect, GetDlgCtrlID());
	m_ToolTip->Activate(TRUE);
}

void CBmpButton::UpdateToolTip(CString tooltip)
{
	if (m_ToolTip) {
		m_ToolTip->Activate(FALSE);
		m_ToolTip->UpdateTipText((LPCTSTR)tooltip, this, GetDlgCtrlID());
		m_ToolTip->Activate(TRUE);
	}
}

void CBmpButton::SetBkColor(COLORREF color)
{
	m_bkcolor = color;
}

void CBmpButton::SetTransparentColor(COLORREF color)
{
	m_transcolor = color;
}

void CBmpButton::DrawTransparent(CDC*pDC, int x, int y, CBitmap& orgBMP, COLORREF crColor)
{
	BITMAP bm;
	orgBMP.GetObject(sizeof(BITMAP), &bm);
	CPoint size(bm.bmWidth, bm.bmHeight);
	pDC->DPtoLP(&size);
	CPoint org(0, 0);
	pDC->DPtoLP(&org);

	//메모리 DC(dcImage)를 생성하고, 거기에 비트맵을 선택한다.
	CDC dcImage;
	dcImage.CreateCompatibleDC(pDC);
	CBitmap* pOldBitmapImage = dcImage.SelectObject(&orgBMP);
	dcImage.SetMapMode(pDC->GetMapMode());

	//두번째 메모리 DC(dcAn)를 생성하고, 그 안에 AND 마스크를 만든다
	CDC dcAnd;
	dcAnd.CreateCompatibleDC(pDC);
	dcAnd.SetMapMode(pDC->GetMapMode());

	CBitmap bitmapAnd;
	bitmapAnd.CreateBitmap(bm.bmWidth, bm.bmHeight, 1, 1, NULL);
	CBitmap* pOldBitmapAnd = dcAnd.SelectObject(&bitmapAnd);

	dcImage.SetBkColor(crColor);
	dcAnd.BitBlt(org.x, org.y, size.x, size.y, &dcImage, org.x, org.y, SRCCOPY);

	//세번째 메모리 DC(dcXor)를 생성하고, 그 안에 XOR 마스크를 만든다
	CDC dcXor;
	dcXor.CreateCompatibleDC(pDC);
	dcXor.SetMapMode(pDC->GetMapMode());

	CBitmap bitmapXor;
	bitmapXor.CreateCompatibleBitmap(&dcImage, bm.bmWidth, bm.bmHeight);
	CBitmap* pOldBitmapXor = dcXor.SelectObject(&bitmapXor);

	dcXor.BitBlt(org.x, org.y, size.x, size.y, &dcImage, org.x, org.y, SRCCOPY);

	dcXor.BitBlt(org.x, org.y, size.x, size.y, &dcAnd, org.x, org.y, 0x220326);
	//0x220326 dcXor = (NOT dcAnd) AND dcXor

	//목적 사각형 안의 픽실을 임시 메모리 DC(dcTemp)로 복사한다.
	CDC dcTemp;
	dcTemp.CreateCompatibleDC(pDC);
	dcTemp.SetMapMode(pDC->GetMapMode());

	CBitmap bitmapTemp;
	bitmapTemp.CreateCompatibleBitmap(&dcImage, bm.bmWidth, bm.bmHeight);
	CBitmap* pOldBitmapTemp = dcTemp.SelectObject(&bitmapTemp);

	dcTemp.BitBlt(org.x, org.y, size.x, size.y, pDC, x, y, SRCCOPY);

	//AND와 XOR 마스크를 적용한 마지막 이미지를 임시 메모리 DC안의 이미지로 생성한다.
	dcTemp.BitBlt(org.x, org.y, size.x, size.y, &dcAnd, org.x, org.y, SRCAND);

	dcTemp.BitBlt(org.x, org.y, size.x, size.y, &dcXor, org.x, org.y, SRCINVERT);

	//화면에 결과 이미지를 블릿한다.
	pDC->BitBlt(x, y, size.x, size.y, &dcTemp, org.x, org.y, SRCCOPY);

	//기본 비트맵을 복원한다.
	dcTemp.SelectObject(pOldBitmapTemp);
	dcXor.SelectObject(pOldBitmapXor);
	dcAnd.SelectObject(pOldBitmapAnd);
	dcImage.SelectObject(pOldBitmapImage);
}
