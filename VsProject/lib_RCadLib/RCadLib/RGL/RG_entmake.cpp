#include "stdafx.h"

//----------------------------------------------------------------
//---- 현재의 (paper space/model space)를 open한다.
//----------------------------------------------------------------
AcDbBlockTableRecord* rg_OpenCurSpaceBlock(AcDb::OpenMode mode, AcDbDatabase* pTargetDB)
{
	AcDbBlockTableRecord* blkRec;
	
	if(!pTargetDB) pTargetDB = acdbCurDwg();
	if(!pTargetDB) return NULL;

    Acad::ErrorStatus es = acdbOpenObject(blkRec, pTargetDB->currentSpaceId(), mode);
    if (es != Acad::eOk)
        return NULL;
    else
        return blkRec;
}

//----------------------------------------------------------------
//---- pEnt를 현재의 (paper space/model space)에 Add한다.
//----------------------------------------------------------------
AcDbObjectId rg_AppendCurSpace(AcDbEntity* pEnt, AcDbDatabase* pTargetDB)
{
    ASSERT(pEnt != NULL);

    AcDbBlockTableRecord* blkRec = rg_OpenCurSpaceBlock(AcDb::kForWrite, pTargetDB);
	ASSERT(blkRec != NULL);
    if (blkRec == NULL)
		return NULL;

	AcDbObjectId entId;
	blkRec->appendAcDbEntity(entId, pEnt);
    blkRec->close();

    return entId;
}

//----------------------------------------------------------------
//--- 지정하는 외부Dwg 화일을 block으로 Add한다.
//----------------------------------------------------------------
AcDbObjectId rg_AppendBlockTable(LPCTSTR lpsDwgFile, LPCTSTR lpsBlkName, AcDbDatabase* pTargetDB)
{
	AcDbObjectId blkId;

	if(!pTargetDB) pTargetDB = acdbCurDwg();
	if(!pTargetDB) return NULL;

	AcDbDatabase* pDwg = new AcDbDatabase(false, true);

	if (pDwg->readDwgFile(lpsDwgFile) == Acad::eOk){
		pTargetDB->insert(blkId, lpsBlkName, pDwg, true);
	}
	
	delete pDwg;

	AcDbBlockTableRecord* pBTR = (AcDbBlockTableRecord*)rg_OpenObject(blkId, true, false);
	if(pBTR){
		pBTR->setBlockInsertUnits(pDwg->insunits());
		pBTR->close();
	}

	return blkId;
}

//////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////

//----------------------------------------------------------------
// 라인을 생성한다.
//----------------------------------------------------------------
AcDbEntity* rg_CreateLine(AcGePoint3d startPt, AcGePoint3d endPt, CString sLayer, int iColor, CString sLType, double dLTScale)
{
	if (startPt==endPt)
		return NULL;

	AcDbLine* pLine = new AcDbLine;
	pLine->setStartPoint(startPt);
	pLine->setEndPoint(endPt);

	rg_SetEntity(pLine, sLayer, iColor, sLType, dLTScale);
	
	return pLine;
}

//----------------------------------------------------------------
// 원호를 생성한다.
//----------------------------------------------------------------
AcDbEntity* rg_CreateArc(AcGePoint3d cenPt, double radius, double rstAngle, double redAngle, 
								 CString sLayer, int iColor, CString sLType, double dLTScale)
{
	AcDbArc* pArc = new AcDbArc;
	pArc->setCenter(cenPt);
	pArc->setRadius(radius);
	pArc->setStartAngle(rstAngle);
	pArc->setEndAngle(redAngle);
	
	rg_SetEntity(pArc, sLayer, iColor, sLType, dLTScale);

	return pArc;
}

//----------------------------------------------------------------
// 원을 생성한다.
//----------------------------------------------------------------
AcDbEntity* rg_CreateCircle(AcGePoint3d cenPt, double radius, CString sLayer, int iColor, CString sLType, double dLTScale)
{
    AcDbCircle* pCircle = new AcDbCircle;
    pCircle->setCenter(cenPt);
    pCircle->setRadius(radius);

	rg_SetEntity(pCircle, sLayer, iColor, sLType, dLTScale);

	return pCircle;
}

