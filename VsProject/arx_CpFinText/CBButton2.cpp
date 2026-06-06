// CBButton.cpp : implementation file
//

#include "stdafx.h"
#include "stdafx.h"

//#include "CBButton.h"	//-- by iknow... 2006.5.15 --//

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCBButton2

CCBButton2::CCBButton2()
{
	m_isToolTip = false;
	m_ID = 0;
}

CCBButton2::~CCBButton2()
{
	m_bitmap.DeleteObject();
}


BEGIN_MESSAGE_MAP(CCBButton2, CButton)
	//{{AFX_MSG_MAP(CCBButton2)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCBButton2 message handlers

bool CCBButton2::SetInfo(UINT btnID, CWnd * pParent, UINT resourceID, bool stretch)
{
	if (!Attach(btnID, pParent))
		return false;

	if (!LoadBitmap(resourceID, stretch)) return false;
	return true;
}

bool CCBButton2::Attach(UINT btnID, CWnd* pParent)
{
	m_ID = btnID;
	if (!SubclassDlgItem(btnID, pParent))
		return false;

	//[20120704]JGKang_윈도우7 테마 관련 Push Like Radio Button 문제 해결을 위해
	if( IsWindow(m_hWnd) ) SetWindowTheme(m_hWnd, L"", L"");

	return true;
}

bool CCBButton2::LoadBitmap(UINT resourceID, bool stretch)
{
//-- by iknow... 2007.4.20 --// vista bmp 
	if (IsVistaLater())
	{						
		m_bitmap.DeleteObject();
		m_bitmap.LoadBitmap(resourceID);
		CButton::SetBitmap((HBITMAP)m_bitmap);
		return true;
	}

	if (stretch) { //Bitmap 크기를 Button에 맞춘다.
		CBitmap BMP;
		BMP.LoadBitmap(resourceID);
		CRect rect;
		GetClientRect(rect);
		rect.DeflateRect(3, 3);
		CClientDC dc(this);

		CDC dcMem1, dcMem2;
		if (!dcMem1.CreateCompatibleDC(&dc)) return false;
		if (!dcMem2.CreateCompatibleDC(&dc)) return false;
		dcMem1.SelectObject(&BMP);
		m_bitmap.CreateCompatibleBitmap(&dc, rect.Width(),rect.Height());
		dcMem2.SelectObject(&m_bitmap); //m_bitmap와 dcMem2를 연결한다.
		
		BITMAP m_bmInfo;
		BMP.GetBitmap(&m_bmInfo);

		dcMem2.StretchBlt(0, 0, rect.Width(), rect.Height(), 
						 &dcMem1, 0, 0, m_bmInfo.bmWidth-1, m_bmInfo.bmHeight-1,
						 SRCCOPY); //m_bitmap로 stretch되어서 들어간다.
		SetBitmap((HBITMAP)m_bitmap);
		BMP.DeleteObject();
	} else {
		m_bitmap.LoadBitmap(resourceID);
		SetBitmap((HBITMAP)m_bitmap);
	}
	return true;
}

void CCBButton2::DeleteObject()
{
	m_bitmap.DeleteObject();
}

LRESULT CCBButton2::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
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
			if (m_isToolTip) {
				MSG msg;
				msg.hwnd = this->m_hWnd;
				msg.message = message;
				msg.wParam = wParam;
				msg.lParam = lParam;
				m_ToolTip.Activate(TRUE);
				m_ToolTip.RelayEvent(&msg);
			}
		}
	}
	
	return CButton::WindowProc(message, wParam, lParam);
}

void CCBButton2::SetToolTip(CString tooltip)
{
	m_isToolTip = true;
	EnableToolTips(true);
	VERIFY(m_ToolTip.Create(this, TTS_ALWAYSTIP));
	CRect rect;
	GetClientRect(rect);
	m_ToolTip.AddTool(this, (LPCTSTR)tooltip, &rect, m_ID);
	m_ToolTip.Activate(TRUE);
}

void CCBButton2::UpdateToolTip(CString tooltip)
{
	if (m_isToolTip) {
		m_ToolTip.Activate(FALSE);
		m_ToolTip.UpdateTipText((LPCTSTR)tooltip, this, m_ID);
		m_ToolTip.Activate(TRUE);
	}
}
