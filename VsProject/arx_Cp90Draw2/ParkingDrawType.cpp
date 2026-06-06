//----------------------------------------------------------------
//
//  ParkingDrawType.cpp
// 
//  Author		: Lim seok woo
//  Date		: 1998.10.13
//  Description : 
//
//----------------------------------------------------------------

#include "stdafx.h"
#include <math.h>

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"


#include "ParkingDrawProc.h"
#include "ParkingDrawType.h"

void
ParkingDrawPatternA(CpParking* gvParking, const AcGePoint3d spt, const AcGePoint3d ept)
{
	// 주차장의 갯수 산정 테스트 코드
	Adesk::UInt16 nCount;
	double remDist;
	getParkingCount(gvParking, spt, ept, nCount, remDist);
	
	// 주차장의 기준점 테스트 코드
	AcGePoint3d bpt;
	getParkingBasePt(gvParking, spt, ept, bpt);

	// 주차장 한 셀을 그려준다.
	AcGePoint3d tpt;
	double ang = rxGeo::angle(spt, ept);

	for(int i = 0;i < nCount;i++) {
		if (isOneRowParking(gvParking)) {
			drawOneCellPatternA(gvParking, ang, bpt);

			double unitDist = getDistanceToBasePt(gvParking, ang, spt, tpt);	
			rxGeo::polar(bpt, ang, unitDist, bpt);
		}
		else {
			drawTwoCellPatternA(gvParking, ang, bpt, nCount);

			if (gvParking->getAngle() == CpParking::kParkingAngle90) 
				rxGeo::polar(bpt, ang, gvParking->getWidth(), bpt);			
			else {
				double dist1, dist2, dist3, dist4;
				getTwoCellDistance(gvParking, dist1, dist2, dist3, dist4);

				rxGeo::polar(bpt, ang, dist1 * 2, bpt);
			}
		}		
	}

	gvParking->setStart(gvParking->getLastNum());
}

// 사용자가 입력한 주차장의 전체 길이를 입력한다.
// 
// * 이상하게도, 이 함수가 return하는 값이 release version에서 날아가 버린다.
//   그래서 이 함수는 일단 안쓰는 것으로 한다. - by lado
double
getTotalParkingLength(const AcGePoint3d spt, const AcGePoint3d ept)
{
	//ads_printf("\nspt>> (%lf, %lf, %lf)", spt.x, spt.y, spt.z);
	//ads_printf("\nept>> (%lf, %lf, %lf)", ept.x, ept.y, ept.z);
	//double result = spt.distanceTo(ept);
	//ads_printf("\nresult length>> %lf", result);
	return spt.distanceTo(ept);
	//return result;
}

// 주어진 영역안에 들어갈 주차장의 갯수와 나머지 길이를 산정한다.
void
getParkingCount(const CpParking* gvParking, const AcGePoint3d spt, const AcGePoint3d ept,
				Adesk::UInt16& nCount, double& remDist)
{
	//double totalLen = getTotalParkingLength(spt, ept);
	double totalLen = spt.distanceTo(ept); // modified by lado

	if (isOneRowParking(gvParking)) {
		double diffDist1, diffDist2;
		getOneCellDistance(gvParking, diffDist1, diffDist2);
	
		totalLen = totalLen - diffDist1 - diffDist2;

		AcGePoint3d tpt;
		double ang = rxGeo::angle(spt, ept);
		double unitDist = getDistanceToBasePt(gvParking, ang, spt, tpt);

		// 주차장의 갯수
		nCount = (Adesk::UInt16)((totalLen / unitDist) + 1);

		// 나머지 길이
		remDist = totalLen - (nCount - 1) * unitDist;
	}
	else {
		if (gvParking->getAngle() == CpParking::kParkingAngle90) {
			// 주차장의 갯수
			nCount = (Adesk::UInt16)(totalLen / gvParking->getWidth());

			// 나머지 길이
			remDist = totalLen - nCount * gvParking->getWidth();

			return;
		}
		else {
			double dist1, dist2, dist3, dist4;			
			getTwoCellDistance(gvParking, dist1, dist2, dist3, dist4);

			totalLen = totalLen - dist4 * 2;
			
			// 주차장의 갯수
			nCount = (Adesk::UInt16)(totalLen / (dist1 * 2));

			// 나머지 길이
			remDist = totalLen - nCount * dist1 * 2;
		}
	}

}

// 주차장 한 셀의 길이값을 계산한다. (일렬 주차)
void
getOneCellDistance(const CpParking* gvParking, double& diffDist1, double& diffDist2)
{
	switch(gvParking->getAngle()) {
	case CpParking::kParkingAngle45:
	case CpParking::kParkingAngle135:
		diffDist1 = gvParking->getWidth() * cos(rxGeo::D2R(45));
		diffDist2 = gvParking->getHeight() * cos(rxGeo::D2R(45));
		break;
	case CpParking::kParkingAngle60:
	case CpParking::kParkingAngle120:
		diffDist1 = gvParking->getWidth() * cos(rxGeo::D2R(30));
		diffDist2 = gvParking->getHeight() * cos(rxGeo::D2R(60));
		break;
	case CpParking::kParkingAngle90:
		diffDist1 = 0.0;
		diffDist2 = gvParking->getWidth();
		break;	
	}
}

// 주차장 한 셀의 길이값을 리턴한다. (일렬 주차)
void
getOneCellDistance(const CpParking* gvParking, const AcGePoint3d spt, const AcGePoint3d ept,
				   double& cellDist)
{
	double ang;
	AcGePoint3d tpt, tpt1, tpt2;

	ang = rxGeo::angle(spt, ept);

	switch(gvParking->getAngle()) {
	case CpParking::kParkingAngle45:
		rxGeo::polar(spt, ang, gvParking->getWidth() / cos(rxGeo::D2R(45)), tpt);		
		rxGeo::polar(tpt, ang + rxGeo::kPi, gvParking->getWidth() * cos(rxGeo::D2R(45)), tpt1);
		rxGeo::polar(tpt, ang, gvParking->getHeight() * cos(rxGeo::D2R(45)), tpt2);
		break;
	case CpParking::kParkingAngle60:
		rxGeo::polar(spt, ang, gvParking->getWidth() / cos(rxGeo::D2R(30)), tpt);
		rxGeo::polar(tpt, ang + rxGeo::kPi, gvParking->getWidth() * cos(rxGeo::D2R(30)), tpt1);
		rxGeo::polar(tpt, ang, gvParking->getHeight() * cos(rxGeo::D2R(60)), tpt2);
		break;
	case CpParking::kParkingAngle90:
		tpt1 = spt;
		rxGeo::polar(tpt1, ang, gvParking->getWidth(), tpt2);
		break;
	case CpParking::kParkingAngle120:
		tpt1 = spt;
		rxGeo::polar(spt, ang, gvParking->getHeight() * cos(rxGeo::D2R(60)), tpt);
		rxGeo::polar(tpt, ang, gvParking->getWidth() * cos(rxGeo::D2R(30)), tpt2);
		break;
	case CpParking::kParkingAngle135:
		tpt1 = spt;
		rxGeo::polar(spt, ang, gvParking->getHeight() * cos(rxGeo::D2R(45)), tpt);
		rxGeo::polar(spt, ang, gvParking->getWidth() * cos(rxGeo::D2R(45)), tpt2);
		break;
	}

	cellDist = tpt1.distanceTo(tpt2);
}

