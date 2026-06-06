#include "stdafx.h"
#include "EntMaker.h"



EntMaker::EntMaker(void)
{
	SetDatabase();

	m_nColor = 256;
	m_dTextHeight = 2.5;
	m_dTextWFactor = 1.0;
	m_dTextAngle = 0.0;

	m_bDimstyleOverride = true;
}

EntMaker::~EntMaker(void)
{
}

void EntMaker::SetDatabase(LPCTSTR lpszBTR, AcDbDatabase* pDb)
{
	// 데이터베이스 지정..
	if (pDb!=NULL)
		m_pDb = pDb;
	else
		m_pDb = acdbCurDwg();

	// 블록테이블 레코드 지정..
	if (lpszBTR!=NULL)
		m_strBTR = lpszBTR;
	else	//-- by iknow... 2008.8.1 --// // 현재 작성중인 공간에 그려지도록 수정...
	{		
		struct resbuf rbb;
		int nTile, nCvpt;
		ads_getvar(_T("TILEMODE"),&rbb);
		nTile = rbb.resval.rint;
		ads_getvar(_T("CVPORT"),&rbb);
		nCvpt = rbb.resval.rint;

		if(nTile==0 && nCvpt==1) 
		{
			const TCHAR* pszName = NULL;
			AcDbLayoutManager*	pMgr = acdbHostApplicationServices()->layoutManager();
			AcDbObjectId idBTR = pMgr->getActiveLayoutBTRId();
			AcDbBlockTableRecord* pRec = NULL;
			if (acdbOpenObject(pRec, idBTR, AcDb::kForRead)==Acad::eOk)
			{
				pRec->getName(pszName);
				pRec->close();
				m_strBTR = pszName;
				return;
			}			
		}
		m_strBTR = ACDB_MODEL_SPACE;
	}		
}

void EntMaker::SSAdd(ads_name ssname)
{
	int nLen = m_idArray.length();
	for (int i=0;i<nLen;i++)
	{			
		ads_name ename;
		acdbGetAdsName(ename, m_idArray.at(i));
		acedSSAdd(ename, ssname, ssname);
	}
}

AcDbObjectId EntMaker::Point(const AcGePoint3d& pt)
{
	AcDbPoint *pPoint = new AcDbPoint(pt);
	pPoint->setDatabaseDefaults(m_pDb);
	pPoint->setLayer(m_idLayer);
	pPoint->setLinetype(m_idLineType);
	pPoint->setColorIndex(m_nColor);

	AcDbObjectId idObj;
	PostToDb(idObj, pPoint);
	return idObj;
}

AcDbObjectId EntMaker::Line(const AcGePoint3d& spt, const AcGePoint3d& ept)
{
	if (spt==ept)
		return AcDbObjectId::kNull;

	AcDbLine *pLine = new AcDbLine(spt, ept);
	pLine->setDatabaseDefaults(m_pDb);
	pLine->setLayer(m_idLayer);
	pLine->setLinetype(m_idLineType);
	pLine->setColorIndex(m_nColor);

	AcDbObjectId idObj;
	PostToDb(idObj, pLine);
	return idObj;
}

AcDbObjectId EntMaker::Circle(const AcGePoint3d& cpt, double dRadius)
{
	if (dRadius==0.0)
		return AcDbObjectId::kNull;

	AcGeVector3d normal(0,0,1);
	GetZUcs(m_pDb, normal);
	AcDbCircle *pCirc = new AcDbCircle(cpt, normal, dRadius);
	pCirc->setDatabaseDefaults(m_pDb);
	pCirc->setLayer(m_idLayer);
	pCirc->setLinetype(m_idLineType);
	pCirc->setColorIndex(m_nColor);

	AcDbObjectId idObj;
	PostToDb(idObj, pCirc);
	return idObj;
}

AcDbObjectId EntMaker::Arc(const AcGePoint3d& pt1, const AcGePoint3d& pt2, const AcGePoint3d& pt3)
{
	if (pt1==pt2||pt1==pt3||pt2==pt3)
		return AcDbObjectId::kNull;

	double dRad, dSang, dEang;
	AcGePoint3d cpt;
	GetArcInfo(pt1, pt2, pt3, cpt, dRad);

	double dAng1 = acutAngle(asDblArray(pt1), asDblArray(pt2));
	double dAng2 = acutAngle(asDblArray(pt2), asDblArray(pt3));

	double dVal = 2 * PI - (dAng1 - dAng2);
	if (dVal > 2 * PI) 
		dVal = dVal - 2 * PI;
	if (dVal >= PI) {
		dSang = acutAngle(asDblArray(cpt), asDblArray(pt3));
		dEang = acutAngle(asDblArray(cpt), asDblArray(pt1));
	}
	else {
		dSang = acutAngle(asDblArray(cpt), asDblArray(pt1));
		dEang = acutAngle(asDblArray(cpt), asDblArray(pt3));
	}
	return Arc(cpt, dRad, dSang, dEang);
}

