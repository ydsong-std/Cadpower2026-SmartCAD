#ifndef __DIMMAKE_H_19981029
#define __DIMMAKE_H_19981029

#define GMRADIAN 0.017453288888889




//-- by iknow... 2003.05.20 --//
//	기존 방법은 치수 생성시 특정설정값으로 모든 치수 변수 값을 재정의 하여 구현.
//	개선 방법은 선택한 임의의 스타일로 재정의 없이 직접 생성하도록 함수 내부변경..

//-- by iknow... 2003.06.23 --//
bool copyDimensionVar(AcDbObjectId idTo, AcDbObjectId idFrom);
bool setDimensionVar(AcDbObjectId idTarget, AcDbObjectId idStyle, double dScale);

//AcDbRotatedDimension make func
AcDbObjectId DimensionMake(AcGePoint3d& basept, double angle, double dist, 
						   AcGePoint3d dimpt, double rotate, double dimlineangle);
//AcDbAlignedDimension make func
AcDbObjectId DimensionMake(AcGePoint3d& basept, double angle, double dist, 
						   AcGePoint3d dimpt, double dimlineangle);
//AcDbRotatedDimension 
AcDbObjectId DimensionMake(AcGePoint3d basept, AcGePoint3d nextpt,
						   AcGePoint3d dimpt, double rotate);
//AcDbAlignedDimension
AcDbObjectId DimensionMake(AcGePoint3d basept, AcGePoint3d nextpt, AcGePoint3d dimpt);



//
//
//-- by iknow... 2003.05.20 --// 사용 안함..
//
//AcDbDimetricDimension 
//AcDbObjectId DimensionMakeDia(AcGePoint3d chord, AcGePoint3d farchord, double length);
//
//AcDbRadialDimension
//AcDbObjectId DimensionMakeRad(AcDbObjectId& idStyle,
//							  AcGePoint3d cp, AcGePoint3d chord, double length);
//
//AcDb2LineAngularDimension
//AcDbObjectId DimensionMake2L(AcGePoint3d ap,
//							 AcGePoint3d start1, AcGePoint3d end1,
//							 AcGePoint3d start2, AcGePoint3d end2);
//AcDb3PointAngularDimension
//AcDbObjectId DimensionMake3P(AcGePoint3d ap, AcGePoint3d cp, 
//							 AcGePoint3d p1, AcGePoint3d p2);
//AcDbOrdinateDimension
//AcDbObjectId DimensionMakeOrd(AcGePoint3d dp, Adesk::Boolean xaxis, 
//							  Adesk::Boolean yaxis, AcGePoint3d ep, AcGePoint3d op);
//
//AcDbObjectId DimensionAppend(AcDbDimension *pDim);
//
//pDim에 있는 기본 치수 정보들을 objId에 셋팅한다.	
//void DimensionInfoCopy(AcDbDimension *pDim, AcDbObjectId objId, bool home); 	


////////////////////////////////////////////////////////////////////////////////////
/*------------------------------------------------------------
AcDbRotatedDimension과 AcDbAlignedDimension의 차이점...

AcDbRotatedDimension은 치수선의 원래 만들어진 형태에서 사용자가
회전을 시켰을때 그에 대한 회전각을 기억한다.
Dim명령후 Hor이나 Ver로 만들어진 개체들이 이에 속한다.

AcDbAlienedDimension은 치수선의 원래 만들어진 형태에서 사용자가
회전을 시킨다 해도 회전각은 존재하지 않는다.
설령 코드값은 있다고 해도 그 값은 0.0으로 존재한다.
Dim명령후 Ali로 만들어진 개체들이 이에 속한다.

치수선 개체가 생성되면 내부에...
1, "DIMENSION" 
2, "AcDbAlignedDimension"
3, "AcDbRotatedDimension"
생긴다.
Hor이나 Ver의 경우.. 내부에 1, 2, 3이 순서대로 보인다.

Ali의 경우.. 내부에 1, 2만 보인다.
------------------------------------------------------------*/

#endif