// 주차장 한 셀의 길이값을 계산한다. (이열 주차)
void
getTwoCellDistance(const CpParking* gvParking,
				   double& calcDist1, double& calcDist2, double& calcDist3, double& calcDist4)
{
	switch(gvParking->getAngle()) {
	case CpParking::kParkingAngle45:
	case CpParking::kParkingAngle135:
		calcDist1 = (gvParking->getWidth() / 2) / cos(rxGeo::D2R(45));
		calcDist2 = calcDist1 * cos(rxGeo::D2R(45));
		calcDist3 = gvParking->getHeight() - calcDist2;
		calcDist4 = calcDist3 * cos(rxGeo::D2R(45));
		break;
	case CpParking::kParkingAngle60:
	case CpParking::kParkingAngle120:
		calcDist1 = (gvParking->getWidth() / 2) / cos(rxGeo::D2R(30));
		calcDist2 = calcDist1 * cos(rxGeo::D2R(60));
		calcDist3 = gvParking->getHeight() - calcDist2;
		calcDist4 = calcDist3 * cos(rxGeo::D2R(60));
		break;
	}
}

// 주차장을 그려나갈 기준점을 리턴한다.
void
getParkingBasePt(const CpParking* gvParking, const AcGePoint3d spt, const AcGePoint3d ept, 
				 AcGePoint3d& bpt)
{
	Adesk::UInt16 nCount;
	double ang, unitDist, remDist, totalDist, tmpDist;
	AcGePoint3d tpt;

	double dist1, dist2, dist3, dist4;
	getTwoCellDistance(gvParking, dist1, dist2, dist3, dist4);

	ang = rxGeo::angle(spt, ept);

	//totalDist = getTotalParkingLength(spt, ept);
	totalDist = spt.distanceTo(ept); // modified by lado
	getParkingCount(gvParking, spt, ept, nCount, remDist);

	switch(gvParking->getJustify()) {
	case CpParking::kParkingLeft:
		if (isOneRowParking(gvParking)) {
			unitDist = getDistanceToBasePt(gvParking, ang, spt, tpt);
			rxGeo::polar(spt, ang, unitDist, bpt);
		}
		else {
			rxGeo::polar(spt, ang, dist4, tpt);
			switch(gvParking->getAngle()) {
			case CpParking::kParkingAngle45:
				if (gvParking->getDirection() == CpParking::kParkingUp)
					rxGeo::polar(tpt, ang + rxGeo::D2R(45), dist2 + gvParking->getHeight(), bpt);
				else if (gvParking->getDirection() == CpParking::kParkingDown)
					rxGeo::polar(tpt, ang + rxGeo::D2R(-45), dist2 + gvParking->getHeight(), bpt);
				break;
			case CpParking::kParkingAngle60:
				if (gvParking->getDirection() == CpParking::kParkingUp)
					rxGeo::polar(tpt, ang + rxGeo::D2R(60), dist2 + gvParking->getHeight(), bpt);
				else if (gvParking->getDirection() == CpParking::kParkingDown)
					rxGeo::polar(tpt, ang + rxGeo::D2R(-60), dist2 + gvParking->getHeight(), bpt);
				break;
			case CpParking::kParkingAngle90:
				if (gvParking->getDirection() == CpParking::kParkingUp)
					rxGeo::polar(spt, ang + rxGeo::kHalfPi, gvParking->getHeight(), bpt);
				else if (gvParking->getDirection() == CpParking::kParkingDown)
					rxGeo::polar(spt, ang - rxGeo::kHalfPi, gvParking->getHeight(), bpt);
				break;
			case CpParking::kParkingAngle120:
				if (gvParking->getDirection() == CpParking::kParkingUp)
					rxGeo::polar(tpt, ang + rxGeo::D2R(120), dist3, bpt);
				else if (gvParking->getDirection() == CpParking::kParkingDown)
					rxGeo::polar(tpt, ang + rxGeo::D2R(-120), dist3, bpt);
				break;
			case CpParking::kParkingAngle135:
				if (gvParking->getDirection() == CpParking::kParkingUp)
					rxGeo::polar(tpt, ang + rxGeo::D2R(135), dist3, bpt);
				else if (gvParking->getDirection() == CpParking::kParkingDown)
					rxGeo::polar(tpt, ang + rxGeo::D2R(-135), dist3, bpt);
				break;
			}
		}
		break;
	case CpParking::kParkingCenter:
		switch(gvParking->getAngle()) {
		case CpParking::kParkingAngle45:
			if (isOneRowParking(gvParking)) {
				tmpDist = remDist / 2 + gvParking->getWidth() * cos(rxGeo::D2R(45));
				rxGeo::polar(spt, ang, tmpDist, bpt);
			}
			else {
				rxGeo::polar(spt, ang, remDist / 2 + dist4, tpt);
				if (gvParking->getDirection() == CpParking::kParkingUp)
					rxGeo::polar(tpt, ang + rxGeo::D2R(45), dist2 + gvParking->getHeight(), bpt);
				else if (gvParking->getDirection() == CpParking::kParkingDown)
					rxGeo::polar(tpt, ang + rxGeo::D2R(-45), dist2 + gvParking->getHeight(), bpt);
			}
			break;
		case CpParking::kParkingAngle60:
			if (isOneRowParking(gvParking)) {
				tmpDist = remDist / 2 + gvParking->getWidth() * cos(rxGeo::D2R(30));
				rxGeo::polar(spt, ang, tmpDist, bpt);
			}
			else {
				rxGeo::polar(spt, ang, remDist / 2 + dist4, tpt);
				if (gvParking->getDirection() == CpParking::kParkingUp)
					rxGeo::polar(tpt, ang + rxGeo::D2R(60), dist2 + gvParking->getHeight(), bpt);
				else if (gvParking->getDirection() == CpParking::kParkingDown)
					rxGeo::polar(tpt, ang + rxGeo::D2R(-60), dist2 + gvParking->getHeight(), bpt);
			}
			break;
		case CpParking::kParkingAngle90:
			if (isOneRowParking(gvParking)) {
				tmpDist = remDist / 2 + gvParking->getWidth();
				rxGeo::polar(spt, ang, tmpDist, bpt);
			}
			else {
				rxGeo::polar(spt, ang, remDist / 2, tpt);
				if (gvParking->getDirection() == CpParking::kParkingUp)
					rxGeo::polar(tpt, ang + rxGeo::kHalfPi, gvParking->getHeight(), bpt);
				else if (gvParking->getDirection() == CpParking::kParkingDown)
					rxGeo::polar(tpt, ang - rxGeo::kHalfPi, gvParking->getHeight(), bpt);
			}
			break;
		case CpParking::kParkingAngle120:
			if (isOneRowParking(gvParking)) {
				tmpDist = remDist / 2 + gvParking->getHeight() * cos(rxGeo::D2R(60));
				rxGeo::polar(spt, ang, tmpDist, bpt);
			}
			else {
				rxGeo::polar(spt, ang, remDist / 2 + dist4, tpt);
				if (gvParking->getDirection() == CpParking::kParkingUp)
					rxGeo::polar(tpt, ang + rxGeo::D2R(120), dist3, bpt);
				else if (gvParking->getDirection() == CpParking::kParkingDown)
					rxGeo::polar(tpt, ang + rxGeo::D2R(-120), dist3, bpt);
			}
			break;
		case CpParking::kParkingAngle135:
			if (isOneRowParking(gvParking)){
				tmpDist = remDist / 2 + gvParking->getHeight() * cos(rxGeo::D2R(45));
				rxGeo::polar(spt, ang, tmpDist, bpt);
			}
			else {
				rxGeo::polar(spt, ang, remDist / 2 + dist4, tpt);
				if (gvParking->getDirection() == CpParking::kParkingUp)
					rxGeo::polar(tpt, ang + rxGeo::D2R(135), dist3, bpt);
				else if (gvParking->getDirection() == CpParking::kParkingDown)
					rxGeo::polar(tpt, ang + rxGeo::D2R(-135), dist3, bpt);
			}
			break;
		}		
		break;
	case CpParking::kParkingRight:
		switch(gvParking->getAngle()) {
		case CpParking::kParkingAngle45:
			if (isOneRowParking(gvParking)) 
				rxGeo::polar(spt, ang, remDist + gvParking->getWidth() * cos(rxGeo::D2R(45)), bpt);
			else {
				rxGeo::polar(spt, ang, remDist, tpt);
				rxGeo::polar(tpt, ang, dist4, tpt);
				if (gvParking->getDirection() == CpParking::kParkingUp)
					rxGeo::polar(tpt, ang + rxGeo::D2R(45), dist2 + gvParking->getHeight(), bpt);
				else if (gvParking->getDirection() == CpParking::kParkingDown)
					rxGeo::polar(tpt, ang + rxGeo::D2R(-45), dist2 + gvParking->getHeight(), bpt);
			}
			break;
		case CpParking::kParkingAngle60:
			if (isOneRowParking(gvParking))
				rxGeo::polar(spt, ang, remDist + gvParking->getWidth() * cos(rxGeo::D2R(30)), bpt);
			else {
				rxGeo::polar(spt, ang, remDist, tpt);
				rxGeo::polar(tpt, ang, dist4, tpt);
				if (gvParking->getDirection() == CpParking::kParkingUp)
					rxGeo::polar(tpt, ang + rxGeo::D2R(60), dist2 + gvParking->getHeight(), bpt);
				else if (gvParking->getDirection() == CpParking::kParkingDown)
					rxGeo::polar(tpt, ang + rxGeo::D2R(-60), dist2 + gvParking->getHeight(), bpt);
			}
			break;
		case CpParking::kParkingAngle90:
			if (isOneRowParking(gvParking))
				rxGeo::polar(spt, ang, remDist + gvParking->getWidth(), bpt);
			else {
				rxGeo::polar(spt, ang, remDist, tpt);
				if (gvParking->getDirection() == CpParking::kParkingUp)
					rxGeo::polar(tpt, ang + rxGeo::kHalfPi, gvParking->getHeight(), bpt);
				else if (gvParking->getDirection() == CpParking::kParkingDown)
					rxGeo::polar(tpt, ang - rxGeo::kHalfPi, gvParking->getHeight(), bpt);
			}
			break;
		case CpParking::kParkingAngle120:
			if (isOneRowParking(gvParking)) 
				rxGeo::polar(spt, ang, remDist + gvParking->getHeight() * cos(rxGeo::D2R(60)), bpt);
			else {
				rxGeo::polar(spt, ang, remDist + dist4, tpt);
				if (gvParking->getDirection() == CpParking::kParkingUp)
					rxGeo::polar(tpt, ang + rxGeo::D2R(120), dist3, bpt);
				else if (gvParking->getDirection() == CpParking::kParkingDown)
					rxGeo::polar(tpt, ang + rxGeo::D2R(-120), dist3, bpt);
			}
			break;
		case CpParking::kParkingAngle135:
			if (isOneRowParking(gvParking))
				rxGeo::polar(spt, ang, remDist + gvParking->getHeight() * cos(rxGeo::D2R(45)), bpt);
			else {
				rxGeo::polar(spt, ang, remDist + dist4, tpt);
				if (gvParking->getDirection() == CpParking::kParkingUp)
					rxGeo::polar(tpt, ang + rxGeo::D2R(135), dist3, bpt);
				else if (gvParking->getDirection() == CpParking::kParkingDown)
					rxGeo::polar(tpt, ang + rxGeo::D2R(-135), dist3, bpt);
			}
			break;
		}
		break;
	}
}

