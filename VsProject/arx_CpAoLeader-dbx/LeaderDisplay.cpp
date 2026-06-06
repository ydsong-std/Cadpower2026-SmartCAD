// LeaderDisplay.cpp: implementation of the LeaderDisplay class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "LeaderDisplay.h"



#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

extern int getStrArray(const CpAoLeader* pLeader, CStringArray& strArr);

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

LeaderDisplay::LeaderDisplay()
{
	m_pTextDraw = new wkDrawText;
	m_pLineDraw = new wkDrawLine; 
	m_pBlockDraw = new wkDrawBlock;
	m_pSolidDraw = new wkDrawSolid;
}

LeaderDisplay::~LeaderDisplay()
{
	if(m_pTextDraw)
		delete m_pTextDraw;
	if(m_pLineDraw)
		delete m_pLineDraw; 
	if(m_pBlockDraw)
		delete m_pBlockDraw;
	if(m_pSolidDraw)
		delete m_pSolidDraw;
}

void LeaderDisplay::setDisplayData(const CpAoLeader* pLeader)
{
	m_idDimSty = pLeader->dimensionStyle();
	m_realDimclrd = pLeader->realDimclrd();	// 보정된 값..
	m_realDimclrt = pLeader->realDimclrt();	// 보정된 값..
	m_ptPos = pLeader->ptPos();
	m_normal = pLeader->normal();
	m_vtDir1 = pLeader->vtDir1();
	m_vtDir2 = pLeader->vtDir2();
	m_tptArr = pLeader->getTxtPtArray();
	m_aptArr = pLeader->validArrowPtArray();
	//pLeader->getStrArray(m_strArr);
	getStrArray(pLeader, m_strArr);
}

void LeaderDisplay::getComputeData(CpAoLeader* pLeader) const
{
	pLeader->setPtPos(m_ptPos);
	pLeader->setVtDir1(m_vtDir1);
	pLeader->setVtDir2(m_vtDir2);
}

bool LeaderDisplay::draw()
{
	drawMainLine();
	drawAllAnnot();
	drawAllArrow();
	return true;
}

void LeaderDisplay::drawMainLine()
{
	m_pLineDraw->setColor(m_realDimclrd);
	m_pLineDraw->setWorldDraw(m_pWorldDraw);
	m_pLineDraw->draw(m_ptPos, m_ptPos+m_vtDir1);
	m_pLineDraw->draw(m_ptPos+m_vtDir1, m_ptPos+m_vtDir1+m_vtDir2);
}

void LeaderDisplay::drawAllAnnot()
{
	AcGeVector3d dir = m_vtDir2;
	eTxtAlign Ali;
	AcGePoint3d mpt = m_ptPos+m_vtDir1;
	AcGePoint3d ept = m_ptPos+m_vtDir1+m_vtDir2;

	if (mpt.x <= ept.x) {
		dir = dir.normalize();
		Ali = kTxtMiddleLeft;
	}
	else {
		dir = (dir.negate()).normalize();
		Ali = kTxtMiddleRight;
	}
	for (int i = 0;i < m_strArr.GetSize();i++)
		drawAnnot(m_tptArr.at(i), (LPCTSTR)m_strArr.GetAt(i), dir, Ali);
}

void LeaderDisplay::drawAnnot(const AcGePoint3d& insert, const TCHAR* str, 
							  const AcGeVector3d& dir, eTxtAlign Ali)
{
	double tx, sc;
	if ((tx=dimtxt())==0)		tx = 1;
	if ((sc=dimscale())==0)		sc = 1;

	m_pTextDraw->setSize(tx * sc);
	m_pTextDraw->setTextstyle(dimtxsty());
	m_pTextDraw->setColor(m_realDimclrt);
	m_pTextDraw->setNormal(m_normal);
	m_pTextDraw->setDirection(dir);
	m_pTextDraw->setJustify(Ali);
	m_pTextDraw->setWorldDraw(m_pWorldDraw);
	m_pTextDraw->draw(insert, str);
}

void LeaderDisplay::drawAllArrow()
{
	drawArrow(m_ptPos, m_vtDir1);

	int len = m_aptArr.length();
	if (len==0)
		return;
	for (int i=0; i<len; i++)
		drawArrow(m_aptArr.at(i), m_vtDir1);
}