AcDbObjectId EntMaker::Arc(const AcGePoint3d& cpt, double dRadius, double dStartAngle, double dEndAngle)
{
	AcDbArc *pArc = new AcDbArc(cpt, dRadius, dStartAngle, dEndAngle);
	pArc->setDatabaseDefaults(m_pDb);
	pArc->setLayer(m_idLayer);
	pArc->setLinetype(m_idLineType);
	pArc->setColorIndex(m_nColor);

	AcDbObjectId idObj;
	PostToDb(idObj, pArc);
	return idObj;
}

AcDbObjectId EntMaker::Ellipse(AcGeEllipArc3d els)
{
	if (els.majorRadius()==0)
		return AcDbObjectId::kNull;

	double dRatio = els.minorRadius() / els.majorRadius();
	AcDbEllipse *pEllipse = new AcDbEllipse(els.center(), els.normal(), els.majorAxis(), dRatio);
	pEllipse->setDatabaseDefaults(m_pDb);
	pEllipse->setLayer(m_idLayer);
	pEllipse->setLinetype(m_idLineType);
	pEllipse->setColorIndex(m_nColor);

	AcDbObjectId idObj;
	PostToDb(idObj, pEllipse);
	return idObj;
}

// dRx - 장축 길이, dRy - 중심에서 단축방향 거리
AcDbObjectId EntMaker::Ellipse(const AcGePoint3d& cpt, double dRx, double dRy, double dAngle)
{
	if (dRx==0.0)
		return AcDbObjectId::kNull;

	AcGeVector3d normal(0,0,1);
	GetZUcs(m_pDb, normal);

	AcGePoint3d pt;
	acutPolar(asDblArray(cpt), dAngle, dRx, asDblArray(pt));
	AcGeVector3d mAxis = pt - cpt;

	AcDbEllipse *pEllipse = new AcDbEllipse(cpt, normal, mAxis, dRy/dRx);
	pEllipse->setDatabaseDefaults(m_pDb);
	pEllipse->setLayer(m_idLayer);
	pEllipse->setLinetype(m_idLineType);
	pEllipse->setColorIndex(m_nColor);

	AcDbObjectId idObj;
	PostToDb(idObj, pEllipse);
	return idObj;
}

//-- by iknow... 2006.12.4 --// AcDbEllipse 동일 생성인수..
AcDbObjectId EntMaker::Ellipse(const AcGePoint3d& cpt, const AcGeVector3d& vNor, const AcGeVector3d& vMajor, 
							   double dRratio, double dSAng, double dEAng)
{
	AcDbEllipse *pEllipse = new AcDbEllipse(cpt, vNor, vMajor, dRratio, dSAng, dEAng);
	pEllipse->setDatabaseDefaults(m_pDb);
	pEllipse->setLayer(m_idLayer);
	pEllipse->setLinetype(m_idLineType);
	pEllipse->setColorIndex(m_nColor);

	AcDbObjectId idObj;
	PostToDb(idObj, pEllipse);
	return idObj;
}

AcDbObjectId EntMaker::Polyline(const AcGeVoidPointerArray& vertexArray, AcDb::Poly2dType polyType, 
								BOOL bIsClosed, double dWidth)
{
	int nLen = vertexArray.length();
	if (nLen<2)		
		return AcDbObjectId::kNull;

	AcDb2dPolyline *pPoly = new AcDb2dPolyline();
	pPoly->setDatabaseDefaults(m_pDb);
	pPoly->setDefaultStartWidth(dWidth);
	pPoly->setDefaultEndWidth(dWidth);
	pPoly->setLayer(m_idLayer);
	pPoly->setLinetype(m_idLineType);
	pPoly->setColorIndex(m_nColor);

	bIsClosed?pPoly->makeClosed():pPoly->makeOpen();
	for(int i=0;i<nLen;i++)
	{
		AcDb2dVertex* pVertex= (AcDb2dVertex*)vertexArray.at(i);
		pPoly->appendVertex(pVertex);
	}
	//-- by iknow... 2006.11.16 --//	convertToPolyType -> setPolyType() + *****Fit()
	pPoly->convertToPolyType(polyType);

	AcDbObjectId idObj;
	PostToDb(idObj, pPoly);
	return idObj;
}