// 주차장을 그려나갈 기준점과 기준점에서 임의의 점까지의 거리를 리턴한다.
double
getDistanceToBasePt(const CpParking* gvParking, const double ang, const AcGePoint3d spt,
					AcGePoint3d& bpt)
{
	switch(gvParking->getAngle()) {
	case CpParking::kParkingAngle45:
		rxGeo::polar(spt, ang, gvParking->getWidth() / cos(rxGeo::D2R(45)), bpt);
		break;
	case CpParking::kParkingAngle60:
		rxGeo::polar(spt, ang, gvParking->getWidth() / cos(rxGeo::D2R(30)), bpt);
		break;
	case CpParking::kParkingAngle90:
		rxGeo::polar(spt, ang, gvParking->getWidth(), bpt);
		break;
	case CpParking::kParkingAngle120:
		rxGeo::polar(spt, ang, gvParking->getWidth() / cos(rxGeo::D2R(30)), bpt);
		break;
	case CpParking::kParkingAngle135:
		rxGeo::polar(spt, ang, gvParking->getWidth() / cos(rxGeo::D2R(45)), bpt);
		break;
	}	

	return spt.distanceTo(bpt);
}

// 일렬주차 주차장 한 셀을 그려준다. (Pattern A)
void
drawOneCellPatternA(CpParking* gvParking, const double ang, const AcGePoint3d bpt)
{	
	double ang1, ang2;
	AcGePoint3d tpt1, tpt2, tpt3, tpt4;
	AcGePoint2dArray ptArr;

	switch(gvParking->getAngle()) {
	case CpParking::kParkingAngle45:
		if (gvParking->getDirection() == CpParking::kParkingUp) {
			ang1 = rxGeo::D2R(135); ang2 = rxGeo::D2R(45);
		}
		else if (gvParking->getDirection() == CpParking::kParkingDown) {
			ang1 = rxGeo::D2R(-135); ang2 = rxGeo::D2R(-45);
		}
		rxGeo::polar(bpt, ang + ang1, gvParking->getWidth(), tpt2);
		rxGeo::polar(tpt2, ang + ang2, gvParking->getHeight(), tpt1);		
		tpt3 = bpt;
		rxGeo::polar(bpt, ang + ang2, gvParking->getHeight(), tpt4);
		break;
	case CpParking::kParkingAngle60:
		if (gvParking->getDirection() == CpParking::kParkingUp) {
			ang1 = rxGeo::D2R(150); ang2 = rxGeo::D2R(60);
		}
		else if (gvParking->getDirection() == CpParking::kParkingDown) {
			ang1 = rxGeo::D2R(-150); ang2 = rxGeo::D2R(-60);
		}
		rxGeo::polar(bpt, ang + ang1, gvParking->getWidth(), tpt2);
		rxGeo::polar(tpt2, ang + ang2, gvParking->getHeight(), tpt1);
		tpt3 = bpt;
		rxGeo::polar(bpt, ang + ang2, gvParking->getHeight(), tpt4);
		break;
	case CpParking::kParkingAngle90:
		if (gvParking->getDirection() == CpParking::kParkingUp) {
			ang1 = rxGeo::D2R(180); ang2 = rxGeo::D2R(90);
		}
		else if (gvParking->getDirection() == CpParking::kParkingDown) {
			ang1 = rxGeo::D2R(-180); ang2 = rxGeo::D2R(-90);
		}
		rxGeo::polar(bpt, ang + ang1, gvParking->getWidth(), tpt2);		
		rxGeo::polar(tpt2, ang + ang2, gvParking->getHeight(), tpt1);		
		tpt3 = bpt;
		rxGeo::polar(bpt, ang + ang2, gvParking->getHeight(), tpt4);
		break;
	case CpParking::kParkingAngle120:
		if (gvParking->getDirection() == CpParking::kParkingUp) {
			ang1 = rxGeo::D2R(120); ang2 = rxGeo::D2R(30);
		}
		else if (gvParking->getDirection() == CpParking::kParkingDown) {
			ang1 = rxGeo::D2R(-120); ang2 = rxGeo::D2R(-30);
		}
		rxGeo::polar(bpt, ang + ang1, gvParking->getHeight(), tpt1);		
		tpt2 = bpt;
		rxGeo::polar(bpt, ang + ang2, gvParking->getWidth(), tpt3);
		rxGeo::polar(tpt3, ang + ang1, gvParking->getHeight(), tpt4);
		break;
	case CpParking::kParkingAngle135:
		if (gvParking->getDirection() == CpParking::kParkingUp) {
			ang1 = rxGeo::D2R(135); ang2 = rxGeo::D2R(45);
		}
		else if (gvParking->getDirection() == CpParking::kParkingDown) {
			ang1 = rxGeo::D2R(-135); ang2 = rxGeo::D2R(-45);
		}
		rxGeo::polar(bpt, ang + ang1, gvParking->getHeight(), tpt1);
		tpt2 = bpt;
		rxGeo::polar(bpt, ang + ang2, gvParking->getWidth(), tpt3);
		rxGeo::polar(tpt3, ang + ang1, gvParking->getHeight(), tpt4);
		break;
	}

	ptArr.append(rxUtils::convert2d(tpt1));
	ptArr.append(rxUtils::convert2d(tpt2));
	ptArr.append(rxUtils::convert2d(tpt3));
	ptArr.append(rxUtils::convert2d(tpt4));
	
	if (!isCloseParking(gvParking)) {
		rxEntity::createPolyline(ptArr, Adesk::kFalse, 0.0, 0.0, 0.0,
			gvParking->getParLayer(), gvParking->getParColor());
	}
	else {
		rxEntity::createPolyline(ptArr, Adesk::kTrue, 0.0, 0.0, 0.0,
			gvParking->getParLayer(), gvParking->getParColor());
		if (gvParking->isGetSlash() == Adesk::kTrue)
			rxEntity::createLine(tpt2, tpt4, gvParking->getParLayer(), gvParking->getParColor());
	}	

	if (gvParking->isGetText() == Adesk::kTrue) {
		AcGePoint3d mpt, cpt;
		double ang, scale;

		getSysVar(_T("LTSCALE"), scale);

		ang = rxGeo::angle(tpt1, tpt4);
		rxGeo::polar(tpt1, ang, tpt1.distanceTo(tpt4) / 2, mpt);
		
		ang = rxGeo::angle(tpt1, tpt2);
		rxGeo::polar(mpt, ang, gvParking->getDiameter() * 0.7 * scale, cpt);

		TCHAR szTemp[10]; 
		_stprintf(szTemp, _T("%d"), gvParking->getStart());
		rxEntity::createText((LPCTSTR)gvParking->getTextStyle(),
							 szTemp, cpt, gvParking->getTextHeight() * scale,
							 0.0, rxDefs::kMiddleCenter, 
							 (LPCTSTR)gvParking->getTxtLayer(), gvParking->getTxtColor());		
		gvParking->setIncStart(gvParking->getIncrease());
		gvParking->setLastNum(gvParking->getStart());

		if (gvParking->getText() == CpParking::kParkingCircleNumber) {
			rxEntity::createCircle(cpt, (gvParking->getDiameter() / 2) * scale,
				gvParking->getSymLayer(), gvParking->getSymColor());		
		}
	}
}

