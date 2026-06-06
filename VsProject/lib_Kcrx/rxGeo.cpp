//----------------------------------------------------------------
//
//  rxGeometry.cpp
// 
//  Author		: Lim seok woo
//  Description : rxLib geometry module
//
//----------------------------------------------------------------



#include <adslib.h>
#include <math.h>
#include <acestext.h>
#include <dbents.h>
#include <dbid.h>
#include <geassign.h>
#include <geline3d.h>
#include <gepnt3d.h>
#include <gevec3d.h>

//-- by iknow... 2006.5.8 --//
#include "stdafx.h"		
//#include "rxLib.h"

#define ERROR_LIMIT				0.0001

const int	rxGeo::kLeftSide	= 0;
const int	rxGeo::kRightSide	= 1;
const int	rxGeo::kOnSide		= 2;

const double rxGeo::kPi			= 3.14159265358979323846;
const double rxGeo::kHalfPi		= rxGeo::kPi / 2.0;
const double rxGeo::kTwoPi		= rxGeo::kPi * 2.0;

const double rxGeo::kRad0		= 0.0;
const double rxGeo::kRad45		= rxGeo::kPi / 4.0;
const double rxGeo::kRad90		= rxGeo::kHalfPi;
const double rxGeo::kRad135		= (rxGeo::kPi * 3.0) / 4.0;
const double rxGeo::kRad180		= rxGeo::kPi;
const double rxGeo::kRad270		= rxGeo::kPi * 1.5;
const double rxGeo::kRad360		= rxGeo::kTwoPi;


//----------------------------------------------------------------
// Function : rxGeo::isInner
//----------------------------------------------------------------
// 임의의 점(pt)이 특정 영역안에 포함되는지를 리턴한다.
//----------------------------------------------------------------
Adesk::Boolean
rxGeo::isInner(const AcGePoint3dArray ptArr, const AcGePoint3d bpt)
{
	Adesk::Boolean ret = Adesk::kFalse;
	int i, j, len;
	
	len = ptArr.length();
	for(i = 0, j = len-1;i < len;j = i++) {
		if((((ptArr[i].y <= bpt.y) && (bpt.y < ptArr[j].y)) || ((ptArr[j].y <= bpt.y) && (bpt.y < ptArr[i].y))) && 
			(bpt.x < (ptArr[j].x - ptArr[i].x) * (bpt.y - ptArr[i].y) / (ptArr[j].y - ptArr[i].y) + ptArr[i].x))
		   ret = !ret;
	}

	return ret;
}

//----------------------------------------------------------------
// Function : rxGeo::checkSide
//----------------------------------------------------------------
// 임의의 점이 주어진 두 점을 잇는 선분에 대해 어떠한 상태에 
// 있는지 알아낸다.
// kLeftSide = 0, kRightSide = 1, kOnSide = 2
//----------------------------------------------------------------
int 
rxGeo::checkSide(const AcGePoint3d spt, const AcGePoint3d ept, const AcGePoint3d rpt)
{
   double slope,dx,dy;
   double yval;
   int ret;

   if (rxGeo::oneLine(spt, ept, rpt) == Adesk::kTrue) 
	   return rxGeo::kOnSide;

   dx = ept.x - spt.x;
   dy = ept.y - spt.y;
   slope = dy / dx;

   yval = slope * (rpt.x - spt.x) + spt.y;

   if (dx > 0) {
      if (yval > rpt.y) 
		  ret = rxGeo::kRightSide;
      else if (yval < rpt.y) 
		  ret = rxGeo::kLeftSide;      
	  else  
		  ret = rxGeo::kOnSide;
   }
   else if (dx < 0) {
      if (yval > rpt.y) 
		  ret = rxGeo::kLeftSide;
      else if (yval < rpt.y) 
		  ret = rxGeo::kRightSide;
      else 
		  ret = rxGeo::kOnSide;
   }
   else {
      if (dy > 0) {
         if (spt.x > rpt.x) 
			 ret = rxGeo::kLeftSide;
         else if (spt.x < rpt.x) 
			 ret = rxGeo::kRightSide;
         else 
			 ret = rxGeo::kOnSide;
      }
      else if (dy < 0) {
         if (spt.x > rpt.x) 
			 ret = rxGeo::kRightSide;
         else if (spt.x < rpt.x) 
			 ret = rxGeo::kLeftSide;
         else 
			 ret = rxGeo::kOnSide;
      }
      else 
		  ret = rxGeo::kOnSide;
   }

   return ret;
}

