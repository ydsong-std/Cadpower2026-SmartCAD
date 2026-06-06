#ifndef __RG_POINT_H__
#define __RG_POINT_H__

class RgPoint
{
public:
    double	m_x;
	double	m_y;
	double	m_z;

public:
    //Constructor
	RgPoint(); // 원점 point를 생성한다.
	RgPoint(const RgPoint& pt); // pt와 동일한 위치를 갖는 point를 생성한다.
	RgPoint(double x, double y, double z = 0); // (x,y) 점을 갖는 point를 생성한다.
	RgPoint(double pt[3]);
	RgPoint(VARIANT& var);

	RgPoint&	operator = (double pt[3]);
	RgPoint&	operator = (VARIANT& var);

	BOOL operator == (const RgPoint& pt) const;
	BOOL operator != (const RgPoint& pt) const;
	BOOL IsEqualTo3D(const RgPoint& pt, double tol) const;
	BOOL IsEqualTo(const RgPoint& pt, double tol) const;

	RgPoint		operator +  (const RgPoint& pt) const;
	RgPoint&	operator += (const RgPoint& pt);
	RgPoint		operator - (const RgPoint& pt) const;
	RgPoint&	operator -= (const RgPoint& pt);
	RgPoint		operator / (double val) const;
	RgPoint&	operator /= (double val);
	RgPoint		operator * (double val) const;
	RgPoint&	operator *= (double val);

	RgPoint&	Set(double x, double y, double z = 0);	
	void		Set(const RgPoint& pt);

	double		Angle(RgPoint p0);
	RgPoint		Polar(double angle, double dist);
	RgPoint		Roate(RgPoint p0, double angle);
	RgPoint		Mirror(RgPoint ps, RgPoint pe);

};

extern double gvGeoTol;

#endif
