// Drawing.cpp : implementation of the Drawing class
//

#include "stdafx.h"
//#include "RG_DrawLib.h"
//#include "RG_Bitmap.h"
//#include "RG_GDIUtil.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

int
RgDrawLib::m_penThkScale = 1;
/////////////////////////////////////////////////////////////////////////////
// RgDrawLib
/////////////////////////////////////////////////////////////////////////////

RgDrawLib::RgDrawLib()
{
	h_line = new CLine;
	h_arc = new CArc;
	h_pline = new CPline;
	h_dim = new CDim;
	h_text = new CText;
	h_hatch = new CHatch;
	h_spline = new CSpline;
	h_sheet = new CSheet;
	h_image = new CImage;
	Empty();

	m_bZoomLimit = false;
	m_Color = BLACK;
	m_dimTextCol = m_Color;
	m_Penthk = 1;
	m_Linetype = PS_SOLID;   //  아래 98에서는 적용 안됨.
	//m_Linetype = PS_SOLID | PS_GEOMETRIC | PS_ENDCAP_FLAT | PS_JOIN_MITER; //PS_SOLID;
	m_bDrawingMode = false;
	m_layer = "0";
	m_bPrinting = false;
	m_bBlackMode = false;

	m_dscale = 1.0;
	m_zoomBorder = 5;
	m_BackColor = BLACK;
	m_penThkScale = 1;


	AddClrTable(0, RGB(0,0,0));			// BLACK
	AddClrTable(1, RGB(255,0,0));		// RED
	AddClrTable(2, RGB(255,255,0));		// YELLOW
	AddClrTable(3, RGB(0,255,0));		// GREEN
	AddClrTable(4, RGB(0,255,255));		// CYAN
	AddClrTable(5, RGB(0,0,255));		// BLUE
	AddClrTable(6, RGB(255,0,255));		// MAGENTA
	AddClrTable(7, RGB(255,255,255));	// WHITE
	AddClrTable(8, 0xc0c0c0);			// 회색
	AddClrTable(9, 0xd3d3d3);			// Form OutLine
	AddClrTable(10,0x708090);			// Form OutLine

	setXdata(NULL, NULL);
	m_dimStyle = 0;
	m_txtStyle = 0;
}

RgDrawLib::~RgDrawLib()
{
	Free();
}

void RgDrawLib::Free()
{
	Empty();
	delete h_line;  	h_line = NULL;
	delete h_arc;   	h_arc = NULL;
	delete h_pline;		h_pline = NULL;  
	delete h_text;   	h_text = NULL;
	delete h_dim;		h_dim = NULL;
	delete h_hatch;   	h_hatch = NULL;
	delete h_spline;	h_spline = NULL;
	delete h_sheet;     h_sheet = NULL;
	delete h_image;		h_image = NULL;
}

void RgDrawLib::Empty()
{
	//----------------------------
	CLine *l, *ltmp = h_line->next;
	while(ltmp){
		l = ltmp; 
		ltmp = l->next;
		delete l;
		}
	h_line->next = NULL;

	//----------------------------
	CArc *a, *atmp = h_arc->next;
	while(atmp)   {
		a = atmp;
		atmp = a->next;	 
		delete a;
	}
	h_arc->next = NULL;

	//----------------------------
	CPline *p, *ptmp = h_pline->next;
	while(ptmp)   {
		p = ptmp;
		ptmp = p->next;	 
		delete p;
	}
	h_pline->next = NULL;

	//----------------------------
	CText *t, *ttmp = h_text->next;
	while(ttmp)   {
		t = ttmp;
		ttmp = t->next;	 
		delete t;
	}
	h_text->next = NULL;

	//----------------------------
	CDim *d, *dtmp = h_dim->next;
	while(dtmp)   {
		d = dtmp;
		dtmp = d->next;	 
		delete d;
	}
	h_dim->next = NULL;

	//----------------------------
	CHatch *h, *htmp = h_hatch->next;
	while(htmp)   {
		h = htmp;
		htmp = h->next;	 
		delete h;
	}
	h_hatch->next = NULL;

	//----------------------------
	CSpline *s, *stmp = h_spline->next;
	while(stmp)   {
		s = stmp;
		stmp = s->next;	 
		delete s;
	}
	h_spline->next = NULL;

	//----------------------------
	CSheet *f, *ftmp = h_sheet->next;
	while(ftmp)   {
		f = ftmp;
		ftmp = f->next;	 
		delete f;
	}
	h_sheet->next = NULL;

	//----------------------------
	CImage *i, *itmp = h_image->next;
	while(itmp)   {
		i = itmp;
		itmp = i->next;
		delete i;
	}
	h_image->next = NULL;

	//----------------------------
	free_fonts();

	//----------------------------
	m_max.Set(-1.0e10, -1.0e10);
	m_min.Set(+1.0e10, +1.0e10);
}


CEntity* RgDrawLib::getLastEntity(int type)
{
	CEntity* pEnt=NULL;
	switch(type)
	{
	case LIN_TYPE:
		pEnt = h_line->GetTail();
		if (pEnt==h_line)
			pEnt=NULL;
		break;
	}
	return pEnt;
}


void RgDrawLib::SetTextFont(int Index, double txAngle, double txSize, int txUndr)
{


}

CEntity* RgDrawLib::Add_Line(RgPoint& ps, RgPoint& pe, int group)
{
	CLine *temp, *endnode;

	temp = new CLine;
	temp->next = NULL;

	temp->p1.Set(ps);
	temp->p2.Set(pe);
	temp->group = group;

	temp->color  = m_Color;
	temp->penthk = m_Penthk;
	temp->ltype = m_Linetype;
	temp->layer = m_layer;

	temp->setXdata(m_Xdata);

	endnode = h_line->GetTail();
	endnode->next = temp;

	SetMinMax(ps);
	SetMinMax(pe);
	return temp;
}

CEntity* RgDrawLib::Add_LineDash(RgPoint& ps, RgPoint& pe, double ltscale, int group)
{
	double rd1 = 1.5*m_dscale*ltscale;
	double rd2 = 0.7*m_dscale*ltscale;
	double angle = rg_angle(ps,pe);

	RgPoint p1,p2;
	p1=ps;
	bool bEnd=false;
	for (int in=0; !bEnd; in++){
		rg_polar(p1, angle, (in%2==0 ? rd1 : rd2), p2);
		if (!rg_perp(p2,ps,pe)){
			p2=pe;
			bEnd=true;
			}
		if (in%2==0)
			Add_Line(p1,p2,group);
		p1=p2;
		}

	SetMinMax(ps);
	SetMinMax(pe);
	return NULL;
}


CEntity* RgDrawLib::_Add_Arc(RgPoint& pc, RgPoint& ps, RgPoint& pe, BOOL bFill)
{
	CArc *temp, *endnode;

	temp = new CArc;
	temp->next = NULL;

	temp->pc.Set(pc);
	temp->p1.Set(ps);
	temp->p2.Set(pe);

	temp->color = m_Color;
	temp->penthk = m_Penthk;
	temp->ltype = m_Linetype;
	temp->bFill = bFill;
	temp->layer = m_layer;

	temp->setXdata(m_Xdata);

	endnode = h_arc->GetTail();
	endnode->next = temp;

	SetMinMax(pc);
	SetMinMax(ps);
	SetMinMax(pe);
	return temp;
}

