#ifndef __UTILITY_H__
#define __UTILITY_H__

#include "stdafx.h"


/////////////////////////////////////////////////////////////////////////////////
double dtr (const double degree);
double rtd (double radian);
double RoundUp(const double value, const int degitno);
double RoundDn(const double value, const int degitno);


BOOL GetTextSize(CString csString,
				 const double TextHeight, 
				 const double TextWidth,
				 double& width,
				 double& height);

///////////////////////////////////////////////////////////////////////
// szBigFont의 이름으로 szStyle이름으로 정한다.
// szBigFont가 NULL이면 szUniFont이름으로 szStyle이름으로 정한다.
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

/////////////////////////////////////////////////////////////////
// return color value
Acad::ErrorStatus
CreateLayer(CString sName, 
			Adesk::UInt16 nColor = 7, 
			TCHAR* szLinetype = _T("CONTINUOUS")); 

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

//////////////////////////////////////////////////////////////////////////////////
#endif  //__UTILITY_H__
