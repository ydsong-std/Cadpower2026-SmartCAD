#include "stdafx.h"
//#include "RG_DrawReport.h"

////////////////////////////////////////////////////////////////////////////
////
RgDrawPage::RgDrawPage(CDC* pDC, double txsz, double width, double height) : RgDrawLib()
{
	m_bEmpty = true;
	m_txsz   = txsz;						// default Text size
	m_toppt  = RgPoint(width, height);
	m_curpt  = RgPoint(0, height);
	m_dscale = 1;
	m_vscale = 1;
	m_pAddDC = pDC;
	m_BackColor = WHITE;

//	SetColor(10);
//	Add_Rectang(RgPoint(0,0), m_toppt);
//	SetColor(BLACK);

	SetMinMax(RgPoint(0,0));
	SetMinMax(m_toppt);
}

RgDrawPage::~RgDrawPage()
{
	FreeGdiObjList();
}

void RgDrawPage::FreeGdiObjList()
{
	for (int in=0; in<m_GdiObjList.Length(); in++)
	{
		CGdiObject* pObj = m_GdiObjList[in];
		delete pObj;
	}
}

void RgDrawPage::SetTextHeight(double& _txsz)
{
	double txsz = (_txsz==-1 ? m_txsz : fabs(_txsz));
	if (_txsz>0)
		m_txsz = txsz;
	_txsz = txsz;
}

CSize RgDrawPage::GetTextSize(CString str, int ifont)
{
	ASSERT(m_pAddDC);
	CSize size;
	if (m_fonts.FindIndex(ifont)!=NULL)
	{
		CFont* font = GetFont(ifont);
		CFont *oFont = m_pAddDC->SelectObject(font);
		size = m_pAddDC->GetTextExtent(str);
		m_pAddDC->SelectObject(oFont);
	}
	else
		size = m_pAddDC->GetTextExtent(str);
	return size;
}

RgPoint RgDrawPage::GetPageCenter()
{
	return GetDividePageWidth(2);
}

RgPoint RgDrawPage::GetDividePageWidth(int div)
{
	RgPoint p1(0, m_curpt.m_y);
	RgPoint p2(m_toppt.m_x, m_curpt.m_y);
	return rg_dividePoint(p1,p2,div);
}

RgPoint RgDrawPage::GetCurPt()
{
	return m_curpt;
}

void RgDrawPage::SetCurPt(RgPoint point)
{
	m_curpt = point;
}

void RgDrawPage::SetCurPt(double x)
{
	m_curpt.m_x = x;
}

//--- 양쪽 간격을 띄운 두점을 만든다.
void RgDrawPage::GetMarginPoint(double left, double right, RgPoint& ptleft, RgPoint& ptright)
{
	ptleft.Set(left, m_curpt.m_y);
	ptright.Set(m_toppt.m_x - right, m_curpt.m_y);
}

//--- 양쪽 간격을 띄운 Box 두점을 만든다.
void RgDrawPage::GetMarginRectPoint(double left, double right, double height, RgPoint& ptleft, RgPoint& ptright)
{
	GetMarginPoint(left, right, ptleft, ptright);
	ptright.m_y -= height;
}


RgPoint RgDrawPage::NextRow(double num, double txsz)
{
	txsz = (txsz==-1 ? m_txsz : txsz);
	m_curpt.m_x = 0;
	m_curpt.m_y -= (txsz*1.5)*num;
	return m_curpt;
}

RgPoint RgDrawPage::NextRowN(double num, double txsz)
{
	RgPoint pt = m_curpt;
	NextRow(num, txsz);
	m_curpt.m_x = pt.m_x;
	return m_curpt;
}

RgPoint RgDrawPage::AddTab(double num, double txsz)
{
	SetTextHeight(txsz);
	int ifont = GetFontIndex(txsz);
	CSize sz = GetTextSize(_T("K"), ifont);
	m_curpt.m_x += (sz.cx*num);
	return m_curpt;
}