CEntity* RgDrawLib::Add_Arc(RgPoint& pc, RgPoint& ps, RgPoint& pe)
{
	return _Add_Arc(pc, ps, pe);
}

CEntity* RgDrawLib::Add_Circle(RgPoint& pc, RgPoint& ps, BOOL bFill)
{
	return _Add_Arc(pc, ps, ps, bFill);
}

CEntity* RgDrawLib::Add_Circle(RgPoint& pc, double rad, BOOL bFill)
{
	RgPoint ps;
	ps.Set(pc.m_x + rad, pc.m_y);
	return _Add_Arc(pc, ps, ps, bFill);
}


CEntity* RgDrawLib::__Add_Pline(RgPointArray& apt, RgDoubleArray& bulge, BOOL bClose)
{
	CPline *temp, *endnode;
	temp = new CPline;
	temp->next = NULL;

	temp->apt = apt;
	temp->bulge = bulge;
	temp->bClose = bClose;

	temp->layer = m_layer;
	temp->color = m_Color;

	temp->setXdata(m_Xdata);

	endnode = h_pline->GetTail();
	endnode->next = temp;

	for(int in=0; in<apt.Length(); in++)
		SetMinMax(apt[in]);
	return temp;
}

CEntity* RgDrawLib::Add_Pline(RgPointArray& apt, RgDoubleArray& bulge)
{
	setXdata(_T("NONE"), _T("PLINE"));
	
	int in;
	for (in=1; in<apt.Length(); in++){
		if (!bulge.IsValid(in) || bulge[in]==0)
			Add_Line(apt[in-1], apt[in]);
		else{
			RgPoint pcen, pb;
			rg_bulgePoint(apt[in-1], apt[in], bulge[in], pb);
			rg_getArcCenter(apt[in-1], pb, apt[in], pcen);

			if (bulge[in]>0)
				Add_Arc(pcen, apt[in-1], apt[in]);
			else
				Add_Arc(pcen, apt[in], apt[in-1]);
			}
		}

	setXdata(NULL, NULL);

	for(in=0; in<apt.Length(); in++)
		SetMinMax(apt[in]);
	return NULL;

//	__Add_Pline(apt, bulge, false);
}

CEntity* RgDrawLib::Add_Pline(int CNT, RgPoint p_pt[], BOOL bClose)
{
	for (int in=1; in<CNT; in++)
		Add_Line(p_pt[in-1], p_pt[in]);

	if (CNT>2 && bClose)
		Add_Line(p_pt[CNT-1], p_pt[0]);
	return NULL;
}

CEntity* RgDrawLib::Add_Pline(RgPointArray& apt, BOOL bClose)
{
/*
	setXdata("NONE", "PLINE");

	int CNT = apt.Length();
	for (int in=1; in<CNT; in++)
		Add_Line(apt[in-1], apt[in]);

	if (CNT>2 && bClose)
		Add_Line(apt[CNT-1], apt[0]);

	setXdata(NULL, NULL);
*/
	RgDoubleArray bulge;
	return __Add_Pline(apt, bulge, bClose);
}


CEntity* RgDrawLib::Add_Pline(int icnt, RgPoint p_pt[], double r_bulge[])
{
	RgPointArray apt;
	RgDoubleArray bulge;

	for (int in=0; in<icnt; in++){
		apt.Append(p_pt[in]);
		bulge.Append(r_bulge[in]);
		}

	return Add_Pline(apt, bulge);
}

CEntity* RgDrawLib::Add_Spline(RgPointArray& apt)
{
	CSpline *temp, *endnode;

	temp = new CSpline;
	temp->next = NULL;

	temp->apt = apt;

	temp->color = m_Color;
	temp->penthk = m_Penthk;
	temp->ltype = m_Linetype;
	temp->layer = m_layer;

	temp->setXdata(m_Xdata);

	endnode = h_spline->GetTail();
	endnode->next = temp;

	for(int in=0; in<apt.Length(); in++)
		SetMinMax(apt[in]);
	return temp;
}


CEntity* RgDrawLib::Add_Rectang(RgPoint& pt1, RgPoint& pt2)
{
	RgPoint p_pt[5];
	p_pt[0].Set(__min(pt1.m_x, pt2.m_x), __min(pt1.m_y, pt2.m_y));
	p_pt[2].Set(__max(pt1.m_x, pt2.m_x), __max(pt1.m_y, pt2.m_y));
	p_pt[1].Set(p_pt[2].m_x, p_pt[0].m_y);
	p_pt[3].Set(p_pt[0].m_x, p_pt[2].m_y);
	p_pt[4].Set(p_pt[0]);

	return Add_Pline(5, p_pt);
}


CEntity* RgDrawLib::Add_Text(RgPoint& pt, LPCTSTR lpstr, double txsize, int color, double angle, int txjust, BOOL bold, BOOL underline)
{
	CText *temp, *endnode;

	if (color==CURRENT)
		color = m_Color;

	temp = new CText;
	temp->next = NULL;

	temp->ifont = (m_bDrawingMode || m_bPrinting ? -1 : GetFontIndex(txsize, angle, underline, bold));
	temp->pt.Set(pt);
	temp->string = lpstr;
	temp->size  = txsize;
	temp->angle = angle;
	temp->just  = txjust;

	temp->layer = m_layer;
	temp->color = color;
	temp->underline = underline;
	temp->bold = bold;

	temp->setXdata(m_Xdata);
	temp->istyle = m_txtStyle;

	endnode = h_text->GetTail();
	endnode->next = temp;

	SetMinMax(pt);
	return temp;
}

//--- 원글자
//    scale : 원의 크기배율
CEntity* RgDrawLib::Add_CText(RgPoint& pt, LPCTSTR lpstr, double txsize, double angle, double scale, int color)
{
	if (color==CURRENT)
		color = m_Color;

	Add_Text(pt, lpstr, txsize, color, angle);
	return Add_Circle(pt, txsize*m_dscale*scale, false);
}

//--- 원글자
//    str1 : 상위문자
//    str2 : 하위문자
CEntity* RgDrawLib::Add_CText(RgPoint& pt, LPCTSTR str1, LPCTSTR str2, double txsize, double angle, double scale, int color)
{
	if (color==CURRENT)
		color = m_Color;

	Add_Text(pt, str1, txsize, color, angle, 2);
	Add_Text(pt, str2, txsize, color, angle, 8);
	return Add_Circle(pt, txsize*m_dscale*scale, false);
}

CEntity* RgDrawLib::Add_Dim(RgPoint pt1, RgPoint pt2, RgPoint pt3, LPCTSTR lpsDim, double rTxSz, int txjust, BOOL bAuto)
{
	RgPoint ptmp;
	return Add_Dim(pt1,pt2,pt3,ptmp,ptmp,lpsDim,rTxSz,txjust,bAuto);
}