//----------------------------------------------------------------
// 문자열을 생성한다.
//----------------------------------------------------------------
AcDbEntity* rg_CreateText(LPCTSTR lpText, AcGePoint3d pt, double Height, int adjust, double angle, 
								  LPCTSTR lpStyle, double wFactor, 
								  CString sLayer, int iColor)
{
    AcDbText* pText = new AcDbText;

	AcDbObjectId styleID = rg_GetSymbolObjectId(_T("TEXTSTYLE"), lpStyle);
	if (!styleID.isNull())
		pText->setTextStyle(styleID);

    pText->setTextString(lpText);
    pText->setPosition(pt);
    pText->setHeight(Height);
    pText->setRotation(angle);
	pText->setWidthFactor(wFactor);

	switch(adjust%3){
		case 1:  //--- Left
			pText->setHorizontalMode(AcDb::kTextLeft);
			break;
		case 2:  //--- Center
			pText->setHorizontalMode(AcDb::kTextCenter);
			break;
		case 0:  //--- Right
			pText->setHorizontalMode(AcDb::kTextRight);
			break;
	}
	if (adjust>6)		//--- Upper
		pText->setVerticalMode(AcDb::kTextTop);
	else if (adjust>3)  //--- Upper
		pText->setVerticalMode(AcDb::kTextVertMid);
	else
		pText->setVerticalMode(AcDb::kTextBottom);

	pText->setAlignmentPoint(pt);

	rg_SetEntity(pText, sLayer, iColor);
	
	return pText;
}

//----------------------------------------------------------------
// 점을 작성한다.
//----------------------------------------------------------------
AcDbObjectId rg_MakePoint(AcGePoint3d p0, CString sLayer, int iColor, AcDbDatabase* pTargetDB)
{
	AcDbPoint* pEnt = new AcDbPoint;
	pEnt->setPosition(p0);
	
	rg_SetEntity(pEnt, sLayer, iColor);
	
	if(!pTargetDB) pTargetDB = acdbCurDwg();

	AcDbObjectId entId = rg_AppendCurSpace(pEnt, pTargetDB);
	if (!entId){
		delete pEnt;
		return NULL;
	}
	pEnt->close();

	return entId;
}

//----------------------------------------------------------------
// 라인을 작성한다.
//----------------------------------------------------------------
AcDbObjectId rg_MakeLine(AcGePoint3d startPt, AcGePoint3d endPt, CString sLayer, int iColor, CString sLType, double dLTScale, AcDbDatabase* pTargetDB)
{
	AcDbEntity* pLine = rg_CreateLine(startPt, endPt , sLayer, iColor, sLType, dLTScale);
	if (!pLine)	return NULL;

	if(!pTargetDB) pTargetDB = acdbCurDwg();

	AcDbObjectId entId = rg_AppendCurSpace(pLine, pTargetDB);
	if (!entId){
		delete pLine;
		return NULL;
	}
	pLine->close();

	return entId;
}

//----------------------------------------------------------------
// 원호를 작성한다. (중심점, 반지름, 시작각, 끝각)
//----------------------------------------------------------------
AcDbObjectId rg_MakeArc(AcGePoint3d cenPt, double radius, double rstAngle, double redAngle, 
								CString sLayer, int iColor, CString sLType, double dLTScale, AcDbDatabase* pTargetDB)
{
	AcDbEntity* pArc = rg_CreateArc(cenPt, radius, rstAngle, redAngle, sLayer, iColor, sLType, dLTScale);
	if (!pArc)
		return NULL;

	if(!pTargetDB) pTargetDB = acdbCurDwg();

	AcDbObjectId entId = rg_AppendCurSpace(pArc, pTargetDB);
	if (!entId){
		delete pArc;
		return NULL;
	}
	pArc->close();

	return entId;
}

//----------------------------------------------------------------
// 원호를 작성한다. (중심점, 시작점, 끝점)
//----------------------------------------------------------------
AcDbObjectId rg_MakeArc(AcGePoint3d cenPt, AcGePoint3d startPt, AcGePoint3d endPt, 
								CString sLayer, int iColor, CString sLType, double dLTScale, AcDbDatabase* pTargetDB)
{
	cenPt.distanceTo(startPt);
	
	double rad = cenPt.distanceTo(startPt);
	double ang1 = rg_angle(cenPt, startPt);
	double ang2 = rg_angle(cenPt, endPt);

	return rg_MakeArc(cenPt, rad, ang1, ang2, sLayer, iColor, sLType, dLTScale, pTargetDB);
}

