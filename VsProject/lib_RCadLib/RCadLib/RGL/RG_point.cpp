#include "stdafx.h"
//#include "..\\RG_Header.h"

double gvGeoTol = 0.1;

// 원점상의 점을 만든다.
RgPoint::RgPoint() : m_x(0.0), m_y(0.0)
{
	m_z = 0.0;
}

// pt point와 동일한 점을 만든다.
RgPoint::RgPoint(const RgPoint& pt) : m_x(pt.m_x), m_y(pt.m_y)
{
	m_z = pt.m_z;
}

// (x, y) 좌표를 가지는 점을 만든다.
RgPoint::RgPoint(double x, double y, double z) : m_x(x), m_y(y)
{
	m_z = z;
}

RgPoint::RgPoint(double pt[3])
{
	Set(pt[0],pt[1],pt[2]);
}

RgPoint::RgPoint(VARIANT& var)
{
	*this = var;
}

RgPoint&	RgPoint::operator = (double pt[3])
{
	m_x = pt[0];
	m_y = pt[1];
	m_z = pt[2];

	return	*this;
}

RgPoint&	RgPoint::operator = (VARIANT& var)
{
	Set(0,0,0);
	if (var.vt == (VT_ARRAY | VT_R8))
	{ 
		if (var.parray->pvData)
		{
			double xy[3];
			memcpy(xy,var.parray->pvData,sizeof(double)*3);
			m_x=xy[0];
			m_y=xy[1];
			m_z=xy[2];
		}
	}
	VariantClear(&var);
	return	*this;
}


// pt와 this point가 같으면 TRUE, 다르면 FALSE를 리턴한다.
BOOL RgPoint::operator == (const RgPoint& pt) const
{
	if(fabs(this->m_x - pt.m_x) < gvGeoTol &&
	   fabs(this->m_y - pt.m_y) < gvGeoTol &&
	   fabs(this->m_z - pt.m_z) < gvGeoTol )
	{
		return	TRUE;
	}
	else
	{
		return	FALSE;
	}
}

// pt와 this point가 다르면 FALSE, 같으면 TRUE를 리턴한다.			
BOOL RgPoint::operator != (const RgPoint& pt) const
{
	if(fabs(this->m_x - pt.m_x) > gvGeoTol ||
	   fabs(this->m_y - pt.m_y) > gvGeoTol ||
	   fabs(this->m_z - pt.m_z) > gvGeoTol )
	{
		return	TRUE;
	}
	else
	{
		return	FALSE;
	}
}


// tol내에서 pt와 this point가 같으면 TRUE, 다르면 FALSE를 리턴한다.
BOOL RgPoint::IsEqualTo3D(const RgPoint& pt, double tol) const
{
	if(fabs(this->m_x - pt.m_x) < tol &&
	   fabs(this->m_y - pt.m_y) < tol &&
	   fabs(this->m_z - pt.m_z) < tol) 
		return	TRUE;
	return	FALSE;
}

// tol내에서 pt와 this point가 같으면 TRUE, 다르면 FALSE를 리턴한다.
BOOL RgPoint::IsEqualTo(const RgPoint& pt, double tol) const
{
	if (fabs(this->m_x - pt.m_x) < tol &&  fabs(this->m_y - pt.m_y) < tol )
		return	TRUE;
	return	FALSE;
}



// this point에 pt를 더한 값(this point + pt)을 리턴한다.
RgPoint RgPoint::operator +  (const RgPoint& pt) const
{
	return	RgPoint(m_x + pt.m_x, m_y + pt.m_y, m_z + pt.m_z);
}

// this point에 pt를 더한 후, this point reference를 리턴한다.
RgPoint& RgPoint::operator += (const RgPoint& pt)
{
	m_x += pt.m_x;
	m_y += pt.m_y;
	m_z += pt.m_z;

	return	*this;
}

// pt에서 this point로의 vector를 리턴한다.
//
RgPoint RgPoint::operator - (const RgPoint& pt) const
{
	return RgPoint(m_x - pt.m_x, m_y - pt.m_y, m_z - pt.m_z);
}


// this point에 pt를 뺀 후, this point reference를 리턴한다.
RgPoint& RgPoint::operator -= (const RgPoint& pt)
{
	m_x -= pt.m_x;
	m_y -= pt.m_y;
	m_z -= pt.m_z;

	return	*this;
}

// this point를 val로 나눈 결과(this point / val)를 리턴한다.
RgPoint RgPoint::operator / (double val) const
{
	return RgPoint (m_x/val, m_y/val, m_z/val);
}

// this point를 val로 나눈 결과값을 this point값으로 지정한후, this point reference를 리턴한다.
RgPoint& RgPoint::operator /= (double val)
{
    m_x /= val;
    m_y /= val;
	m_z /= val;

    return *this;
}

// this point에 val만큼 곱한 결과(this point * val)를 리턴한다.
RgPoint RgPoint::operator * (double val) const
{
	return RgPoint(m_x*val, m_y*val, m_z*val);
}

// this point에 val를 곱한 결과값을 this point값으로 지정한후, this point reference를 리턴한다.
RgPoint& RgPoint::operator *= (double val)
{
    m_x *= val;
    m_y *= val;
	m_z *= val;

    return *this;
}

// m_x, m_y값을 각각 x, y로 지정한후, this point reference를 리턴한다.
//
//inline 
RgPoint&
RgPoint::Set(double x, double y, double z)
{
    m_x = x;
    m_y = y;
	m_z = z;

    return *this;
}

void
RgPoint::Set(const RgPoint& pt)
{
	m_x = pt.m_x;
	m_y = pt.m_y;
	m_z = pt.m_z;
}

double
RgPoint::Angle(RgPoint p0)
{
	return rg_angle(p0, *this);
}

RgPoint
RgPoint::Polar(double angle, double dist)
{
	RgPoint pt;
	rg_polar(*this, angle, dist, pt);
	return pt;
}

//--- p0를 기준으로 회전
RgPoint
RgPoint::Roate(RgPoint p0, double angle)
{
	RgPoint pt(*this);
	rg_Rotate(pt, p0, angle);
	return pt;
}

//--- ps-pe 를 기준으로 Mirror
RgPoint
RgPoint::Mirror(RgPoint ps, RgPoint pe)
{
	RgPoint pt(*this);
	rg_mirror(pt, ps, pe);
	return pt;
}