CEntity* RgDrawLib::Add_Dim(RgPoint pt1, RgPoint pt2, RgPoint pt3, RgPoint& p_1, RgPoint& p_2, LPCTSTR lpsDim, double rTxSz, int txjust, BOOL bAuto)
{
	if (rg_distance(pt1,pt2)<0.1)
		return NULL;

	RgPoint p1,p2,p3,p4, ptmp,pint,ps1,ps2,pext;
	BOOL bAutoPosForce = (rTxSz>0);		// 간격이 좁으면 위로 배치한다.
	rTxSz = fabs(rTxSz);

	rg_perp(pt3,pt1,pt2,pint);
	double ang = rg_angle(pint,pt3);
	double dst = rg_distance(pint,pt3);

	p1=pt1;
	rg_polar(pt1, ang, dst, p2);
	rg_polar(pt2, ang, dst, p3);
	p4=pt2;

	/*
     p2 +------------+ p3  (pt3)
        |            |
        |            |
        |            |
     p1 +   -   -   -+ p4
	 (pt1)          (pt2)

	*/
	const int LineColor = m_Color;
	const int MarkColor = m_Color;
	const int TextColor = m_dimTextCol;

	setXdata(_T("NONE"), _T("DIM"));

	//-------------------- Whitness #1
	rg_LineStretch(p1, p2, rTxSz*m_dscale*0.5, ps1,ps2);
	Add_Line(p1, ps2);

	//-------------------- Whitness #2
	rg_LineStretch(p4, p3, rTxSz*m_dscale*0.5, ps1,ps2);
	Add_Line(p4, ps2);

	//-------------------- Dimline #1
	Add_Line(p2, p3);

	//-------------------- DimMark
	rg_getRectPoint(p2, rTxSz*m_dscale*0.2, ps1, ps2);
//	Add_Rectang(ps1, ps2);
	Add_Circle(p2, rTxSz*m_dscale*0.2, true);

	rg_getRectPoint(p3, rTxSz*m_dscale*0.2, ps1, ps2);
//	Add_Rectang(ps1, ps2);
	Add_Circle(p3, rTxSz*m_dscale*0.2, true);


	//-------------------- DimText
	RgPoint pt;
	int i_txjust;
	CString sdim = lpsDim;
	if (sdim == "#")  //---- Auto Mode
	{
		int idim = (int)(rg_distance(p2,p3)+0.3);
		sdim = rg_strUnitValue(idim,2,m_Units);
	}

	if (txjust%3==1){        //---- Left
		rg_polar(p2, rg_angle(p2,p3), rTxSz*0.6*m_dscale, pt);
		i_txjust = MIDLEFT;
		}
	else if (txjust%3==-1){   //---- Left
		rg_polar(p2, rg_angle(p3,p2), rTxSz*0.6*m_dscale, pt);
		i_txjust = MIDRIGHT;
		double rext = GetTextWidth(rTxSz, sdim) + rTxSz*m_dscale;
		rg_polar(p2, rg_angle(p3,p2), rext, pext);
		Add_Line(p2, pext);
		}
    else if (txjust%3==2){   //---- Center
		pt = rg_dividePoint(p2, p3, 2);
		i_txjust = MIDCENTER;
		}
	else{                   //---- Right;
		if (txjust<0){
			rg_polar(p3, rg_angle(p2,p3), rTxSz*0.6*m_dscale, pt);
			i_txjust = MIDLEFT;
			double rext = GetTextWidth(rTxSz, sdim) + rTxSz*m_dscale;
			rg_polar(p3, rg_angle(p2,p3), rext, pext);
			Add_Line(p3, pext);
			}
		else{
			rg_polar(p3, rg_angle(p3,p2), rTxSz*0.6*m_dscale, pt);
			i_txjust = MIDRIGHT;
			}
		}

	int idir;
	if (ang > DTR(0) && ang <= DTR(180)) idir=+1;
	else idir=-1;

	BOOL bUpper=false;
	if (bAutoPosForce)
	{
		if (rg_distance(p1,p4) < GetTextWidth(rTxSz, sdim))
			bUpper = true;
	}
	double rtxOffset = (rTxSz+bUpper*rTxSz)*0.65*m_dscale*idir;


	if (abs(txjust)<=3)
		rg_polar(pt, ang, -1*rtxOffset, pt);
    else if (abs(txjust)<=6);
	else
	   rg_polar(pt, ang, +1*rtxOffset, pt);

	double txAngle = rg_angle(p2,p3);
	if (txAngle>DTR(90.001) && txAngle<=DTR(270.001))
		txAngle = rg_angle(p3,p2);

	Add_Text(pt, sdim, rTxSz, TextColor, txAngle, i_txjust, false);

	setXdata(NULL, NULL);

	//////////////////////////
	///
	CDim *temp, *endnode;
	temp = new CDim;
	temp->next = NULL;

	temp->p1 = pt1;
	temp->p2 = pt2;
	temp->p3 = pt3;
	temp->_p1 = p_1;
	temp->_p2 = p_2;

	temp->layer = m_layer;
	temp->color = m_Color;
	temp->istyle = m_dimStyle;

	temp->bAuto = bAuto;
	temp->sdim = (bAuto ? "" : sdim);

	endnode = h_dim->GetTail();
	endnode->next = temp;
	return temp;
}

CEntity* RgDrawLib::Add_DimOffset(RgPoint pt1, RgPoint pt2, double doff, double dline, LPCTSTR lpsDim, double rTxSz, int txjust, BOOL bAuto)
{
	RgPoint pt3, ptmp;
	rg_LineOffset(pt1,pt2,doff,pt1,pt2);
	rg_polar(pt2, rg_angle(pt1,pt2)+DTR(90), dline, pt3);
	return Add_Dim(pt1,pt2,pt3,ptmp,ptmp,lpsDim,rTxSz,txjust,bAuto);
}


//---- 호 DIMENTION
//    
//    offset  : 중심점에서 떨어진 간격
//    dimLine : 보조선 길이
CEntity* RgDrawLib::Add_aDim(RgPoint& pcen, RgPoint& pt1, RgPoint& pt2, double offset, double dimLine, LPCTSTR lpsDim, double rTxSz, int txjust)
{

	/*
           _ -  -  -  _   
         `                /
               _ -  -  _    
        pt2  +          /  pt1
              `.       /
                `.    /
                  `. /
                    + pcen
	*/

	RgPoint p11,p12,p21,p22,ps1,ps2,pt;


	const int LineColor = m_Color;
	const int MarkColor = m_Color;
	const int TextColor = m_dimTextCol;

	//-------------------- Whitness #1
	rg_LineStretch(pcen,pt1, rTxSz*m_dscale*1.0, ps1,ps2);
	//	Add_Line(pcen, ps2);

	//-------------------- Whitness #2
	rg_LineStretch(pcen, pt2, rTxSz*m_dscale*1.0, ps1,ps2);
	//	Add_Line(pcen, ps2);

	//-------------------- Dimline #1
	Add_Arc(pcen,pt1,pt2);

	//-------------------- DimMark
	Add_Circle(pt1, rTxSz*m_dscale*0.15, true);
	Add_Circle(pt2, rTxSz*m_dscale*0.15, true);


	//-------------------- DimText
	int idir = (txjust<0 ? -1 : +1);
	double angle = rg_angle(pcen,pt1) + rg_3ptAngle(pcen,pt1,pt2)/2.;
	double rdist = rg_distance(pcen,pt1) + rTxSz*m_dscale*idir;
	rg_polar(pcen, angle, rdist,pt);

	Add_Text(pt, lpsDim, rTxSz, TextColor, angle-DTR(90)*idir, 5, false);

	return NULL;
}