//----------------------------------------------------------------
// 세점을 지나는 원호를 작성한다. (시계 반대방향)
//----------------------------------------------------------------
AcDbObjectId rg_MakeArc3p(AcGePoint3d p1, AcGePoint3d p2, AcGePoint3d p3, 
								  CString sLayer, int iColor, CString sLType, double dLTScale, AcDbDatabase* pTargetDB)
{
	AcGePoint3d pcen;
	rg_getArcCenter(p1, p2, p3, pcen);

	return rg_MakeArc(pcen, p1, p3, sLayer, iColor, sLType, dLTScale, pTargetDB);
}

//----------------------------------------------------------------
// 원을 작성한다.
//----------------------------------------------------------------
AcDbObjectId rg_MakeCircle(AcGePoint3d cenPt, double radius,
						CString sLayer, int iColor, CString sLType, double dLTScale, AcDbDatabase* pTargetDB)
{
	AcDbEntity* pCircle = rg_CreateCircle(cenPt, radius, sLayer, iColor, sLType, dLTScale);
	if (!pCircle)
		return NULL;
	
	if(!pTargetDB) pTargetDB = acdbCurDwg();

	AcDbObjectId entId = rg_AppendCurSpace(pCircle, pTargetDB);
	if (!entId){
		delete pCircle;
		return NULL;
	}
	pCircle->close();

	return entId;
}

//----------------------------------------------------------------
// Bulge가 있는 Polyline을 작성한다.
//----------------------------------------------------------------
AcDbObjectId rg_MakePLine(AcGePoint3dArray& apt, RgDoubleArray& bulge, BOOL bClose, double rWidth,
								  CString sLayer, int iColor, CString sLType, double dLTScale, AcDbDatabase* pTargetDB)
{
	int iCNT = apt.length();
	if (iCNT<2)
		return NULL;
	
    AcDbPolyline* pline = new AcDbPolyline(iCNT);

    for (int in=0; in<iCNT; in++)
	{
		pline->addVertexAt(in, AcGePoint2d(apt[in].x, apt[in].y), bulge.IsValid(in) ? bulge[in] : 0);
	}

    pline->setElevation(apt[0].z);
    pline->setClosed(bClose);
    pline->setConstantWidth(rWidth);

	rg_SetEntity(pline, sLayer, iColor, sLType, dLTScale);

	if(!pTargetDB) pTargetDB = acdbCurDwg();

	AcDbObjectId entId = rg_AppendCurSpace(pline, pTargetDB);
	if (!entId){
		delete pline;
		return NULL;
	}
	pline->close();

	return entId;
}

//----------------------------------------------------------------
// Bulge가 없는 Polyline을 작성한다.
//----------------------------------------------------------------
AcDbObjectId rg_MakePLine(AcGePoint3dArray& apt, BOOL bClose, double rWidth,
						  CString sLayer, int iColor, CString sLType, double dLTScale, AcDbDatabase* pTargetDB)
{
	RgDoubleArray bulge;
	for (int in=0; in<apt.length(); in++)
		bulge.Append(0);

	return rg_MakePLine(apt, bulge, bClose, rWidth, sLayer, iColor, sLType, dLTScale, pTargetDB);
}

//----------------------------------------------------------------
// 폭이 있는 Polyline을 작성한다. (Bulge가 있는)
//----------------------------------------------------------------
AcDbObjectId rg_MakePLineW(AcGePoint3dArray& apt, RgDoubleArray& bulge, 
						   BOOL bClose, double startW, double endW,
						   CString sLayer, int iColor, CString sLType, double dLTScale, AcDbDatabase* pTargetDB)
{
	int iCNT = apt.length();
	if (iCNT<2) return NULL;

    AcDbPolyline* pline = new AcDbPolyline(iCNT);

    for (int in=0; in<iCNT; in++)
	{
		pline->addVertexAt(in, AcGePoint2d(apt[in].x, apt[in].y), bulge.IsValid(in) ? bulge[in] : 0, startW, endW);
	}

    pline->setElevation(apt[0].z);
    pline->setClosed(bClose);

	rg_SetEntity(pline, sLayer, iColor, sLType, dLTScale);

	if(!pTargetDB) pTargetDB = acdbCurDwg();

	AcDbObjectId entId = rg_AppendCurSpace(pline, pTargetDB);
	if (!entId){
		delete pline;
		return NULL;
	}
	pline->close();

	return entId;
}

