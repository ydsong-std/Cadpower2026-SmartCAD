// PreviewCtrl.cpp : implementation file
//

#include "stdafx.h"
//#include "dspmfc.h"
#include "PreviewCtrl.h"

#include <math.h>
//#include "resource.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// PreviewCtrl

PreviewCtrl::PreviewCtrl()
: m_border(2)
{
	SetDoubleBuffer(true);
	DrawBackground(false);
	DrawBorder(true);
	//SetBorder(SUNKEN);
	SetBorder(LOW);
	SetAutoFocus(false);
	selected = false;
	mouseX = mouseY = 0;

	m_bitmap_info.biSize = sizeof(BITMAPINFOHEADER);
	m_bitmap_info.biWidth = 50;
	m_bitmap_info.biHeight = -50;
	m_bitmap_info.biPlanes = 1;
	m_bitmap_info.biBitCount = 32;
	m_bitmap_info.biCompression = BI_RGB;
	m_bitmap_info.biSizeImage = 0;
	m_bitmap_info.biXPelsPerMeter = 0;
	m_bitmap_info.biYPelsPerMeter = 0;
	m_bitmap_info.biClrUsed = 0;
	m_bitmap_info.biClrImportant = 0;

	m_dZoom = 1;
	m_dZoomTolerance = 0.1;
	m_CX=0;	// 현재 환면의 DX
	m_CY=0;	// 현재 화면의 DY;
	m_mnuID = IDCM_ZOOM_WINDOW;
	m_bZoom = TRUE;
	m_bPan = TRUE;
	m_dispCFG = DISP_NONE;
	// color 설정
	m_colBackground = RGB(255,255,255);
	m_colEntity = RGB(0,0,0);
	m_colMarkText = RGB(147,189,245);

	// Enable Option
	m_enOption = EN_NONE;
/*	for(int i=0; i<10; i++)
	{
		poles.Add(Pole(rand()%150,rand()% 150));
	}
*/
/*	CpDbList *pList = &m_list;
	CpDbPoint *pPt;
	pPt->SetPoint(50,80);
	pList->AddTail(pPt);
	
	pPt = new CpDbPoint;
	pPt->SetPoint(190,100);
	pList->AddTail(pPt);

	pPt = new CpDbPoint;
	pPt->SetPoint(200,130);
	pList->AddTail(pPt);

	pPt = new CpDbPoint;
	pPt->SetPoint(300,250);
	pList->AddTail(pPt);

	pPt = new CpDbPoint;
	pPt->SetPoint(200,290);
	pList->AddTail(pPt);

	pPt = new CpDbPoint;
	pPt->SetPoint(100,250);
	pList->AddTail(pPt);
*/
}

PreviewCtrl::~PreviewCtrl()
{
	if(!m_list.IsEmpty())
		m_list.RemoveAllData();
}



///////////////////////////////////////////////////////////////////////////////////////////
// Virtual