CEntity* RgDrawLib::Add_Hatch(RgPointArray& apt, int color, int type)
{
	CHatch *temp, *endnode;

	temp = new CHatch;
	temp->next = NULL;

	if (color==CURRENT)
		color = m_Color;

	temp->type = type;
	temp->color = color;
	temp->layer = m_layer;
	temp->apt = apt;

	temp->setXdata(m_Xdata);

	endnode = h_hatch->GetTail();
	endnode->next = temp;

	for(int in=0; in<apt.Length(); in++)
		SetMinMax(apt[in]);
	return temp;
}

CEntity* RgDrawLib::Add_Sheet(RgPoint& p1, RgPoint& p2, int color, int type)
{
	CSheet *temp, *endnode;

	temp = new CSheet;
	temp->next = NULL;

	temp->type = type;
	temp->color = color;
	temp->layer = m_layer;

	temp->p1.Set(__min(p1.m_x,p2.m_x), __min(p1.m_y,p2.m_y));
	temp->p2.Set(__max(p1.m_x,p2.m_x), __max(p1.m_y,p2.m_y));

	temp->setXdata(m_Xdata);

	endnode = h_sheet->GetTail();
	endnode->next = temp;

	SetMinMax(p1);
	SetMinMax(p2);
	return temp;
}

CEntity* RgDrawLib::Add_Image(RgPoint& pt, HBITMAP hBitmap, int just, int width, int height)
{
	if (width==-1 || height==-1)
	{
		CDC ScreenDC;
		VERIFY(ScreenDC.CreateIC(_T("DISPLAY"), NULL, NULL, NULL));
		int iPixcelInchX = ScreenDC.GetDeviceCaps(LOGPIXELSX);
		int iPixcelInchY = ScreenDC.GetDeviceCaps(LOGPIXELSY);

		BITMAP bm;
		GetObject(hBitmap, sizeof(bm), &bm);
		double bw = (bm.bmWidth/(double)iPixcelInchX)*25.4;
		double bh = (bm.bmHeight/(double)iPixcelInchY)*25.4;

		width = (width==-1 ? (int)bw : width);
		height = (height==-1 ? (int)bh : height);
	}

	CImage *temp, *endnode;
	temp = new CImage;
	temp->next = NULL;
	temp->pt = pt;
	temp->hBitmap = hBitmap;
	temp->just = just;
	temp->width = width;
	temp->height = height;

	endnode = h_image->GetTail();
	endnode->next = temp;

	SetMinMax(pt);
	return temp;
}

CEntity* RgDrawLib::Add_Image(RgPoint& pt, RgDIB* pDib, int just, int width, int height)
{
	if (width==-1 || height==-1)
	{
		CDC ScreenDC;
		VERIFY(ScreenDC.CreateIC(_T("DISPLAY"), NULL, NULL, NULL));
		int iPixcelInchX = ScreenDC.GetDeviceCaps(LOGPIXELSX);
		int iPixcelInchY = ScreenDC.GetDeviceCaps(LOGPIXELSY);

		CSize size = pDib->GetSize();
		double bw = (size.cx/(double)iPixcelInchX)*25.4; //*1.125;
		double bh = (size.cy/(double)iPixcelInchY)*25.4; //*1.125;
		width = (width==-1 ? (int)bw : width);
		height = (height==-1 ? (int)bh : height);
	}

	CImage *temp, *endnode;
	temp = new CImage;
	temp->next = NULL;
	temp->pt = pt;
	temp->hDib.Set(pDib);
	temp->just = just;
	temp->width = width;
	temp->height = height;

	endnode = h_image->GetTail();
	endnode->next = temp;

	SetMinMax(pt);
	return temp;
}

CEntity* RgDrawLib::Add_Image(RgPoint& pt, NsDrawHEADER hDraw, int just, int width, int height)
{
	if (width==-1 || height==-1)
	{
		width = (width==-1 ? hDraw.width : width);
		height = (height==-1 ? hDraw.height : height);
	}

	CImage *temp, *endnode;
	temp = new CImage;
	temp->next = NULL;
	temp->pt = pt;
	temp->hDrawExt = hDraw;
	temp->just = just;
	temp->width = width;
	temp->height = height;

	endnode = h_image->GetTail();
	endnode->next = temp;

	SetMinMax(pt);
	return temp;
}



///////////////////////////////////////////////////////////////////////////////
////
void RgDrawLib::setOption(double dscale, double vscale, double orgx, double orgy)
{
	m_dscale = dscale;
	m_vscale = vscale;
	m_orgx   = orgx;	 
	m_orgy   = orgy;
}

void RgDrawLib::ZoomAll(CRect ClientRect, int szBorder)
{
	m_zoomBorder = szBorder==-1 ? m_zoomBorder : szBorder;
	ZoomScale(ClientRect, m_min.m_x, m_max.m_y, m_max.m_x, m_min.m_y, szBorder);
}

void RgDrawLib::ZoomAll(CRect& ClientRect, double width, double height, int szBorder)
{
	m_zoomBorder = szBorder==-1 ? m_zoomBorder : szBorder;
	ZoomScale(ClientRect, 0, height, width, 0, m_zoomBorder);
}

void RgDrawLib::ZoomScale(CRect& ClientRect, double _left, double _top, double _right, double _bottom, int _zoomBorder)
{
	// calc Zoom Scale
	m_vscale = CalcZoomScale(ClientRect, _left, _top, _right, _bottom, _zoomBorder);

	// Borders in pixel after zoom
	//
	int pixLeft  =(int)(_left  *m_vscale);    
	int pixTop   =(int)(_top   *m_vscale);
	int pixRight =(int)(_right *m_vscale);
	int pixBottom=(int)(_bottom*m_vscale);

	// Set new offet for zero point:
	//
	CRect& rect = ClientRect;
	m_orgx = - pixLeft + (rect.Width() -pixRight +pixLeft)/2;
	m_orgy =  rect.Height()+pixTop  - (rect.Height()-pixBottom+pixTop )/2;

	free_fonts();
}

