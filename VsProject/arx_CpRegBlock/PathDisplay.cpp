/*
 *  PathDisplay.cpp
 *
 *  CPathDisplay implementation
 *    A simple class for displaying long filespecs in static text controls
 *
 */

#include "stdafx.h"
#include "PathDisplay.h"

//#ifdef _DEBUG
//#define new DEBUG_NEW
//#undef THIS_FILE
//static char THIS_FILE[] = __FILE__;
//#endif

/////////////////////////////////////////////////////////////////////////////
// CPathDisplay

CPathDisplay::CPathDisplay(DWORD  dwFormat      /* = DT_LEFT | DT_NOPREFIX | DT_VCENTER */,
   BOOL   bPathEllipsis /* = FALSE */ )
{
	m_bPathEllipsis = bPathEllipsis;
	m_dwFormat = dwFormat;

	m_crTextColor = ::GetSysColor(COLOR_WINDOWTEXT);
    m_crBkColor = ::GetSysColor(COLOR_3DFACE);

	m_text.Empty();
	
	m_isToolTip = false;
}

CPathDisplay::~CPathDisplay()
{
	if (m_isToolTip) delete m_tooltip;
}

BEGIN_MESSAGE_MAP(CPathDisplay, CStatic)
	//{{AFX_MSG_MAP(CPathDisplay)
	ON_WM_PAINT()
 	ON_WM_ERASEBKGND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPathDisplay message handlers

BOOL CPathDisplay::OnEraseBkgnd(CDC* pDC) 
{
	RECT  rectWnd;    // window rectangle
	
	// Erase background
	GetClientRect(&rectWnd);
	pDC->FillSolidRect(&rectWnd, m_crBkColor);
	return (TRUE);
}

void CPathDisplay::OnPaint() 
{
	CPaintDC dc(this);  // device context for painting
	DWORD    dwFormat;  // text format
	RECT	 rectWnd;	// window rectangle
	CWnd*    pWndParent = NULL;    // parent window

	// Set default font
	pWndParent = GetParent();
	if (pWndParent)
		dc.SelectObject(pWndParent->GetFont());

	// Draw text
	dc.SetTextColor(m_crTextColor);
	dc.SetBkColor(m_crBkColor);
	GetClientRect(&rectWnd);
	dwFormat = m_dwFormat | (m_bPathEllipsis ? DT_PATH_ELLIPSIS : DT_END_ELLIPSIS);
	rectWnd.top += 3;
	::DrawText (dc.m_hDC,
				m_text.GetBuffer(0),
				m_text.GetLength(),
				&rectWnd,
				dwFormat);

	// Do not call CButton::OnPaint() for painting messages
}

void CPathDisplay::SetBkColor(COLORREF color)
{
	_ASSERT(::IsWindow(m_hWnd));

    m_crBkColor = color;

    Invalidate();
}

void CPathDisplay::SetTextColor(COLORREF color)
{
	_ASSERT(::IsWindow(m_hWnd));

    m_crTextColor = color;

    Invalidate();
}

void CPathDisplay::SetText(CString str)
{
	_ASSERT(::IsWindow(m_hWnd));

    m_text = str;

	if (m_isToolTip) UpdateToolTip();
	else CreateToolTip();

    Invalidate();
}

CString CPathDisplay::GetText()
{
	return m_text;
}

void CPathDisplay::SetInfo(UINT nID, CWnd * pParent, bool Path)
{
	m_nID = nID;
	SubclassDlgItem(nID, pParent);
	SetPath(Path);
	SetFormat(DT_LEFT | DT_VCENTER);
	if (m_isToolTip)
		UpdateToolTip();
	else CreateToolTip();  
}

void CPathDisplay::CreateToolTip()
{
	m_isToolTip = true;
	EnableToolTips(true);
	VERIFY(m_tooltip.Create(this, TTS_ALWAYSTIP));
	CRect rect;
	GetClientRect(rect);
	m_tooltip.AddTool(this, (LPCTSTR)m_text, &rect, m_nID);
	m_tooltip.Activate(TRUE);
}

void CPathDisplay::UpdateToolTip()
{
	if (m_isToolTip) {
		m_tooltip.Activate(FALSE);
		m_tooltip.UpdateTipText((LPCTSTR)m_text, this, m_nID);
		m_tooltip.Activate(TRUE);
	}
}

LRESULT CPathDisplay::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	// TODO: Add your specialized code here and/or call the base class
	switch (message)
	{
	case WM_LBUTTONDOWN:
	case WM_RBUTTONDOWN:
	case WM_MBUTTONDOWN:
	case WM_LBUTTONUP:
	case WM_MBUTTONUP:
	case WM_RBUTTONUP:
		return NULL;
	case WM_MOUSEMOVE:
		{
			if (m_isToolTip) {
				MSG msg;
				msg.hwnd = this->m_hWnd;
				msg.message = message;
				msg.wParam = wParam;
				msg.lParam = lParam;
				m_tooltip.Activate(TRUE);
				m_tooltip.RelayEvent(&msg);
			}
		}
	}
	return CStatic::WindowProc(message, wParam, lParam);
}