//----------------------------------------------------------------
// 원호의 정보를 얻어온다.
//----------------------------------------------------------------
void
rxGeo::arcInfo(const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3,
			   AcGePoint3d& cpt, double& radius)
{
   double A, B, C, D, E, F, G;

   A = pt2.x - pt1.x; 
   B = pt2.y - pt1.y; 
   C = pt3.x - pt1.x; 
   D = pt3.y - pt1.y;

   E = A * (pt1.x + pt2.x) + B * (pt1.y + pt2.y);
   F = C * (pt1.x + pt3.x) + D * (pt1.y + pt3.y);

   G = 2.0 * (A * (pt3.y - pt2.y) - B * (pt3.x - pt2.x));

   cpt.x = (D * E - B * F) / G; 
   cpt.y = (A * F - C * E ) / G; 
   cpt.z = pt1.z;

   radius = sqrt(pow(pt1.x - cpt.x, 2) + pow(pt1.y - cpt.y, 2));
}

//----------------------------------------------------------------
//  직선의 중간점을 얻어온다.
//----------------------------------------------------------------
void
rxGeo::getLineMidPt(const AcGePoint3d& pt1, const AcGePoint3d& pt2, 
					AcGePoint3d& mpt)
{
	double ang = rxGeo::angle(pt1, pt2);
	double dist = pt1.distanceTo(pt2);

	rxGeo::polar(pt1, ang, dist / 2, mpt);
}

//----------------------------------------------------------------
//  직선의 중간점을 얻어온다.
//----------------------------------------------------------------
void
rxGeo::getLineMidPt(const AcGeLineSeg3d& line, AcGePoint3d& mpt)
{
	AcGePoint3d spt, ept;
	spt = line.startPoint();
	ept = line.endPoint();

	rxGeo::getLineMidPt(spt, ept, mpt);
}

//----------------------------------------------------------------
// 원호의 중간점을 얻어온다.
//----------------------------------------------------------------
void
rxGeo::getArcMidPt(const AcDbObjectId objId, AcGePoint3d& mpt)
{
	int side;
	double arcRad, arcSang, arcEang, sang, eang, tlen, tang;
	AcGePoint3d arcCpt, spt, ept, tpt;

	AcDbArc* pArc = new AcDbArc;
	if (pArc == NULL)
		return;

	pArc = (AcDbArc*)rxUtils::openAcDbEntity(objId, AcDb::kForRead);

	arcCpt = pArc->center();
	arcRad = pArc->radius();
	arcSang = pArc->startAngle();
	arcEang = pArc->endAngle();

	sang = modAngle(arcSang);
	eang = modAngle(arcEang);
	rxGeo::polar(arcCpt, sang, arcRad, spt); 
	rxGeo::polar(arcCpt, eang, arcRad, ept);

	tang = rxGeo::angle(spt, ept);
	tlen = spt.distanceTo(ept);
	rxGeo::polar(spt, tang, tlen / 2, tpt);

	if (tpt == arcCpt) {
		tang = rxGeo::angle(arcCpt, tpt);
		rxGeo::polar(arcCpt, tang, arcRad, tpt);
		side = rxGeo::checkSide(spt, ept, tpt);
		if (side == rxGeo::kRightSide)
			mpt = tpt;
		else
			rxGeo::polar(arcCpt, tang + rxGeo::kPi, arcRad, mpt);		
	}
	else {
		tang = rxGeo::angle(spt, ept);
		rxGeo::polar(arcCpt, tang - rxGeo::kHalfPi, arcRad, tpt);
		side = rxGeo::checkSide(spt, ept, tpt);
		if (side == rxGeo::kRightSide) 
			mpt = tpt;					
		else 
			rxGeo::polar(arcCpt, tang + rxGeo::kHalfPi, arcRad, mpt);
	}

	pArc->close();
}

//----------------------------------------------------------------
// 
//----------------------------------------------------------------
double 
rxGeo::modAngle(const double angle)
{
	Adesk::Int16 num;
	double retAng;

	num = (Adesk::Int16)(angle / rxGeo::kTwoPi);
	retAng = angle - num * rxGeo::kTwoPi;

	return retAng;
}

//----------------------------------------------------------------
// 두 점(pt1, pt2) 사이에 해당 점(pt3)가 존재하는지의 여부를 
// 리턴한다.
//----------------------------------------------------------------
Adesk::Boolean
rxGeo::onLine(const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3)
{
	Adesk::Boolean ret;
	AcGeVector3d vec1, vec2;

	vec1 = pt3 - pt1;
	vec1.normalize();
	vec2 = pt3 - pt2;
	vec2.normalize();

	if (vec1 != vec2)
		ret = Adesk::kTrue;
	else 
		ret = Adesk::kFalse;

	return ret;
}