void PreviewCtrl::Paint(CDC *dc)
{
	CRect rect;
	GetClientRect(rect);

	nico.DrawStretch(dc,0,0,GetWidth(), GetHeight());

	CPen pen(PS_SOLID,1, RGB(255,0,0));

	CPen* oldPen = dc->SelectObject(&pen);

	for(int i=0; i<poles.GetSize(); i++)
	{
		int x = poles[i].x;
		int y = poles[i].y;

		Circle(dc,x,y,5);
	}

	// ...
	CPen pen2(PS_SOLID,1, RGB(0,0,0));
	dc->SelectObject(&pen2);
/*	dc->MoveTo(0, rect.Height() / 2);
	dc->LineTo(rect.Width(), rect.Height() / 2);
	dc->MoveTo(rect.Width()/2, 0);
	dc->LineTo(rect.Width()/2, rect.Height() );
*/
	// Draw Objects
	DrawObject(dc);

	//축 표현을 이미지 기반으로 변경
	//이미지 기반으로 할 경우 다양한 형태로 지원이 가능하다.

	//-- by iknow... 2005.11.28 --//
	CAcModuleResourceOverride UseThis;	
	CBitmap BMP;
	BMP.LoadBitmap(IDB_AXIS_XY);
	if (!BMP.GetSafeHandle()) return;
	CRect rc;
	GetClientRect(rc);
	BITMAP BMPINFO;
	BMP.GetBitmap(&BMPINFO);
	int X, Y;
	X = 5;
	Y = rc.bottom - BMPINFO.bmHeight - 5;
	DrawTransparent(dc, X, Y, BMP, RGB(0, 0, 0));

	// Mouse Icon
	if(IsMouseIn()){
		CPen pen4(PS_SOLID, 1, RGB(50,150,150));
		dc->SelectObject(&pen4);
		dc->MoveTo(0, mouseY);
		dc->LineTo(rect.Width(), mouseY);
		dc->MoveTo(mouseX, 0);
		dc->LineTo(mouseX, rect.Height() );
	}	
	
	dc->SelectObject(oldPen);
}

void PreviewCtrl::DrawTransparent(CDC*pDC, int x, int y, CBitmap& orgBMP, COLORREF crColor)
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

	//기본 비트맵을 복운한다.
	dcTemp.SelectObject(pOldBitmapTemp);
	dcXor.SelectObject(pOldBitmapXor);
	dcAnd.SelectObject(pOldBitmapAnd);
	dcImage.SelectObject(pOldBitmapImage);
}


void PreviewCtrl::PreSubclassWindow() 
{
	// TODO: Add your specialized code here and/or call the base class
	ICONINFO info;
	HCURSOR cursor;

	//-- by iknow... 2005.11.28 --//
	CAcModuleResourceOverride UseThis;	
	HICON icon = AfxGetApp()->LoadIcon(IDI_ICON1);

	GetIconInfo(icon, &info);

	info.fIcon = FALSE;
	info.xHotspot = 30;
	info.yHotspot = 27;

	cursor = CreateIconIndirect(&info);
	
	SetCursor(cursor);
	BYTE* lp;
	CClientDC dc(this);

	hBmp = CreateDIBSection(dc.GetSafeHdc(), (LPBITMAPINFO)&m_bitmap_info, DIB_RGB_COLORS,(LPVOID*)&lp, NULL, 0);

	for(int h=0;h<50;h++)
	{
		for(int w=0;w<50;w++)
		{
			/**(lp++) = 255-5*w;	// Blue
			*(lp++) = 3*w+2*h;	// Green
			*(lp++) = 255-5*h;	// Red
			*(lp++) = 0;	// Reserved
			*/
			/**(lp++) = 193;	// Blue
			*(lp++) = 224;	// Green
			*(lp++) = 255;	// Red
			*(lp++) = 0;	// Reserved*/
			*(lp++) = 255;	// Blue
			*(lp++) = 255;	// Green
			*(lp++) = 255;	// Red
			*(lp++) = 0;	// Reserved
		}
	}

	nico.Attach(hBmp);
	
	CCanvas::PreSubclassWindow();	
	//CDialog::PreSubclassWindow();
}

// ~Virtual
///////////////////////////////////////////////////////////////////////////////////////////


BEGIN_MESSAGE_MAP(PreviewCtrl, CCanvas)
	//{{AFX_MSG_MAP(PreviewCtrl)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_MOUSEWHEEL()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// PreviewCtrl message handlers

int PreviewCtrl::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CCanvas::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	// TODO: Add your specialized creation code here

	return 0;
}

void PreviewCtrl::Circle(CDC *dc, int x, int y, int radius)
{
	dc->Arc(x-radius,y-radius,x+radius,y+radius,x-radius,y-radius,x-radius,y-radius);
}

CpDbList* PreviewCtrl::GetObjList()
{
	return &m_list;
}