// 이열주차 주차장 한 셀을 그려준다. (Pattern A)
void
drawTwoCellPatternA(CpParking* gvParking, const double ang, const AcGePoint3d bpt, const Adesk::UInt16 nCount)
{
	double ang1, ang2;
	AcGePoint2dArray ptArr1, ptArr2;
	AcGePoint3d ftpt1, ftpt2, ftpt3, ftpt4, stpt1, stpt2, stpt3, stpt4;
	AcGePoint3d spt1, spt2, spt3, spt4;

	switch(gvParking->getDirection()) {
	case CpParking::kParkingUp:
		switch(gvParking->getAngle()) {
		case CpParking::kParkingAngle45:
			ang1 = rxGeo::D2R(-135); ang2 = rxGeo::D2R(-45);
			break;
		case CpParking::kParkingAngle60:
			ang1 = rxGeo::D2R(-120); ang2 = rxGeo::D2R(-30);
			break;
		case CpParking::kParkingAngle90:
			ang1 = rxGeo::D2R(-90); ang2 = rxGeo::D2R(0);
			break;
		case CpParking::kParkingAngle120:
			ang1 = rxGeo::D2R(-60); ang2 = rxGeo::D2R(30);
			break;
		case CpParking::kParkingAngle135:
			ang1 = rxGeo::D2R(-45); ang2 = rxGeo::D2R(45);
			break;
		}
		break;
	case CpParking::kParkingDown:
		switch(gvParking->getAngle()) {
		case CpParking::kParkingAngle45:
			ang1 = rxGeo::D2R(135); ang2 = rxGeo::D2R(45);
			break;
		case CpParking::kParkingAngle60:
			ang1 = rxGeo::D2R(120); ang2 = rxGeo::D2R(30);
			break;
		case CpParking::kParkingAngle90:
			ang1 = rxGeo::D2R(90); ang2 = rxGeo::D2R(0);
			break;
		case CpParking::kParkingAngle120:
			ang1 = rxGeo::D2R(60); ang2 = rxGeo::D2R(-30);
			break;
		case CpParking::kParkingAngle135:
			ang1 = rxGeo::D2R(45); ang2 = rxGeo::D2R(-45);
			break;
		}
		break;
	}

	// 첫번째 주차장
	ftpt1 = bpt;
	ptArr1.append(rxUtils::convert2d(ftpt1));
	rxGeo::polar(ftpt1, ang + ang1, gvParking->getHeight(), ftpt2);
	ptArr1.append(rxUtils::convert2d(ftpt2));
	spt1 = ftpt2;
	rxGeo::polar(ftpt2, ang + ang2, gvParking->getWidth(), ftpt3);
	ptArr1.append(rxUtils::convert2d(ftpt3));
	rxGeo::polar(ftpt1, ang + ang2, gvParking->getWidth(), ftpt4);
	ptArr1.append(rxUtils::convert2d(ftpt4));
	spt2 = ftpt4;
	
	// 두번째 주차장
	stpt1 = ftpt2;	
	rxGeo::polar(stpt1, ang + ang1, gvParking->getHeight(), stpt2);	
	spt3 = stpt2;
	rxGeo::polar(stpt2, ang + ang2, gvParking->getWidth(), stpt3);
	ptArr2.append(rxUtils::convert2d(stpt3));
	rxGeo::polar(stpt1, ang + ang2, gvParking->getWidth(), stpt4);
	ptArr2.append(rxUtils::convert2d(stpt4));
	spt4 = stpt4;
	ptArr2.append(rxUtils::convert2d(stpt1));
	ptArr2.append(rxUtils::convert2d(stpt2));
	
	if (!isCloseParking(gvParking)) {
		rxEntity::createPolyline(ptArr1, Adesk::kFalse, 0.0, 0.0, 0.0, 
			gvParking->getParLayer(), gvParking->getParColor());
		rxEntity::createPolyline(ptArr2, Adesk::kFalse, 0.0, 0.0, 0.0, 
			gvParking->getParLayer(), gvParking->getParColor());
	}
	else {
		rxEntity::createPolyline(ptArr1, Adesk::kTrue, 0.0, 0.0, 0.0, 
			gvParking->getParLayer(), gvParking->getParColor());
		rxEntity::createPolyline(ptArr2, Adesk::kTrue, 0.0, 0.0, 0.0, 
			gvParking->getParLayer(), gvParking->getParColor());
		if (gvParking->isGetSlash() == Adesk::kTrue) {
			rxEntity::createLine(spt1, spt2, gvParking->getParLayer(), gvParking->getParColor());
			rxEntity::createLine(spt3, spt4, gvParking->getParLayer(), gvParking->getParColor());
		}
	}	

	if (gvParking->isGetText() == Adesk::kTrue) {
		AcGePoint3d mpt, cpt;
		double ang, scale;

		getSysVar(_T("LTSCALE"), scale);

		// 첫번째 주차장
		ang = rxGeo::angle(ftpt1, ftpt4);
		rxGeo::polar(ftpt1, ang, ftpt1.distanceTo(ftpt4) / 2, mpt);
		
		ang = rxGeo::angle(ftpt1, ftpt2);
		rxGeo::polar(mpt, ang, gvParking->getDiameter() * 0.7 * scale, cpt);

		TCHAR szTemp[10];
		_stprintf(szTemp, _T("%d"), gvParking->getStart());
		rxEntity::createText((LPCTSTR)gvParking->getTextStyle(),
							 szTemp, cpt, gvParking->getTextHeight() * scale,
							 0.0, rxDefs::kMiddleCenter, 
							 (LPCTSTR)gvParking->getTxtLayer(), gvParking->getTxtColor());		

		if (gvParking->getText() == CpParking::kParkingCircleNumber) {
			rxEntity::createCircle(cpt, (gvParking->getDiameter() / 2) * scale,
				gvParking->getSymLayer(), gvParking->getSymColor());
		}
		
		// 두번째 주차장
		ang = rxGeo::angle(stpt2, stpt3);
		rxGeo::polar(stpt2, ang, stpt2.distanceTo(stpt3) / 2, mpt);
		
		ang = rxGeo::angle(stpt2, stpt1);
		rxGeo::polar(mpt, ang, gvParking->getDiameter() * 0.7 * scale, cpt);

		Adesk::UInt16 nStart;
		nStart = (Adesk::UInt16)(gvParking->getStart() + nCount * gvParking->getIncrease());
		_stprintf(szTemp, _T("%d"), nStart);
		rxEntity::createText((LPCTSTR)gvParking->getTextStyle(),
							 szTemp, cpt, gvParking->getTextHeight() * scale,
							 0.0, rxDefs::kMiddleCenter, 
							 (LPCTSTR)gvParking->getTxtLayer(), gvParking->getTxtColor());		
		gvParking->setIncStart(gvParking->getIncrease());
		gvParking->setLastNum((Adesk::UInt16)(nStart + 1));

		if (gvParking->getText() == CpParking::kParkingCircleNumber) {
			rxEntity::createCircle(cpt, (gvParking->getDiameter() / 2) * scale,
				gvParking->getSymLayer(), gvParking->getSymColor());
		}
	}
}