double RgDrawLib::CalcZoomScale(CRect& ClientRect, double _left, double _top, double _right, double _bottom, int _zoomBorder)
{
	CRect& rect = ClientRect;
	double zoomX=210.0; // 480.0;
	double zoomY=297.0; // 640.0;
	double vscale, dum;

	// Switch left/right and top/bottom is necessary:
	//
	if(_left>_right) { dum=_left; _left=_right; _right=dum; }
	if(_bottom>_top) { dum=_top; _top=_bottom; _bottom=dum; }

	// Get zoom in X and zoom in Y:
	//
	if(_right-_left!=0.0) zoomX = rect.Width()  / (_right-_left);
	if(_top-_bottom!=0.0) zoomY = rect.Height() / (_top-_bottom);

	// Take smaller zoom:
	//
	if (zoomX<zoomY) {
	if (rect.Width()!=0) {
		vscale=((double)(rect.Width()-2*_zoomBorder)) /
			 (double)rect.Width()*zoomX;
	}
	}
	else {
	if (rect.Height()!=0) {
		vscale=((double)(rect.Height()-2*_zoomBorder)) /
			 (double)rect.Height()*zoomY;
	}
	}

	if(vscale<0.0) 
		vscale*=-1.0;
	if (m_bZoomLimit)  // View에서 사용할때는 문자등의 scale때문에 최소를 정한다.
		vscale = __max(vscale, 0.0023);
	if (_zoomBorder)
		vscale = __min(vscale, _zoomBorder);

	return vscale;
}


void RgDrawLib::ZoomRatio(CRect& ClientRect, CPoint ptcen,  double ratio)
{
	CRect& rect = ClientRect;
	int sizex = (int)((rect.Width()*(1+ratio))/2.0);
	int sizey = (int)((rect.Height()*(1+ratio))/2.0);

	int x1 = ptcen.x - sizex;
	int y1 = ptcen.y - sizey;
	int x2 = ptcen.x + sizex; 
	int y2 = ptcen.y + sizey;

	CPoint pw1(x1,y1);
	CPoint pw2(x2,y2);
	ZoomWindow(rect, pw1, pw2);
}

void RgDrawLib::ZoomWindow(CRect& ClientRect, CPoint point1, CPoint point2)
{
	CRect& rect = ClientRect;
	double xmin = m_vscale ? +(__min(point1.x, point2.x)-m_orgx)/m_vscale : 0;
	double ymin = m_vscale ? -(__max(point1.y, point2.y)-m_orgy)/m_vscale : 0;
	double xmax = m_vscale ? +(__max(point1.x, point2.x)-m_orgx)/m_vscale : 0;
	double ymax = m_vscale ? -(__min(point1.y, point2.y)-m_orgy)/m_vscale : 0;

	ZoomScale(rect, xmin, ymin, xmax, ymax, m_zoomBorder);
}

void RgDrawLib::ZoomPan(CRect& ClientRect, CPoint pFrom, CPoint pTo)
{
	int xpan = pTo.x - pFrom.x;
	int ypan = pTo.y - pFrom.y;

	CRect& rect = ClientRect;
	double left   = m_vscale ? +((rect.left-xpan)-m_orgx)/m_vscale : 0;
	double top    = m_vscale ? -((rect.top-ypan)-m_orgy)/m_vscale : 0;
	double right  = m_vscale ? +((rect.right-xpan)-m_orgx)/m_vscale : 0;
	double bottom = m_vscale ? -((rect.bottom-ypan)-m_orgy)/m_vscale : 0;

	ZoomScale(rect, left, top, right, bottom, m_zoomBorder);
}




///////////////////////////////////////////////////////////////////////////////
////
BOOL m_printRevers;
void RgDrawLib::calcPoint(RgPoint pold, int *x, int *y)
{
	if (m_printRevers){
		*y = -(int)( (pold.m_x-m_orgx)*10.0/m_vscale );
		*x =  (int)( (pold.m_y-m_orgy)*10.0/m_vscale );
		}
	else{
		*x = (int)(+pold.m_x*m_vscale+(double)m_orgx + 0.5);
		*y = (int)(-pold.m_y*m_vscale+(double)m_orgy + 0.5);
	}
}

void RgDrawLib::calcPoint(RgPoint pOld, CPoint& pNew)
{
	int x,y;
	calcPoint(pOld, &x, &y);
	pNew.x = x;
	pNew.y = y;
}

void RgDrawLib::GetScreenPoint(CRect rect, RgPoint& min, RgPoint& max)
{
	min = screenToReal(CPoint(rect.left,rect.bottom));
	max = screenToReal(CPoint(rect.right,rect.top));
}

CPoint RgDrawLib::realToScreen(RgPoint pt)
{
	return CPoint((int)(pt.m_x*m_vscale+(double)m_orgx), (int)(-pt.m_y*m_vscale+(double)m_orgy));
}

RgPoint RgDrawLib::screenToReal(CPoint pt)
{
	if (m_vscale==0)
		return RgPoint(0,0);
	return RgPoint((double)(pt.x-m_orgx)/m_vscale, -(double)(pt.y-m_orgy)/m_vscale);
}

double RgDrawLib::screenToReal(int ival)
{
	return ival/m_vscale;
}

int RgDrawLib::realToScreen(double rval)
{
	return (int)(rval*m_vscale);
}


/////////////////////////////////////////////////////////////////
/// Draw
void RgDrawLib::Draw_All(CDC*& pDC)
{
	if (!m_bPrinting){
		CSheet *sheetmp = h_sheet->next;
		while(sheetmp){
			Draw_Sheet(sheetmp, pDC);
			sheetmp = sheetmp->next;
			}
		}

	if (!m_bBlackMode){
		CHatch *hatchtmp = h_hatch->next;
		while(hatchtmp){
			Draw_Hatch(hatchtmp, pDC);
			hatchtmp = hatchtmp->next;
			}
		}

	CImage *imagetmp = h_image->next;
	while(imagetmp){
		Draw_Image(imagetmp, pDC);
		imagetmp = imagetmp->next;
		}

	CPline *plinetmp = h_pline->next;
	while(plinetmp){
        Draw_PLine(plinetmp, pDC);
		plinetmp = plinetmp->next;	
		}

	CArc *arctmp = h_arc->next;
	while(arctmp){
        Draw_Arc(arctmp, pDC);
		arctmp = arctmp->next;
		}

	CLine *linetmp = h_line->next;
	while(linetmp){
        Draw_Line(linetmp, pDC);
		linetmp = linetmp->next;	
		}

	CText *texttmp = h_text->next;
	pDC->SetBkMode(TRANSPARENT);
	while(texttmp){
		Draw_Text(texttmp, pDC);
		texttmp = texttmp->next;
		}

	CSpline *spltmp = h_spline->next;
	while(spltmp){
        Draw_Spline(spltmp, pDC);
		spltmp = spltmp->next;
		}
}

void RgDrawLib::Draw_Line(CLine *line, CDC*& pDC)
{
	if (m_bPrinting && line->color==9)
		return;
	if (line->p1==line->p2)
		return;

	int x1, y1, x2, y2;
	calcPoint(line->p1, &x1, &y1);
	calcPoint(line->p2, &x2, &y2);
	DrawLine(pDC, CPoint(x1,y1), CPoint(x2,y2), line->color, line->ltype, line->penthk);
}


