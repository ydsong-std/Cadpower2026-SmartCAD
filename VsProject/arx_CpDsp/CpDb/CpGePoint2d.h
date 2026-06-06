// pGePoint2d.h: interface for the CpGePoint2d class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PGEPOINT2D_H__30B72201_84F6_4CE2_BCCA_FED788ED6142__INCLUDED_)
#define AFX_PGEPOINT2D_H__30B72201_84F6_4CE2_BCCA_FED788ED6142__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CpDbEntity.h"
typedef class CpGePoint2d CpGePoint2d;
class CpGePoint2d : public CpDbEntity  
{
public:
	void Move(double iDeltaX, double iDeltaY);
	void Set(CpGePoint2d pt);
	//double m_pt[2];
	double x,y;
	CpGePoint2d();
	CpGePoint2d(double ix, double iy);
	virtual ~CpGePoint2d();

};

#endif // !defined(AFX_PGEPOINT2D_H__30B72201_84F6_4CE2_BCCA_FED788ED6142__INCLUDED_)
