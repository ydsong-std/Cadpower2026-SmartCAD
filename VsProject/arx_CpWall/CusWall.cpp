//////////////////////////////////////////////////////////////////////////////////////
//      벽체 그리기 
//
//개발자 : 안창근
//일  시 : 2000.02.14 
//내  용 : 이미 설정된 벽체에 대해서 Preview가 보이면서 그려지는 기능.
//         선 다음에 오는 호와는 교점 처리 안함.(이미 접점이 교점)
//         호 다음에 오는 호와는 교점 처리 안함.(이미 접점이 교점)
//         호 다음에 오는 선에 대해서는 교점 처리 함.
//주  의 : 정렬에 따른 호와 호의 교점 & 선과 호의 교점은 무시했음.
//
//	makeWall & modifyWall & worldDraw의 source가 80프로 이상이 일치한다.
//  makeWall에서는 실제로 개체를 만들고
//  modifyWall에서는 이미 만들어진 개체를 undo시 재 수정해서 원상복구한다.
//  worldDraw에서는 똑같은 코드이나 단순히 Preview 기능만 한다.
//
//
//	소스 코드가 80프로 이상 일치하기 때문에 하나의 함수로 합치는게 가능하나
//  소스의 판독이 복잡해지므로 비록 중복코드가 난무하지만 그냥 놔두기로 한다.
//
///////////////////////////////////////////////////////////////////////////////////////
#include "stdafx.h"

#include <acdb.h>
#include <math.h>
#include <string.h>
#include "adslib.h"
#include "rxregsvc.h"
#include "CusWall.h"
//#include "cadMath.h"
#include "cadFunc.h"
#include "geassign.h"
#include "math.h"
//#include "postToDb.h"

BOOL intLineLine(AcDbObjectId objId, AcGePoint3d& rspt, AcGePoint3d& rept)
{
	AcDbLine *pLine=NULL;
	AcDbEntity *pEnt=NULL;
	Acad::ErrorStatus es;

	es = acdbOpenObject(pEnt, objId, AcDb::kForWrite);
	if (es != Acad::eOk) return FALSE;
	pLine = (AcDbLine*)AcDbEntity::cast(pEnt);

	AcGePoint3d spt, ept, ipt;
	spt = pLine->startPoint();
	ept = pLine->endPoint();

	int status = ads_inters(asDblArray(rspt), asDblArray(rept), 
		asDblArray(spt), asDblArray(ept), 0, asDblArray(ipt));
	if (status == RTNORM) {
		pLine->setEndPoint(ipt);
		rspt = ipt;
	}
	pLine->close();

	return TRUE;
}

//end point direction of first object 
//start point direction of second object
BOOL intLineLine(AcDbObjectId objId1, AcDbObjectId objId2)
{
	AcDbLine *pLine1=NULL, *pLine2=NULL;
	AcDbEntity *pEnt1=NULL, *pEnt2=NULL;
	Acad::ErrorStatus es;
	es = acdbOpenObject(pEnt1, objId1, AcDb::kForWrite);
	if (es != Acad::eOk) return FALSE;
	es = acdbOpenObject(pEnt2, objId2, AcDb::kForWrite);
	if (es != Acad::eOk) return FALSE;
	pLine1 = (AcDbLine *)AcDbEntity::cast(pEnt1);
	pLine2 = (AcDbLine *)AcDbEntity::cast(pEnt2);
	AcGePoint3d spt1, ept1, spt2, ept2, ipt;
	spt1 = pLine1->startPoint();
	ept1 = pLine1->endPoint();
	spt2 = pLine2->startPoint();
	ept2 = pLine2->endPoint();
		
	int status = ads_inters(asDblArray(spt1), asDblArray(ept1), 
		asDblArray(spt2), asDblArray(ept2), 0, asDblArray(ipt));
	if (status == RTNORM) {
		pLine1->setEndPoint(ipt);
		pLine2->setStartPoint(ipt);
	}
	pEnt1->close();
	pEnt2->close();

	return TRUE;
}

