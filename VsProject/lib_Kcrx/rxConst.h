//----------------------------------------------------------------
//
//  rxConst.h
// 
//  Author		: Lim seok woo
//  Description : rxLib constants header file
//
//----------------------------------------------------------------

#ifndef __RX_CONST_H_INCLUDED__
#define __RX_CONST_H_INCLUDED__

#include "adsdef.h"

//-- by iknow... 2004.12.13 --//	refactoring...  add_
const double PI_ = 3.14159265358979323846;


typedef enum {
	kLeftSide = 0,
	kRightSide,
	kOnSide
} rxSideType;

struct rxDefs
{
	enum Color {
	    kByBlock	= 0,
	    kRed		= 1,
	    kYellow		= 2,
		kGreen		= 3,
		kCyan		= 4,
		kBlue		= 5,
		kMagenta	= 6,
		kWhite		= 7,
		kByLayer	= 256
	};

	enum LinetypeFile {
		kStandardLinetypes,
		kComplexLinetypes,
		kAllLinetypes
	};

	enum LinearUnit {
		kCurrentLU 		= -1,
		kScientific		= 1,
		kDecimal		= 2,
		kEngineering	= 3,
		kArchitectural	= 4,
		kFractional		= 5
	};

	enum AngularUnit {
		kCurrentAU		= -1,
		kDegrees		= 0,
		kDegMinSec		= 1,
		kGrads			= 2,
		kRadians		= 3,
		kSurveyor		= 4
	};

	enum Precision {
		kCurrentPrecLU	= -1,
		kCurrentPrecAU	= -1
	};

	enum TextJustify {		
		kAlign		= 0,
		kFit,
		kCenter,
		kMiddle,
		kRight,
		kTopLeft,
		kTopCenter,
		kTopRight,
		kMiddleLeft,
		kMiddleCenter,
		kMiddleRight,
		kBottomLeft,
		kBottomCenter,
		kBottomRight
	};

	enum CursorType {
		kNormalCursor = 0,
		kNoCrossHair,
		kSelectCursor
	};

	enum DraggenType {
		kDragMove = 0,
		kDragScale,
		kDragRotateX,
		kDragRotateY,
		kDragRotateZ
	};
};

//----------------------------------------------------------------
// Function : copyPoint
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
inline void
copyPoint(ads_point pt1, ads_point pt2)
{
	pt1[0] = pt2[0];
	pt1[1] = pt2[1];
	pt1[2] = pt2[2];
}

//----------------------------------------------------------------
// Function : copyEname
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
inline void
copyEname(ads_name ename1, ads_name ename2)
{
	ename1[0] = ename2[0];
	ename1[1] = ename2[1];
}

#endif // __RX_CONST_H_INCLUDED__