// 주차장이 일렬주차인지 이열주차인지를 리턴한다.
Adesk::Boolean 
isOneRowParking(const CpParking* gvParking)
{
	Adesk::Boolean ret;

	switch(gvParking->getType()) {
	case CpParking::kParkingType1: case CpParking::kParkingType3:
	//case CpParking::kParkingType5: case CpParking::kParkingType7:
	case CpParking::kParkingType5:
		ret = Adesk::kTrue;
		break;
	case CpParking::kParkingType2: case CpParking::kParkingType4:
	//case CpParking::kParkingType6: case CpParking::kParkingType8:
		ret = Adesk::kFalse;
		break;
	}

	return ret;
}

// 열린 주차장인지 닫힌 주차장인지를 리턴한다.
Adesk::Boolean
isCloseParking(const CpParking* gvParking)
{
	Adesk::Boolean ret;

	switch(gvParking->getType()) {
	case CpParking::kParkingType1: case CpParking::kParkingType2:
	//case CpParking::kParkingType5: case CpParking::kParkingType6:
		ret = Adesk::kFalse;
		break;
	case CpParking::kParkingType3: case CpParking::kParkingType4:
	//case CpParking::kParkingType7: case CpParking::kParkingType8:
	case CpParking::kParkingType5:
		ret = Adesk::kTrue;
		break;
	}	

	return ret;
}

