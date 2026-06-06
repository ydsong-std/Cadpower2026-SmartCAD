// TitleTip.cpp : implementation file
//

#include "stdafx.h"
#include "TitleTip.h"


// CTitleTip

IMPLEMENT_DYNAMIC(CTitleTip, CWnd)

CTitleTip::CTitleTip()
{
	WNDCLASS wndcls;
    HINSTANCE hInst = AfxGetInstanceHandle();
    if(!(::GetClassInfo(hInst, TITLETIP_CLASSNAME, &wndcls)))    
	{
        wndcls.style            = CS_SAVEBITS ;
        wndcls.lpfnWndProc      = ::DefWindowProc;
        wndcls.cbClsExtra       = wndcls.cbWndExtra = 0;
        wndcls.hInstance        = hInst;
        wndcls.hIcon            = NULL;
        wndcls.hCursor          = LoadCursor( hInst, IDC_ARROW );
        wndcls.hbrBackground    = (HBRUSH)(COLOR_INFOBK + 1);
        wndcls.lpszMenuName     = NULL;
        wndcls.lpszClassName    = TITLETIP_CLASSNAME;

        if (!AfxRegisterClass(&wndcls)) 
			AfxThrowResourceException();
    }
}

CTitleTip::~CTitleTip()
{
}


BEGIN_MESSAGE_MAP(CTitleTip, CWnd)
END_MESSAGE_MAP()



// CTitleTip message handlers
void CTitleTip::Show(CRect rectTitle,LPCTSTR lpszTitleText,int xoffset /*=0*/)
{
    ASSERT( ::IsWindow( m_hWnd ) );
    ASSERT( !rectTitle.IsRectEmpty() );

    if( IsWindowVisible() )
		return;
        
    m_rectTitle.top = -1;
    m_rectTitle.left = -xoffset;
    m_rectTitle.right = rectTitle.Width()-xoffset;
    m_rectTitle.bottom = rectTitle.Height();
    m_pParentWnd->ClientToScreen( rectTitle );

    CClientDC dc(this);
    CString strTitle(lpszTitleText);
    CFont *pFont = m_pParentWnd->GetFont();
    CFont *pFontDC = dc.SelectObject( pFont );
    CRect rectDisplay = rectTitle;
    CSizesize = dc.GetTextExtent( strTitle );

    rectDisplay.left += xoffset;
    rectDisplay.right = rectDisplay.left + size.cx + 5;
    // 만약 텍스트가 공간에 맞다면 보이지 않는다.

    if( rectDisplay.right <= rectTitle.right-xoffset )              
		return;

    SetWindowPos( &wndTop, rectDisplay.left, rectDisplay.top, 
		rectDisplay.Width(), rectDisplay.Height(), 
		SWP_SHOWWINDOW|SWP_NOACTIVATE );

    dc.SetBkMode( TRANSPARENT );
    dc.TextOut( 0, -1, strTitle );        
    dc.SelectObject( pFontDC );
    SetCapture();
}

void CTitleTip::OnMouseMove(UINT nFlags, CPoint point)
{
    if( !m_rectTitle.PtInRect( point ) )         
	{
        ReleaseCapture();
        ShowWindow( SW_HIDE );

        // 메시지를 전달한다.
        ClientToScreen( &point );
        CWnd *pWnd = WindowFromPoint( point );
        if( pWnd == this ) pWnd = m_pParentWnd;
        pWnd->ScreenToClient( &point );
        pWnd->PostMessage(WM_MOUSEMOVE, nFlags, MAKELONG( point.x, point.y ));
    }
}

BOOL CTitleTip::PreTranslateMessage(MSG* pMsg)
{
    CWnd *pWnd;
    switch( pMsg->message )      
	{
       case WM_LBUTTONDOWN:
       case WM_RBUTTONDOWN:
       case WM_MBUTTONDOWN:
             POINTS pts = MAKEPOINTS( pMsg->lParam );
             POINT  point;
             point.x = pts.x;
             point.y = pts.y;
             ClientToScreen( &point );
             pWnd = WindowFromPoint( point );
             if( pWnd == this ) pWnd = m_pParentWnd;
             pWnd->ScreenToClient( &point );
             pMsg->lParam = MAKELONG( point.x, point.y );        
                        // 그냥 밑으로 가게 합니다.
       case WM_KEYDOWN:
       case WM_SYSKEYDOWN:
             ReleaseCapture( );
             ShowWindow( SW_HIDE );
             m_pParentWnd->PostMessage(pMsg->message, pMsg->wParam, pMsg->lParam);
             return TRUE;
    }
    
	if( GetFocus() == NULL )       
	{
       ReleaseCapture();
       ShowWindow( SW_HIDE );
       return TRUE;
    }
       
	return CWnd::PreTranslateMessage(pMsg);
}






