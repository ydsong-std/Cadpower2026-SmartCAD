
#include "stdafx.h"
#include "utility.h"
#include "dbpl.h"


///////////////////////////////////////////////////////////////////////
Acad::ErrorStatus
defineNewAnonymousBlock(AcDbBlockTableRecord*& newBlkRec,
						AcDbObjectId& newBlkRecId) 
{
	AcDbDatabase *pDb = acdbCurDwg();

	Acad::ErrorStatus es;
	AcDbBlockTable* pBlockTable;
	es = pDb->getBlockTable(pBlockTable, AcDb::kForWrite);
	ASSERT(es == Acad::eOk);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..defineNewAnonymousBlock : %d"), acadErrorStatusText(es));	
		return(es);
	}
	
	newBlkRec = new AcDbBlockTableRecord;
	newBlkRec->setPathName(_T(""));	

	es = newBlkRec->setName(_T("*U"));	
	if (es == Acad::eOk)
		es = pBlockTable->add(newBlkRecId, newBlkRec);

	if (es != Acad::eOk) {
		acrx_abort(_T("Error..defineNewAnonymousBlock : %d"), acadErrorStatusText(es));	
		delete newBlkRec;
		newBlkRec = NULL;
	}
	pBlockTable->close();
	return(es);

}
////////////////////////////////////////////////////////////////////////////
Acad::ErrorStatus
addToModelSpaceAndClose(AcDbEntity* newEnt)
{
	ASSERT(newEnt != NULL);
	Acad::ErrorStatus es;

	/*
	AcDbBlockTable *pBlockTable;
    acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead);

    AcDbBlockTableRecord *pBlockTableRecord;
    pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord, AcDb::kForWrite);
    pBlockTable->close();

    AcDbObjectId objectId;
    pBlockTableRecord->appendAcDbEntity(objectId, newEnt);

    pBlockTableRecord->close();
    newEnt->close();
	*/

	AcDbDatabase *pDb = acdbCurDwg();
	AcDbBlockTable* pBlockTable;
	es = pDb->getBlockTable(pBlockTable, AcDb::kForRead);
	ASSERT(es == Acad::eOk);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..addToModelSpaceAndClose-1 : %d"), acadErrorStatusText(es));	
		return(es);
	}
	AcDbBlockTableRecord* pBlockTableRecord;
	es = pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord, AcDb::kForWrite);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..addToModelSpaceAndClose-2 : %d"), acadErrorStatusText(es));	
		return(es);
	}
	pBlockTable->close();

	///////////
	ASSERT(pBlockTableRecord != NULL);
	if (pBlockTableRecord == NULL) return(Acad::eInvalidInput);

	// append new entity to model space block
	AcDbObjectId objId;
	es = pBlockTableRecord->appendAcDbEntity(objId, newEnt);
	if (es != Acad::eOk) {
		ads_printf(_T("\nERROR: Could not append entity to ModelSpace."));
		acrx_abort(_T("Error..addToModelSpaceAndClose-3 : %d"), acadErrorStatusText(es));	
	}
	pBlockTableRecord->close();
	newEnt->close();

	return(es);
}
///////////////////////////////////////////////////////////////////////////
void arxPolar0(const AcGePoint3d pt, 
			   const double angle, 
			   const double dist, 
			   AcGePoint3d& rpt)
{
	ads_point tpt;

	ads_polar(asDblArray(pt), angle, dist, tpt);
	tpt[X] = RoundDn(tpt[X], 6);
	tpt[Y] = RoundDn(tpt[Y], 6);
	tpt[Z] = RoundDn(tpt[Z], 6);

	rpt = asPnt3d(tpt);

}
//************************************************************************
//----------------------------------------------------------------
// Line 엔티티를 생성하여 pBlockTableRecord에 Append시킨다.
//----------------------------------------------------------------
Acad::ErrorStatus
BlockMakeLine(AcDbBlockTableRecord*& pBlockTableRecord,
			  const AcGePoint3d spt,
			  const AcGePoint3d ept,
			  const Adesk::UInt16 nColor)
{
	
	Acad::ErrorStatus es;
	AcDbDatabase *pDb = acdbCurDwg();

	AcDbObjectId layerId;
	layerId = pDb->clayer();
	AcDbLayerTableRecord* pLayerRecord;
	es = acdbOpenObject(pLayerRecord, layerId, AcDb::kForRead);
	if (es != Acad::eOk) return es;
	AcCmColor color = pLayerRecord->color();
	pLayerRecord->close();
	int bycolor = color.colorIndex();

	AcDbLine* pLine = new AcDbLine;
	if (pLine == NULL) return Acad::eOutOfMemory;
	
	AcGeVector3d normal;
	AcGeVector3d x = pDb->pucsxdir();
    AcGeVector3d y = pDb->pucsydir();
    normal = x.crossProduct(y);
    normal.normalize();
	pLine->setNormal(normal);

	pLine->setDatabaseDefaults(pDb);
	pLine->setNormal(normal);
	pLine->setStartPoint(spt);
	pLine->setEndPoint(ept);
	if (nColor != 256 && nColor != bycolor) pLine->setColorIndex(nColor);
	
	AcDbObjectId lineId;
	es = pBlockTableRecord->appendAcDbEntity(lineId, pLine);
	if (es != Acad::eOk) {
		delete pLine;
		acrx_abort(_T("Error..BlockMakeLine : %d"), acadErrorStatusText(es));	
		return es;
	}

	es = pLine->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..BlockMakeLine : %d"), acadErrorStatusText(es));	
	}

	return es;
}