// 가변인수 형
AcDbObjectId EntMaker::Polyline(BOOL bIsClosed, double dWidth, int nNum, AcGePoint3d pt, ...)
{
	AcGePoint3dArray Arr;

	va_list ap;
	va_start(ap, nNum);
	for(int i=0;i<nNum;i++)
		Arr.append(va_arg(ap, AcGePoint3d));
	va_end(ap);

	return Polyline(Arr, bIsClosed, dWidth);
}

AcDbObjectId EntMaker::Polyline(const AcGePoint3dArray& ptArray, BOOL bIsClosed, double dWidth)
{
	int nLen = ptArray.length();
	if (nLen<2)
		return AcDbObjectId::kNull;

	AcDbPolyline *pPoly = new AcDbPolyline;
	pPoly->setDatabaseDefaults(m_pDb);
	pPoly->setConstantWidth(dWidth);
	pPoly->setClosed((Adesk::Boolean)bIsClosed);
	pPoly->setLayer(m_idLayer);
	pPoly->setLinetype(m_idLineType);
	pPoly->setColorIndex(m_nColor);
	for(int i=0;i<nLen;i++)
		pPoly->addVertexAt(i, asPnt2d(asDblArray(ptArray.at(i))));

	AcDbObjectId idObj;
	PostToDb(idObj, pPoly);
	return idObj;
}

AcDbObjectId EntMaker::Polyline(const AcGePoint3dArray& ptArray, AcGeDoubleArray* pdBulgeArray, BOOL bIsClosed, double dWidth)
{
	int nLen = ptArray.length();
	if (nLen<2)
		return AcDbObjectId::kNull;

	AcDbPolyline *pPoly = new AcDbPolyline;
	pPoly->setDatabaseDefaults(m_pDb);
	pPoly->setConstantWidth(dWidth);
	pPoly->setClosed((Adesk::Boolean)bIsClosed);
	pPoly->setLayer(m_idLayer);
	pPoly->setLinetype(m_idLineType);
	pPoly->setColorIndex(m_nColor);

	for(int i=0;i<nLen;i++)
		pPoly->addVertexAt(i, asPnt2d(asDblArray(ptArray.at(i))));

	if (pdBulgeArray!=NULL)
	{
		for(int i=0;i<pdBulgeArray->length();i++)
			pPoly->setBulgeAt(i, pdBulgeArray->at(i));
	}

	AcDbObjectId idObj;
	PostToDb(idObj, pPoly);
	return idObj;
}

AcDbObjectId EntMaker::Solid(const AcGePoint3d& pt1, const AcGePoint3d& pt2, const AcGePoint3d& pt3)
{
	if (pt1==pt2||pt1==pt3||pt2==pt3)
		return AcDbObjectId::kNull;

	AcDbSolid *pSolid = new AcDbSolid(pt1, pt2, pt3);
	pSolid->setDatabaseDefaults(m_pDb);
	pSolid->setLayer(m_idLayer);
	pSolid->setLinetype(m_idLineType);
	pSolid->setColorIndex(m_nColor);

	AcDbObjectId idObj;
	PostToDb(idObj, pSolid);
	return idObj;
}

AcDbObjectId EntMaker::Text(const AcGePoint3d& ipt, LPCTSTR lpszText, AcDb::TextHorzMode hmode, AcDb::TextVertMode vmode)
{
	if (lpszText==NULL || _tcslen(lpszText)<1)
		return AcDbObjectId::kNull;

	AcDbText *pText = new AcDbText(ipt, lpszText, m_idTextStyle, m_dTextHeight, m_dTextAngle);
	pText->setDatabaseDefaults(m_pDb);
	pText->setWidthFactor(m_dTextWFactor);
	pText->setHorizontalMode(hmode);
	pText->setVerticalMode(vmode);
	pText->setAlignmentPoint(ipt);
	pText->setLayer(m_idLayer);
	pText->setLinetype(m_idLineType);
	pText->setColorIndex(m_nColor);

	AcDbObjectId idObj;
	PostToDb(idObj, pText);
	return idObj;
}