// 기준점을 표시한다.
void PreviewCtrl::DrawBaseMark(CDC *pDC)
{
	CRect rc;
	CpGePoint2d pt;
	CoodToDC(pt, pt);
	rc.SetRect(pt.x, pt.y, pt.x, pt.y);
	rc.DeflateRect(3,3,3,3);
	CPen *open, pen;
	
	pen.CreatePen(PS_SOLID, 1, RGB(0,0,255));
	open = pDC->SelectObject(&pen);
	CBrush brush(RGB(0, 0, 255)), *oldBrush=NULL;

	// Ellilse는 SetectObject가 필요하고. FillRect는 안필요하다.
	//oldBrush = pDC->SelectObject(&brush);
	
	pDC->FillRect(rc, &brush);
	//pDC->Ellipse(rc);

	pDC->SelectObject(open);
	//pDC->SelectObject(oldBrush);
	pen.DeleteObject();	
}

void PreviewCtrl::DrawObject(CDC *pDC)
{
	CRect rc;
	GetClientRect(rc);
	InitializeView(rc.Width(), rc.Height());

	CpDbEntity *pEnt;
	CpDbPoint *pFirst, *pPt;
	CpDbList *pList = &m_list;
	CpGePoint2d pt;
	int nIdx=0;
	POSITION pos = pList->GetHeadPosition();
	if(!pos) return;

	while(pos){
		pEnt = (CpDbEntity *) pList->GetNext(pos);
		if(pEnt->GetKind() == DB_POINT){
			pPt = (CpDbPoint *) pEnt;
			if(pPt == pList->GetAt(pList->GetHeadPosition())){
				pt = pPt->GetOrigin();
				CoodToDC(pt, pt);
				pDC->MoveTo( (int)pt.x, (int)pt.y);
				pFirst = pPt;
			}
			else{
				pt = pPt->GetOrigin();
				CoodToDC(pt, pt);
				CPen *open, pen;
				pen.CreatePen(PS_SOLID, 1, m_colEntity);
				open = pDC->SelectObject(&pen);
				pDC->LineTo((int)pt.x, (int)pt.y);
				pDC->SelectObject(open);
				pen.DeleteObject();	
			}
		}

		//폰트 생성
		if(m_dispCFG & DISP_POINTNUMBER || m_dispCFG & DISP_POINTMARK){
			CString sDispTxt(_T("")), sPointMark, sPointNumber;
			int h=10;
			CFont font;

			sPointNumber.Format(_T("P%d"), nIdx++); 
			sPointMark.Format(_T("(%.2f, %.2f)"), pPt->GetOrigin().x, pPt->GetOrigin().y); 
			if(m_dispCFG & DISP_POINTNUMBER)
				sDispTxt += sPointNumber;
			if(m_dispCFG & DISP_POINTMARK)
				if(sDispTxt.IsEmpty())
					sDispTxt += sPointMark;
				else
					sDispTxt = sDispTxt + _T(" ") + sPointMark; 
 

			
			/*h = int(20 * m_dZoom);
			if (h < 2) continue;*/

			font.CreateFont(
			   h,						  // nHeight
			   0,                         // nWidth
			   int(1*10), // nEscapement
			   0,                         // nOrientation
			   FW_NORMAL,                 // nWeight
			   FALSE,                     // bItalic
			   FALSE,                     // bUnderline
			   0,                         // cStrikeOut
			   DEFAULT_CHARSET,           // nCharSet
			   OUT_DEFAULT_PRECIS,        // nOutPrecision
			   CLIP_DEFAULT_PRECIS,       // nClipPrecision
			   DEFAULT_QUALITY,           // nQuality
			   DEFAULT_PITCH,			  // nPitchAndFamily
			   _T(""));            // lpszFacename 

			//폰트 설정
			CFont *oldFont = pDC->SelectObject(&font);
			pDC->SetBkMode(TRANSPARENT);
			pDC->SetTextColor(m_colMarkText);
			pDC->TextOut(pt.x, pt.y, sDispTxt);
			pDC->SelectObject(oldFont);
			//폰트 해제
			font.DeleteObject();
		}

		// Circle
		{
		rc.SetRect(pt.x, pt.y, pt.x, pt.y);
		rc.DeflateRect(2,2,2,2);
		CPen *open, pen;
		pen.CreatePen(PS_SOLID, 1, RGB(255,0,0));
		open = pDC->SelectObject(&pen);
		pDC->Ellipse(rc);
		pDC->SelectObject(open);
		pen.DeleteObject();			
		}

		// Base Mark
		DrawBaseMark(pDC);

	}
	pt = pPt->GetOrigin();
	CoodToDC(pt, pt);
	pDC->LineTo( (int)pt.x, (int)pt.y);
//	pDC->LineTo( (int)pFirst->GetOrigin().x, (int)pFirst->GetOrigin().y);
}