//***********************************************************************
//----------------------------------------------------------------
// Polyline 엔티티를 생성하여 pBlockTableRecord에 Append시킨다.
//----------------------------------------------------------------
Acad::ErrorStatus
BlockMakePolyline(AcDbBlockTableRecord*& pBlockTableRecord,
				  const AcGePoint2dArray& vertex, 
				  const Adesk::Boolean bClosed,
				  const double width,
				  const double thick,
				  const double elev,
				  const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbDatabase *pDb = acdbCurDwg();

	AcDbObjectId layerId;
	layerId = pDb->clayer();
	AcDbLayerTableRecord* pLayerRecord;
	es = acdbOpenObject(pLayerRecord, layerId, AcDb::kForRead);
	if (es != Acad::eOk) return es;
	AcCmColor color = pLayerRecord->color();
	pLayerRecord->close();
	int bycolor = color.colorIndex();

	AcDbPolyline* pPoly = new AcDbPolyline((unsigned int)vertex.length());
	if (pPoly == NULL) return Acad::eOutOfMemory;
	
	pPoly->setDatabaseDefaults(pDb);
	if (nColor != 256 && nColor != bycolor) pPoly->setColorIndex(nColor);
		
	for(unsigned int i = 0;i < (unsigned int)vertex.length();i++) 
		pPoly->addVertexAt(i, vertex[i]);	

	pPoly->setConstantWidth(width);
	pPoly->setThickness(thick);
	pPoly->setElevation(elev);
	pPoly->setClosed(bClosed);
	
	AcDbObjectId polyId;
	es = pBlockTableRecord->appendAcDbEntity(polyId, pPoly);
	if (es != Acad::eOk) {
		delete pPoly;
		acrx_abort(_T("Error..BlockMakePolyline : %d"), acadErrorStatusText(es));	
		return es;
	}

	es = pPoly->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..BlockMakePolyline : %d"), acadErrorStatusText(es));	
	}

	return es;

}
//----------------------------------------------------------------
// 문자(Text) 엔티티를 생성하여 pBlockTableRecord에 Append시킨다.
//----------------------------------------------------------------
Acad::ErrorStatus
BlockMakeText(AcDbBlockTableRecord*& pBlockTableRecord,
			  CString csString,
			  const AcGePoint3d bpt,
			  const double height,
			  const double ang,
			  const AcDb::TextHorzMode hMode,
			  const AcDb::TextVertMode vMode,
			  const Adesk::UInt16 nColor)
{

	Acad::ErrorStatus es;
	AcDbDatabase *pDb = acdbCurDwg();

	AcDbObjectId layerId;
	layerId = pDb->clayer();
	AcDbLayerTableRecord* pLayerRecord;
	es = acdbOpenObject(pLayerRecord, layerId, AcDb::kForRead);
	if (es != Acad::eOk) return es;
	AcCmColor color = pLayerRecord->color();
	pLayerRecord->close();
	int bycolor = color.colorIndex();

	AcDbObjectId styleId = pDb->textstyle();

	AcDbText* pText = new AcDbText;
	if (pText == NULL) return Acad::eOutOfMemory;
	pText->setDatabaseDefaults(pDb);
	pText->setTextStyle(styleId);
	pText->setTextString(csString.GetBuffer(csString.GetLength()));		
	pText->setHeight(height);
	pText->setRotation(ang);
	if (nColor != 256 && nColor != bycolor) pText->setColorIndex(nColor);

	pText->setHorizontalMode(hMode);
	pText->setVerticalMode(vMode);
	pText->setAlignmentPoint(bpt);
	if (vMode != AcDb::kTextBase) pText->setPosition(bpt);

	AcGeMatrix3d m;
	AcGeVector3d x = pDb->ucsxdir();
	AcGeVector3d y = pDb->ucsydir();
	AcGeVector3d z = x.crossProduct(y);
	m.setCoordSystem(pDb->ucsorg(), x, y, z);
	pText->transformBy(m);

	AcDbObjectId textId;
	es = pBlockTableRecord->appendAcDbEntity(textId, pText);
	if (es != Acad::eOk) {
		delete pText;
		acrx_abort(_T("Error..BlockMakeText : %d"), acadErrorStatusText(es));	
		return es;
	}
	
	es = pText->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..BlockMakeText : %d"), acadErrorStatusText(es));	
	}

	return es;

}

