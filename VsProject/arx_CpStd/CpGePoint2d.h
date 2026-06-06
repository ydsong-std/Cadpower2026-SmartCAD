// pGePoint2d.h: interface for the CpGePoint2d class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PGEPOINT2D_H__30B72201_84F6_4CE2_BCCA_FED788ED6142__INCLUDED_)
#define AFX_PGEPOINT2D_H__30B72201_84F6_4CE2_BCCA_FED788ED6142__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <afxtempl.h>
#include "CpDbEntity.h"

typedef class CpGePoint2d CpGePoint2d;
//class CpGePoint2d : public CpDbEntity  
class CpGePoint2d
{
public:
	void Move(double iDeltaX, double iDeltaY);
	void Rotate(CpGePoint2d basePoint, double dDegreeAngle);
	void Set(CpGePoint2d pt);
	//double m_pt[2];
	double x,y;
	CpGePoint2d();
	CpGePoint2d(double ix, double iy);
	virtual ~CpGePoint2d();

};

// CpGePoint2dList Class
// - Data Linked-List구조이다.
typedef class CList<CpGePoint2d*, CpGePoint2d*> CpGePoint2dListTemplate;
class CpGePoint2dList :public CpGePoint2dListTemplate
{
public:
	bool Extents(CpGePoint2d &leftBottom, CpGePoint2d &rightTop);
	void Move(double iDeltaX, double iDeltaY);
	void Rotate(CpGePoint2d basePoint, double dDegreeAngle);
	void RemoveAllData();
	//double m_pt[2];
	CpGePoint2dList();
	virtual ~CpGePoint2dList();
};

#endif // !defined(AFX_PGEPOINT2D_H__30B72201_84F6_4CE2_BCCA_FED788ED6142__INCLUDED_)

