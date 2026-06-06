// ColorBar.cpp: implementation of the CColorBar class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ColorBar.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CColorBar::CColorBar()
{
	m_bkColor = ::GetSysColor(COLOR_BTNFACE);
	MARGIN = 2;
	BOUNDARY = FALSE;
}

CColorBar::~CColorBar()
{
	m_list.RemoveAll();
}

BEGIN_MESSAGE_MAP(CColorBar, CWnd)
	//{{AFX_MSG_MAP(CColorBar)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CColorBar::Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd) 
{
	// create window
	BOOL ret;
	static CString className = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW,AfxGetApp()->LoadStandardCursor(IDC_ARROW));
	ret = CWnd::CreateEx(0/*WS_EX_CLIENTEDGE*/,className,NULL,dwStyle, 
		rect.left,rect.top,rect.right - rect.left,rect.bottom - rect.top,
		pParentWnd->GetSafeHwnd(),0);

	m_time = CTime(1980, 1, 1, 1, 1, 1); //Initialize time
	m_Index = -1;
	return ret;
}

void CColorBar::OnPaint() 
{
	CPaintDC dc(this);
	if (m_list.GetCount()) {
		POSITION POS = m_list.GetHeadPosition();
		int index = 0;
		while (POS) {
			COLORREF color = m_list.GetNext(POS);
			CRect rect = GetRect(index++);
			dc.Rectangle(rect);
			rect.DeflateRect(1, 1);
			dc.FillSolidRect(rect, color);
		}
	}
	if (BOUNDARY) {
		CRect rect;
		GetClientRect(&rect);
		dc.SelectStockObject(NULL_BRUSH);
		dc.Rectangle(rect);
	}
}

void CColorBar::Add(COLORREF color)
{
	m_list.AddTail(color);
	//OnPaint();
}

void CColorBar::SetBkColor(COLORREF color)
{
	m_bkColor = color;
	Invalidate();
}

COLORREF CColorBar::GetBkColor()
{
	return m_bkColor;
}

BOOL CColorBar::OnEraseBkgnd(CDC* pDC) 
{
	CRect rect;
	GetClientRect(&rect);
	pDC->FillSolidRect(rect, m_bkColor);

	return CWnd::OnEraseBkgnd(pDC);
}

CRect CColorBar::GetRect(int index)
{
	CRect btnRect, colorRect(0, 0, 0, 0);
	if (m_list.GetCount() == 0) return colorRect;
	GetClientRect(btnRect);

	int WIDTH = (btnRect.Width()-MARGIN*(m_list.GetCount()-1))/m_list.GetCount();
	int HEIGHT = btnRect.Height();

	colorRect.SetRect(WIDTH*index+MARGIN*index, 0, 
		WIDTH*index+MARGIN*index+WIDTH, HEIGHT);
	return colorRect;
}

void CColorBar::OnLButtonDown(UINT nFlags, CPoint point) 
{
	CWnd::OnLButtonDown(nFlags, point);

	CTime OldTime = m_time;
	m_time = CTime::GetCurrentTime();
	UINT code = NM_CLICK;
	CTimeSpan Span = m_time - OldTime;
	if (Span.GetSeconds() < 1) code = NM_DBLCLK;
	//선택 칼라를 WM_NOTIFY 메세지를 통해서 보낸다.
	if (m_list.GetCount()) {
		POSITION POS = m_list.GetHeadPosition();
		int index = 0;
		while (POS) {
			COLORREF color = m_list.GetNext(POS);
			CRect rect = GetRect(index);
			if (rect.PtInRect(point) && GetParent() && GetParent()->GetSafeHwnd()) {
				if (m_Index != index) {
					code = NM_CLICK;
					m_Index = index;
				}
				NMHDR hdr;
				hdr.hwndFrom = GetSafeHwnd();
				hdr.idFrom = index;
				hdr.code = code;
				GetParent()->SendMessage(WM_NOTIFY, (WPARAM)color, (LPARAM)&hdr);
				break;
			} //end if
			index++;
		} //end while
	} //end if
}

void CColorBar::SetBoundary(BOOL draw)
{
	BOUNDARY = draw;
}