void PreviewCtrl::GLToScreen(float x, float y, float z, int& xscr, int& yscr)
{
	float xs, ys;

	xs = float(x*m_dZoom + m_ptPan.x);
	ys = float(y*m_dZoom + m_ptPan.y);
	
	xscr = int(xs + m_CX/2.0f);
	yscr = int(m_CY/2.0f - ys);
}

void PreviewCtrl::ScreenToGL(int xscr, int yscr, float &x, float &y, float &z)
{
	float xs, ys;

	xs = xscr - m_CX/2.0f;
	ys = m_CY/2.0f - yscr;

	x = float((xs - m_ptPan.x)/m_dZoom);
	y = float((ys - m_ptPan.y)/m_dZoom);
	z = 0.0;
}

void PreviewCtrl::CoodToDC(CpGePoint2d ptCood, CpGePoint2d &ptDC)
{
	float z=0;
	int rx, ry;
	GLToScreen(ptCood.x, ptCood.y, z, rx, ry);
	ptDC.x = (double) rx;
	ptDC.y = (double) ry;
/*	// mania, 00-11-28
	// Pan, Zoom 에 맞는 좌표를 변환하는 함수를 만들었다.
	CRect rect;
	GetClientRect(rect);
	CClientDC dc(this);
	int halfX, halfY;

	// 1. Application Panning factor 
	double xx, yy;
	xx = ptCood.x;
	yy = ptCood.y;
	yy *= -1;			// GDI Y축을 표현하기 위해서.
	xx  -= m_ptPan.x;
	yy	-= m_ptPan.y;

	// 2. Application Zooming factor
	xx *=  m_dZoom;
	yy *=  m_dZoom;

	// 3. DC의 중심점으로 부터 point 점까지의 상대 거리를 구한다.
	halfX = rect.Width() / 2;
	halfY = rect.Height() / 2;
	ptDC.x = (double) xx + halfX;
	ptDC.y = (double) halfY + yy;
*/
}

void PreviewCtrl::OnSize(UINT nType, int cx, int cy) 
{
	CCanvas::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here
	
	if (nType == SIZE_MINIMIZED) return;

    if ( cy <= 0 || cx <= 0) return;

	//좌표 계산을 위한 화면의 영역을 저장해 둔다.
	if (!GetSafeHwnd()) return;
	if (!IsWindow(m_hWnd)) return;
	InitializeView(cx, cy);	
}
void PreviewCtrl::InitializeView(int cx, int cy)
{
	m_CX = cx;
	m_CY = cy;
}

void PreviewCtrl::MouseWheel(short zDelta)
{
	if (GetCapture()) return; //기능이 동작중일 때에는 사용을 금지 시킨다.
	if (zDelta < 0) { //back
		ZoomOut();
	} else if (zDelta > 0) { //forward
		ZoomIn();
	}
}