//----------------------------------------------------------------
// 폭이 없는 Polyline을 작성한다. (Bulge가 없는)
//----------------------------------------------------------------
AcDbObjectId rg_MakePLineW(AcGePoint3dArray& apt, BOOL bClose, double startW, double endW,
								   CString sLayer, int iColor, CString sLType, double dLTScale, AcDbDatabase* pTargetDB)
{
	RgDoubleArray bulge;
	for (int in=0; in<apt.length(); in++)
		bulge.Append(0);

	return rg_MakePLineW(apt, bulge, bClose, startW, endW, sLayer, iColor, sLType, dLTScale, pTargetDB);
}

//----------------------------------------------------------------
// 3d Polyline을 작성한다.
//----------------------------------------------------------------
AcDbObjectId rg_Make3dPLine(AcGePoint3dArray& apt, BOOL bClose,
							CString sLayer, int iColor, CString sLType, double dLTScale, AcDbDatabase* pTargetDB)
{	if (apt.length()<2)
		return NULL;

    AcDb3dPolyline* pline = new AcDb3dPolyline(AcDb::k3dSimplePoly, apt, bClose);

	rg_SetEntity(pline, sLayer, iColor, sLType, dLTScale);

	if(!pTargetDB) pTargetDB = acdbCurDwg();

	AcDbObjectId entId = rg_AppendCurSpace(pline, pTargetDB);
	if (!entId){
		delete pline;
		return NULL;
	}
	pline->close();

	return entId;
}

//----------------------------------------------------------------
// Polyline을 이용하여 타원을 작성한다.
//----------------------------------------------------------------
AcDbObjectId rg_MakeDonut(AcGePoint3d p0, double rDia,
						  CString sLayer, int iColor, CString sLType, double dLTScale, AcDbDatabase* pTargetDB)
{
	AcGePoint3d pa1,pa2;
	pa1.set(p0.x - rDia/2.0, p0.y, 0.0);
	pa2.set(p0.x + rDia/2.0, p0.y, 0.0);

	AcGePoint3dArray apt;
	RgDoubleArray bulge;
	apt.append(pa1);  bulge.Append(-1);
	apt.append(pa2);  bulge.Append(-1);
	apt.append(pa1);  bulge.Append(0);

	return rg_MakePLine(apt, bulge, false, rDia, 
					sLayer, iColor, sLType, dLTScale, pTargetDB);
}

//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbObjectId rg_MakeSolid(AcGePoint3d pt0, AcGePoint3d pt1, AcGePoint3d pt2, AcGePoint3d pt3,
					CString sLayer, int iColor, CString sLType, double dLTScale, AcDbDatabase* pTargetDB)
{
	AcDbSolid* pSolid = new AcDbSolid;
	pSolid->setPointAt(0, pt0);
	pSolid->setPointAt(1, pt1);
	pSolid->setPointAt(2, pt2);
	pSolid->setPointAt(3, pt3);

	rg_SetEntity(pSolid, sLayer, iColor, sLType, dLTScale);
	
	if(!pTargetDB) pTargetDB = acdbCurDwg();

	AcDbObjectId entId = rg_AppendCurSpace(pSolid, pTargetDB);
	if (!entId){
		delete pSolid;
		return NULL;
	}

	pSolid->close();

	return entId;
}

//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbObjectId rg_MakeSolid(AcGePoint3dArray& apt,
				 CString sLayer, int iColor, CString sLType, double dLTScale, AcDbDatabase* pTargetDB)
{
	AcDbSolid* pSolid = new AcDbSolid;
	for (int in=0; in<apt.length(); in++)
		pSolid->setPointAt(in, apt[in]);

	rg_SetEntity(pSolid, sLayer, iColor, sLType, dLTScale);

	if(!pTargetDB) pTargetDB = acdbCurDwg();

	AcDbObjectId entId = rg_AppendCurSpace(pSolid, acdbCurDwg());
	if (!entId){
		delete pSolid;
		return NULL;
	}
	pSolid->close();

	return entId;
}