BOOL intArcLine(AcDbObjectId objId, AcGePoint3d& spt, AcGePoint3d& ept)
{
	AcDbEntity *pEnt = NULL;
	AcDbArc *pArc=NULL;
	Acad::ErrorStatus es;
	es = acdbOpenObject(pEnt, objId, AcDb::kForWrite);
	if (es != Acad::eOk) return FALSE;
	pArc = (AcDbArc *)AcDbEntity::cast(pEnt);

	AcGePoint3d cpt = pArc->center();
	AcGeVector3d norm = pArc->normal();
	double radius = pArc->radius();
	double sang = pArc->startAngle(), eang = pArc->endAngle(), nang;

	//호와의 교점은 호와 선이 겹쳐져야 구해지므로 임의로 점을 호의 중심을 향해서 이동시킨다.
	AcGePoint3d bspt;
	ads_polar(asDblArray(spt), ads_angle(asDblArray(ept), asDblArray(spt)),
		(spt - cpt).length()*10, asDblArray(bspt));

	AcGeCircArc3d arc(cpt, norm, radius);
	AcGeLineSeg3d line(bspt, ept);

	AcGePoint3d pt1, pt2;
	int howmany;
	if (arc.intersectWith(line, howmany, pt1, pt2)) {
		if (howmany > 1) {
			if ((spt-pt1).length() < (spt-pt2).length()) spt = pt1;
			else spt = pt2;
		} else spt = pt1;

		//교점으로 인한 이전 호의 변환
		nang = ads_angle(asDblArray(cpt), asDblArray(spt));
		AcGePoint3d aspt, aept;
		ads_polar(asDblArray(cpt), sang, radius, asDblArray(aspt));
		ads_polar(asDblArray(cpt), eang, radius, asDblArray(aept));
		if (fabs((spt-aspt).length()) < fabs((spt-aept).length()))
			pArc->setStartAngle(nang);
		else 
			pArc->setEndAngle(nang);
	}

	pArc->close();

	return TRUE;
}

//BPT는 두 호의 교점 처리를 위한 기준점.. BPT와 가까운 곳의 교점만 처리한다.
BOOL intArcArc(AcDbObjectId objId1, AcDbObjectId objId2, AcGePoint3d BPT)
{
	AcDbEntity *pEnt1 = NULL, *pEnt2=NULL;
	AcDbArc *pArc1=NULL, *pArc2=NULL;
	Acad::ErrorStatus es;
	es = acdbOpenObject(pEnt1, objId1, AcDb::kForWrite);
	if (es != Acad::eOk) return FALSE;
	es = acdbOpenObject(pEnt2, objId2, AcDb::kForWrite);
	if (es != Acad::eOk) return FALSE;
	pArc1 = (AcDbArc *)AcDbEntity::cast(pEnt1);
	pArc2 = (AcDbArc *)AcDbEntity::cast(pEnt2);

	AcGeCircArc3d arc1(pArc1->center(), pArc1->normal(), pArc1->radius());
	AcGeCircArc3d arc2(pArc2->center(), pArc2->normal(), pArc2->radius());

	AcGePoint3d pt1, pt2;
	int howmany;
	double nang;
	if (arc1.intersectWith(arc2, howmany, pt1, pt2)) {
		//BPT와 가까운 점으로 pt1에 셋팅한다.
		if (howmany > 1) {
			if ((BPT-pt1).length() < (BPT-pt2).length()) ;
			else pt1 = pt2;
		} 
		//교점으로 인한 호의 변환
		AcGePoint3d aspt, aept;
		nang = ads_angle(asDblArray(pArc1->center()), asDblArray(pt1));
		ads_polar(asDblArray(pArc1->center()), pArc1->startAngle(), 
			pArc1->radius(), asDblArray(aspt));
		ads_polar(asDblArray(pArc1->center()), pArc1->endAngle(), 
			pArc1->radius(), asDblArray(aept));
		if (fabs((pt1-aspt).length()) < fabs((pt1-aept).length()))
			pArc1->setStartAngle(nang);
		else 
			pArc1->setEndAngle(nang);

		nang = ads_angle(asDblArray(pArc2->center()), asDblArray(pt1));
		ads_polar(asDblArray(pArc2->center()), pArc2->startAngle(), 
			pArc2->radius(), asDblArray(aspt));
		ads_polar(asDblArray(pArc2->center()), pArc2->endAngle(), 
			pArc2->radius(), asDblArray(aept));
		if (fabs((pt1-aspt).length()) < fabs((pt1-aept).length()))
			pArc2->setStartAngle(nang);
		else 
			pArc2->setEndAngle(nang);
	}

	pArc1->close();
	pArc2->close();

	return TRUE;
}

