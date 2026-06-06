// LeaderDisplaySpline.cpp: implementation of the LeaderDisplaySpline class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "LeaderDisplayBreak.h"
#include "LeaderDisplayExtend.h"
#include "LeaderDisplaySpline.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif



LeaderDisplay* NewLeaderDisplay(int nType)
{
	switch(nType) {
	case TypeNormal :	return new LeaderDisplay;
	case TypeBreak :	return new LeaderDisplayBreak;
	case TypeExtend :	return new LeaderDisplayExtend;
	case TypeSpline :	return new LeaderDisplaySpline;
	default:			return new LeaderDisplay;
	}
}

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

LeaderDisplaySpline::LeaderDisplaySpline()
{

}

LeaderDisplaySpline::~LeaderDisplaySpline()
{

}

bool LeaderDisplaySpline::draw()
{
	drawMainLine();
	drawAllAnnot();
	drawArrow(m_ptPos, m_vtDir1+m_vtDir2);
	return true;
}

void LeaderDisplaySpline::drawMainLine()	// 일단 임시로..
{
	AcDbSpline spl(getSplineShape());

	int nOldColor = m_pWorldDraw->subEntityTraits().color();

//	m_pWorldDraw->subEntityTraits().setSelectionMarker(-1);	// 모두 -1
	m_pWorldDraw->subEntityTraits().setColor(m_realDimclrd); // 색 설정...
	spl.worldDraw(m_pWorldDraw);

	m_pWorldDraw->subEntityTraits().setColor(nOldColor);
}

void LeaderDisplaySpline::drawAllAnnot()
{
	eTxtAlign Ali;

	double tx, gp, sc;
	if ((tx=dimtxt())==0)		tx = 1;
	if ((gp=dimgap())==0)		gp = 1;
	if ((sc=dimscale())==0)		sc = 1;

	AcGeVector3d gap;
	gap = AcGeVector3d(1,0,0) * gp * 1.6 * tx * sc * 0.5;

	AcGePoint3d ept = m_ptPos+m_vtDir1+m_vtDir2;
	if (m_ptPos.x <= ept.x)
		Ali = kTxtMiddleLeft;
	else { 
		Ali = kTxtMiddleRight;
		gap.negate();
	}
	for (int i = 0;i < m_strArr.GetSize();i++)
		drawAnnot(m_tptArr.at(i)+gap, (LPCTSTR)m_strArr.GetAt(i), AcGeVector3d(1,0,0), Ali);
}

//---------------------------------------------------------------------------------
AcGePoint3dArray LeaderDisplaySpline::getSplineShape() const
{
	AcGePoint3dArray arr;

	AcGeVector3d vtDir3 = (m_vtDir1 + m_vtDir2).normalize();
	AcGeVector3d vUp = (m_normal.crossProduct(vtDir3)).normalize();
	AcGeVector3d vDn = (vtDir3.crossProduct(m_normal)).normalize();

	AcGePoint3d mpt = m_ptPos + (m_vtDir1+m_vtDir2) * 0.5;
	double crv = (m_vtDir1+m_vtDir2).length() * 0.01;

	arr.append(m_ptPos);	
	arr.append(mpt + (vDn * 0.2 + vtDir3) * crv);	
	arr.append(mpt + (vDn * 0.6 - vtDir3) * crv);
	arr.append(m_ptPos+m_vtDir1+m_vtDir2);

	return arr;
}
//---------------------------------------------------------------------------------
Acad::ErrorStatus LeaderDisplaySpline::getGripPoints(AcGePoint3dArray& gripPoints,
													 AcDbIntArray& osnapModes,
													 AcDbIntArray& geomIds)
{
	gripPoints.append(m_ptPos);
	gripPoints.append(m_ptPos+m_vtDir1+m_vtDir2);
	return Acad::eOk;
}

Acad::ErrorStatus LeaderDisplaySpline::moveGripPointsAt(const AcDbIntArray& indices,
														const AcGeVector3d& offset)
{
	switch (indices[0]) {
	case 0 :
		if (offset==m_vtDir1 || offset==m_vtDir1+m_vtDir2)
			break;
		m_ptPos += offset;
		m_vtDir1 += AcGeVector3d(offset).negate();
		break;
	case 1 :
		if (offset==m_vtDir1 || offset==AcGeVector3d(m_vtDir1+m_vtDir2).negate())
			break;
		m_vtDir1 += offset;
		break;
	}
	return Acad::eOk;
}
Acad::ErrorStatus LeaderDisplaySpline::getOsnapPoints(AcDb::OsnapMode osnapMode,
													  int gsSelectionMark,
													  const AcGePoint3d& pickPoint,
													  const AcGePoint3d& lastPoint,
													  const AcGeMatrix3d& viewXform,
													  AcGePoint3dArray& snapPoints,
													  AcDbIntArray& geomIds)
{
	AcGePoint3d ptOnCurve, mpt1, mpt2;
	AcDbIntArray tmodes;
	AcDbIntArray tgeomIds;

	switch (osnapMode) {
	case AcDb::kOsModeEnd:
		getGripPoints(snapPoints, tmodes, tgeomIds);
		break;
	case AcDb::kOsModeNear:
		getClosestPointTo(pickPoint, ptOnCurve, Adesk::kFalse);
		snapPoints.append(ptOnCurve);
		break;
	default :
		return Acad::eNotApplicable;
	}
	return Acad::eOk;
}
Acad::ErrorStatus LeaderDisplaySpline::getClosestPointTo(const AcGePoint3d& givenPnt,
														 AcGePoint3d& pointOnCurve,
														 Adesk::Boolean extend)
{
	AcDbSpline* pSpl = new AcDbSpline(getSplineShape());
	if (pSpl) {
		Acad::ErrorStatus es;
		es = pSpl->getClosestPointTo(givenPnt, pointOnCurve);
		delete pSpl;
		return es;
	}
	return Acad::eNotApplicable;
}
Acad::ErrorStatus LeaderDisplaySpline::intersectWith(const AcDbEntity* pEnt,
													 AcDb::Intersect intType,
													 AcGePoint3dArray& points,
													 int thisGsMarker,
													 int otherGsMarker)
{
	AcDbSpline* pSpl = new AcDbSpline(getSplineShape());
	if (pSpl) {
		Acad::ErrorStatus es;
		es = pSpl->intersectWith(pEnt, intType, points);
		delete pSpl;
		return es;
	}
	return Acad::eNotApplicable;
}
Acad::ErrorStatus LeaderDisplaySpline::intersectWith(const AcDbEntity* pEnt,
													 AcDb::Intersect intType,
													 const AcGePlane& projPlane,
													 AcGePoint3dArray& points,
													 int thisGsMarker,
													 int otherGsMarker)
{
	AcDbSpline* pSpl = new AcDbSpline(getSplineShape());
	if (pSpl) {
		Acad::ErrorStatus es;
		es = pSpl->intersectWith(pEnt, intType, projPlane, points);
		delete pSpl;
		return es;
	}
	return Acad::eNotApplicable;	
}