//----------------------------------------------------------------
// Point 엔티티를 생성하여 pBlockTableRecord에 Append시킨다.
//----------------------------------------------------------------
Acad::ErrorStatus
BlockMakePoint(AcDbBlockTableRecord*& pBlockTableRecord,
			   const AcGePoint3d pt,
			   const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbDatabase *pDb = acdbCurDwg();

	AcDbObjectId layerId;
	layerId = pDb->clayer();
	AcDbLayerTableRecord* pLayerRecord;
	es = acdbOpenObject(pLayerRecord, layerId, AcDb::kForRead);
	if (es != Acad::eOk) return es;
	AcCmColor color = pLayerRecord->color();
	pLayerRecord->close();
	int bycolor = color.colorIndex();

	AcDbPoint* pPoint = new AcDbPoint;
	if (pPoint == NULL)	return Acad::eOutOfMemory;
	
	AcGeVector3d normal;
	AcGeVector3d x = pDb->pucsxdir();
    AcGeVector3d y = pDb->pucsydir();
    normal = x.crossProduct(y);
    normal.normalize();
	pPoint->setNormal(normal);

	pPoint->setDatabaseDefaults(pDb);
	pPoint->setNormal(normal);
	pPoint->setPosition(pt);
	if (nColor != 256 && nColor != bycolor) pPoint->setColorIndex(nColor);

	AcDbObjectId ptId;
	es = pBlockTableRecord->appendAcDbEntity(ptId, pPoint);
	if (es != Acad::eOk) {
		delete pPoint;
		acrx_abort(_T("Error..BlockMakePoint : %d"), acadErrorStatusText(es));	
		return es;
	}

	es = pPoint->close();
	if (es != Acad::eOk) {
		delete pPoint;
		acrx_abort(_T("Error..BlockMakePoint : %d"), acadErrorStatusText(es));	
	}

	return es;

}

//----------------------------------------------------------------
// Solid 엔티티를 생성하여 pBlockTableRecord에 Append시킨다.
//----------------------------------------------------------------
Acad::ErrorStatus
BlockMakeSolid(AcDbBlockTableRecord*& pBlockTableRecord,
			   const AcGePoint2dArray& vertex,
			   const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbDatabase *pDb = acdbCurDwg();

	AcDbObjectId layerId;
	layerId = pDb->clayer();
	AcDbLayerTableRecord* pLayerRecord;
	es = acdbOpenObject(pLayerRecord, layerId, AcDb::kForRead);
	if (es != Acad::eOk) return es;
	AcCmColor color = pLayerRecord->color();
	pLayerRecord->close();
	int bycolor = color.colorIndex();

	AcDbSolid* pSolid = new AcDbSolid;
	if (pSolid == NULL) return Acad::eOutOfMemory;

	pSolid->setDatabaseDefaults(pDb);
	
	AcGeVector3d normal;
	AcGeVector3d x = pDb->pucsxdir();
    AcGeVector3d y = pDb->pucsydir();
    normal = x.crossProduct(y);
    normal.normalize();
	pSolid->setNormal(normal);

	AcGePoint3d pt; 
	for(unsigned int i = 0; i < (unsigned int)vertex.length(); i++) { 
		pt.x = vertex[i].x;
		pt.y = vertex[i].y;
		pt.z = 0.0;
		pSolid->setPointAt(i, pt);
	}
	pSolid->setThickness(0);
	if (nColor != 256 && nColor != bycolor) pSolid->setColorIndex(nColor);

	AcDbObjectId solidId;
	es = pBlockTableRecord->appendAcDbEntity(solidId, pSolid);
	if (es != Acad::eOk) {
		delete pSolid;
		acrx_abort(_T("Error..BlockMakeSolid : %d"), acadErrorStatusText(es));	
		return es;
	}

	es = pSolid->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..BlockMakeSolid : %d"), acadErrorStatusText(es));	
	}

	return es;

}

