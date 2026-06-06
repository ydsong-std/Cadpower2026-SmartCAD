#ifndef __CADMATH_H
#define __CADMATH_H

#include "gepnt3d.h"
//#include "adslib.h"

#define PI 3.14159265358979323846

//-- by iknow... 2007.5.2 --//   CpMacro.h 에서 정의..
//#define RTD(x) (((x) * 180.0) / 3.14159265358979323846)
//#define DTR(x) (3.14159265358979323846 * ((x) / 180.0))

//0-360이내의 각도로 환산
void normalizeAngle(double& angle);
void normalizeRadian(double& radian);

//기준각 & 시작점 & 끝점을 이용해서 중심점 계산
void getArcCenter(double LA, AcGePoint3d spt, 
				  AcGePoint3d ept, 
				  AcGePoint3d& cpt);

//spt, ept에 대해 rpt에서 수직점을 구해 rpt에 담아 돌려보낸다.
void perpendicular(ads_point spt, ads_point ept, ads_point& rpt);

// UCS --> WCS
Adesk::Boolean _uc2wc(ads_point p, ads_point q, Adesk::Boolean vec);
Adesk::Boolean _uc2wc(AcGePoint3d p, AcGePoint3d& q, Adesk::Boolean vec);
// UCS --> ECS
Adesk::Boolean _uc2ec(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec);
Adesk::Boolean _uc2ec(AcGePoint3d p, AcGePoint3d& q, AcGeVector3d norm, Adesk::Boolean vec);

// WCS --> UCS
Adesk::Boolean _wc2uc(ads_point p, ads_point q, Adesk::Boolean vec);
Adesk::Boolean _wc2uc(AcGePoint3d p, AcGePoint3d& q, Adesk::Boolean vec);
// WCS --> ECS
Adesk::Boolean _wc2ec(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec);
Adesk::Boolean _wc2ec(AcGePoint3d p, AcGePoint3d& q, AcGeVector3d norm, Adesk::Boolean vec);

// ECS --> WCS
Adesk::Boolean _ec2wc(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec);
Adesk::Boolean _ec2wc(AcGePoint3d p, AcGePoint3d& q, AcGeVector3d norm, Adesk::Boolean vec);
// ECS --> UCS
Adesk::Boolean _ec2uc(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec);
Adesk::Boolean _ec2uc(AcGePoint3d p, AcGePoint3d& q, AcGeVector3d norm, Adesk::Boolean vec);

#endif