BOOL PreviewCtrl::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt) 
{
	// TODO: Add your message handler code here and/or call default
	BOOL bRet = CWnd::OnMouseWheel(nFlags, zDelta, pt);
	MouseWheel(zDelta);
	return bRet;
	
	//return CCanvas::OnMouseWheel(nFlags, zDelta, pt);
}

void PreviewCtrl::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	SetFocus();	
	CCanvas::OnLButtonDown(nFlags, point);

	
	switch (m_mnuID) {
	case IDCM_ZOOM_WINDOW :
		if(!(m_enOption & EN_ZOOMWIN)) return;
		if (!m_bZoom) break;
		if (!GetCapture()) { //Start....
			ProcessStart(point);
		} else {
			if (m_mousePt[0] == m_mousePt[1]) break;
			if (GetCapture()) {
				PushZoom();
				float x[2], y[2], z[2];
				ScreenToGL(m_mousePt[0].x, m_mousePt[0].y, x[0], y[0], z[0]);
				ScreenToGL(m_mousePt[1].x, m_mousePt[1].y, x[1], y[1], z[1]);
				double oldScale = m_dZoom;
				ZoomWindow(x[0], y[0], x[1], y[1]);
				if (oldScale != m_dZoom) Invalidate();
				else dcDrawRectangle(m_mousePt[0], m_mousePt[1]); //rubberbanding 삭제
				ProcessEnd();
				Repaint();
			}
		}
		break;
	case IDCM_PAN :
		if(!(m_enOption & EN_PAN)) return;
		if (!m_bPan) break;
		if (!GetCapture()) {
			PushZoom();
			ProcessStart(point);
		}
		break;
	}
}

void PreviewCtrl::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	
	CCanvas::OnMouseMove(nFlags, point);

	float x, y, z;
	ScreenToGL(point.x, point.y, x, y, z);
	DisplayInfo(CpGePoint2d(x,y));
//DisplayInfo(point);

	if (!GetCapture()) return;
	if (m_mousePt[1] == point) return;
	CPoint oldPt = m_mousePt[1];
	m_mousePt[1] = point;
	switch (m_mnuID) {
	case IDCM_ZOOM_WINDOW : 
		if(!(m_enOption & EN_ZOOMWIN)) return;
		dcDrawRectangle(m_mousePt[0], oldPt);
		dcDrawRectangle(m_mousePt[0], m_mousePt[1]);
		Repaint();
		break;
	case IDCM_PAN :
		{
		if(!(m_enOption & EN_PAN)) return;
			int cx = m_mousePt[1].x - m_mousePt[0].x;
			int cy = m_mousePt[0].y - m_mousePt[1].y;

			float fx, fy, fz, fx1, fy1, fz1;
			ScreenToGL(m_mousePt[0].x, m_mousePt[0].y, fx, fy, fz);
			ScreenToGL(m_mousePt[1].x, m_mousePt[1].y, fx1, fy1, fz1);
			fx = fx1-fx;
			fy = fy1-fy;
			
			m_ptPan.Move(fx*m_dZoom, fy*m_dZoom);
			Invalidate();
			m_mousePt[0] = point;
		}
		break;
	}
}

void PreviewCtrl::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CCanvas::OnLButtonUp(nFlags, point);

	switch (m_mnuID) {
	case IDCM_PAN :
		if(!(m_enOption & EN_PAN)) return;
		if (GetCapture()) ProcessEnd();
		break;
	}
}

void PreviewCtrl::ProcessStart(CPoint pt)
{
	SetCapture();
	m_mousePt[0] = m_mousePt[1] = pt; //마우스 좌표를 기억한다.
}

void PreviewCtrl::ProcessEnd()
{
	ReleaseCapture();
}

