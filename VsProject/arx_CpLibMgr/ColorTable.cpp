// ColorTable.cpp: implementation of the CColorTable class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ColorTable.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CColorTable::CColorTable()
{
	MARGIN = 1;
	VCOUNT = 10;
}

CColorTable::~CColorTable()
{
	m_list.RemoveAll();
}

BEGIN_MESSAGE_MAP(CColorTable, CWnd)
	//{{AFX_MSG_MAP(CColorTable)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CColorTable::Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd) 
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

void CColorTable::OnPaint() 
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
}

void CColorTable::Add(COLORREF color)
{
	m_list.AddTail(color);
	//OnPaint();
}

void CColorTable::OnLButtonDown(UINT nFlags, CPoint point) 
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
					m_Index = index;
					code = NM_CLICK;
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

/* Index Table

  8	18	
  6	.
  4	.
  2	.
  0	10

  1	11
  3	.
  5	.
  7	.
  9	19

*/
CRect CColorTable::GetRect(int index)
{
	CRect btnRect, colorRect(0, 0, 0, 0);
	if (m_list.GetCount() == 0) return colorRect;
	int HCOUNT = m_list.GetCount() / VCOUNT; //세로축을 기준으로 가로 색상의 수 계산
	if (HCOUNT == 0) return colorRect;
	//이미지의 사이즈/////////////////////////////////////////
	GetClientRect(btnRect);
	int WIDTH = (btnRect.Width()-MARGIN*(HCOUNT-1))/HCOUNT;
	int HEIGHT = (btnRect.Height()-MARGIN*(VCOUNT-1))/VCOUNT;
	///////////////////////////////////////////////////////////
	//해당 색상의 위치 인덱스 계산
	int xPos = index / VCOUNT; 
	int yPos = index % VCOUNT;
	int YP[10] = { 4, 5, 3, 6, 2, 7, 1, 8, 0, 9 }; //실제 Y 인덱스

	colorRect.SetRect(WIDTH*xPos+MARGIN*xPos, HEIGHT*YP[yPos]+MARGIN*YP[yPos],
			WIDTH*xPos+MARGIN*xPos+WIDTH, HEIGHT*YP[yPos]+MARGIN*YP[yPos]+HEIGHT);

	int OX, OY;
	OX = (btnRect.Width() - WIDTH*HCOUNT - MARGIN*(HCOUNT-1))/2;
	OY = (btnRect.Height() - HEIGHT*VCOUNT - MARGIN*(VCOUNT-1))/2;

	colorRect.OffsetRect(OX, OY);

	return colorRect;
}
