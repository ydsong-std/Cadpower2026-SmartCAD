// CBButton.cpp : implementation file
//

#include "stdafx.h"
#include "CBButton.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCBButton

CBButton::CBButton()
{
	m_ID = 0;
	m_ToolTip = NULL;
	m_bkcolor = GetSysColor(COLOR_BTNFACE);
}

CBButton::~CBButton()
{
	m_bitmap.DeleteObject();
	if (m_ToolTip) delete m_ToolTip;
}


BEGIN_MESSAGE_MAP(CBButton, CButton)
	//{{AFX_MSG_MAP(CCBButton)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCBButton message handlers

bool CBButton::SetInfo(UINT btnID, CWnd * pParent, UINT resourceID, bool stretch)
{
	if (!Attach(btnID, pParent))
		return false;

	if (!LoadBitmap(resourceID, stretch)) return false;
	return true;
}

bool CBButton::Attach(UINT btnID, CWnd * pParent)
{
	m_ID = btnID;
	if (!SubclassDlgItem(btnID, pParent))
		return false;
	return true;
}

bool CBButton::LoadBitmap(UINT resourceID, bool stretch)
{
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

	CClientDC dc(this);  // 2007.1 x64 Migration  (x64 플랫폼에서 이미지 로드 에러)

	CDC dcMem1, dcMem2;
	if (!dcMem1.CreateCompatibleDC(&dc)) return false;
	if (!dcMem2.CreateCompatibleDC(&dc)) return false;
	CBitmap *oldbmp;
	oldbmp = dcMem1.SelectObject(&BMP);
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
	CButton::SetBitmap((HBITMAP)oldbmp);
	dcMem1.SelectObject(oldbmp);
	dcMem1.DeleteDC();
	dcMem2.DeleteDC();
	BMP.DeleteObject();

	//CButton::SetBitmap((HBITMAP)BMP);
	//BMP.DeleteObject();


	//void SomeDrawObject(CDC *pDC, BOOLEAN isReverse)
	//{
	//	CBitmap bitmap, *pOldBitmap;
	//	CDC memDC;           
	//	memDC.CreateCompatibleDC(pDC);              /* create memory DC */
	//	bitmap.CreateCompatibleBitmap(pDC, wWidth, wHeight);    /* create blank bitmap */
	//	pOldBitmap = memDC.SelectObject(&bitmap);
	//	/*
	//	Drawing something using Device Context drawing method
	//	.
	//	.
	//	.
	//	below code is example
	//	*/
	//	memDC.SetPixel(100, 100, RGB(128, 128, 128));      /* drawing something on bitmap */

	//	if(isReverse) {         /* drawing option is normal */
	//		pDC->FillSolidRect(0, 0, x, y, RGB(255, 255, 255));          /* fill bitmap with white color */
	//		pDC->StretchBlt(0,0, 100, 100, &memDC, 0, 0, 100, 100, SRCINVERT);
	//	}
	//	else                                                /* drawing option is revserse */
	//	{
	//		pDC->FillSolidRect(0, 0, x, y, RGB(0,0,0));     /* fill bitmap with black color */
	//		pDC->StretchBlt(0,0, 100, 100, &memDC, 0, 0, 100, 100, SRCCOPY);                       
	//	}
	//	memDC.SelectObject(pOldBitmap);  /* change original bitmap */
	//	memDC.DeleteDC();                                   /* release memory DC */
	//}


	return true;
}

bool CBButton::LoadBitmap(CString filename, bool stretch)
{
	HBITMAP hbitmap;

	m_bitmap.DeleteObject();

	hbitmap = (HBITMAP)::LoadImage(AfxGetInstanceHandle(), filename,
		IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE|LR_CREATEDIBSECTION);
	if (hbitmap == NULL) {
		Invalidate();
		return false;
	}
	BITMAP bm;
	::GetObject(hbitmap, sizeof(BITMAP), &bm);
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
		bsize.cx = rect.Width();
		bsize.cy = rect.Height();
	}

	CClientDC dc(this);

	CDC dcMem1, dcMem2;
	if (!dcMem1.CreateCompatibleDC(&dc)) return false;
	if (!dcMem2.CreateCompatibleDC(&dc)) return false;
	::SelectObject(dcMem1.m_hDC, hbitmap);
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
	::DeleteObject(hbitmap);
	return true;
}

void CBButton::DeleteObject()
{
	m_bitmap.DeleteObject();
	Invalidate();
}

LRESULT CBButton::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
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

void CBButton::SetToolTip(CString tooltip)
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

void CBButton::UpdateToolTip(CString tooltip)
{
	if (m_ToolTip) {
		m_ToolTip->Activate(FALSE);
		m_ToolTip->UpdateTipText((LPCTSTR)tooltip, this, m_ID);
		m_ToolTip->Activate(TRUE);
	}
}

bool CBButton::SetBitmap(HBITMAP hbmp, bool stretch)
{
	//Bitmap Size와 버튼 크기를 고려해서 Bitmap 원형이 깨지지 않게 만든다.
	if (stretch) { //Bitmap 크기를 Button에 맞춘다.
		CSize bsize;
		CBitmap *BMP;
		BMP = CBitmap::FromHandle(hbmp);
		BITMAP m_bmInfo;
		BMP->GetBitmap(&m_bmInfo);
		CRect rect;
		GetClientRect(rect); //Button Size
		rect.DeflateRect(3, 3);
		long value1, value2;
		double scale;

		//Scale
		bsize.cx = m_bmInfo.bmWidth;
		bsize.cy = m_bmInfo.bmHeight;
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

		CClientDC dc(this);

		CDC dcMem1, dcMem2;
		if (!dcMem1.CreateCompatibleDC(&dc)) return false;
		if (!dcMem2.CreateCompatibleDC(&dc)) return false;
		dcMem1.SelectObject(BMP);
		m_bitmap.CreateCompatibleBitmap(&dc, rect.Width(),rect.Height());
		dcMem2.SelectObject(&m_bitmap); //m_bitmap와 dcMem2를 연결한다.
		
		//버튼 배경 초기화....
		CBrush Brush(m_bkcolor), *OldBrush;
		CPen Pen(PS_SOLID, 1, m_bkcolor), *oldpen;
		OldBrush = dcMem2.SelectObject(&Brush);
		oldpen = dcMem2.SelectObject(&Pen);
		dcMem2.SetBkMode(OPAQUE);
		dcMem2.Rectangle(rect.left-3, rect.top-3, rect.right-3, rect.bottom-3);
		dcMem2.SelectObject(OldBrush);
		dcMem2.SelectObject(oldpen);
		Pen.DeleteObject();
		Brush.DeleteObject();
		dcMem2.StretchBlt((rect.Width() - bsize.cx) / 2, (rect.Height() - bsize.cy) / 2, 
						 bsize.cx, bsize.cy,//rect.Width(), rect.Height(), 
						 &dcMem1, 0, 0, m_bmInfo.bmWidth, m_bmInfo.bmHeight,
						 SRCCOPY); //m_bitmap로 stretch되어서 들어간다.
		CButton::SetBitmap((HBITMAP)m_bitmap);
		BMP->DeleteObject();
	} else {
		CBitmap *BMP = CBitmap::FromHandle(hbmp);
		BITMAP sBMP;
		BMP->GetBitmap(&sBMP);
		m_bitmap.CreateBitmapIndirect(&sBMP);
		CButton::SetBitmap((HBITMAP)m_bitmap);
	}
	return true;
}

void CBButton::SetBkColor(COLORREF color)
{
	m_bkcolor = color;
}