void RgDrawLib::Draw_Arc(CArc *arc, CDC*& pDC)
{
	RgPoint pbox1,pbox2;

    double rad = rg_distance(arc->pc, arc->p1);
	pbox1.Set(arc->pc.m_x-rad,arc->pc.m_y+rad);
	pbox2.Set(arc->pc.m_x+rad,arc->pc.m_y-rad);

	int x1,y1,x2,y2,x3,y3,x4,y4;
	calcPoint(pbox1, &x1, &y1);
	calcPoint(pbox2, &x2, &y2);

	calcPoint(arc->p1, &x3, &y3);
	calcPoint(arc->p2, &x4, &y4);


	CPen* oPen = SetPen(pDC, arc->ltype, arc->penthk, getRGB(arc->color));
//	CPen newPen;
//	newPen.CreatePen(arc->ltype, arc->penthk, getRGB(arc->color));
//	CPen *oPen = pDC->SelectObject(&newPen);

	if (rg_eqPoint(arc->p1,arc->p2))	//---- Circle
	{
		RgPoint pa1,pa2;
		pa1.Set(arc->pc.m_x + rad, arc->pc.m_y);
		pa2.Set(arc->pc.m_x - rad, arc->pc.m_y);
		calcPoint(pa1, &x3, &y3);
		calcPoint(pa2, &x4, &y4);
		pDC->Arc(x1,y1,x2,y2,x3,y3,x4,y4);
		pDC->Arc(x1,y1,x2,y2,x4,y4,x3,y3);
		if (arc->bFill)
		{
			CRgn rgn;
			rgn.CreateEllipticRgn(x1, y1, x2, y2);
			pDC->FillRgn(&rgn, &CBrush(getRGB(arc->color)));
		}
	}
    else								//---- Arc
		pDC->Arc(x1,y1,x2,y2,x3,y3,x4,y4);

    pDC->SelectObject(oPen);
}


void RgDrawLib::Draw_PLine(CPline* pline, CDC*& pDC)
{
	RgPointArray apt = pline->apt;
	int CNT = apt.Length();
	if (pline->bClose && apt[0]!=apt[CNT-1])
	{
		apt.Append(apt[0]);
		CNT++;
	}

	for (int in=1; in<CNT; in++)
	{
		CLine Line;
		Line.p1 = apt[in-1];
		Line.p2 = apt[in];
		Line.color = pline->color;
		Line.ltype = PS_SOLID;
		Line.penthk = 1;
		Draw_Line(&Line, pDC);
	}
}



void RgDrawLib::Draw_Spline(CSpline *spl, CDC*& pDC)
{
	int inum = spl->apt.Length();

	CPoint *pts;
	pts = new CPoint[inum];

	int x,y;
	for (int in=0; in<inum; in++){
		calcPoint(spl->apt[in], &x, &y);
		pts[in].x = x;
		pts[in].y = y;
		}

	CPen* oPen = SetPen(pDC, spl->ltype, spl->penthk, getRGB(spl->color));
//	CPen newPen;
//	newPen.CreatePen(spl->ltype, spl->penthk, getRGB(spl->color));
//	CPen *oPen = pDC->SelectObject(&newPen);

	pDC->PolyBezier(pts, inum);

    pDC->SelectObject(oPen);
	delete [] pts;
}


void RgDrawLib::Draw_Text(CText *text, CDC*& pDC)
{
	int x1, y1;
	calcPoint(text->pt, &x1, &y1);
	RgPoint p0,pt,deleta;
	p0.Set(x1, y1);
/*
CPen newPen;
newPen.CreatePen(PS_SOLID, 1, RGB(255,0,0));
CPen *oPen = pDC->SelectObject(&newPen);
pDC->MoveTo(0, 0);
pDC->LineTo(x1, y1);
pDC->SelectObject(oPen);
*/
	pt = p0;
	if (text->just>=4 && text->just<=6)
		rg_polar(p0, text->angle+DTR(90), -(int)(text->size*m_dscale*0.5*m_vscale), pt);
	else if (text->just>=7 && text->just<=9)
		rg_polar(p0, text->angle+DTR(90), -(int)(text->size*m_dscale*m_vscale), pt);
	deleta = pt-p0;
	deleta.m_y *= -1;  // 아래방향이 음수이니까

	x1 = (int)(p0.m_x + deleta.m_x);
	y1 = (int)(p0.m_y + deleta.m_y);
//	x1 = (int)(p0.m_x);
//	y1 = (int)(p0.m_y);

	CFont *font = GetFont(text);
	CFont *oFont = pDC->SelectObject(font);
	pDC->SetTextColor(getRGB(text->color));

	if (text->just%3==1)
		pDC->SetTextAlign(TA_LEFT | TA_BASELINE);
	else if (text->just%3==2)
		pDC->SetTextAlign(TA_CENTER | TA_BASELINE);
	else
		pDC->SetTextAlign(TA_RIGHT | TA_BASELINE);

	pDC->SetBkMode(TRANSPARENT);
	pDC->TextOut(x1, y1, text->string);
	pDC->SelectObject(oFont);
}

void RgDrawLib::Draw_Hatch(CHatch *hatch, CDC*& pDC)
{
	if (hatch->apt.Length()<3)
		return;

	DrawSoild(pDC, hatch->apt, hatch->color);
}

void RgDrawLib::Draw_Sheet(CSheet *sheet, CDC*& pDC)
{
	int x1,y1,x2,y2;
	calcPoint(sheet->p1, &x1, &y1);
	calcPoint(sheet->p2, &x2, &y2);

	CRect rect;
	rect.SetRect(x1,y1,x2,y2);

	pDC->FillSolidRect(rect, RGB(255, 255, 255));

	CPen* pOldPen = (CPen*)pDC->SelectStockObject(BLACK_PEN);
	pDC->Rectangle(rect);
	pDC->SelectObject(pOldPen);

	CRect rc = rect;
	rc.left = rc.right;
	rc.right = rc.left + 17;
	rc.top -= 17;
	rc.bottom -= 17;
	pDC->FillSolidRect(rc, RGB(0, 0, 0));

	rc = rect;
	rc.top = rc.top;
	rc.bottom = rc.top - 17;
	rc.left += 17;
	rc.right += 17;
	pDC->FillSolidRect(rc, RGB(0, 0, 0));
}

