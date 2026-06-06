// CpGeoMath.h: interface for the CpGeoMath class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPGEOMATH_H__145330F7_F627_4AFC_8E45_1D7B2716875A__INCLUDED_)
#define AFX_CPGEOMATH_H__145330F7_F627_4AFC_8E45_1D7B2716875A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CpGeoMath  
{
public:
	int GetOriginPoint(AcGePoint3d *pt);
	int GetBoundary(const CpDbObject *pEnt, CpGeRect *pRect);
	int DrawDonut(CString Msg, AcGePoint3d pt);
	bool IsParallel();
	bool IsSameAngle();
	bool IsSamePoint();
	CpGeoMath();
	virtual ~CpGeoMath();

};

#endif // !defined(AFX_CPGEOMATH_H__145330F7_F627_4AFC_8E45_1D7B2716875A__INCLUDED_)
