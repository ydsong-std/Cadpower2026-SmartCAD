//////////////////////////////////////////////////////////////////////
// Utility.h
#ifndef __UTILITY_H__
#define __UTILITY_H__

#include "stdafx.h"

////////////////////////////////////////////////

double dtr (const double dgr);
double rtd (const double red);
double RoundUp(const double value, const int degitno);
double RoundDn(const double value, const int degitno);

double CheckDoubleError(const double value, const int degitno);

int IsLineIntersection(AcGePoint3d Line1pt1, 
					   AcGePoint3d Line1pt2,
					   AcGePoint3d Line2pt1, 
					   AcGePoint3d Line2pt2);

double GetAngle3Point(AcGePoint3d p1, 
					  AcGePoint3d p2, 
					  AcGePoint3d p3);

BOOL IsTriAngle(AcGePoint3d p1, 
				AcGePoint3d p2, 
				AcGePoint3d p3);


Acad::ErrorStatus
CreateLayer(CString sName, 
			Adesk::UInt16 nColor = 7, 
			TCHAR* szLinetype = _T("CONTINUOUS")); 

Acad::ErrorStatus
CreateLine(AcDbObjectId&		lineId, 
		   const AcGePoint3d	spt, 
		   const AcGePoint3d	ept,
		   const Adesk::UInt16	nColor = 256);

Acad::ErrorStatus
CreateCircle(AcDbObjectId&			lineId, 
			 const AcGePoint3d		cpt, 
			 const double			radius,
			 const Adesk::UInt16	nColor = 256);

Acad::ErrorStatus
CreatePoint(const AcGePoint3d pt, const Adesk::UInt16 nColor = 256);

///////////////////////////////////////////////////////////////////////
// szStyle이 NULL이면 szBigFont의 이름으로 szStyle이름으로 정한다.
//    szBigFont가 NULL이면 szUniFont이름으로 szStyle이름으로 정한다.
// 새로 생성하거나 기존에 있으면 Current Style로 정한다.
Acad::ErrorStatus
CreateTextStyle(CString			szUniFont, 
				CString			szBigFont,
				double			height = 0.0, 
				double			widthFactor = 1.0,
				double			obliquingAngle = 0.0,
				Adesk::Boolean	bReverse = Adesk::kFalse,
				Adesk::Boolean	bUpDown = Adesk::kFalse, 
				Adesk::Boolean	bVertical = Adesk::kFalse);

/////////////////////////////////////////////////////////////////////////
/*
The allowable values for hMode are:
	AcDb::kTextLeft
	AcDb::kTextCenter
	AcDb::kTextRight
	AcDb::kTextAlign
	AcDb::kTextMid
	AcDb::kTextFit
The horizontal mode is used for DXF group code 72.
//
The allowable values for vMode are:
	AcDb::kTextBase
	AcDb::kTextBottom
	AcDb::kTextVertMid
	AcDb::kTextTop
The vertical mode is used for DXF group code 73.
*/
Acad::ErrorStatus
CreateText(AcDbObjectId& objectId, 
		   CString csString, 
		   const AcGePoint3d bpt,
		   const double height = 0, 
		   const double ang = 0, 
		   const AcDb::TextHorzMode hMode = AcDb::kTextLeft,
		   const AcDb::TextVertMode	vMode = AcDb::kTextBase,
		   const Adesk::UInt16 nColor = 256);

////////////////////////////////////////////////////////////////////////
BOOL GetTextSize(CString csString,
				 const double TextHeight, 
				 const double TextWidth,
				 double& width,
				 double& height);

////////////////////////////////////////////////////////////////////////

#endif //__UTILITY_H__