void LeaderDisplay::drawArrow(const AcGePoint3d& insert, const AcGeVector3d& dir)
{
	AcGeVector3d xDir, yDir;
	xDir = (AcGeVector3d(dir).negate()).normalize();
	yDir = (m_normal.crossProduct(xDir)).normalize();

	double az, sc;
	if ((az=dimasz())==0)		az = 1;
	if ((sc=dimscale())==0)		sc = 1;

	AcGeMatrix3d mat, mat2;
	mat.setCoordSystem(insert, xDir, yDir, m_normal);
	mat2.setToScaling(sc * az);
	mat.setToProduct(mat, mat2);

	if (dimldrblk()==AcDbObjectId::kNull) {	//	closedFilled 일때	
		m_pSolidDraw->setPoint(3, CLOZFILD);
		m_pSolidDraw->setColor(m_realDimclrd);
		m_pSolidDraw->setMatrix(mat);
		m_pSolidDraw->setWorldDraw(m_pWorldDraw);
		m_pSolidDraw->draw(insert);
		return;
	}
	m_pBlockDraw->setBlockId(dimldrblk());
	m_pBlockDraw->setColor(m_realDimclrd);
	m_pBlockDraw->setMatrix(mat);
	m_pBlockDraw->setWorldDraw(m_pWorldDraw);
	m_pBlockDraw->draw(insert);
}

void LeaderDisplay::getExplodeEnt(AcDbVoidPtrArray& arr)
{
	m_pTextDraw->getExplodeEnt(arr);
	m_pLineDraw->getExplodeEnt(arr);
	m_pBlockDraw->getExplodeEnt(arr);
	m_pSolidDraw->getExplodeEnt(arr);
}

AcGePoint3dArray LeaderDisplay::getMainPtArry()
{
	AcGePoint3dArray arr;
	arr.append(m_ptPos);
	arr.append(m_ptPos+m_vtDir1);
	arr.append(m_ptPos+m_vtDir1+m_vtDir2);
	return arr;
}

//---------------------------------------------------------------------------------
Acad::ErrorStatus LeaderDisplay::getGripPoints(AcGePoint3dArray& gripPoints,
													 AcDbIntArray& osnapModes,
													 AcDbIntArray& geomIds)
{
	gripPoints.append(getMainPtArry());
	gripPoints.append(m_aptArr);
	return Acad::eOk;
}