void
ParkingDrawPatternB(CpParking* gvParking, const AcGePoint3d spt, const AcGePoint3d ept)
{
	// 주차장의 갯수 산정 테스트 코드
	Adesk::UInt16 nCount;
	double remDist;
	getParkingCount(gvParking, spt, ept, nCount, remDist);
	
	// 주차장의 기준점 테스트 코드
	AcGePoint3d bpt;
	getParkingBasePt(gvParking, spt, ept, bpt);

	// 주차장 한 셀을 그려준다.
	AcGePoint3d tpt;
	double ang = rxGeo::angle(spt, ept);		
	for(int i = 0;i < nCount;i++) {
		if (isOneRowParking(gvParking)) {
			drawOneCellPatternB(gvParking, ang, bpt);

			double unitDist = getDistanceToBasePt(gvParking, ang, spt, tpt);	
			rxGeo::polar(bpt, ang, unitDist, bpt);
		}
		else {
			drawTwoCellPatternB(gvParking, ang, bpt, nCount);

			if (gvParking->getAngle() == CpParking::kParkingAngle90) 
				rxGeo::polar(bpt, ang, gvParking->getWidth(), bpt);			
			else {
				double dist1, dist2, dist3, dist4;
				getTwoCellDistance(gvParking, dist1, dist2, dist3, dist4);

				rxGeo::polar(bpt, ang, dist1 * 2, bpt);
			}
		}		
	}

	gvParking->setStart(gvParking->getLastNum());
}