//////////////////호 정보를 생성한다.
//Input 
//		LA : last angle
//		spt : start point
//		ept : end point
//Output 
//		cpt : center point
//		radius : radius
//		sang : start angle
//		eang : end angle
//Return 
//		Reverse : 각도의 반전이 생겼는지 여부
BOOL calcArc(double LA, AcGePoint3d spt, AcGePoint3d ept, 
				 AcGePoint3d& cpt, double& radius, double& sang, double& eang)
{
	getArcCenter(LA, spt, ept, cpt);
	//반지름을 구한다.
	radius = (cpt - spt).length();

	//호의 생성을 진행각에 일치시켜준다.
	//생성되는 방향이 진행각을 기준으로 위쪽이면 그냥 진행하고 아래쪽이면 각을 바꾼다.
	double ang = ads_angle(asDblArray(spt), asDblArray(ept));
	double dang = RTD(ang) - RTD(LA);
	normalizeAngle(dang);

	//호에 등록할 각도를 구한다. 
	sang = ads_angle(asDblArray(cpt), asDblArray(spt));
	eang = ads_angle(asDblArray(cpt), asDblArray(ept));

	BOOL Reverse = FALSE;
	if (dang > 180) { 
		Reverse = TRUE;
		dang = sang; 	sang = eang;	eang = dang;
	}
	return Reverse;
}
/////////////////Class CVertex////////////////////////////////////////////
//
CVertex::CVertex() : m_pt(0,0,0), m_isArc(FALSE)
{
	m_alignment = 0;
}

BOOL CVertex::isArc()
{
	return m_isArc;
}

void CVertex::setArc(BOOL V)
{
	m_isArc = V;
}

AcGePoint3d CVertex::point()
{
	return m_pt;
}

void CVertex::setPoint(AcGePoint3d pt)
{
	m_pt = pt;
}

void CVertex::setAlignment(int align)
{
	m_alignment = align;
}

int CVertex::alignment()
{
	return m_alignment;
}

void CVertex::setUserPos(double userpos)
{
	m_UserPos = userpos;
}

double CVertex::userPos()
{
	return m_UserPos;
}

void CVertex::initObjectId()
{
	m_objId = 0;
	AcDbObjectId objId;
	while (m_objIdArray.length()) m_objIdArray.removeAt(0);
}

int CVertex::countObjectId()
{
	return m_objIdArray.length();
}

AcDbObjectId CVertex::objectId()
{
	return m_objId;
}

AcDbObjectId CVertex::objectId(int index)
{
	return m_objIdArray[index];
}

void CVertex::setObjectId(AcDbObjectId objId)
{
	m_objId = objId;
}

void CVertex::appendObjectId(AcDbObjectId objId)
{
	m_objIdArray.append(objId);
}

void CVertex::insertAtObjectId(int index, AcDbObjectId objId)
{
	m_objIdArray.insertAt(index, objId);
}

void CVertex::setLastAngle(double LA)
{
	m_LastAngle = LA;
}

double CVertex::lastAngle()
{
	return m_LastAngle;
}



//-- by iknow... 2006.6.15 --// 임시 객체이므로 사용하지 않음.. 추가시 2007 계열에서 다운..
//14
//ACRX_DXF_DEFINE_MEMBERS(CCusWall, AcDbEntity, 0xFF, CCusWall, CCusWall);
//
//2000
//ACRX_DXF_DEFINE_MEMBERS(CCusWall, AcDbEntity,
//						AcDb::kDHL_CURRENT, AcDb::kMReleaseCurrent, 
//						0xFF, CCusWall, CCusWall);


CCusWall::CCusWall() : mNormal(0,0,1)
{
	mVertexList.RemoveAll();
	mWallInfoList.RemoveAll();
}

CCusWall::~CCusWall()
{
	CVertex *CV = NULL;
	while (mVertexList.GetCount()) {
		CV = mVertexList.RemoveHead();
		delete CV;
	}
	reinitWallInfo();
}

///////////////// AcDbObject overrides ///////////////////////////////////////
//
Acad::ErrorStatus 
CCusWall::dwgOutFields(AcDbDwgFiler* filer) const
{
	assertReadEnabled();

	AcDbEntity::dwgOutFields(filer);

	/*
	filer->writeItem(mLastAngle);
    filer->writeItem(mNormal);*/

    return filer->filerStatus();
}
//
/////////////////// End AcDbObject overrides /////////////////////////////////

