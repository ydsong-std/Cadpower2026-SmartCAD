//----------------------------------------------------------------
//
//  rxGeo.h
// 
//  Author		: Lim seok woo
//  Description : KcrxLib geometry module header file
//
//----------------------------------------------------------------

#ifndef __RX_GEO_H_INCLUDED__
#define __RX_GEO_H_INCLUDED__

#include "rxConst.h"

struct rxGeo {
	static const int	kLeftSide;
	static const int	kRightSide;
	static const int	kOnSide;

	static const double kPi;
	static const double kHalfPi;
	static const double kTwoPi;

	static const double kRad0;
	static const double kRad45;
	static const double kRad90;
	static const double kRad135;
	static const double kRad180;
	static const double kRad270;
	static const double kRad360;

	enum IntersStatus {
		kNoInters = 0,
		kOneInters,
		kTwoInters
	};

//----------------------------------------------------------------
// 임의의 점(pt)이 특정 영역안에 포함되는지를 리턴한다.
//----------------------------------------------------------------
static Adesk::Boolean
isInner(const AcGePoint3dArray ptArr, const AcGePoint3d bpt);

//----------------------------------------------------------------
// 임의의 점이 주어진 두 점을 잇는 선분에 대해 어떠한 상태에 
// 있는지 알아낸다.
// kLeftSide = 0, kRightSide = 1, kOnSide = 2
//----------------------------------------------------------------
static int 
checkSide(const AcGePoint3d spt, const AcGePoint3d ept, const AcGePoint3d rpt);

//----------------------------------------------------------------
// 원호의 정보를 얻어온다.
//----------------------------------------------------------------
static void
arcInfo(const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3,
		AcGePoint3d& cpt, double& radius);

//----------------------------------------------------------------
//  직선의 중간점을 얻어온다.
//----------------------------------------------------------------
static void
getLineMidPt(const AcGePoint3d& pt1, const AcGePoint3d& pt2, 
			 AcGePoint3d& mpt);

//----------------------------------------------------------------
//  직선의 중간점을 얻어온다.
//----------------------------------------------------------------
static void
getLineMidPt(const AcGeLineSeg3d& line, AcGePoint3d& mpt);

//----------------------------------------------------------------
// 원호의 중간점을 얻어온다.
//----------------------------------------------------------------
static void
getArcMidPt(const AcDbObjectId objId, AcGePoint3d& mpt);

//----------------------------------------------------------------
// 
//----------------------------------------------------------------
static double 
modAngle(const double angle);

//----------------------------------------------------------------
// 두 점(pt1, pt2) 사이에 해당 점(pt3)가 존재하는지의 여부를 
// 리턴한다.
//----------------------------------------------------------------
static Adesk::Boolean
onLine(const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3);

//----------------------------------------------------------------
// 두 점(pt1, pt2) 사이의 연장선상에 해당 점(pt3)가 존재하는지의
// 여부를 리턴한다.
//----------------------------------------------------------------
static Adesk::Boolean
oneLine(const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3);

//----------------------------------------------------------------
// 임의의 두점이 이루는 각을 리턴한다.
//----------------------------------------------------------------
static double
angle(const AcGePoint3d pt1, const AcGePoint3d pt2);

//----------------------------------------------------------------
// 임의의 점(pt)에서 주어진 각(angle)으로 주어진 거리(dist)만큼 
// 떨어진 점(rpt)을 계산한다.
//----------------------------------------------------------------
static void
polar(const AcGePoint3d pt, const double angle, const double dist, AcGePoint3d& rpt);

//----------------------------------------------------------------
//	두 점(spt,ept) 사이의 중간점(mpt)을 리턴한다.
//----------------------------------------------------------------
static void
midPoint(const AcGePoint3d spt, const AcGePoint3d ept, AcGePoint3d& mpt);

//----------------------------------------------------------------
//	임의의 점(pt)에서 두 점(spt - ept)에 수직인 점(rpt)을 
//  구한다.
//----------------------------------------------------------------
static void
perPoint(const AcGePoint3d spt, const AcGePoint3d ept, const AcGePoint3d pt, AcGePoint3d& rpt);

//----------------------------------------------------------------
//	임의의 점(pt)에서 두 점(spt - ept)에 수직인 점(rpt) 까지의 
//  거리를 구한다.
//----------------------------------------------------------------
static double
perDist(const AcGePoint3d spt, const AcGePoint3d ept, const AcGePoint3d pt);

//----------------------------------------------------------------
// 임의의 두 점(spt1, ept1)이 이루는 선분과 또 다른 임의의 두 점
// (spt2, ept2)의 교차점을 구한다.
//----------------------------------------------------------------
static Adesk::Boolean
intersPt(const AcGePoint3d spt1, const AcGePoint3d ept1,
		 const AcGePoint3d spt2, const AcGePoint3d ept2, AcGePoint3d& ipt);

//----------------------------------------------------------------
// 임의의 선분(pLine1)과 또 다른 임의의 선분(pLine2)의 교차점을 
// 구한다.
//----------------------------------------------------------------
static Adesk::Boolean
intersPt(const AcDbLine* pLine1, const AcDbLine* pLine2, AcGePoint3d& ipt);

//----------------------------------------------------------------
// 임의의 선분(lineId1)과 또 다른 임의의 선분(lineId2)의 교차점을 
// 구한다.
//----------------------------------------------------------------
static Adesk::Boolean
intersPt(const AcDbObjectId lineId1, const AcDbObjectId lineId2, AcGePoint3d& ipt);

//----------------------------------------------------------------
// 임의의 선분과 원호의 교차점을 구한다.
//----------------------------------------------------------------
static IntersStatus
intersPt(const AcGePoint3d spt, const AcGePoint3d ept, const AcGePoint3d cpt, const double rad, 
		 AcGePoint3d& ipt1, AcGePoint3d& ipt2);

//----------------------------------------------------------------
// 임의의 원호와 원호의 교차점을 구한다.
//----------------------------------------------------------------
static IntersStatus
intersPt(const AcGeCircArc3d arc1, const AcGeCircArc3d arc2,
		 AcGePoint3d& ipt1, AcGePoint3d& ipt2);

//----------------------------------------------------------------
// Degree값을 Radian값으로 변환한다.
//----------------------------------------------------------------
//-- by iknow... 2004.12.13 --//	refactoring...  add_
static double 
D2R(double ang);	//	DTR(double ang);

//----------------------------------------------------------------
// Radian값을 Degree값으로 변환한다.
//----------------------------------------------------------------
//-- by iknow... 2004.12.13 --//	refactoring...  add_
static double
R2D(double ang);	//	RTD(double ang);

//----------------------------------------------------------------
// 입력한 값을 반올림한다.
//----------------------------------------------------------------
static double 
ROUND(double value);

//----------------------------------------------------------------
// 입력한 값을 반올림한다.
//----------------------------------------------------------------
static double 
ROUNDN(double value, int n);

//----------------------------------------------------------------
// 정수 부분만을 리턴한다.
//----------------------------------------------------------------
static double 
aint(const double value);

//----------------------------------------------------------------
// 각도의 범위를 0 <= angle <= 2 * PI로 제한한다.
//----------------------------------------------------------------
static double 
fixAngle(const double angle);

static BOOL		
fuzzyEqual(const AcGePoint3d& pt1, const AcGePoint3d& pt2);

static BOOL		
fuzzyEqual(const AcGeVector3d& vec1, const AcGeVector3d& vec2);

static BOOL		
fuzzyEqual(const AcGePoint2d& pt1, const AcGePoint2d& pt2);

static BOOL		
fuzzyEqual(const AcGeVector2d& vec1, const AcGeVector2d& vec2);

static BOOL		
fuzzyEqual(double x1, double x2);

};


#endif // __RX_GEO_H_INCLUDED__