void PreviewCtrl::dcDrawRectangle(CPoint spt, CPoint ept)
{
	CClientDC dc(this);
	CPen pen(PS_SOLID, 1, RGB(255, 255, 255));
	dc.SetBkColor(RGB(m_fBkColor[0]*255, m_fBkColor[1]*255, m_fBkColor[2]*255));
	CPen *oldPen=NULL;
	dc.SetROP2(R2_XORPEN);
	oldPen = dc.SelectObject(&pen);
	dc.MoveTo(spt);
	dc.LineTo(spt.x, ept.y);
	dc.LineTo(ept);
	dc.LineTo(ept.x, spt.y);
	dc.LineTo(spt);
	dc.SelectObject(oldPen);
	pen.DeleteObject();
}

void PreviewCtrl::PushZoom()
{
	float x[2], y[2], z;
	ScreenToGL(0, 0, x[0], y[0], z);
	ScreenToGL(m_CX, m_CY, x[1], y[1], z);
	m_ZoomStack.Push(x[0], y[0], x[1], y[1]);
}

void PreviewCtrl::ZoomPrevious()
{
	float x[2], y[2];
	if (m_ZoomStack.Pop(x[0], y[0], x[1], y[1])) {
		ZoomWindow(x[0], y[0], x[1], y[1]);
		//Invalidate();
		Repaint();
	}
}

void PreviewCtrl::ZoomIn()
{
/*	m_dZoom += m_dZoomTolerance + m_dZoom*0.1; // 줌 스케일은 항상 현재의 0.5%에 Tolerance비를 곱한 값으로 한다.
	CDC *pDC = GetDC();
	if(pDC == NULL) return;
	DrawObject(pDC);
	//Invalidate();
	Repaint();	*/

//	if (bPushZoom) PushZoom();
	float fScale, ZoomIn=1.25f;
	fScale = m_dZoom * ZoomIn;
	if (fScale > GLWND_ZOOMMAX) return;
	m_dZoom = fScale;
	m_ptPan.x *= ZoomIn;
	m_ptPan.y *= ZoomIn;
	Repaint();
	//DisplayInfo();
}

void PreviewCtrl::ZoomOut()
{
/*	m_dZoom -= m_dZoomTolerance + m_dZoom*0.1; // 줌 스케일은 항상 현재의 0.5%에 Tolerance비를 곱한 값으로 한다.
	CDC *pDC = GetDC();
	if(pDC == NULL) return;
	//Invalidate();
	Repaint();	*/
	float fScale, ZoomIn=0.8f;
	fScale = m_dZoom * ZoomIn;
	if (fScale > GLWND_ZOOMMAX) return;
	m_dZoom = fScale;
	m_ptPan.x *= ZoomIn;
	m_ptPan.y *= ZoomIn;
	Repaint();
}

//주어진 영역에 대한 줌을 수행한다.
//주어지는 좌표는 GL 좌표값이다.
void PreviewCtrl::ZoomWindow(float x1, float y1, float x2, float y2)
{
	float oldScale = m_dZoom;
	CpGePoint2d oldPtTrans = m_ptPan;
	float x[2], y[2], z[2];
	{ //좌표 값을 좌하단에서 우상단으로 진행하도록 Normalize한다
		float f1, f2;
		f1 = MIN(x1, x2);	f2 = MAX(x1, x2);
		x1 = f1; x2 = f2;
		f1 = MIN(y1, y2);	f2 = MAX(y1, y2);
		y1 = f1; y2 = f2;
	}

	//원점을 이동한다.
	m_ptPan.x = -(x1+((x2-x1)/2.0f));
	m_ptPan.y = -(y1+((y2-y1)/2.0f));
	
	//축척 계산을 위해서 1로 변형한다.
	m_dZoom = 1.0; //축척이 1일 때의 좌표값을 획득한다.
	ScreenToGL(0, 0, x[0], y[0], z[0]);
	ScreenToGL(m_CX, m_CY, x[1], y[1], z[1]);
	
	//화면과의 너비/폭에 대해서 적절한 축척값을 구한다.
	float wScale = float((fabs(x[1]-x[0]))/(fabs(x2-x1)));
	float hScale = float((fabs(y[1]-y[0]))/(fabs(y2-y1)));
	m_dZoom = wScale < hScale ? wScale : hScale;
	
	if (m_dZoom < GLWND_ZOOMMIN)
		m_dZoom = GLWND_ZOOMMIN;
	if (m_dZoom > GLWND_ZOOMMAX) 
		m_dZoom = GLWND_ZOOMMAX;

	//구해진 축척값을 원점 좌표에 반영한다.
	m_ptPan.x *= m_dZoom;
	m_ptPan.y *= m_dZoom;
}

