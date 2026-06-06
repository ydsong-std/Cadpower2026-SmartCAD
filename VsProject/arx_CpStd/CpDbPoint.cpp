// pDbPoint.cpp: implementation of the CpDbPoint class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "resource.h"	//-- by iknow... 2006.5.12 --//
#include "CpDbPoint.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpDbPoint::CpDbPoint()
{
	SetKind(DB_POINT);
}

CpDbPoint::~CpDbPoint()
{

}

CpGePoint2d CpDbPoint::GetOrigin()
{
	return m_pt2d;
}

void CpDbPoint::SetPoint(double x, double y)
{
	m_pt2d.x = x;
	m_pt2d.y = y;
}
