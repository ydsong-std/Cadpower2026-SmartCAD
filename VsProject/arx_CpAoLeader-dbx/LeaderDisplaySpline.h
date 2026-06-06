// LeaderDisplaySpline.h: interface for the LeaderDisplaySpline class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_LEADERDISPLAYSPLINE_H__F7D754E0_747D_4763_B3D8_B8CA8FA77EBE__INCLUDED_)
#define AFX_LEADERDISPLAYSPLINE_H__F7D754E0_747D_4763_B3D8_B8CA8FA77EBE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "LeaderDisplay.h"

class LeaderDisplaySpline : public LeaderDisplay  
{
public:
	LeaderDisplaySpline();
	virtual ~LeaderDisplaySpline();

	virtual bool		draw();
	virtual void		drawMainLine();
	virtual void		drawAllAnnot();

	AcGePoint3dArray	getSplineShape() const;
//---------------------------------------------------------------------------------
	virtual	Acad::ErrorStatus moveGripPointsAt(const AcDbIntArray& indices,
											   const AcGeVector3d& offset);
	virtual	Acad::ErrorStatus getClosestPointTo(const AcGePoint3d& givenPnt,
												AcGePoint3d& pointOnCurve,
                                                Adesk::Boolean extend);

	virtual Acad::ErrorStatus getGripPoints(AcGePoint3dArray& gripPoints,
	                                        AcDbIntArray& osnapModes,
	                                        AcDbIntArray& geomIds);
	virtual Acad::ErrorStatus getOsnapPoints(AcDb::OsnapMode osnapMode,
											 int gsSelectionMark,
											 const AcGePoint3d& pickPoint,
											 const AcGePoint3d& lastPoint,
											 const AcGeMatrix3d& viewXform,
											 AcGePoint3dArray& snapPoints,
											 AcDbIntArray& geomIds);
	virtual Acad::ErrorStatus intersectWith(const AcDbEntity* pEnt,
											AcDb::Intersect intType,
											AcGePoint3dArray& points,
											int thisGsMarker,
											int otherGsMarker);		
	virtual	Acad::ErrorStatus intersectWith(const AcDbEntity* pEnt,
											AcDb::Intersect intType,
											const AcGePlane& projPlane,
											AcGePoint3dArray& points,
											int thisGsMarker,
											int otherGsMarker);
};

#endif // !defined(AFX_LEADERDISPLAYSPLINE_H__F7D754E0_747D_4763_B3D8_B8CA8FA77EBE__INCLUDED_)