//----------------------------------------------------------------
// 두 점(pt1, pt2) 사이의 연장선상에 해당 점(pt3)가 존재하는지의
// 여부를 리턴한다.
//----------------------------------------------------------------
Adesk::Boolean
rxGeo::oneLine(const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3)
{
   double xx, yy, mu, delta;

   if (fabs(pt1.z - pt2.z) < ERROR_LIMIT) {
      if (fabs(pt1.z - pt3.z) < ERROR_LIMIT) {
         delta = (pt2.y - pt1.y) / (pt2.x - pt1.x);
         yy = delta * (pt3.x - pt1.x) + pt1.y;
         if (fabs(pt3.y - yy) < ERROR_LIMIT) 
			 return Adesk::kTrue;
         return Adesk::kFalse;
      }
      else 
		  return Adesk::kFalse;
   }
   else {
      mu = (pt1.z - pt3.z) / (pt1.z - pt2.z);
      xx = pt1.x - mu * (pt1.x - pt2.x);
      yy = pt1.y - mu * (pt1.y - pt2.y);

      if ((fabs(xx - pt3.x) < ERROR_LIMIT) && (fabs(yy - pt3.y) < ERROR_LIMIT)) 
		  return Adesk::kTrue;
      else 
		  return Adesk::kFalse;
   }
}

//----------------------------------------------------------------
// Function : rxGeo::angle
//----------------------------------------------------------------
// 임의의 두점이 이루는 각을 리턴한다.
//----------------------------------------------------------------
double
rxGeo::angle(const AcGePoint3d pt1, const AcGePoint3d pt2)
{
	return ads_angle(asDblArray(pt1), asDblArray(pt2));		
}

//----------------------------------------------------------------
// Function : rxGeo::polar
//----------------------------------------------------------------
// 임의의 점(pt)에서 주어진 각(angle)으로 주어진 거리(dist)만큼 
// 떨어진 점(rpt)을 계산한다.
//----------------------------------------------------------------
void
rxGeo::polar(const AcGePoint3d pt, const double angle, const double dist, AcGePoint3d& rpt)
{
	ads_point tpt;

	ads_polar(asDblArray(pt), angle, dist, tpt);

	rpt = asPnt3d(tpt);

	/*AcGeVector3d vector;

	vector.set(dist * cos(DTR(angle)), dist * sin(DTR(angle)), 0.0);

	rpt = pt + vector;*/

}

//----------------------------------------------------------------
// Function : rxGeo::midPoint
//----------------------------------------------------------------
//	두 점(spt,ept) 사이의 중간점(mpt)을 리턴한다.
//----------------------------------------------------------------
void
rxGeo::midPoint(const AcGePoint3d spt, const AcGePoint3d ept, AcGePoint3d& mpt)
{
	mpt.x = (spt.x + ept.x) / 2.0;
	mpt.y = (spt.y + ept.y) / 2.0;
	mpt.z = (spt.z + ept.z) / 2.0;
}

//----------------------------------------------------------------
// Function : rxGeo::perPoint
//----------------------------------------------------------------
//	임의의 점(pt)에서 두 점(spt - ept)에 수직인 점(rpt)을 
//  구한다.
//----------------------------------------------------------------
void
rxGeo::perPoint(const AcGePoint3d spt, const AcGePoint3d ept, const AcGePoint3d pt,
				AcGePoint3d& rpt)
{
	double ang = rxGeo::angle(spt, ept) + rxGeo::D2R(90.0);
	AcGePoint3d tpt;
	rxGeo::polar(pt, ang, 1.0, tpt);

	AcGeLine3d line1, line2;

	line1.set(spt, ept);
	line2.set(pt, tpt);

	line1.intersectWith(line2, rpt);
}

//----------------------------------------------------------------
// Function : rxGeo::perDist
//----------------------------------------------------------------
//	임의의 점(pt)에서 두 점(spt - ept)에 수직인 점(rpt) 까지의 
//  거리를 구한다.
//----------------------------------------------------------------
double
rxGeo::perDist(const AcGePoint3d spt, const AcGePoint3d ept, const AcGePoint3d pt)
{
	AcGePoint3d rpt;

	rxGeo::perPoint(spt, ept, pt, rpt);

	return pt.distanceTo(rpt);
}