////////////////// AcDbEntity overrides //////////////////////////////////////
//
// Preview를 보여주는건 가능하나.. 현재의 값에 따른
// 이전 벽체와의 교점 상태를 보여주는건 문제점이 있다.
// 이전 벽체들의 정보 갱신을 worldDraw에서 할 경우 많은 잔상들이 생긴다.
// 해서 다음 코드에서는 makeWall 이나 modifyWall에서와 같이 이전 벽체의 상황은 제외된다.
Adesk::Boolean
CCusWall::subWorldDraw(AcGiWorldDraw* wd)
{
	assertReadEnabled();

	if (wd->regenAbort())
        return Adesk::kTrue;

	///////////////////Preview DRAW////////////////////////////////////////////////
	double sang, eang, radius, mang;
	AcGePoint3d b_spt, b_ept, spt, ept, cpt;
	double radian;
	CWallInfo *WI=NULL;
	double dist=0;
	AcDbObjectId objId;
	CVertex *CV = NULL;
	
	CV = mVertexList.GetTail();

	b_spt = CV->point();
	b_ept = mPt;
	
	wd->subEntityTraits().setSelectionMarker(1);
	if (CV->isArc()) { //make MultiArcWall
		BOOL Reverse = calcArc(mLastAngle, b_spt, b_ept, cpt, radius, sang, eang);
		//정렬에 따른 거리 계산
		switch (CV->alignment()) {
			case 0 : break;//top
			case 1 : radius += width()/2; //middle
				break;
			case 2 : radius += width(); //bottom
				break;
			case 3 : radius += CV->userPos();
				break;
		}

		POSITION POS = mWallInfoList.GetHeadPosition();
		//호를 그리기 위해서 세점을 생성한다.
		//중점은 시작각과 끝각의 사이의 중간각을 설정해서 구한다.
		if (eang > sang) mang = (eang - sang)/2 + sang;
		else mang = (sang - eang)/2 + eang + PI;

		while (POS) {
			WI = mWallInfoList.GetNext(POS);
			//간격 획득
			if (Reverse) 
				radius -= WI->distance();
			else radius += WI->distance();

			//색상 설정
			wd->subEntityTraits().setColor(WI->color());
			//레이어 설정
			AcDbObjectId layerId;
			if (getLayerIdFromString(WI->layer().GetBuffer(0), layerId) == Acad::eOk)
				wd->subEntityTraits().setLayer(layerId);

			AcGePoint3d aSpt, aEpt, aMpt;
			double radius2;
			if (Reverse) 
				radius2 = radius;
			else radius2 = radius-width();			
			ads_polar(asDblArray(cpt), sang, radius2, asDblArray(aSpt));
			ads_polar(asDblArray(cpt), eang, radius2, asDblArray(aEpt));
			ads_polar(asDblArray(cpt), mang, radius2, asDblArray(aMpt));

			///////////////////DRAW////////////////////////////////////////////////
			wd->geometry().circularArc(aSpt, aMpt, aEpt, kAcGiArcSimple);
		}
	} else { //make MultiLineWall
		radian = ads_angle(asDblArray(b_spt), asDblArray(b_ept));
		POSITION POS = mWallInfoList.GetHeadPosition();
		//정렬에 따른 거리 계산
		switch (CV->alignment()) {
			case 0 : break;//top
			case 1 : dist -= width()/2; //middle
				break;
			case 2 : dist -= width(); //bottom
				break;
			case 3 : dist -= CV->userPos();
				break;
		}
		while (POS) {
			WI = mWallInfoList.GetNext(POS);
			dist += WI->distance(); //간격 획득
			//좌표 계산
			ads_polar(asDblArray(b_spt), radian - PI/2, dist, asDblArray(spt));
			ads_polar(asDblArray(b_ept), radian - PI/2, dist, asDblArray(ept));
			//
			//색상 설정
			wd->subEntityTraits().setColor(WI->color());
			//레이어 설정
			AcDbObjectId layerId;
			if (getLayerIdFromString(WI->layer().GetBuffer(0), layerId) == Acad::eOk)
				wd->subEntityTraits().setLayer(layerId);

			AcGePoint3d ptArray[2];
			ptArray[0] = spt;
			ptArray[1] = ept;
			wd->geometry().polyline(2, ptArray);
		}
	}
	//////////////////End Preview Draw///////////////////////////////////////////////

	//다음 코드는 위의 Preview가 없는 상태일때 단순한 선과 호를 표현하는 코드이다.
	//POSITION POS = mVertexList.GetHeadPosition();
	//CVertex *CV = NULL;
	CV = mVertexList.GetTail();
	if (CV->isArc()) {
		AcGePoint3d mSpt, mCpt;
		double mRadius;
		mSpt = CV->point();
		////////////////////CALCULATION//////////////////////////////////
		getArcCenter(mLastAngle, mSpt, mPt, mCpt);
		mRadius = (mCpt - mSpt).length();
		double sang, eang, ang, dang;
		AcGePoint3d spt, mpt, ept, ucs_cpt;

		_wc2uc(asDblArray(mSpt), asDblArray(spt), 0);
		_wc2uc(asDblArray(mPt), asDblArray(ept), 0);
		_wc2uc(asDblArray(mCpt), asDblArray(ucs_cpt), 0);

		eang = ads_angle(asDblArray(ucs_cpt), asDblArray(ept));
		sang = ads_angle(asDblArray(ucs_cpt), asDblArray(spt));

		//호의 생성을 진행각에 일치시켜준다.
		//생성되는 방향이 진행각을 기준으로 위쪽이면 그냥 진행하고 아래쪽이면 각을 바꾼다.
		ang = ads_angle(asDblArray(spt), asDblArray(ept));
		
		dang = RTD(ang) - RTD(mLastAngle);
		normalizeAngle(dang);
		
		if (dang > 180) {
			dang = sang; 	sang = eang;	eang = dang;
		}

		//호를 그리기 위해서 세점을 생성한다.
		//중점은 시작각과 끝각의 사이의 중간각을 설정해서 구한다.
		if (eang > sang) ang = (eang - sang)/2 + sang;
		else ang = (sang - eang)/2 + eang + PI;
		spt = mSpt;
		ept = mPt;
		_wc2uc(asDblArray(mCpt), asDblArray(ucs_cpt), 0);
		ads_polar(asDblArray(ucs_cpt), ang, mRadius, asDblArray(mpt));
		_uc2wc(asDblArray(mpt), asDblArray(mpt), 0);
		////////////////////END CALCULATION////////////////////////////////

		///////////////////DRAW////////////////////////////////////////////////
		wd->subEntityTraits().setColor(7);
		wd->subEntityTraits().setSelectionMarker(2);
		wd->geometry().circularArc(spt, mpt, ept, kAcGiArcSimple);
	}
	//////////////////END DRAW//////////////////////////////////////////////
	
    return Adesk::kTrue;
}

