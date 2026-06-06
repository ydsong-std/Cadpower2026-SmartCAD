// CpGeRect.cpp: implementation of the CpGeRect class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "CpGeRect.h"
#include "CpGeMath.h"

#include "math.h" // fabs()

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

CpGeRect CpGeRect::NullRect = CpGeRect();

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpGeRect::CpGeRect()
{
	m_dLeft = 0.0;
	m_dTop = 0.0;
	m_dRight = 0.0;
	m_dBottom = 0.0;
}

CpGeRect::CpGeRect(double left, double top, double right, double bottom)
	: m_dLeft(left), m_dTop(top), m_dRight(right), m_dBottom(bottom)
{
	if (!IsValidRect()) MakeNullRect();
}

CpGeRect::CpGeRect(const AcGePoint3d &BottomLeft, const AcGePoint3d &TopRight)
{
	m_dBottom = BottomLeft.y;
	m_dLeft = BottomLeft.x;
	m_dTop = TopRight.y;
	m_dRight = TopRight.x;

	if (!IsValidRect()) MakeNullRect();
}

CpGeRect::CpGeRect(const CpGeRect &rect)
{
	m_dLeft = rect.m_dLeft;
	m_dTop = rect.m_dTop;
	m_dRight = rect.m_dRight;
	m_dBottom = rect.m_dBottom;

	if (!IsValidRect()) MakeNullRect();
}

CpGeRect::~CpGeRect()
{

}


/////////////////////////////////////////////////////////////////////////////////
// [MANIA STAGE START]
bool CpGeRect::Set(const AcGePoint3d &lb, const AcGePoint3d &rt)
{
	m_dBottom = lb.y;
	m_dLeft = lb.x;
	m_dRight = rt.x;
	m_dTop = rt.y;

	if (!IsValidRect()) { MakeNullRect(); return false; }
	else return true;
}

bool CpGeRect::Offset(double offset, double widthfactor)
{
	m_dBottom -= offset;
	m_dLeft -= offset*widthfactor;
	m_dRight += offset*widthfactor;
	m_dTop += offset;

	if (!IsValidRect()) { MakeNullRect(); return false; }
	else return true;
}

void CpGeRect::Get(AcGePoint3d &lb, AcGePoint3d &rt)
{
	lb = AcGePoint3d(m_dLeft, m_dBottom, 0);
	rt = AcGePoint3d(m_dRight, m_dTop, 0);
}

CpGeRect& CpGeRect::operator += (const CpGeRect& r)
{
	CpGeMath math;
	double data1 = r.m_dLeft, data2 = m_dLeft;
	math._lowhigh(data1, data2);
	m_dLeft = data1;

	data1 = r.m_dBottom, data2 = m_dBottom;
	math._lowhigh(data1, data2);
	m_dBottom = data1;

	data1 = r.m_dRight, data2 = m_dRight;
	math._lowhigh(data1, data2);
	m_dRight = data2;

	data1 = r.m_dTop, data2 = m_dTop;
	math._lowhigh(data1, data2);
	m_dTop = data2;
	return *this;
}
// [MANIA STAGE END]
/////////////////////////////////////////////////////////////////////////////////

CpGeRect& CpGeRect::operator= (const CpGeRect &rect)
{
	if (this == &rect) return *this;
	m_dLeft = rect.m_dLeft;
	m_dTop = rect.m_dTop;
	m_dRight = rect.m_dRight;
	m_dBottom = rect.m_dBottom;
	return *this;
}

bool CpGeRect::operator== (const CpGeRect &rect)
{
	return IsEqualTo(rect, 0.0001);
}

bool CpGeRect::IsEqualTo(const CpGeRect &rect, double tolerance)
{
	if (this == &rect) return true;

	if (fabs(m_dLeft - rect.m_dLeft) <= tolerance &&
		fabs(m_dTop - rect.m_dTop) <= tolerance &&
		fabs(m_dRight = rect.m_dRight) <= tolerance &&
		fabs(m_dBottom = rect.m_dBottom) <= tolerance)
		return true;
	else return false;
}

bool CpGeRect::IsValidRect()
{
	if (m_dTop < m_dBottom || m_dRight < m_dLeft) return false;
	else return true;
}

void CpGeRect::MakeNullRect()
{
	m_dLeft = 0.0;
	m_dTop = 0.0;
	m_dRight = 0.0;
	m_dBottom = 0.0;
}

AcGePoint3d CpGeRect::GetLB()
{
	return AcGePoint3d(m_dLeft, m_dBottom, 0);
}

AcGePoint3d CpGeRect::GetLT()
{
	return AcGePoint3d(m_dLeft, m_dTop, 0);
}

AcGePoint3d CpGeRect::GetRB()
{
	return AcGePoint3d(m_dRight, m_dBottom, 0);
}

AcGePoint3d CpGeRect::GetRT()
{
	return AcGePoint3d(m_dRight, m_dTop, 0);
}

bool CpGeRect::IsPntInRect(const AcGePoint3d &pnt)
{
	if (pnt.x < m_dRight && pnt.x > m_dLeft && pnt.y < m_dTop && pnt.y > m_dBottom)
		return true;
	else return false;
}

CpGeRect CpGeRect::Union(const CpGeRect &rect)
{
	CpGeRect tempRect;
	tempRect.m_dLeft = __min(m_dLeft, rect.m_dLeft);
	tempRect.m_dRight = __max(m_dRight, rect.m_dRight);
	tempRect.m_dBottom = __min(m_dBottom, rect.m_dBottom);
	tempRect.m_dTop = __max(m_dTop, rect.m_dTop);
	return (tempRect.IsValidRect() ? tempRect : NullRect);
}

CpGeRect CpGeRect::Substract(const CpGeRect &rect)
{
	CpGeRect tempRect;
	tempRect.m_dLeft = __max(m_dLeft, rect.m_dLeft);
	tempRect.m_dRight = __min(m_dRight, rect.m_dRight);
	tempRect.m_dBottom = __max(m_dBottom, rect.m_dBottom);
	tempRect.m_dTop = __min(m_dTop, rect.m_dTop);
	return (tempRect.IsValidRect() ? tempRect : NullRect);
}

CpGeRect CpGeRect::Clon(double x, double y)
{
	CpGeRect tempRect;
	tempRect.m_dLeft = m_dLeft + x;
	tempRect.m_dRight = m_dRight + x;
	tempRect.m_dBottom = m_dBottom + y;
	tempRect.m_dTop = m_dTop + y;
	return (tempRect.IsValidRect() ? tempRect : NullRect);
}

bool CpGeRect::MakeTrueRect(double length, double tolerance)
{
	if (m_dTop - m_dBottom <= tolerance) {
		m_dTop += length/2.0;
		m_dBottom -= length/2.0;
	}
	if (m_dRight - m_dLeft <= tolerance) {
		m_dRight += length/2.0;
		m_dLeft -= length/2.0;
	}

	if (!IsValidRect()) { MakeNullRect(); return false; }
	else return true;
}

bool CpGeRect::MakeCenSquare(double width, double height)
{
	double cenX, cenY;
	cenX = (m_dRight + m_dLeft)/2.0;
	cenY = (m_dTop + m_dBottom)/2.0;
	
	m_dLeft = cenX - width/2.0;
	m_dRight = cenX + width/2.0;
	m_dTop = cenY + height/2.0;
	m_dBottom = cenY - height/2.0;

	if (!IsValidRect()) { MakeNullRect(); return false; }
	else return true;
}