//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbObjectIdArray rg_MakeSolidCircle(AcGePoint3d pcen, double radius,
					  CString sLayer, int iColor, CString sLType, double dLTScale, AcDbDatabase* pTargetDB)
{
	AcGePoint3d pt1, pt2, pt3, pt4;
	AcDbObjectIdArray entarr;
	AcGePoint3dArray ptr;
	int in = 0, index = 0;
	double ang = M_PI/2.;

	AcDbSolid* pSolid = new AcDbSolid;

	for(in=0; in<=18; in++)
	{
		ptr.removeAll();

		pt1 = rg_polar(pcen, ang, radius);
		pt2 = rg_polar(pcen, ang+M_PI, radius);
		pt3 = rg_polar(pcen, ang-(M_PI*2)/36., radius);
		pt4 = rg_polar(pcen, ang+M_PI-(M_PI*2)/36., radius);
		ptr.append(pt1);
		ptr.append(pt2);
		ptr.append(pt3);
		ptr.append(pt4);

		entarr.append(rg_MakeSolid(ptr, sLayer, iColor, sLType, dLTScale));

		ang -= (M_PI*2)/36.;
	}

	return entarr;
}

//----------------------------------------------------------------
// 문자열을 작성한다.
//----------------------------------------------------------------
AcDbObjectId rg_MakeText(LPCTSTR lpText, AcGePoint3d pt, double Height, 
						 int adjust, double angle, LPCTSTR lpStyle, double wFactor,
						 CString sLayer, int iColor, AcDbDatabase* pTargetDB)
{
	AcDbEntity* pText = rg_CreateText(lpText, pt, Height, 
							adjust, angle, lpStyle, wFactor,
							sLayer, iColor);
	if (!pText)
		return NULL;

	if(!pTargetDB) pTargetDB = acdbCurDwg();

	AcDbObjectId entId = rg_AppendCurSpace(pText, pTargetDB);
	if (!entId){
		delete pText;
		return NULL;
	}
	pText->close();

	return entId;
}

//----------------------------------------------------------------
// 블럭을 작성한다. 
//----------------------------------------------------------------
AcDbObjectId rg_MakeBlock(LPCTSTR lpsDwgFile, LPCTSTR lpsBlkName, AcGePoint3d p0, 
						  double rAngle, double rScaleX, double rScaleY,
						  CString sLayer, int iColor, AcDbDatabase* pTargetDB)
{
	if(!pTargetDB) pTargetDB = acdbCurDwg();

	if (lpsDwgFile && !rg_GetSymbolObjectId(pTargetDB, _T("BLOCK"), lpsBlkName)) //--- 외부블럭을 만든다.
		rg_AppendBlockTable(lpsDwgFile, lpsBlkName, pTargetDB);

	AcDbObjectId blockId = rg_GetSymbolObjectId(pTargetDB, _T("BLOCK"), lpsBlkName);
	if (!blockId)
		return NULL;

	return rg_MakeBlock(blockId, p0, rAngle, rScaleX, rScaleY, sLayer, iColor, pTargetDB);
}

//----------------------------------------------------------------
// 블럭을 작성한다. 
//----------------------------------------------------------------
AcDbObjectId rg_MakeBlock(AcDbObjectId blockId, AcGePoint3d p0, double rAngle, 
						  double rScaleX, double rScaleY,
						  CString sLayer, int iColor, AcDbDatabase* pTargetDB)
{
    AcDbBlockReference* blkRef = new AcDbBlockReference;
	
	if (blkRef->setBlockTableRecord(blockId)!=Acad::eOk){
        delete blkRef;
		return NULL;
	}

	blkRef->setPosition(p0);
	blkRef->setRotation(rAngle);

	AcGeScale3d scale(rScaleX, rScaleY, (rScaleX==rScaleY ? rScaleX : 1));
	blkRef->setScaleFactors(scale);

	rg_SetEntity(blkRef, sLayer, iColor);

	if(!pTargetDB) pTargetDB = acdbCurDwg();

	AcDbObjectId entId = rg_AppendCurSpace(blkRef, pTargetDB);
	if (!entId){
		delete blkRef;
		return NULL;
	}
	blkRef->close();
	
	return entId;
}
