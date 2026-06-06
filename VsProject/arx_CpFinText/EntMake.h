
#include "stdafx.h"


Acad::ErrorStatus
defineNewAnonymousBlock(AcDbBlockTableRecord*& newBlkRec,
						AcDbObjectId& newBlkRecId);

Acad::ErrorStatus
addToModelSpaceAndClose(AcDbEntity* newEnt);


void arxPolar0(const AcGePoint3d pt, 
			   const double angle, 
			   const double dist, 
			   AcGePoint3d& rpt);

void ZeroBasePoint(const AcGePoint3dArray plist,
				   const int index,
				   AcGePoint3d& pt);

Acad::ErrorStatus
BlockMakeLine(AcDbBlockTableRecord*& pBlockTableRecord,
			  const AcGePoint3d spt,
			  const AcGePoint3d ept,
			  const Adesk::UInt16 nColor);

Acad::ErrorStatus
BlockMakePolyline(AcDbBlockTableRecord*& pBlockTableRecord,
				  const AcGePoint2dArray& vertex,
				  const Adesk::Boolean bClosed,
				  const double width,
				  const double thick,
				  const double elev,
				  const Adesk::UInt16 nColor);

Acad::ErrorStatus
BlockMakeText(AcDbBlockTableRecord*& pBlockTableRecord,
			  CString csString,
			  const AcGePoint3d bpt,
			  const double height,
			  const double ang,
			  const AcDb::TextHorzMode hMode,
			  const AcDb::TextVertMode vMode,
			  const Adesk::UInt16 nColor);

Acad::ErrorStatus
BlockMakePoint(AcDbBlockTableRecord*& pBlockTableRecord,
			   const AcGePoint3d pt,
			   const Adesk::UInt16 nColor);

Acad::ErrorStatus
BlockMakeSolid(AcDbBlockTableRecord*& pBlockTableRecord,
			   const AcGePoint2dArray& vertex,
			   const Adesk::UInt16 nColor);

Acad::ErrorStatus
BlockMakeCircle(AcDbBlockTableRecord*& pBlockTableRecord,
				const AcGePoint3d cpt,
				const double radius,
				const Adesk::UInt16 nColor);

Acad::ErrorStatus
BlockMakeDonut(AcDbBlockTableRecord*& pBlockTableRecord,
			   const AcGePoint3d cpt,
			   const double radius,
			   const Adesk::UInt16 nColor);