// 일렬주차 주차장 한 셀을 그려준다. (Pattern B)
void
drawOneCellPatternB(CpParking* gvParking, const double ang, const AcGePoint3d bpt)
{	
	double tang, ang1, ang2, dist;
	AcGePoint3d tpt1, tpt2, tpt3, tpt4, spt1, spt2, spt3, spt4;
	AcGePoint2dArray ptArr1, ptArr2, ptArr3;

	switch(gvParking->getAngle()) {
	case CpParking::kParkingAngle45:
		if (gvParking->getDirection() == CpParking::kParkingUp) {
			ang1 = rxGeo::D2R(135); ang2 = rxGeo::D2R(45);
		}
		else if (gvParking->getDirection() == CpParking::kParkingDown) {
			ang1 = rxGeo::D2R(-135); ang2 = rxGeo::D2R(-45);
		}
		rxGeo::polar(bpt, ang + ang1, gvParking->getWidth(), tpt2);
		rxGeo::polar(tpt2, ang + ang2, gvParking->getHeight(), tpt1);		
		tpt3 = bpt;
		rxGeo::polar(bpt, ang + ang2, gvParking->getHeight(), tpt4);
		break;
	case CpParking::kParkingAngle60:
		if (gvParking->getDirection() == CpParking::kParkingUp) {
			ang1 = rxGeo::D2R(150); ang2 = rxGeo::D2R(60);
		}
		else if (gvParking->getDirection() == CpParking::kParkingDown) {
			ang1 = rxGeo::D2R(-150); ang2 = rxGeo::D2R(-60);
		}
		rxGeo::polar(bpt, ang + ang1, gvParking->getWidth(), tpt2);
		rxGeo::polar(tpt2, ang + ang2, gvParking->getHeight(), tpt1);
		tpt3 = bpt;
		rxGeo::polar(bpt, ang + ang2, gvParking->getHeight(), tpt4);
		break;
	case CpParking::kParkingAngle90:
		if (gvParking->getDirection() == CpParking::kParkingUp) {
			ang1 = rxGeo::D2R(180); ang2 = rxGeo::D2R(90);
		}
		else if (gvParking->getDirection() == CpParking::kParkingDown) {
			ang1 = rxGeo::D2R(-180); ang2 = rxGeo::D2R(-90);
		}
		rxGeo::polar(bpt, ang + ang1, gvParking->getWidth(), tpt2);		
		rxGeo::polar(tpt2, ang + ang2, gvParking->getHeight(), tpt1);		
		tpt3 = bpt;
		rxGeo::polar(bpt, ang + ang2, gvParking->getHeight(), tpt4);
		break;
	case CpParking::kParkingAngle120:
		if (gvParking->getDirection() == CpParking::kParkingUp) {
			ang1 = rxGeo::D2R(120); ang2 = rxGeo::D2R(30);
		}
		else if (gvParking->getDirection() == CpParking::kParkingDown) {
			ang1 = rxGeo::D2R(-120); ang2 = rxGeo::D2R(-30);
		}
		rxGeo::polar(bpt, ang + ang1, gvParking->getHeight(), tpt1);		
		tpt2 = bpt;
		rxGeo::polar(bpt, ang + ang2, gvParking->getWidth(), tpt3);
		rxGeo::polar(tpt3, ang + ang1, gvParking->getHeight(), tpt4);
		break;
	case CpParking::kParkingAngle135:
		if (gvParking->getDirection() == CpParking::kParkingUp) {
			ang1 = rxGeo::D2R(135); ang2 = rxGeo::D2R(45);
		}
		else if (gvParking->getDirection() == CpParking::kParkingDown) {
			ang1 = rxGeo::D2R(-135); ang2 = rxGeo::D2R(-45);
		}
		rxGeo::polar(bpt, ang + ang1, gvParking->getHeight(), tpt1);
		tpt2 = bpt;
		rxGeo::polar(bpt, ang + ang2, gvParking->getWidth(), tpt3);
		rxGeo::polar(tpt3, ang + ang1, gvParking->getHeight(), tpt4);
		break;
	}	
	
	ptArr1.append(rxUtils::convert2d(tpt1));
	ptArr1.append(rxUtils::convert2d(tpt2));
	rxEntity::createPolyline(ptArr1, Adesk::kFalse, gvParking->getThick(), 0.0, 0.0, 
		gvParking->getParLayer(), gvParking->getParColor());

	ptArr2.append(rxUtils::convert2d(tpt3));
	ptArr2.append(rxUtils::convert2d(tpt4));
	rxEntity::createPolyline(ptArr2, Adesk::kFalse, gvParking->getThick(), 0.0, 0.0, 
		gvParking->getParLayer(), gvParking->getParColor());

	tang = rxGeo::angle(tpt2, tpt3);
	dist = gvParking->getWidth() - gvParking->getStopperLength();
	rxGeo::polar(tpt2, tang, dist / 2, spt1);
	tang = rxGeo::angle(tpt2, tpt1);
	rxGeo::polar(spt1, tang, gvParking->getStopperOffset(), spt1);
	rxGeo::polar(spt1, tang - rxGeo::kHalfPi, gvParking->getStopperLength(), spt2);
	rxGeo::polar(spt2, tang - rxGeo::kPi, gvParking->getStopperWidth(), spt3);
	rxGeo::polar(spt3, tang + rxGeo::kHalfPi, gvParking->getStopperLength(), spt4);
	
	ptArr3.append(rxUtils::convert2d(spt1));
	ptArr3.append(rxUtils::convert2d(spt2));
	ptArr3.append(rxUtils::convert2d(spt3));
	ptArr3.append(rxUtils::convert2d(spt4));
	rxEntity::createPolyline(ptArr3, Adesk::kTrue, 0.0, 0.0, 0.0,
		gvParking->getParLayer(), gvParking->getParColor());

	if (gvParking->isGetSlash() == Adesk::kTrue)
		rxEntity::createLine(tpt2, tpt4, gvParking->getParLayer(), gvParking->getParColor());

	if (gvParking->isGetText() == Adesk::kTrue) {
		AcGePoint3d mpt, cpt;
		double ang, scale;

		getSysVar(_T("LTSCALE"), scale);

		ang = rxGeo::angle(tpt1, tpt4);
		rxGeo::polar(tpt1, ang, tpt1.distanceTo(tpt4) / 2, mpt);
		
		ang = rxGeo::angle(tpt1, tpt2);
		rxGeo::polar(mpt, ang, gvParking->getDiameter() * 0.7 * scale, cpt);

		TCHAR szTemp[10];
		_stprintf(szTemp, _T("%d"), gvParking->getStart());
		rxEntity::createText((LPCTSTR)gvParking->getTextStyle(),
							 szTemp, cpt, gvParking->getTextHeight() * scale,
							 0.0, rxDefs::kMiddleCenter, 
							 (LPCTSTR)gvParking->getTxtLayer(), gvParking->getTxtColor());		
		gvParking->setIncStart(gvParking->getIncrease());
		gvParking->setLastNum(gvParking->getStart());

		if (gvParking->getText() == CpParking::kParkingCircleNumber) {
			rxEntity::createCircle(cpt, (gvParking->getDiameter() / 2) * scale,
				gvParking->getSymLayer(), gvParking->getSymColor());		
		}
	}
}