Acad::ErrorStatus
CCusWall::subTransformBy(const AcGeMatrix3d& xform)
{
    assertWriteEnabled();

	/*
    AcGePoint3d xquad = mCenter + AcGeVector3d(mRadius, 0, 0);
    xquad.transformBy(xform);
    mCenter.transformBy(xform);
    mRadius = mCenter.distanceTo(xquad);*/

    return Acad::eOk;
}

/*
Acad::ErrorStatus 
CCusWall::getGripPoints(AcGePoint3dArray& gripPoints,
		AcDbIntArray& osnapModes,
		AcDbIntArray& geomIds) const
{
	gripPoints.append(mCenter);

	return Acad::eOk;
}*/
//
//////////////////////////End AcDbEntity overrides////////////////////////////////

////////////////////User Defined Member functions//////////////////////////////////
//
AcDbObjectId CCusWall::createArc(AcGePoint3d spt, AcGePoint3d ept)
{
	AcGePoint3d cpt;
	double radius;
	double sang, eang, ang, dang, lastang;
	AcGePoint3d ucs_spt, ucs_ept, ucs_cpt;
	AcGePoint3d ecs_spt, ecs_ept, ecs_cpt;
	
	//중심점을 구한다.
	getArcCenter(mLastAngle, spt, ept, cpt);
	//반지름을 구한다.
	radius = (cpt - spt).length();

	//UCS 좌표계에 맞는 점들을 구한다.
	_wc2uc(spt, ucs_spt, 0);
	_wc2uc(ept, ucs_ept, 0);
	_wc2uc(cpt, ucs_cpt, 0);
	//ECS 좌표계에 맞는 점들을 구한다. :: 개체 정보로써 입력할 경우 각도는 ECS 좌표계에 의한 각이 들어가야 정상적이다.
	_wc2ec(spt, ecs_spt, mNormal, 0);
	_wc2ec(ept, ecs_ept, mNormal, 0);
	_wc2ec(cpt, ecs_cpt, mNormal, 0);
		
	//화면상에 표현되는 정보들로써의 계산은 UCS 좌표계에 의존한다.
	//호의 생성을 진행각에 일치시켜준다.
	//생성되는 방향이 진행각을 기준으로 위쪽이면 그냥 진행하고 아래쪽이면 각을 바꾼다.
	ang = ads_angle(asDblArray(ucs_spt), asDblArray(ucs_ept));
	dang = RTD(ang) - RTD(mLastAngle);
	normalizeAngle(dang);

	lastang = ads_angle(asDblArray(ucs_cpt), asDblArray(ucs_ept));

	//호에 등록할 각도를 구한다. 이는 ECS 좌표계로 계산한다.
	sang = ads_angle(asDblArray(ecs_cpt), asDblArray(ecs_spt));
	eang = ads_angle(asDblArray(ecs_cpt), asDblArray(ecs_ept));
	
	if (dang > 180) { 
		mLastAngle = lastang - PI / 2;
		dang = sang; 	sang = eang;	eang = dang;
	} else mLastAngle = lastang + PI / 2;

/*	기준선 개체 생성 막음
	AcDbObjectId objId;
	AcDbArc *pArc = new AcDbArc(cpt, 
			normal(),
			radius, 
			sang, eang);
	postToDb(pArc, objId);

	return objId;
	*/
	return 0;
}