void RgDrawLib::Draw_Image(CImage *image, CDC*& pDC)
{
	int x,y;
	calcPoint(image->pt, &x, &y);

	/*int iPixcelInchX = pDC->GetDeviceCaps(LOGPIXELSX);
	int iPixcelInchY = pDC->GetDeviceCaps(LOGPIXELSY);

	BITMAP bm;
	GetObject(image->hBitmap, sizeof(bm), &bm);
	int bmWidth = (bm.bmWidth/(double)iPixcelInchX)*25.4*m_vscale;
	int bmHeight = (bm.bmHeight/(double)iPixcelInchY)*25.4*m_vscale;
	int width = (image->width==-1 ? bmWidth : image->width);
	int height = (image->height==-1 ? bmHeight : image->height); */

//	BITMAP bm;
//	GetObject(image->hBitmap, sizeof(bm), &bm);

	int width = int(image->width*m_vscale);
	int height = int(image->height*m_vscale);

//CString str;
//str.Format("%.3f", m_vscale);
//AfxGetMainWnd()->SetWindowText(str);


	if (image->just%3==2) // mid
		x -= width/2;
	else if (image->just%3==0) // right
		x -= width;

	if (image->just>=7);
	else if (image->just>=4)
		y -= height/2;
	else
		y -= height;

	if (image->hBitmap)
	{
		CClientDC dc(NULL);
		RgBitmap bitmap;
		CDC* pDCBmp = bitmap.PrepareDC(&dc, width, height);
		rg_drawBitmap(pDCBmp, image->hBitmap, 0, 0, width, height);
		bitmap.ReleaseDC();
		bitmap.Draw(pDC, x, y, RGB(0,0,0));

//		NsBitmap bitmap;
//		CDC* pDCBmp = bitmap.PrepareDC(pDC, width, height);
//		uds_drawBitmap(pDCBmp, image->hBitmap, 0, 0, width, height);
//		bitmap.ReleaseDC();
//		bitmap.Draw(pDC, x, y, RGB(0,0,0));

//		uds_drawBitmap(pDC, image->hBitmap, x, y, width, height);
	}
	else if (!image->hDib.IsEmpty())
	{
		RgDIB dib(image->hDib);
		dib.Draw(pDC, width, height, x, y);
	}
	else if (image->hDrawExt.pFuc)
	{
		NsDrawHEADER& hDraw = image->hDrawExt;
		(*hDraw.pFuc)(pDC, hDraw.pObject, x, y, width, height);
	}
}


void RgDrawLib::DrawSoild(CDC*& pDC, RgPointArray& apt, int color)
{
	int CNT = apt.Length();
	CPoint *ptArr = new CPoint[CNT];
	for (int in=0; in<CNT; in++)
		calcPoint(apt[in], ptArr[in]);
	CRgn rgn;
	rgn.CreatePolygonRgn(ptArr, CNT, ALTERNATE);

    CBrush brush(getRGB(color));
	pDC->FillRgn(&rgn, &brush);

	delete []ptArr;
}

void RgDrawLib::DrawSolidLine(CDC* pDC, RgPoint p1, RgPoint p2, COLORREF color, double penthk)
{
	RgPoint pt1,pt2,pb1,pb2;
	rg_LineOffset(p1,p2,+penthk/20.,pt1,pt2);
	rg_LineOffset(p1,p2,-penthk/20.,pb1,pb2);
	RgPointArray apt;
	apt.Append(pb1);
	apt.Append(pb2);
	apt.Append(pt2);
	apt.Append(pt1);
	apt.Append(pb1);
	DrawSoild(pDC, apt, color);
}



//////////////////////////////////////////////////////////////////////////////////
///// Device Draw

void RgDrawLib::DrawFillR(CDC* pDC, CPoint topLeft, CPoint bottomRight, COLORREF color)
{
	CRect rect;
	rect.SetRect(topLeft, bottomRight);
	pDC->FillSolidRect(rect, color);
}

void RgDrawLib::DrawFill(CDC* pDC, CPoint topLeft, CPoint bottomRight, int color)
{
	DrawFillR(pDC, topLeft, bottomRight, getRGB(color));
}


void RgDrawLib::DrawPixcel(CDC* pDC, CPoint pt, COLORREF color)
{
	pDC->SetPixel(pt, color);
}

void RgDrawLib::DrawLineR(CDC* pDC, CPoint p1, CPoint p2, COLORREF color, int ltype, int penthk)
{
	CPen newPen;
	newPen.CreatePen(ltype, penthk, color);
	CPen *oPen = pDC->SelectObject(&newPen);

    pDC->MoveTo(p1);
    pDC->LineTo(p2);
    pDC->SelectObject(oPen);
}

void RgDrawLib::DrawLine(CDC* pDC, CPoint p1, CPoint p2, int color, int ltype, int penthk)
{
	CPen* oPen = SetPen(pDC, ltype, penthk, getRGB(color));
    pDC->MoveTo(p1);
    pDC->LineTo(p2);
    pDC->SelectObject(oPen);
}

void RgDrawLib::DrawText(CDC* pDC, CPoint pt, LPCTSTR string, int color, int just, CFont *font)
{
	CFont *oFont = pDC->SelectObject(font);
	pDC->SetTextColor(getRGB(color));

	if (just%3==1)
		pDC->SetTextAlign(TA_LEFT | TA_BASELINE);
	else if (just%3==2)
		pDC->SetTextAlign(TA_CENTER | TA_BASELINE);
	else
		pDC->SetTextAlign(TA_RIGHT | TA_BASELINE);

	pDC->SetBkMode(TRANSPARENT);
	pDC->TextOut(pt.x, pt.y, string);
	pDC->SelectObject(oFont);
}

CFont* RgDrawLib::NewFont(long ltxsz, double angle, BOOL underline, BOOL bold, LPCTSTR sfont, BOOL bKorean)
{
	LOGFONT l_Font;
	Setlogfont(ltxsz, angle, underline, bold, &l_Font);
	_tcscpy(l_Font.lfFaceName, sfont);
	if (bKorean)
		l_Font.lfCharSet = HANGEUL_CHARSET;

	CFont* pfont  = new CFont();
	pfont->CreateFontIndirect(&l_Font);
	return pfont;
}





//////////////////////////////////////////////////////////////////////////////////
/////
double RgDrawLib::GetTextWidth(double txHg, LPCTSTR lpstr)
{
	double ratio = 0.6;
	int CNT = (int)_tcslen(lpstr);

	double rdst = ratio*txHg*m_dscale*(CNT+0) + ratio*txHg*m_dscale*0.5*(__max(CNT-1,0));


	return rdst;
}

void RgDrawLib::Setlogfont(long ltxsz, double angle, BOOL underline, BOOL bold, LOGFONT *logFont)
{
	logFont->lfHeight = ltxsz;
    logFont->lfWidth = 0;
    logFont->lfEscapement = (long)(RTD(angle)*10);

    logFont->lfOrientation = 0;
    logFont->lfOrientation = 0;
    logFont->lfWeight = (bold ? FW_BOLD : FW_NORMAL);
    logFont->lfItalic = 0;
    logFont->lfUnderline = underline;
    logFont->lfStrikeOut = 0;
    logFont->lfCharSet = ANSI_CHARSET;
    logFont->lfOutPrecision = OUT_DEFAULT_PRECIS;
    logFont->lfClipPrecision = CLIP_LH_ANGLES; //CLIP_DEFAULT_PRECIS;
    logFont->lfQuality = PROOF_QUALITY;
    logFont->lfPitchAndFamily = VARIABLE_PITCH | FF_ROMAN;
	_tcscpy(logFont->lfFaceName, _T("Times New Roman"));
}

