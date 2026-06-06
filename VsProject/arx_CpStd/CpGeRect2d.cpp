// pGePoint2d.cpp: implementation of the CpGeRect2d class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "resource.h"	//-- by iknow... 2006.5.12 --//
#include "CpGeRect2d.h"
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

CpGeRect2d::CpGeRect2d()
{
	m_left = m_right =0;
	m_top = m_bottom =0;
}
CpGeRect2d::CpGeRect2d(double left, double right, double top, double bottom) 
{ 
	m_left = left;
	m_right = right;
	m_top = top;
	m_bottom = bottom;
}
CpGeRect2d::~CpGeRect2d()
{

}

void CpGeRect2d::Set(CpGePoint2d leftBottom, CpGePoint2d rightTop)
{
	m_left = leftBottom.x;
	m_right = rightTop.x;
	m_top = rightTop.y;
	m_bottom = leftBottom.y;
}

//■ 현재 Point좌표를 주어진 Delta만큼 이동시킨다
void CpGeRect2d::Move(double iDeltaX, double iDeltaY)
{
	m_left += iDeltaX;
	m_right += iDeltaX;
	m_top += iDeltaY;
	m_bottom += iDeltaY;
}

// //■ 좌표를 0,0을 기준으로 회전시킨다.
/*void CpGeRect2d::Rotate(CpGePoint2d basePoint, double dDegreeAngle)
{
	//CpGeMath m;
	//m.RotatePt(x, y, DEG_TO_RAD(dDegreeAngle));
}*/