//-- by iknow... 2006.2.20 --//		프리뷰를 위한 절점 추가...
void CCusWall::Addvertex(AcGePoint3d pt, BOOL V, int align, double userPos)
{
	assertWriteEnabled();

	CVertex *CV = new CVertex;
	CV->setPoint(pt);
	CV->setArc(V);
	CV->setAlignment(align);
	CV->setUserPos(userPos);

	mVertexList.AddTail(CV);
}

void CCusWall::vertexAppend(AcGePoint3d pt, BOOL V, int align, double userPos)
{
	assertWriteEnabled();

	CVertex *CV = NULL;
	
	AcDbObjectId objId;
	//개체가 생성될 수 있다면..
	if (mVertexList.GetCount() > 0) {
		CV = mVertexList.GetTail();
		CV->setLastAngle(mLastAngle); //Last Angle을 기억한다.
		AcGePoint3d spt, ept;
		spt = CV->point();
		ept = pt;
		if (CV->isArc()) {
			objId = createArc(spt, ept);
		} else { //Line Append
			//기준선 개체 생성 막음
			//AcDbLine *pLine = new AcDbLine(spt, ept);
			//postToDb(pLine, objId);

			AcGePoint3d tspt, tept;
			_wc2uc(asDblArray(spt), asDblArray(tspt), 0);
			_wc2uc(asDblArray(ept), asDblArray(tept), 0);
			mLastAngle = ads_angle(asDblArray(tspt), asDblArray(tept));
		}
		//CV->setObjectId(objId); //새로이 생성한 개체를 기억한다.
		makeWall(CV, pt);
	}
	
	//Append Vertex Information 
	CV = new CVertex;

	CV->setPoint(pt);
	CV->setArc(V);
	CV->setAlignment(align);
	CV->setUserPos(userPos);

	mVertexList.AddTail(CV);
}

//for 'Close' Option
void CCusWall::vertexClose(BOOL V)
{
	if (mVertexList.GetCount() < 3) return;
	CVertex *LCV=NULL;
	LCV = mVertexList.GetHead();
	vertexAppend(LCV->point(), V);
	
	//첫 점의 개체들과 마지막 개체들의 교점 처리
	POSITION POS = mVertexList.GetTailPosition();
	CVertex *CV = mVertexList.GetPrev(POS); //마지막 점에는 단지 점 정보만 존재
	CV = mVertexList.GetPrev(POS); //마지막 생성 개체들이 담긴 구조체 획득
	int index;
	AcDbObjectId objId1, objId2;
	
	index = CV->countObjectId();
	for (int i=0; i<index; i++) {
		objId1 = CV->objectId(i);
		objId2 = LCV->objectId(i);
		if (CV->isArc() && LCV->isArc()) { //ARC & ARC
			intArcArc(objId1, objId2, LCV->point());
		} else if (!CV->isArc() && !LCV->isArc()) { //Line & Line
			intLineLine(objId1, objId2);
		} else { //Arc & Line
			AcDbLine *pLine = NULL;
			AcDbEntity *pEnt = NULL;
			AcGePoint3d spt, ept;
			if (CV->isArc()) { //호에서 선으로
				acdbOpenObject(pEnt, objId2, AcDb::kForWrite);
				pLine = (AcDbLine *)AcDbEntity::cast(pEnt);
				spt = pLine->startPoint();
				ept = pLine->endPoint();
				intArcLine(objId1, spt, ept);
				pLine->setStartPoint(spt);
				pEnt->close();
			} else { //선에서 호로
				acdbOpenObject(pEnt, objId1, AcDb::kForWrite);
				pLine = (AcDbLine *)AcDbEntity::cast(pEnt);
				ept = pLine->startPoint();
				spt = pLine->endPoint();
				intArcLine(objId2, spt, ept);
				pLine->setEndPoint(spt);
				pEnt->close();
			}
		}
	} 
	////////////////////////////////////////////
}