//--- 주어지는 height를 얻기위한 실제 문자높이를 계산한다.
double RgDrawLib::GetFontSize(long height, CRect ClientRect, double maxWidth, double maxheight, int szBorder)
{
	szBorder = (szBorder==-1 ? m_zoomBorder : szBorder);
	double vscale = CalcZoomScale(ClientRect, 0.0, maxheight, maxWidth, 0.0, szBorder);
	double txsz = height / (m_dscale*1.25*vscale);
	return txsz;
}

int RgDrawLib::GetFontIndex(double rtxsz, double angle, BOOL underline, BOOL bold, double vscale)
{
	int ifont;
	POSITION pos = m_fonts.GetHeadPosition();
	for (ifont=0; pos; ifont++){
		RFONTS *pfont=m_fonts.GetNext(pos);
		if (pfont->rtxsz==rtxsz && pfont->angle==angle && 
					pfont->underline==underline && pfont->bold==bold &&
					pfont->vscale == vscale)
			return ifont;
		}

	LOGFONT l_Font;
	long ltxsz = (long)(rtxsz*m_dscale*1.25*vscale);
//	long ltxsz = -MulDiv(rtxsz*m_dscale*vscale, 96, 72);

	Setlogfont(ltxsz, angle, underline, bold, &l_Font);

	_tcscpy(l_Font.lfFaceName, _T("돋움"));
	l_Font.lfCharSet = HANGEUL_CHARSET;

	RFONTS* pfont = new RFONTS;
	pfont->rtxsz = rtxsz;
	pfont->angle = angle;
	pfont->vscale = vscale;
	pfont->underline = underline;
	pfont->bold = bold;
	pfont->font  = new CFont();
	pfont->font->CreateFontIndirect(&l_Font);
	m_fonts.AddTail(pfont);

	return ifont;
}

int RgDrawLib::GetFontIndex(double rtxsz)
{
	POSITION pos = m_fonts.GetHeadPosition();
	for (int ifont=0; pos; ifont++)
	{
		RFONTS *pfont=m_fonts.GetNext(pos);
		if (pfont->rtxsz==rtxsz)
			return ifont;
	}
	return -1;
}

CFont* RgDrawLib::GetFont(int index)
{
	POSITION pos = m_fonts.FindIndex(index);
	if (pos)
	{
		RFONTS* pfont = m_fonts.GetAt(pos);
		return pfont->font;
	}
	return CFont::FromHandle((HFONT)::GetStockObject(DEFAULT_GUI_FONT));
}

CFont* RgDrawLib::GetFont(CText *text)
{
	int index = text->ifont;
	POSITION pos = m_fonts.FindIndex(index);
	if (!pos)
		index = GetFontIndex(text->size, text->angle, text->underline, text->bold, m_vscale);

	return GetFont(index);
}

int RgDrawLib::GetFontWidth(CFont* pFont)
{
	LOGFONT logFont;
	if (!pFont->GetLogFont(&logFont))
		return 1;

	return 1;
}

CPen* RgDrawLib::SetPen(CDC*& pDC, int ltype, int penthk, COLORREF color)
{
	m_pen.DeleteObject();
	m_pen.CreatePen(ltype, penthk*m_penThkScale, color);
	CPen *oPen = pDC->SelectObject(&m_pen);
	return oPen;
}



/////////////////////////////////////////////////////////////////////////////
// CEntity
/////////////////////////////////////////////////////////////////////////////
CEntity::CEntity()
{
}

CEntity::~CEntity()
{
}


/////////////////////////////////////////////////////////////////////////////
// CLine
/////////////////////////////////////////////////////////////////////////////
CLine::CLine()
{
	next = NULL;
}

CLine::~CLine()
{
}

CLine * CLine::GetTail()
{
	CLine *tail = (CLine *)this;
	while (tail->next) tail = tail->next;
	return tail;
}


/////////////////////////////////////////////////////////////////////////////
// CArc
/////////////////////////////////////////////////////////////////////////////
CArc::CArc()
{
	next = NULL;
}

CArc::~CArc()
{
	next = NULL;
}

CArc * CArc::GetTail()
{
	CArc *tail = (CArc *)this;
	while (tail->next) tail = tail->next;
	return tail;
}


/////////////////////////////////////////////////////////////////////////////
// CPline
/////////////////////////////////////////////////////////////////////////////
CPline::CPline()
{
	next = NULL;
}

CPline::~CPline()
{
}

CPline * CPline::GetTail()
{
	CPline *tail = (CPline *)this;
	while (tail->next) tail = tail->next;
	return tail;
}


/////////////////////////////////////////////////////////////////////////////
// CText
/////////////////////////////////////////////////////////////////////////////
CText::CText()
{
	next = NULL;
	ifont = -1;
}

CText::~CText()
{
}

CText * CText::GetTail()
{
	CText *tail = (CText *)this;
	while (tail->next) tail = tail->next;
	return tail;
}


/////////////////////////////////////////////////////////////////////////////
// CDim
/////////////////////////////////////////////////////////////////////////////
CDim::CDim()
{
	next = NULL;
}

CDim::~CDim()
{
}

CDim * CDim::GetTail()
{
	CDim *tail = (CDim *)this;
	while (tail->next) tail = tail->next;
	return tail;
}


/////////////////////////////////////////////////////////////////////////////
// CHatch
/////////////////////////////////////////////////////////////////////////////
CHatch::CHatch()
{
	next = NULL;
}

CHatch::~CHatch()
{
}

CHatch * CHatch::GetTail()
{
	CHatch *tail = (CHatch *)this;
	while (tail->next) tail = tail->next;
	return tail;
}


/////////////////////////////////////////////////////////////////////////////
// CSpline
/////////////////////////////////////////////////////////////////////////////
CSpline::CSpline()
{
	next = NULL;
}

CSpline::~CSpline()
{
	next = NULL;
}

CSpline * CSpline::GetTail()
{
	CSpline *tail = (CSpline *)this;
	while (tail->next) tail = tail->next;
	return tail;
}


/////////////////////////////////////////////////////////////////////////////
// CSheet
/////////////////////////////////////////////////////////////////////////////
CSheet::CSheet()
{
	next = NULL;
}

CSheet::~CSheet()
{
}

CSheet * CSheet::GetTail()
{
	CSheet *tail = (CSheet *)this;
	while (tail->next) tail = tail->next;
	return tail;
}



/////////////////////////////////////////////////////////////////////////////
// CImage
/////////////////////////////////////////////////////////////////////////////
CImage::CImage()
{
	just = UPPLEFT;
	hBitmap = NULL;
	hDib = NULL;
	width = -1;
	height = -1;
	next = NULL;
	hDrawExt.pFuc=NULL;
}

CImage::~CImage()
{
}

CImage * CImage::GetTail()
{
	CImage *tail = (CImage *)this;
	while (tail->next) tail = tail->next;
	return tail;
}