//AcDbRotatedDimension
// 연속작성을 위한 기능.. bpt 는 다음치수선 시작점으로 사용.. 
AcDbObjectId EntMaker::Dimension(AcGePoint3d& bpt, const AcGePoint3d& dpt, double dRotate, 
								 double dAng, double dDist, double dDimlineangle)
{
	ads_point apt1, apt2, apt3, apt4;
	acutPolar(asDblArray(bpt), dAng, dDist, apt1); //다음 점에 따른 임시 위치 설정

	//치수선의 진행 각도와 구해진 DimLine 각도가 예각이 아니면 DimLine각도가 
	//반대 방향이므로 이를 수정하여 원래의 방향으로 치수선이 생기도록 보정한다.
	if (fabs(dAng-dDimlineangle) > 0.5*PI && fabs(dAng-dDimlineangle) < 1.5*PI) 
	{
		dDimlineangle += PI;
		if (dDimlineangle > 2*PI) 
			dDimlineangle -= 2*PI;
	}
	//치수선의 각도에 맞게 거리 만큼 떨어진 임시 위치 지정..
	acutPolar(asDblArray(bpt), dDimlineangle, dDist, apt2); 

	double dTmp = dDimlineangle - 0.5*PI;
	if (dTmp < 0)
		dTmp += 2*PI;

	acutPolar(apt2, dTmp, dDist, apt3);	//보조선에 해당하는 선을 구성..
	acdbInters(asDblArray(bpt), apt1, apt2, apt3, 0, apt4);

	AcDbObjectId objId = Dimension(bpt, asPnt3d(apt4), dpt, dRotate);
	bpt = asPnt3d(apt4);
	return objId;
}

AcDbObjectId EntMaker::Dimension(const AcGePoint3d& bpt, const AcGePoint3d& npt, const AcGePoint3d& dpt, 
								 double dRotate)
{
	AcDbRotatedDimension *pDim = new AcDbRotatedDimension(dRotate, bpt, npt, dpt);
	pDim->setDatabaseDefaults(m_pDb);
	pDim->setLayer(m_idLayer);
	pDim->setLinetype(m_idLineType);
	pDim->setColorIndex(m_nColor);

	pDim->setDimensionStyle(m_idDimStyle);	//스타일 지정->현재스타일 아닐경우 차이값이 모두 재정의됨.
	pDim->setDimstyleData(m_idDimStyle);	//해당 스타일값을 적용 -> 재정의 없음.;
	if (m_bDimstyleOverride)
		pDim->setDimscale(m_dDimscale);

	AcDbObjectId idObj;
	PostToDb(idObj, pDim);
	return idObj;
}

//AcDbAlignedDimension
AcDbObjectId EntMaker::Dimension(AcGePoint3d& bpt, const AcGePoint3d& dpt,
								 double dAng, double dDist, double dDimlineangle)
{
	ads_point apt1, apt2, apt3, apt4;
	acutPolar(asDblArray(bpt), dAng, dDist, apt1); //다음 점에 따른 임시 위치 설정

	//치수선의 진행 각도와 구해진 DimLine 각도가 예각이 아니면 DimLine각도가 
	//반대 방향이므로 이를 수정하여 원래의 방향으로 치수선이 생기도록 보정한다.
	if (fabs(dAng-dDimlineangle) > 0.5*PI && fabs(dAng-dDimlineangle) < 1.5*PI) 
	{
		dDimlineangle += PI;
		if (dDimlineangle > 2*PI) 
			dDimlineangle -= 2*PI;
	}
	//치수선의 각도에 맞게 거리 만큼 떨어진 임시 위치 지정..
	acutPolar(asDblArray(bpt), dDimlineangle, dDist, apt2); 

	double dTmp = dDimlineangle - 0.5*PI;
	if (dTmp < 0)
		dTmp += 2*PI;

	acutPolar(apt2, dTmp, dDist, apt3);	//보조선에 해당하는 선을 구성..
	acdbInters(asDblArray(bpt), apt1, apt2, apt3, 0, apt4);

	AcDbObjectId objId = Dimension(bpt, asPnt3d(apt4), dpt);
	bpt = asPnt3d(apt4);
	return objId;
}

