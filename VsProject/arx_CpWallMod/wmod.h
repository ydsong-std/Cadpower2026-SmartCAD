#ifndef _WMOD_H_20000316
#define _WMOD_H_20000316

#include "explodePolylineForWall.h"
#include "wmodClass.h"
#include "isEntLayer.h"
                                                  
//-- by iknow... 2004.12.13 --//	refactoring...
//#include "postToDb.h"
//#include "layer.h"

#include "cadFunc.h"
//#include "getAppPath.h" // blocked by lado
#include "isEnt.h"
//#include "cadMath.h"
#include "gept3dar.h"
#include "dbidar.h"

//Global Variable
extern BOOL g_WallDifferent;
extern int g_BaseWall;
extern double g_CapDist;

void UnitWallProcess(AcDbObjectId Unit11, AcDbObjectId Unit12, 
			   AcDbObjectId Unit21, AcDbObjectId Unit22,
			   ads_point pt1, ads_point pt2, BOOL FIN);
void UnitDifferentWallProcess(AcDbObjectId L, AcDbObjectId BL1, 
			   AcDbObjectId BL2, ads_point pt1, ads_point pt2, 
			   BOOL BASEWALL, AcDbObjectId& objId);

void WallLayerClear(ads_point pt1, ads_point pt2);
void SameWallConnect(ads_point pt1, ads_point pt2);
void DifferentWallConnect(ads_point pt1, ads_point pt2);
void WallEndCap(ads_point pt1, ads_point pt2);
void _WallBaseCap(LINELIST *Wall, ads_point pt1, ads_point pt2);
void _WallSection(LINELIST& LIST, LINELIST& nLIST, ads_point pt);
void _WallSection(LINELIST& LIST, LINELIST& nLIST, ads_point pt1, ads_point pt2);

void _ConnectLine2(ads_name ename1, ads_point pt1, 
				   ads_name ename2, ads_point pt2, 
				   ads_name baseEname, ads_point pt3, int Type);

////////////WOT/////////////////////////
int checkWOT(LINELIST& LIST, ads_point& pt, BOOL bW, double Dist,
		double Width, double& RAD);
AcGePoint3dArray previewWOT(LINELIST& LIST, ads_point bpt, BOOL bW, 
							double Dist, double Width, double RAD, int direction);

#endif