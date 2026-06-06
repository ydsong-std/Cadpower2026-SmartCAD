// pGePoint2d.cpp: implementation of the CpGePoint2d class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "resource.h"	//-- by iknow... 2006.5.12 --//
#include "CpGePoint2d.h"
#include "CpGeMath.h"
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpGePoint2d::CpGePoint2d()
{
//	m_pt[0] = 0.0;
//	m_pt[1] = 0.0;
	x=0.0;
	y=0.0;
}
CpGePoint2d::CpGePoint2d(double ix, double iy) 
{ 
	x = ix; 
	y = iy; 
}
CpGePoint2d::~CpGePoint2d()
{

}

void CpGePoint2d::Set(CpGePoint2d pt)
{
	x = pt.x;
	y = pt.y;
}

//■ 현재 Point좌표를 주어진 Delta만큼 이동시킨다
void CpGePoint2d::Move(double iDeltaX, double iDeltaY)
{
	x += iDeltaX;
	y += iDeltaY;
}

// //■ 좌표를 0,0을 기준으로 회전시킨다.
void CpGePoint2d::Rotate(CpGePoint2d basePoint, double dDegreeAngle)
{
	CpGeMath m;
	m.RotatePt(x, y, DEG_TO_RAD(dDegreeAngle));
}

//////////////////////////////////////////////////////////////////////////////
// CpGePoint2dList
CpGePoint2dList::CpGePoint2dList()
{
}
CpGePoint2dList::~CpGePoint2dList()
{

}

void CpGePoint2dList::Move(double mx, double my)
{
	POSITION pos = GetHeadPosition();
	while(pos){
		CpGePoint2d *pt = (CpGePoint2d*) GetNext(pos);
		pt->Move(mx, my);
	}

}
void CpGePoint2dList::Rotate(CpGePoint2d basePoint, double dDegreeAngle)
{
	POSITION pos = GetHeadPosition();
	while(pos){
		CpGePoint2d *pt = (CpGePoint2d*) GetNext(pos);
		pt->Rotate(basePoint, dDegreeAngle);
	}
}

void CpGePoint2dList::RemoveAllData()
{
	POSITION opos, pos = GetHeadPosition();
	if(!pos) return;
	while(pos){
		opos = pos;
		CpGePoint2d *pt = (CpGePoint2d*) GetNext(pos);
		RemoveAt(opos);
		delete pt;
	}
}

bool CpGePoint2dList::Extents(CpGePoint2d &leftBottom, CpGePoint2d &rightTop)
{
	// CList내의 요소 갯수를 확인하고, 인수로 지정한 범위를 Check한다
	double x, y, minX, maxX, minY, maxY;
	minX = 9999999.9999;	//최소, 최대 비교를 위해 초기화!!
	maxX = minX * -1; 
	minY = minX;  
	maxY = maxX;  

	int PtCount = GetCount();
	if (PtCount == 0)
	{
		leftBottom.x = minX;
		rightTop.x = maxX;
		leftBottom.y = minY;
		rightTop.y = maxY;
		return false;
	}

	CpGePoint2d Pt;

	POSITION pos = GetHeadPosition();
	if(!pos) return false;
	while(pos)
	{
		CpGePoint2d *Pt = GetNext(pos);
		x = Pt->x;
		y = Pt->y;

		if (x < minX)	minX = x;
		if (x > maxX)	maxX = x;
		if (y < minY)	minY = y;
		if (y > maxY)	maxY = y;
	}

	leftBottom.x = minX;
	rightTop.x = maxX;
	leftBottom.y = minY;
	rightTop.y = maxY;
	
	return true;
}