AcDbObjectId EntMaker::Dimension(const AcGePoint3d& bpt, const AcGePoint3d& npt, const AcGePoint3d& dpt)
{
	AcDbAlignedDimension *pDim = new AcDbAlignedDimension(bpt, npt, dpt);
	pDim->setDatabaseDefaults(m_pDb);
	pDim->setLayer(m_idLayer);
	pDim->setLinetype(m_idLineType);
	pDim->setColorIndex(m_nColor);

	pDim->setDimensionStyle(m_idDimStyle);	//스타일 지정->현재스타일 아닐경우 차이값이 모두 재정의됨.
	pDim->setDimstyleData(m_idDimStyle);	//해당 스타일값을 적용 -> 재정의 없음.;
	if (m_bDimstyleOverride)
		pDim->setDimscale(m_dDimscale);

	AcDbObjectId idObj;
	PostToDb(idObj, pDim);
	return idObj;
}

//////////////////////////////////////////////////////////////////////////

Acad::ErrorStatus EntMaker::PostToDb(AcDbObjectId& idObj, AcDbEntity* pEnt)
{
	if (pEnt==NULL)		return Acad::eNotApplicable;
	AcDbBlockTable*	pTbl = NULL;
	Acad::ErrorStatus es = m_pDb->getBlockTable(pTbl, AcDb::kForRead);
	if (es == Acad::eOk)
	{
		AcDbBlockTableRecord* pRec = NULL;
		es = pTbl->getAt(m_strBTR, pRec, AcDb::kForWrite);
		pTbl->close();
		if (es == Acad::eOk)
		{
			es = pRec->appendAcDbEntity(idObj, pEnt);
			pRec->close();
			pEnt->close();
			m_idArray.append(idObj);			
			if (es == Acad::eOk)	return es;
		}
	}
	delete pEnt;
	return es;
}

Acad::ErrorStatus EntMaker::PostToDb(AcDbEntity* pEnt)
{
	AcDbObjectId idObj;
	return PostToDb(idObj, pEnt);
}

//////////////////////////////////////////////////////////////////////////

void EntMaker::GetZUcs(const AcDbDatabase* pDb, AcGeVector3d& v)
{
	AcGeVector3d x = pDb->pucsxdir();
	AcGeVector3d y = pDb->pucsydir();
	v = x.crossProduct(y);
	v.normalize();
}

void EntMaker::GetArcInfo(const AcGePoint3d& pt1, const AcGePoint3d& pt2, const AcGePoint3d& pt3, AcGePoint3d& cpt, double& radius)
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

void EntMaker::GetExtents(ads_name ssname, AcDbExtents& rExtents)
{
	Adesk::Int32 nLen;
	if (acedSSLength(ssname, &nLen) != RTNORM) return;

	for (int i=0;i<nLen;i++)
	{
		ads_name ename;
		acedSSName(ssname, i, ename);
		AcDbObjectId id;
		acdbGetObjectId(id, ename);
		AcDbEntity* pEnt = NULL;
		if (acdbOpenAcDbEntity(pEnt, id, AcDb::kForRead)==Acad::eOk)
		{
			AcDbExtents ext;
			pEnt->getGeomExtents(ext);
			rExtents.addExt(ext);
			pEnt->close();
		}
	}
}

void EntMaker::GetExtents(const AcDbObjectIdArray& idArray, AcDbExtents& rExtents)
{
	int nLen = idArray.length();
	for (int i=0;i<nLen;i++)
	{
		AcDbEntity* pEnt = NULL;
		if (acdbOpenAcDbEntity(pEnt, idArray.at(i), AcDb::kForRead)==Acad::eOk)
		{
			AcDbExtents ext;
			pEnt->getGeomExtents(ext);
			rExtents.addExt(ext);
			pEnt->close();
		}
	}
}

void EntMaker::TransFormBy(ads_name ssname, AcGeMatrix3d& rMat)
{
	Adesk::Int32 nLen;
	if (acedSSLength(ssname, &nLen) != RTNORM) return;

	for (int i=0;i<nLen;i++)
	{
		ads_name ename;
		acedSSName(ssname, i, ename);
		AcDbObjectId id;
		acdbGetObjectId(id, ename);
		AcDbEntity* pEnt = NULL;
		if (acdbOpenAcDbEntity(pEnt, id, AcDb::kForWrite)==Acad::eOk)
		{
			pEnt->transformBy(rMat);
			pEnt->close();
		}
	}
}

void EntMaker::TransFormBy(const AcDbObjectIdArray& idArray, AcGeMatrix3d& rMat)
{
	int nLen = idArray.length();
	for (int i=0;i<nLen;i++)
	{
		AcDbEntity* pEnt = NULL;
		if (acdbOpenAcDbEntity(pEnt, idArray.at(i), AcDb::kForWrite)==Acad::eOk)
		{
			pEnt->transformBy(rMat);
			pEnt->close();
		}
	}
}