//----------------------------------------------------------------
// Function : rxGeo::intersPt
//----------------------------------------------------------------
// 임의의 두 점(spt1, ept1)이 이루는 선분과 또 다른 임의의 두 점
// (spt2, ept2)의 교차점을 구한다.
//----------------------------------------------------------------
Adesk::Boolean
rxGeo::intersPt(const AcGePoint3d spt1, const AcGePoint3d ept1,
				const AcGePoint3d spt2, const AcGePoint3d ept2, AcGePoint3d& ipt) 
{
	AcGeLine3d line1, line2;

	line1.set(spt1, ept1);
	line2.set(spt2, ept2);

	return line1.intersectWith(line2, ipt);
}

//----------------------------------------------------------------
// Function : rxGeo::intersPt
//----------------------------------------------------------------
// 임의의 선분(pLine1)과 또 다른 임의의 선분(pLine2)의 교차점을 
// 구한다.
//----------------------------------------------------------------
Adesk::Boolean
rxGeo::intersPt(const AcDbLine* pLine1, const AcDbLine* pLine2,
				AcGePoint3d& ipt)
{
	AcGeLine3d line1, line2;

	line1.set(pLine1->startPoint(), pLine1->endPoint());
	line2.set(pLine2->startPoint(), pLine2->endPoint());

	return line1.intersectWith(line2, ipt);
}

//----------------------------------------------------------------
// Function : rxGeo::intersPt
//----------------------------------------------------------------
// 임의의 선분(lineId1)과 또 다른 임의의 선분(lineId2)의 교차점을 
// 구한다.
//----------------------------------------------------------------
Adesk::Boolean
rxGeo::intersPt(const AcDbObjectId lineId1, const AcDbObjectId lineId2,
				AcGePoint3d& ipt)
{
	AcGeLine3d line1, line2;
	
	AcDbLine* pLine1;
	Acad::ErrorStatus es = acdbOpenObject(pLine1, lineId1, AcDb::kForRead);
	if (es != Acad::eOk) 
		return Adesk::kFalse;
	
	AcDbLine* pLine2;
	es = acdbOpenObject(pLine2, lineId2, AcDb::kForRead);
	if (es != Acad::eOk) 
		return Adesk::kFalse;

	line1.set(pLine1->startPoint(), pLine1->endPoint());
	line2.set(pLine2->startPoint(), pLine2->endPoint());

	es = pLine1->close();
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pLine2->close();
		if (es2 != Acad::eOk)
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
		return Adesk::kFalse;
	}
		
	es = pLine2->close();
	if (es != Acad::eOk)
		return Adesk::kFalse;

	return line1.intersectWith(line2, ipt);
}

//----------------------------------------------------------------
// Function : rxGeo::intersPt
//----------------------------------------------------------------
// 임의의 선분과 원호의 교차점을 구한다.
//----------------------------------------------------------------
rxGeo::IntersStatus
rxGeo::intersPt(const AcGePoint3d spt, const AcGePoint3d ept, const AcGePoint3d cpt, const double rad, 
				AcGePoint3d& ipt1, AcGePoint3d& ipt2)
{
	IntersStatus ret;
	double angle, nang, fang, dist, theta, tdist;
	AcGePoint3d tpt, temp, npt;

	angle = rxGeo::angle(spt, ept);
	nang = angle + rxGeo::kHalfPi;

	if (cpt.distanceTo(spt) > cpt.distanceTo(ept)) 
		fang = rxGeo::angle(ept, spt);
	else
		fang = rxGeo::angle(spt, ept);

	rxGeo::polar(cpt, angle + rxGeo::kHalfPi, 1, tpt);
	rxGeo::intersPt(spt, ept, cpt, tpt, temp);
	nang = rxGeo::angle(cpt, temp);

	dist = cpt.distanceTo(temp);

	if (rxGeo::ROUNDN(rad, 4) == rxGeo::ROUNDN(dist, 4)) {
		ipt1 = temp;
		ret = rxGeo::kOneInters;
	}
	else if (rad < dist) {
		ret = rxGeo::kNoInters;
		return ret;
	}
	else {
		ret = rxGeo::kTwoInters;
		rxGeo::polar(cpt, fang, rad, npt);
		if (rxGeo::ROUNDN(dist, 4) == 0.0) {
			theta = rxGeo::kHalfPi;
			nang = angle + rxGeo::kHalfPi;
		}
		else {
			tdist = sqrt(fabs(pow(rad,2)-pow(dist,2)));
			theta = fabs(atan(tdist / dist));
		}
	
		rxGeo::polar(cpt, nang - theta, rad, ipt1);
		rxGeo::polar(cpt, nang + theta, rad, ipt2);

		if (npt.distanceTo(ipt2) < npt.distanceTo(ipt1)) {
			temp = ipt1;
			ipt1 = ipt2;
			ipt2 = temp;
		}
	}

	return ret;
}

