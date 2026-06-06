// pGePoint2d.cpp: implementation of the CpGePoint2d class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "resource.h"
#include "CpGePoint2d.h"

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
