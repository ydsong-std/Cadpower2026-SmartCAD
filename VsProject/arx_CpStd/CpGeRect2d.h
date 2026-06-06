// pGePoint2d.h: interface for the CpGeRect2d class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PGERect2_H__30B72201_84F6_4CE2_BCCA_FED788ED6142__INCLUDED_)
#define AFX_PGERect2_H__30B72201_84F6_4CE2_BCCA_FED788ED6142__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CpGePoint2d.h"
class CpGeRect2d
{
public:
	void Move(double iDeltaX, double iDeltaY);
//	void Rotate(CpGePoint2d basePoint, double dDegreeAngle);
	void Set(CpGePoint2d leftBottom, CpGePoint2d rightTop);
	//double m_pt[2];
	double m_left, m_right;
	double m_top, m_bottom;
	CpGeRect2d();
	CpGeRect2d(double left, double right, double top, double bottom);
	virtual ~CpGeRect2d();

};


#endif // !defined(AFX_PGEPOINT2D_H__30B72201_84F6_4CE2_BCCA_FED788ED6142__INCLUDED_)


