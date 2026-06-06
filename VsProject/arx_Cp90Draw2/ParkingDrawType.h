//----------------------------------------------------------------
//
//  ParkingDrawType.h
// 
//  Author		: Lim seok woo
//  Date		: 1998.10.13
//  Description : 
//
//----------------------------------------------------------------

#ifndef __CP8_PARKINGDRAWTYPE_H_INCLUDED_
#define __CP8_PARKINGDRAWTYPE_H_INCLUDED_

class CpParking;

//
// 주차장 Pattern A
//
void
ParkingDrawPatternA(CpParking* gvParking, const AcGePoint3d spt, const AcGePoint3d ept);

// 사용자가 입력한 주차장의 전체 길이를 입력한다.
double
getTotalParkingLength(const AcGePoint3d spt, const AcGePoint3d ept);

// 주어진 영역안에 들어갈 주차장의 갯수와 나머지 길이를 산정한다.
void
getParkingCount(const CpParking* gvParking, const AcGePoint3d spt, const AcGePoint3d ept,
				Adesk::UInt16& nCount, double& remDist);

// 주차장 한 셀의 길이값을 계산한다. (일렬 주차)
void
getOneCellDistance(const CpParking* gvParking, double& diffDist1, double& diffDist2);

// 주차장 한 셀의 길이값을 리턴한다. (일렬 주차)
void
getOneCellDistance(const CpParking* gvParking, const AcGePoint3d spt, const AcGePoint3d ept,
				   double& cellDist);

// 주차장 한 셀의 길이값을 계산한다. (이열 주차)
void
getTwoCellDistance(const CpParking* gvParking,
				   double& calcDist1, double& calcDist2, double& calcDist3, double& calcDist4);

// 주차장을 그려나갈 기준점을 리턴한다.
void
getParkingBasePt(const CpParking* gvParking, const AcGePoint3d spt, const AcGePoint3d ept, 
				 AcGePoint3d& bpt);

// 주차장을 그려나갈 기준점과 기준점에서 임의의 점까지의 거리를 리턴한다.
double
getDistanceToBasePt(const CpParking* gvParking, const double ang, const AcGePoint3d spt,
					AcGePoint3d& bpt);

// 일렬주차 주차장 한 셀을 그려준다. (Pattern A)
void
drawOneCellPatternA(CpParking* gvParking, const double ang, const AcGePoint3d bpt);

// 이열주차 주차장 한 셀을 그려준다. (Pattern A)
void
drawTwoCellPatternA(CpParking* gvParking, const double ang, const AcGePoint3d bpt, const Adesk::UInt16 nCount);

// 주차장이 일렬주차인지 이열주차인지를 리턴한다.
Adesk::Boolean 
isOneRowParking(const CpParking* gvParking);

// 열린 주차장인지 닫힌 주차장인지를 리턴한다.
Adesk::Boolean
isCloseParking(const CpParking* gvParking);

//
// 주차장 Pattern B
//
void
ParkingDrawPatternB(CpParking* gvParking, const AcGePoint3d spt, const AcGePoint3d ept);

// 일렬주차 주차장 한 셀을 그려준다. (Pattern B)
void
drawOneCellPatternB(CpParking* gvParking, const double ang, const AcGePoint3d bpt);

// 이열주차 주차장 한 셀을 그려준다. (Pattern B)
void
drawTwoCellPatternB(CpParking* gvParking, const double ang, const AcGePoint3d bpt, const Adesk::UInt16 nCount);

#endif //__CP8_PARKINGDRAWTYPE_H_INCLUDED_