void PreviewCtrl::ZoomExt()
{
	PushZoom();
	//개체들의 Min/Max값을 산출한다.
//	CBcDbExtents ext = m_pDatabase->extents();
	CpGePoint2d minpt, maxpt;
	Extents(minpt, maxpt);
	double dist = (maxpt.x - minpt.x)/10;
	minpt.x -= dist;	minpt.y -= dist;
	maxpt.x += dist;	maxpt.y += dist;

	ZoomWindow(float(minpt.x), float(minpt.y), float(maxpt.x), float(maxpt.y));
	Repaint();
}

void PreviewCtrl::Extents(CpGePoint2d &minPoint, CpGePoint2d &maxPoint)
{
	CpDbEntity *pEnt;
	CpDbPoint *pPt;
	CpDbList *pList = &m_list;
	CpGePoint2d pt, minpt(100000000,100000000), maxpt(-100000000,-100000000);
	int nIdx=0;
	POSITION pos = pList->GetHeadPosition();
	if(!pos) return;

	while(pos){
		pEnt = (CpDbEntity *) pList->GetNext(pos);
		if(pEnt->GetKind() == DB_POINT){
			pPt = (CpDbPoint *) pEnt;
			pt = pPt->GetOrigin();
			if(pPt == pList->GetAt(pList->GetHeadPosition())){
				maxpt = minpt = pt;				
			}
			else{
				float f1, f2;
				f1 = MIN(minpt.x, pt.x);	f2 = MAX(maxpt.x, pt.x);
				minpt.x = f1; maxpt.x = f2;
				f1 = MIN(minpt.y, pt.y);	f2 = MAX(maxpt.y, pt.y);
				minpt.y = f1; maxpt.y = f2;
			}
		}
	}
	minPoint = minpt;
	maxPoint = maxpt;
}

void PreviewCtrl::ClearZoomInfo()
{
	m_ZoomStack.RemoveAll();// RemoveAllData()와 같다.
}

void PreviewCtrl::Clear()
{
	ClearZoomInfo();
	m_list.RemoveAllData();
	//Invalidate();
	Repaint();
}

void PreviewCtrl::SetDispCfg(DWORD dwCfg)
{
	m_dispCFG  = (DISP_CFG) dwCfg;
}

DWORD PreviewCtrl::GetDispCfg()
{
	return (DWORD) m_dispCFG;
}

void PreviewCtrl::DisplayInfo(CpGePoint2d pt)
{
	if(GetSafeHwnd()){
		CWnd *pWnd = GetParent()->GetDlgItem(IDC_STD_1_STATUS);
		if(!pWnd) return;
		CString sTxt;
		sTxt.Format(_T("%.2f, %.2f"), pt.x, pt.y);  
		pWnd->SetWindowText(sTxt);
	}
}

void PreviewCtrl::SetEntityColor(COLORREF colEnt)
{
	m_colEntity = colEnt;
}

void PreviewCtrl::SetMarkTextColor(COLORREF colMarkText)
{
	m_colMarkText = colMarkText;
}

void PreviewCtrl::SetEnableOption(EN_OPTION enOption)
{
	m_enOption = enOption;
}

DWORD PreviewCtrl::GetEnableOption()
{
	return (DWORD)m_enOption;
}