//for Undo
void CCusWall::vertexRemoveLast(AcGePoint3d& pt, BOOL& V, int& align)
{
	assertWriteEnabled();

	if (mVertexList.GetCount() < 2) return;

	//마지막 점 정보 삭제
	CVertex *CV;
	CV = mVertexList.RemoveTail();
	delete CV;

	//이전 점 정보 재 설정
	CV = mVertexList.GetTail();
	pt = CV->point();
	V = CV->isArc();
	align = CV->alignment();

	mLastAngle = CV->lastAngle();

	//기준선 개체 생성 막혔으므로 comment 처리
	/*
	//생성된 개체 삭제
	AcDbObjectId objId = CV->objectId();
	ads_name objName;
	if (objId) {
		acdbGetAdsName(objName, objId);
		ads_entdel(objName);
	} 
	*/
	//생성된 벽체 개체 삭제
	AcDbObjectId objId;
	ads_name objName;
	int count = CV->countObjectId();
	for (int i=0; i<count; i++) {
		objId = CV->objectId(i);
		if (objId) {
			acdbGetAdsName(objName, objId);
			ads_entdel(objName);
		}
	}
	CV->initObjectId(); //ObjectId Array를 초기화 한다.

	//마지막으로 생성된 벽체의 정보를 다시 마무리를 지어준다.
	POSITION POS = mVertexList.GetTailPosition();
	CV = mVertexList.GetPrev(POS); //벽체 정보가 하나도 없음. 현재 작업중임.
	AcGePoint3d ept = CV->point();
	if (POS) { 
		CV = mVertexList.GetPrev(POS); //이전 벽체 정보가 담겨져 있다.
		modifyWall(CV, ept); //벽체 끝부분을 깨끗하게 정렬한다.
	}
}

int CCusWall::vertexCount()
{
	assertReadEnabled();

	return mVertexList.GetCount();
}

void CCusWall::vertexSetArcLast(BOOL V)
{
	CVertex* CV = mVertexList.GetTail();
	CV->setArc(V);
}

void CCusWall::vertexSetAlignment(int align)
{
	CVertex* CV = mVertexList.GetTail();
	CV->setAlignment(align);
}

void CCusWall::vertexSetUserPos(double userPos)
{
	CVertex* CV = mVertexList.GetTail();
	CV->setUserPos(userPos);
}

void CCusWall::setPoint(AcGePoint3d pt)
{
	mPt = pt;
}

//명령어 사용이 취소 된 경우..
void CCusWall::cancel() 
{
	CVertex *CV = NULL;
	POSITION POS = mVertexList.GetHeadPosition();

	while (POS) {
		CV = mVertexList.GetNext(POS);
		AcDbObjectId objId = CV->objectId();
		ads_name objName;
		if (objId) {
			acdbGetAdsName(objName, objId);
			ads_entdel(objName);
		}
		//생성된 벽체 개체 삭제
		int count = CV->countObjectId();
		for (int i=0; i<count; i++) {
			objId = CV->objectId(i);
			if (objId) {
				acdbGetAdsName(objName, objId);
				ads_entdel(objName);
			}
		}
	}
}

//wall information
void CCusWall::appendWallInfo(double dist, CString layer, int color)
{
	CWallInfo *WI = new CWallInfo(dist, layer, color);

	mWallInfoList.AddTail(WI);
}

double CCusWall::width()
{
	POSITION POS = mWallInfoList.GetHeadPosition();
	CWallInfo *WI = NULL;
	double w = 0;
	while (POS) {
		WI = mWallInfoList.GetNext(POS);
		w += WI->distance(); //fabs(WI->distance()); 음수값 허용 안함..
	}
	return w;
}

void CCusWall::reinitWallInfo()
{
	CWallInfo *WI = NULL;
	while (mWallInfoList.GetCount()) {
		WI = mWallInfoList.RemoveHead();
		delete WI;
	}
}