//************************************************************************
//----------------------------------------------------------------
// Circle 엔티티를 생성하여 pBlockTableRecord에 Append시킨다.
//----------------------------------------------------------------
Acad::ErrorStatus
BlockMakeCircle(AcDbBlockTableRecord*& pBlockTableRecord,
				const AcGePoint3d cpt,
				const double radius,
				const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbDatabase *pDb = acdbCurDwg();

	AcDbObjectId layerId;
	layerId = pDb->clayer();
	AcDbLayerTableRecord* pLayerRecord;
	es = acdbOpenObject(pLayerRecord, layerId, AcDb::kForRead);
	if (es != Acad::eOk) return es;
	AcCmColor color = pLayerRecord->color();
	pLayerRecord->close();
	int bycolor = color.colorIndex();

	AcDbCircle* pCircle = new AcDbCircle;
	if (pCircle == NULL) return Acad::eOutOfMemory;
	
	pCircle->setDatabaseDefaults(pDb);

	AcGeVector3d normal;
	AcGeVector3d x = pDb->pucsxdir();
    AcGeVector3d y = pDb->pucsydir();
    normal = x.crossProduct(y);
    normal.normalize();
	pCircle->setNormal(normal);

	pCircle->setCenter(cpt);
	pCircle->setRadius(radius);
	if (nColor != 256 && nColor != bycolor) pCircle->setColorIndex(nColor);
	
	AcDbObjectId circleId;
	es = pBlockTableRecord->appendAcDbEntity(circleId, pCircle);
	if (es != Acad::eOk) {
		delete pCircle;
		acrx_abort(_T("Error..BlockMakeCircle : %d"), acadErrorStatusText(es));	
		return es;
	}

	es = pCircle->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..BlockMakeCircle : %d"), acadErrorStatusText(es));	
	}

	return es;

}

//************************************************************************
//----------------------------------------------------------------
// Donut 엔티티를 생성하여 pBlockTableRecord에 Append시킨다.
//----------------------------------------------------------------
Acad::ErrorStatus
BlockMakeDonut(AcDbBlockTableRecord*& pBlockTableRecord,
			   const AcGePoint3d cpt,
			   const double radius,
			   const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbDatabase *pDb = acdbCurDwg();

	AcDbObjectId layerId;
	layerId = pDb->clayer();
	AcDbLayerTableRecord* pLayerRecord;
	es = acdbOpenObject(pLayerRecord, layerId, AcDb::kForRead);
	if (es != Acad::eOk) return es;
	AcCmColor color = pLayerRecord->color();
	pLayerRecord->close();
	int bycolor = color.colorIndex();

	AcGePoint3d spt, ept;
	arxPolar0(cpt, dtr(180), radius / 2.0, spt);
	arxPolar0(cpt, dtr(0), radius / 2.0, ept);

	AcGePoint2dArray vertex;
	vertex.append(asPnt2d(asDblArray(spt)));
	vertex.append(asPnt2d(asDblArray(ept)));
	vertex.append(asPnt2d(asDblArray(spt)));

	AcDbPolyline* pPoly = new AcDbPolyline((unsigned int)vertex.length());
	if (pPoly == NULL) return Acad::eOutOfMemory;
	
	pPoly->setDatabaseDefaults(pDb);
		
	for(unsigned int i = 0; i < (unsigned int)vertex.length(); i++) {
		pPoly->addVertexAt(i, vertex[i]);
		pPoly->setBulgeAt(i, -1);
	}

	pPoly->setConstantWidth(radius);
	pPoly->setThickness(0);
	pPoly->setElevation(0);
	if (nColor != 256 && nColor != bycolor) pPoly->setColorIndex(nColor);

	AcDbObjectId polyId;
	es = pBlockTableRecord->appendAcDbEntity(polyId, pPoly);
	if (es != Acad::eOk) {
		delete pPoly;
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),	
			acadErrorStatusText(es));
		return es;
	}

	es = pPoly->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),	
				acadErrorStatusText(es));
	}

	return es;

}
//************************************************************************
void ZeroBasePoint(const AcGePoint3dArray plist, 
				   const int index, 
				   AcGePoint3d& pt)
{
    pt.x = plist[index].x - plist[0].x;
    pt.y = plist[index].y - plist[0].y;
    pt.z = plist[index].z - plist[0].z;
}
//************************************************************************