CEntity* RgDrawPage::AddText(LPCTSTR lpstr, double txsz, int color, int just, BOOL bold, BOOL underline)
{
	SetTextHeight(txsz);
	CText* pText = (CText*)RgDrawLib::Add_Text(m_curpt, lpstr, txsz, color, 0.0, just, bold, underline);
	if (pText)
	{
		CSize sz = GetTextSize(lpstr, pText->ifont);
		m_curpt.m_x += sz.cx;
	}
	return pText;
}

CEntity* RgDrawPage::AddTextR(LPCTSTR lpstr, double txsz, int color, int just, BOOL bold, BOOL underline)
{
	CEntity* pEnt = AddText(lpstr, txsz, color, just, bold, underline);
	NextRow(1, txsz);
	return pEnt;
}

CEntity* RgDrawPage::AddTextN(LPCTSTR lpstr, double txsz, int color, int just, BOOL bold, BOOL underline)
{
	RgPoint pt = m_curpt;
	CEntity* pEnt = AddTextR(lpstr, txsz, color, just, bold, underline);
	m_curpt.m_x = pt.m_x;
	return pEnt;
}

CEntity* RgDrawPage::AddTextf(LPTSTR sz,...)
{
    TCHAR ach[512];
    va_list args; 
    va_start(args, sz); 
    _vstprintf (ach, sz, args);
	return AddText(ach, -1);
}

void RgDrawPage::AddRegion(RgRegion& region)
{
	region.AddBorder(this);
}


////////////////////////////////////////////////////////////////////////////
////
RgDrawReport::RgDrawReport()
{
	m_shtx = 210; //198; // 210.0;
	m_shty = 297; // 288; // 297.0;
	m_txsz = 2.5;
	m_pCurPage = NULL;

	// 종이크기
	rg_getPrinterPageSize(m_pagesz, m_dmOrientation);	// DMORIENT_PORTRAIT, DMORIENT_LANDSCAPE

	CDC ScreenDC;
	VERIFY(ScreenDC.CreateIC(_T("DISPLAY"), NULL, NULL, NULL));
	m_pixcelInch.cx = ScreenDC.GetDeviceCaps(LOGPIXELSX);
	m_pixcelInch.cy = ScreenDC.GetDeviceCaps(LOGPIXELSY);
}

RgDrawReport::~RgDrawReport()
{
	clear();
}

//--- 인쇄방향 DMORIENT_PORTRAIT, DMORIENT_LANDSCAPE
void RgDrawReport::SetOrientation(short dmOrientation)
{
	if (m_dmOrientation!=dmOrientation)
	{
		m_dmOrientation = dmOrientation;
		int tmp=m_pagesz.cx;  m_pagesz.cx=m_pagesz.cy;	m_pagesz.cy=tmp;
	}
}

RgDrawPage* RgDrawReport::NewPage(CDC* pDC, double txsz, double width, double height)
{
	width = (width==-1 ? m_shtx : width);
	height = (height==-1 ? m_shty : height);
	txsz = (txsz==-1 ? m_txsz : txsz);

	RgDrawPage* page = new RgDrawPage(pDC, txsz, width, height);

	AddTail(page);
	return page;
}

RgDrawPage* RgDrawReport::GetPage(int index)
{
	POSITION pos = FindIndex(index);
	if (pos)
		return GetAt(pos);
	return NULL;
}

void RgDrawReport::AddText(int page, LPCTSTR lpstr, double txsz, int color, int just, BOOL bold, BOOL underline)
{
	RgDrawPage* pPage = GetPage(page);
	if (pPage)
		pPage->AddText(lpstr, txsz, color, just, bold, underline);
}

void RgDrawReport::OnPrint(CDC *pDC, CPrintInfo *pInfo)
{
	int page = pInfo->m_nCurPage-1;

	CRect rectDraw = pInfo->m_rectDraw;
	RgDrawLib* pPage = GetPage(page);
	if (pPage)
	{
		pPage->ZoomAll(rectDraw, 0);
		pPage->Draw_All(pDC);
	}
}
