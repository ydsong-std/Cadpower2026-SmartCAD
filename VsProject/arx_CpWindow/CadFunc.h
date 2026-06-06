#ifndef __CADFUNC_H_2000
#define __CADFUNC_H_2000

#include "DBMAIN.H"
#include "dbents.h"

//명령어 메세지가 보이거나 보이지 않게 한다.
void AcadCmdView(BOOL status);
//점이 선상에 존재하는지 판정한다
BOOL ptOnLine(AcGePoint3d pt, AcGePoint3d spt, AcGePoint3d ept);
//점이 영역안에 존재하는지 판정한다.
BOOL ptInArea(AcGePoint3d pt, AcGePoint3d pt1, AcGePoint3d pt2);
//점과 선과의 거리를 계산한다.
double distancePL(AcGePoint3d pt, AcDbObjectId objId);
//두선간의 거리를 계산한다.(평행하다는 조건에서 앞 개체의 한점을 구해 뒤선과의 거리 구함)
double distanceLL(AcDbObjectId id1, AcDbObjectId id2);
//선의 시작점과 끝점을 얻어온다.
BOOL getPointOfLine(AcGePoint3d& spt, AcGePoint3d& ept, AcDbObjectId objId);
//선에 시작점과 끝점을 재설정한다.
void setPointToLine(AcGePoint3d spt, AcGePoint3d ept, AcDbObjectId objId);
BOOL isCoLinear(AcDbObjectId lnId1, AcDbObjectId lnId2);

//화면의 사이즈에 비례한 글자를 생성한다
AcDbObjectId printText(ads_point pt, CString text, int color);

#endif