//----------------------------------------------------------------
// Function : rxGeo::intersPt
//----------------------------------------------------------------
// 임의의 원호와 원호의 교차점을 구한다.
//----------------------------------------------------------------
rxGeo::IntersStatus
rxGeo::intersPt(const AcGeCircArc3d arc1, const AcGeCircArc3d arc2,
				AcGePoint3d& ipt1, AcGePoint3d& ipt2)
{
	int num;
	IntersStatus ret;

	if (arc1.intersectWith(arc2, num, ipt1, ipt2) == Adesk::kTrue) {
		if (num > 0)
			ret = rxGeo::kOneInters;
		else if (num > 1)
			ret = rxGeo::kTwoInters;
	}
	else
		ret = rxGeo::kNoInters;

	return ret;
}

//-- by iknow... 2004.12.13 --//	refactoring...  DTR -> D2R
//----------------------------------------------------------------
// Function : rxGeo::D2R
//----------------------------------------------------------------
// Degree값을 Radian값으로 변환한다.	
//----------------------------------------------------------------
double 
rxGeo::D2R(double ang)
{
	return (double)(PI_ * (ang / 180.0));
}

//-- by iknow... 2004.12.13 --//	refactoring...  RTD -> R2D
//----------------------------------------------------------------
// Function : rxGeo::R2D
//----------------------------------------------------------------
// Radian값을 Degree값으로 변환한다.
//----------------------------------------------------------------
double
rxGeo::R2D(double ang)
{
	return (double)((ang * 180.0) / PI_);
}

//----------------------------------------------------------------
// Function : rxGeo::ROUND
//----------------------------------------------------------------
// 입력한 값을 반올림한다.
//----------------------------------------------------------------
double
rxGeo::ROUND(double value)
{
	return ((value > 0) ? floor(value+0.5): ceil(value-0.5));
}

//----------------------------------------------------------------
// Function : rxGeo::ROUNDN
//----------------------------------------------------------------
// 입력한 값을 반올림한다.
//----------------------------------------------------------------
double
rxGeo::ROUNDN(double value, int n)
{
	//-- by iknow... 2006.5.8 --//
	return (rxGeo::ROUND(value * pow(10.0, n)) / pow(10.0, n));
	//return (rxGeo::ROUND(value * pow(10, n)) / pow(10, n));
}

//----------------------------------------------------------------
// Function : rxGeo::aint
//----------------------------------------------------------------
// 정수 부분만을 리턴한다.
//----------------------------------------------------------------
double 
rxGeo::aint(const double value)
{
	long l;
	double x = value;

    // Note that this routine cannot handle the full floating point
    // number range.  This function should be in the machine-dependent
    // floating point library!

    l = long(x);
    if ((int) (-0.5) != 0 && l < 0)
        l++;
    x = l;

    return x;
}

//----------------------------------------------------------------
// Function : rxGeo::fixAngle
//----------------------------------------------------------------
// 각도의 범위를 0 <= angle <= 2 * PI로 제한한다.
//----------------------------------------------------------------
double
rxGeo::fixAngle(const double angle)
{
	return angle - (2 * rxGeo::kPi) * aint((angle / (2 * rxGeo::kPi)) - (angle < 0.0));
}

//----------------------------------------------------------------
// Function : rxGeo::fuzzyEqual
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxGeo::fuzzyEqual(const AcGePoint3d& pt1, const AcGePoint3d& pt2)
{
	return((pt1 - pt2).length() <= AcGeContext::gTol.equalPoint());
}

//----------------------------------------------------------------
// Function : rxGeo::fuzzyEqual
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxGeo::fuzzyEqual(const AcGeVector3d& vec1, const AcGeVector3d& vec2)
{
	return((vec1 - vec2).length() <= AcGeContext::gTol.equalVector());
}

//----------------------------------------------------------------
// Function : rxGeo::fuzzyEqual
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxGeo::fuzzyEqual(const AcGePoint2d& pt1, const AcGePoint2d& pt2)
{
	return((pt1 - pt2).length() <= AcGeContext::gTol.equalPoint());
}

//----------------------------------------------------------------
// Function : rxGeo::fuzzyEqual
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxGeo::fuzzyEqual(const AcGeVector2d& vec1, const AcGeVector2d& vec2)
{
	return((vec1 - vec2).length() <= AcGeContext::gTol.equalVector());
}

//----------------------------------------------------------------
// Function : rxGeo::fuzzyEqual
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxGeo::fuzzyEqual(double x1, double x2)
{
	return(fabs(x1 - x2) <= AcGeContext::gTol.equalPoint());
}