Acad::ErrorStatus LeaderDisplay::moveGripPointsAt(const AcDbIntArray& indices,
												  const AcGeVector3d& offset)
{
	AcGePlane pln;
	AcGeVector3d xDir(1,0,0), yDir(0,1,0);
	AcGeTol tol;
	tol.setEqualVector(1.e-1);

	switch (indices[0]) {
	case 0 :
		if (offset != m_vtDir1 && offset != m_vtDir1+m_vtDir2) {
			m_ptPos = m_ptPos + offset;
			m_vtDir1 = m_vtDir1 + AcGeVector3d(offset).negate();
		}
		if (m_vtDir1.isParallelTo(yDir, tol)) {
			pln.set(m_ptPos+m_vtDir1, xDir);
			m_ptPos = m_ptPos.orthoProject(pln);
			m_vtDir1 = m_vtDir1.orthoProject(xDir);
		}
		if (m_vtDir1.isParallelTo(xDir, tol)) {
			pln.set(m_ptPos+m_vtDir1, yDir);
			m_ptPos = m_ptPos.orthoProject(pln);
			m_vtDir1 = m_vtDir1.orthoProject(yDir);
		}
		break;
	case 1 :
		if (offset != AcGeVector3d(m_vtDir1).negate())
			m_vtDir1 = m_vtDir1 + offset;
		if (m_vtDir1.isParallelTo(yDir, tol))
			m_vtDir1 = m_vtDir1.orthoProject(xDir);
		if (m_vtDir1.isParallelTo(xDir, tol))
			m_vtDir1 = m_vtDir1.orthoProject(yDir);
		break;
	case 2 :
		if (offset != AcGeVector3d(m_vtDir2).negate() && offset != AcGeVector3d(m_vtDir1+m_vtDir2).negate())
			m_vtDir2 = m_vtDir2 + offset;
		if (m_vtDir2.isParallelTo(yDir, tol))
			m_vtDir2 = m_vtDir2.orthoProject(xDir);
		if (m_vtDir2.isParallelTo(xDir, tol))
			m_vtDir2 = m_vtDir2.orthoProject(yDir);
		break;
	}

	AcGeVector3d dir1(m_vtDir1);
	if (m_vtDir2.isCodirectionalTo(dir1.negate(), tol))
		m_vtDir2.negate();
	return Acad::eOk;
}
Acad::ErrorStatus LeaderDisplay::getOsnapPoints(AcDb::OsnapMode osnapMode,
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
	case AcDb::kOsModeMid:
		snapPoints.append(m_ptPos + m_vtDir1*0.5);
		snapPoints.append(m_ptPos + m_vtDir1 + m_vtDir2*0.5);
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
Acad::ErrorStatus LeaderDisplay::getClosestPointTo(const AcGePoint3d& givenPnt,
												   AcGePoint3d& pointOnCurve,
												   Adesk::Boolean extend)
{
	AcDb3dPolyline* pPoly = new AcDb3dPolyline(AcDb::k3dSimplePoly, getMainPtArry());
	if (pPoly) {
		Acad::ErrorStatus es;
		es = pPoly->getClosestPointTo(givenPnt, pointOnCurve);
		delete pPoly;
		return es;
	}
	return Acad::eNotApplicable;
}
Acad::ErrorStatus LeaderDisplay::getClosestPointTo(const AcGePoint3d& givenPnt,
												   const AcGeVector3d& direction,
												   AcGePoint3d& pointOnCurve,
												   Adesk::Boolean extend)
{
	AcDb3dPolyline* pPoly = new AcDb3dPolyline(AcDb::k3dSimplePoly, getMainPtArry());
	if (pPoly) {
		Acad::ErrorStatus es;
		es = pPoly->getClosestPointTo(givenPnt, direction, pointOnCurve, extend);
		delete pPoly;
		return es;
	}
	return Acad::eNotApplicable;
}
Acad::ErrorStatus LeaderDisplay::intersectWith(const AcDbEntity* pEnt,
											   AcDb::Intersect intType,
											   AcGePoint3dArray& points,
											   int thisGsMarker,
											   int otherGsMarker)
{
	AcDb3dPolyline* pPoly = new AcDb3dPolyline(AcDb::k3dSimplePoly, getMainPtArry());
	if (pPoly) {
		Acad::ErrorStatus es;
		es = pPoly->intersectWith(pEnt, intType, points);
		delete pPoly;
		return es;
	}
	return Acad::eNotApplicable;
}
Acad::ErrorStatus LeaderDisplay::intersectWith(const AcDbEntity* pEnt,
											   AcDb::Intersect intType,
											   const AcGePlane& projPlane,
											   AcGePoint3dArray& points,
											   int thisGsMarker,
											   int otherGsMarker)
{
	AcDb3dPolyline* pPoly = new AcDb3dPolyline(AcDb::k3dSimplePoly, getMainPtArry());
	if (pPoly) {
		Acad::ErrorStatus es;
		es = pPoly->intersectWith(pEnt, intType, projPlane, points);
		delete pPoly;
		return es;
	}
	return Acad::eNotApplicable;	
}
//---------------------------------------------------------------------------------
double LeaderDisplay::dimasz() const
{
	double val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return 2.5;
	val = pRec->dimasz();
	pRec->close();
	return val;
}
Adesk::UInt16 LeaderDisplay::dimclrd() const
{
	AcCmColor val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return 7;
	val = pRec->dimclrd();
	pRec->close();
	return val.colorIndex();
}
Adesk::UInt16 LeaderDisplay::dimclrt() const
{
	AcCmColor val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return 7;
	val = pRec->dimclrt();
	pRec->close();
	return val.colorIndex();
}
AcDbObjectId LeaderDisplay::dimldrblk() const
{
	AcDbObjectId val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return AcDbObjectId::kNull;
	val = pRec->dimldrblk();
	pRec->close();
	return val;
}
double LeaderDisplay::dimscale() const
{
	double val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return 1.0;
	val = pRec->dimscale();
	pRec->close();
	return val;
}
AcDbObjectId LeaderDisplay::dimtxsty() const
{
	AcDbObjectId val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return AcDbObjectId::kNull;
	val = pRec->dimtxsty();
	pRec->close();
	return val;
}
double LeaderDisplay::dimtxt() const
{
	double val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return 2.5;
	val = pRec->dimtxt();
	pRec->close();
	return val;
}
double LeaderDisplay::dimgap() const
{
	double val;
	AcDbDimStyleTableRecord* pRec;
	if (acdbOpenObject(pRec, m_idDimSty, AcDb::kForRead) != Acad::eOk)
		return 0.625;
	val = pRec->dimgap();
	pRec->close();
	return val;
}
//---------------------------------------------------------------------------------