//UCS & ECS 무시하고 작업.....
void CCusWall::makeWall(CVertex* CV, AcGePoint3d PT)
{
	POSITION POS;
	//교점 처리를 하기 위한 이전 개체들의 정보를 획득한다.
	CVertex* bCV = NULL, *cCV = NULL;
	POS = mVertexList.GetHeadPosition();
	while (POS) {
		cCV = mVertexList.GetNext(POS);
		if (cCV == CV) break;
		bCV = cCV;
	}

	double sang, eang, radius;
	AcGePoint3d b_spt, b_ept, spt, ept, cpt;
	double radian;
	CWallInfo *WI=NULL;
	double dist=0;
	int index;
	AcDbObjectId objId;

	b_spt = CV->point();
	b_ept = PT;
	
	if (CV->isArc()) { //make MultiArcWall
		BOOL Reverse = calcArc(CV->lastAngle(), b_spt, b_ept, cpt, radius, sang, eang);
		//정렬에 따른 거리 계산
		switch (CV->alignment()) {
			case 0 : break;//top
			case 1 : radius += width()/2; //middle
				break;
			case 2 : radius += width(); //bottom
				break;
			case 3 : radius += CV->userPos();
				break;
		}

		POS = mWallInfoList.GetHeadPosition();
		index = 0;
		//반시계 방향으로 생성될 경우와 시계 방향으로 생성될 경우 다음 선과의 교점이
		//구해질 때 꼬이는 경우가 있다. 이러한 꼬임을 풀기 위해서 
		//Reverse에 따라서 반지름 계산과 반지름 설정을 다르게 한다.
		while (POS) {
			WI = mWallInfoList.GetNext(POS);
			//간격 획득
			if (Reverse) 
				radius -= WI->distance();
			else radius += WI->distance();

			if (bCV) { //이전 개체가 있다면, 교점을 구한다.
				objId = bCV->objectId(index);
				if (bCV->isArc()) ; //ARC & ARC는 의미 없음
				else ; //line & Arc 또한 의미 없음. intLineArc(objId, cpt, radius, sang, eang);
			}
			AcDbArc *pArc = new AcDbArc(cpt, 
					normal(),
					radius, 
					sang, eang);
			if (!Reverse) pArc->setRadius(radius-width());
			//색상 설정
			pArc->setColorIndex(WI->color());
			//레이어 설정
			pArc->setLayer(WI->layer().GetBuffer(0));
			postToDb(pArc, objId);
			CV->appendObjectId(objId);
			index++;
		}
	} else { //make MultiLineWall
		radian = ads_angle(asDblArray(b_spt), asDblArray(b_ept));
		POS = mWallInfoList.GetHeadPosition();
		//정렬에 따른 거리 계산
		switch (CV->alignment()) {
			case 0 : break;//top
			case 1 : dist -= width()/2; //middle
				break;
			case 2 : dist -= width(); //bottom
				break;
			case 3 : dist -= CV->userPos();
				break;
		}
		index = 0;
		while (POS) {
			WI = mWallInfoList.GetNext(POS);
			dist += WI->distance(); //간격 획득
			//좌표 계산
			ads_polar(asDblArray(b_spt), radian - PI/2, dist, asDblArray(spt));
			ads_polar(asDblArray(b_ept), radian - PI/2, dist, asDblArray(ept));
			//
			if (bCV) { //이전 개체가 있다면, 교점을 구한다.
				objId = bCV->objectId(index);
				if (bCV->isArc()) intArcLine(objId, spt, ept);
				else intLineLine(objId, spt, ept);
			}
			AcDbLine *pLine = new AcDbLine(spt, ept);
			//색상 설정
			pLine->setColorIndex(WI->color());
			//레이어 설정
			pLine->setLayer(WI->layer().GetBuffer(0));
			postToDb(pLine, objId);
			CV->appendObjectId(objId);
			index++;
		}
	}
}

//Undo 발생시 마지막으로 작업한 벽체들은 다시 깨끗하게 정렬이 되어야 한다.
void CCusWall::modifyWall(CVertex* CV, AcGePoint3d PT)
{
	POSITION POS;
	AcGePoint3d b_spt, b_ept, spt, ept;
	double radian;
	AcGePoint3d cpt;
	double sang, eang, radius;
	CWallInfo *WI=NULL;
	double dist=0;
	int index;
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	
	b_spt = CV->point();
	b_ept = PT;

	if (CV->isArc()) { //make MultiArcWall
		//호는 수정시에 시작각과 끝각만 조정되면 된다.
		calcArc(CV->lastAngle(), b_spt, b_ept, cpt, radius, sang, eang);
		POS = mWallInfoList.GetHeadPosition();
		index = 0;
		while (POS) {
			WI = mWallInfoList.GetNext(POS);

			AcDbArc *pArc = NULL;
			objId = CV->objectId(index);
			acdbOpenObject(pEnt, objId, AcDb::kForWrite);
			pArc = (AcDbArc *)AcDbEntity::cast(pEnt);
			pArc->setStartAngle(sang);
			pArc->setEndAngle(eang);
			pArc->close();
			index++;
		}
	} else { //make MultiLineWall
		radian = ads_angle(asDblArray(b_spt), asDblArray(b_ept));
		POS = mWallInfoList.GetHeadPosition();
		//정렬에 따른 거리 계산
		switch (CV->alignment()) {
			case 0 : break;//top
			case 1 : dist -= width()/2; //middle
				break;
			case 2 : dist -= width(); //bottom
				break;
			case 3 : dist -= CV->userPos();
				break;
		}
		index = 0;
		while (POS) {
			WI = mWallInfoList.GetNext(POS);
			dist += WI->distance(); //간격 획득
			//좌표 계산
			ads_polar(asDblArray(b_ept), radian - PI/2, dist, asDblArray(ept));
			//
			AcDbLine *pLine = NULL;
			objId = CV->objectId(index);
			acdbOpenObject(pEnt, objId, AcDb::kForWrite);
			pLine = (AcDbLine *)AcDbEntity::cast(pEnt);
			pLine->setEndPoint(ept);
			pLine->close();
			index++;
		}
	}
}
//
///////////////////End User Defined Member functions//////////////////////////////