// 이열주차 주차장 한 셀을 그려준다. (Pattern B)
void
drawTwoCellPatternB(CpParking* gvParking, const double ang, const AcGePoint3d bpt, const Adesk::UInt16 nCount)
{
	double tang, ang1, ang2, dist;
	AcGePoint2dArray fptArr1, fptArr2, fptArr3, sptArr1, sptArr2, sptArr3;
	AcGePoint3d ftpt1, ftpt2, ftpt3, ftpt4, stpt1, stpt2, stpt3, stpt4;
	AcGePoint3d spt1, spt2, spt3, spt4;
	AcGePoint3d tpt1, tpt2, tpt3, tpt4;

	switch(gvParking->getDirection()) {
	case CpParking::kParkingUp:
		switch(gvParking->getAngle()) {
		case CpParking::kParkingAngle45:
			ang1 = rxGeo::D2R(-135); ang2 = rxGeo::D2R(-45);
			break;
		case CpParking::kParkingAngle60:
			ang1 = rxGeo::D2R(-120); ang2 = rxGeo::D2R(-30);
			break;
		case CpParking::kParkingAngle90:
			ang1 = rxGeo::D2R(-90); ang2 = rxGeo::D2R(0);
			break;
		case CpParking::kParkingAngle120:
			ang1 = rxGeo::D2R(-60); ang2 = rxGeo::D2R(30);
			break;
		case CpParking::kParkingAngle135:
			ang1 = rxGeo::D2R(-45); ang2 = rxGeo::D2R(45);
			break;
		}
		break;
	case CpParking::kParkingDown:
		switch(gvParking->getAngle()) {
		case CpParking::kParkingAngle45:
			ang1 = rxGeo::D2R(135); ang2 = rxGeo::D2R(45);
			break;
		case CpParking::kParkingAngle60:
			ang1 = rxGeo::D2R(120); ang2 = rxGeo::D2R(30);
			break;
		case CpParking::kParkingAngle90:
			ang1 = rxGeo::D2R(90); ang2 = rxGeo::D2R(0);
			break;
		case CpParking::kParkingAngle120:
			ang1 = rxGeo::D2R(60); ang2 = rxGeo::D2R(-30);
			break;
		case CpParking::kParkingAngle135:
			ang1 = rxGeo::D2R(45); ang2 = rxGeo::D2R(-45);
			break;
		}
		break;
	}

	// 첫번째 주차장
	ftpt1 = bpt;
	rxGeo::polar(ftpt1, ang + ang1, gvParking->getHeight(), ftpt2);
	spt1 = ftpt2;
	rxGeo::polar(ftpt2, ang + ang2, gvParking->getWidth(), ftpt3);
	rxGeo::polar(ftpt1, ang + ang2, gvParking->getWidth(), ftpt4);
	spt2 = ftpt4;

	fptArr1.append(rxUtils::convert2d(ftpt1));
	fptArr1.append(rxUtils::convert2d(ftpt2));
	rxEntity::createPolyline(fptArr1, Adesk::kFalse, gvParking->getThick(), 0.0, 0.0, 
		gvParking->getParLayer(), gvParking->getParColor());

	fptArr2.append(rxUtils::convert2d(ftpt3));
	fptArr2.append(rxUtils::convert2d(ftpt4));
	rxEntity::createPolyline(fptArr2, Adesk::kFalse, gvParking->getThick(), 0.0, 0.0, 
		gvParking->getParLayer(), gvParking->getParColor());

	tang = rxGeo::angle(ftpt2, ftpt3);
	dist = gvParking->getWidth() - gvParking->getStopperLength();
	rxGeo::polar(ftpt2, tang, dist / 2, tpt1);
	tang = rxGeo::angle(ftpt2, ftpt1);
	rxGeo::polar(tpt1, tang, gvParking->getStopperOffset(), tpt1);
	rxGeo::polar(tpt1, tang - rxGeo::kHalfPi, gvParking->getStopperLength(), tpt2);
	rxGeo::polar(tpt2, tang - rxGeo::kPi, gvParking->getStopperWidth(), tpt3);
	rxGeo::polar(tpt3, tang + rxGeo::kHalfPi, gvParking->getStopperLength(), tpt4);
	
	fptArr3.append(rxUtils::convert2d(tpt1));
	fptArr3.append(rxUtils::convert2d(tpt2));
	fptArr3.append(rxUtils::convert2d(tpt3));
	fptArr3.append(rxUtils::convert2d(tpt4));
	rxEntity::createPolyline(fptArr3, Adesk::kTrue, 0.0, 0.0, 0.0,
		gvParking->getParLayer(), gvParking->getParColor());
	
	// 두번째 주차장
	stpt1 = ftpt2;	
	rxGeo::polar(stpt1, ang + ang1, gvParking->getHeight(), stpt2);	
	spt3 = stpt2;
	rxGeo::polar(stpt2, ang + ang2, gvParking->getWidth(), stpt3);
	rxGeo::polar(stpt1, ang + ang2, gvParking->getWidth(), stpt4);
	spt4 = stpt4;

	sptArr1.append(rxUtils::convert2d(stpt1));
	sptArr1.append(rxUtils::convert2d(stpt2));
	rxEntity::createPolyline(sptArr1, Adesk::kFalse, gvParking->getThick(), 0.0, 0.0, 
		gvParking->getParLayer(), gvParking->getParColor());

	sptArr2.append(rxUtils::convert2d(stpt3));
	sptArr2.append(rxUtils::convert2d(stpt4));
	rxEntity::createPolyline(sptArr2, Adesk::kFalse, gvParking->getThick(), 0.0, 0.0, 
		gvParking->getParLayer(), gvParking->getParColor());

	tang = rxGeo::angle(stpt1, stpt4);
	dist = gvParking->getWidth() - gvParking->getStopperLength();
	rxGeo::polar(stpt1, tang, dist / 2, tpt1);
	tang = rxGeo::angle(stpt1, stpt2);
	rxGeo::polar(tpt1, tang, gvParking->getStopperOffset(), tpt1);
	rxGeo::polar(tpt1, tang + rxGeo::kHalfPi, gvParking->getStopperLength(), tpt2);
	rxGeo::polar(tpt2, tang + rxGeo::kPi, gvParking->getStopperWidth(), tpt3);
	rxGeo::polar(tpt3, tang - rxGeo::kHalfPi, gvParking->getStopperLength(), tpt4);
	
	sptArr3.append(rxUtils::convert2d(tpt1));
	sptArr3.append(rxUtils::convert2d(tpt2));
	sptArr3.append(rxUtils::convert2d(tpt3));
	sptArr3.append(rxUtils::convert2d(tpt4));
	rxEntity::createPolyline(sptArr3, Adesk::kTrue, 0.0, 0.0, 0.0,
		gvParking->getParLayer(), gvParking->getParColor());
	
	if (gvParking->isGetSlash() == Adesk::kTrue) {
		rxEntity::createLine(spt1, spt2, gvParking->getParLayer(), gvParking->getParColor());
		rxEntity::createLine(spt3, spt4, gvParking->getParLayer(), gvParking->getParColor());
	}

	if (gvParking->isGetText() == Adesk::kTrue) {
		AcGePoint3d mpt, cpt;
		double ang, scale;

		getSysVar(_T("LTSCALE"), scale);

		// 첫번째 주차장
		ang = rxGeo::angle(ftpt1, ftpt4);
		rxGeo::polar(ftpt1, ang, ftpt1.distanceTo(ftpt4) / 2, mpt);
		
		ang = rxGeo::angle(ftpt1, ftpt2);
		rxGeo::polar(mpt, ang, gvParking->getDiameter() * 0.7 * scale, cpt);

		TCHAR szTemp[10];
		_stprintf(szTemp, _T("%d"), gvParking->getStart());
		rxEntity::createText((LPCTSTR)gvParking->getTextStyle(),
							 szTemp, cpt, gvParking->getTextHeight() * scale,
							 0.0, rxDefs::kMiddleCenter, 
							 (LPCTSTR)gvParking->getTxtLayer(), gvParking->getTxtColor());		

		if (gvParking->getText() == CpParking::kParkingCircleNumber) {
			rxEntity::createCircle(cpt, (gvParking->getDiameter() / 2) * scale,
				gvParking->getSymLayer(), gvParking->getSymColor());
		}
		
		// 두번째 주차장
		ang = rxGeo::angle(stpt2, stpt3);
		rxGeo::polar(stpt2, ang, stpt2.distanceTo(stpt3) / 2, mpt);
		
		ang = rxGeo::angle(stpt2, stpt1);
		rxGeo::polar(mpt, ang, gvParking->getDiameter() * 0.7 * scale, cpt);

		Adesk::UInt16 nStart;
		nStart = (Adesk::UInt16)(gvParking->getStart() + nCount * gvParking->getIncrease());
		_stprintf(szTemp, _T("%d"), nStart);
		rxEntity::createText((LPCTSTR)gvParking->getTextStyle(),
							 szTemp, cpt, gvParking->getTextHeight() * scale,
							 0.0, rxDefs::kMiddleCenter, 
							 (LPCTSTR)gvParking->getTxtLayer(), gvParking->getTxtColor());		
		gvParking->setIncStart(gvParking->getIncrease());
		gvParking->setLastNum((Adesk::UInt16)(nStart + 1));

		if (gvParking->getText() == CpParking::kParkingCircleNumber) {
			rxEntity::createCircle(cpt, (gvParking->getDiameter() / 2) * scale,
				gvParking->getSymLayer(), gvParking->getSymColor());
		}
	}
}