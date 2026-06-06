//----------------------------------------------------------------
//
//  rxEntity.cpp
// 
//  Author		: Lim seok woo
//  Description : rxLib entity handling module
//
//----------------------------------------------------------------

//-- by iknow... 2006.5.8 --//
#include "stdafx.h"		
//#include "rxLib.h"

//----------------------------------------------------------------
// Function : rxEntity::createPoint
//----------------------------------------------------------------
// Point 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createPoint(const AcGePoint3d pt,
					  const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbObjectId objId;

	es = createPoint(objId, pt, szLayer, nColor);

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createPoint
//----------------------------------------------------------------
// Point 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createPoint(AcDbObjectId& ptId,
					  const AcGePoint3d pt,
					  const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	AcDbPoint* pPoint = new AcDbPoint;

	if (pPoint == NULL)
		return Acad::eOutOfMemory;

	AcDbDatabase *pDb = acdbCurDwg();
	AcGeVector3d normal;
	rxUtils::getZUcs(pDb, normal);

	pPoint->setDatabaseDefaults(pDb);
	
	pPoint->setNormal(normal);
	pPoint->setPosition(pt);
	switch(rxSymTbl::isLayerTable(szLayer)) {
	case Adesk::kTrue:
		pPoint->setLayer(szLayer);
		break;
	case Adesk::kFalse:
		pPoint->setLayer(_T("0"));
		break;
	}
	pPoint->setColorIndex(nColor);

	Acad::ErrorStatus es;
	AcDbBlockTable* pTable;
	es = pDb->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		delete pPoint;
		return es;
	}

	AcDbBlockTableRecord* pRecord;
	es = pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForWrite);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pTable->close();
		if (es2 != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
		}
		delete pPoint;
		return es;
	}

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	es = pRecord->appendAcDbEntity(ptId, pPoint);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pRecord->close();
		if (es2 != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
		}
		delete pPoint;
		return es;
	}

	es = pRecord->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	es = pPoint->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createPoint
//----------------------------------------------------------------
// Point 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createPoint(AcDbBlockTableRecord*& pRecord,
					  const AcGePoint3d pt,
					  const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbObjectId objId;

	es = createPoint(pRecord, objId, pt, szLayer, nColor);

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createPoint
//----------------------------------------------------------------
// Point 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createPoint(AcDbBlockTableRecord*& pRecord,
					  AcDbObjectId& ptId,
					  const AcGePoint3d pt,
					  const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	AcDbPoint* pPoint = new AcDbPoint;

	if (pPoint == NULL)
		return Acad::eOutOfMemory;

	AcDbDatabase *pDb = acdbCurDwg();
	AcGeVector3d normal;
	rxUtils::getZUcs(pDb, normal);

	pPoint->setDatabaseDefaults(pDb);
	
	pPoint->setNormal(normal);
	pPoint->setPosition(pt);
	switch(rxSymTbl::isLayerTable(szLayer)) {
	case Adesk::kTrue:
		pPoint->setLayer(szLayer);
		break;
	case Adesk::kFalse:
		pPoint->setLayer(_T("0"));
		break;
	}
	pPoint->setColorIndex(nColor);

	Acad::ErrorStatus es;
	es = pRecord->appendAcDbEntity(ptId, pPoint);
	if (es != Acad::eOk) {
		delete pPoint;
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
		return es;
	}

	es = pPoint->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createLine
//----------------------------------------------------------------
// Line 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createLine(const AcGePoint3d spt, const AcGePoint3d ept,
					 const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbObjectId objId;

	es = createLine(objId, spt, ept, szLayer, nColor);

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createLine
//----------------------------------------------------------------
// Line 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createLine(AcDbObjectId& lineId,
					 const AcGePoint3d spt, const AcGePoint3d ept,
					 const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	AcDbLine* pLine = new AcDbLine;

	if (pLine == NULL)
		return Acad::eOutOfMemory;

	AcDbDatabase *pDb = acdbCurDwg();
	AcGeVector3d normal;
	rxUtils::getZUcs(pDb, normal);

	pLine->setDatabaseDefaults(pDb);
	
	pLine->setNormal(normal);
	pLine->setStartPoint(spt);
	pLine->setEndPoint(ept);
	switch(rxSymTbl::isLayerTable(szLayer)) {
	case Adesk::kTrue:
		pLine->setLayer(szLayer);
		break;
	case Adesk::kFalse:
		pLine->setLayer(_T("0"));
		break;
	}
	pLine->setColorIndex(nColor);

	Acad::ErrorStatus es;
	AcDbBlockTable* pTable;
	es = pDb->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		delete pLine;
		return es;
	}

	AcDbBlockTableRecord* pRecord;
	es = pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForWrite);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pTable->close();
		if (es2 != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
		}
		delete pLine;
		return es;
	}

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	es = pRecord->appendAcDbEntity(lineId, pLine);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pRecord->close();
		if (es2 != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
		}
		delete pLine;
		return es;
	}

	es = pRecord->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	es = pLine->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createLine
//----------------------------------------------------------------
// Line 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createLine(AcDbBlockTableRecord*& pRecord,
					 const AcGePoint3d spt, const AcGePoint3d ept,
					 const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbObjectId objId;

	es = createLine(pRecord, objId, spt, ept, szLayer, nColor);

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createLine
//----------------------------------------------------------------
// Line 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createLine(AcDbBlockTableRecord*& pRecord,
					 AcDbObjectId& lineId,
					 const AcGePoint3d spt, const AcGePoint3d ept,
					 const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	AcDbLine* pLine = new AcDbLine;

	if (pLine == NULL)
		return Acad::eOutOfMemory;

	AcDbDatabase *pDb = acdbCurDwg();
	AcGeVector3d normal;
	rxUtils::getZUcs(pDb, normal);

	pLine->setDatabaseDefaults(pDb);
	
	pLine->setNormal(normal);
	pLine->setStartPoint(spt);
	pLine->setEndPoint(ept);
	switch(rxSymTbl::isLayerTable(szLayer)) {
	case Adesk::kTrue:
		pLine->setLayer(szLayer);
		break;
	case Adesk::kFalse:
		pLine->setLayer(_T("0"));
		break;
	}
	pLine->setColorIndex(nColor);

	Acad::ErrorStatus es;
	es = pRecord->appendAcDbEntity(lineId, pLine);
	if (es != Acad::eOk) {
		delete pLine;
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
		return es;
	}

	es = pLine->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createCircle
//----------------------------------------------------------------
// 원(Circle) 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createCircle(const AcGePoint3d cpt, const double radius,
					   const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbObjectId objId;

	es = createCircle(objId, cpt, radius, szLayer, nColor);

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createCircle
//----------------------------------------------------------------
// 원(Circle) 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createCircle(AcDbObjectId& lineId,
					   const AcGePoint3d cpt, const double radius,
					   const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	AcDbCircle* pCircle = new AcDbCircle;

	if (pCircle == NULL)
		return Acad::eOutOfMemory;

	AcDbDatabase *pDb = acdbCurDwg();
	AcGeVector3d normal;
	rxUtils::getZUcs(pDb, normal);

	pCircle->setDatabaseDefaults(pDb);
	
	pCircle->setNormal(normal);
	pCircle->setCenter(cpt);
	pCircle->setRadius(radius);
	switch(rxSymTbl::isLayerTable(szLayer)) {
	case Adesk::kTrue:
		pCircle->setLayer(szLayer);
		break;
	case Adesk::kFalse:
		pCircle->setLayer(_T("0"));
		break;
	}
	pCircle->setColorIndex(nColor);

	Acad::ErrorStatus es;
	AcDbBlockTable* pTable;
	es = pDb->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		delete pCircle;
		return es;
	}

	AcDbBlockTableRecord* pRecord;
	es = pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForWrite);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pTable->close();
		if (es2 != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
		}
		delete pCircle;
		return es;
	}

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	es = pRecord->appendAcDbEntity(lineId, pCircle);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pRecord->close();
		if (es2 != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
		}
		delete pCircle;
		return es;
	}

	es = pRecord->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	es = pCircle->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createCircle
//----------------------------------------------------------------
// 원(Circle) 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createCircle(AcDbBlockTableRecord*& pRecord,
					   const AcGePoint3d cpt, const double radius,
					   const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbObjectId objId;

	es = createCircle(pRecord, objId, cpt, radius, szLayer, nColor);

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createCircle
//----------------------------------------------------------------
// 원(Circle) 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createCircle(AcDbBlockTableRecord*& pRecord, 
					   AcDbObjectId& lineId,
					   const AcGePoint3d cpt, const double radius,
					   const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	AcDbCircle* pCircle = new AcDbCircle;

	if (pCircle == NULL)
		return Acad::eOutOfMemory;

	AcDbDatabase *pDb = acdbCurDwg();
	AcGeVector3d normal;
	rxUtils::getZUcs(pDb, normal);

	pCircle->setDatabaseDefaults(pDb);
	
	pCircle->setNormal(normal);
	pCircle->setCenter(cpt);
	pCircle->setRadius(radius);
	switch(rxSymTbl::isLayerTable(szLayer)) {
	case Adesk::kTrue:
		pCircle->setLayer(szLayer);
		break;
	case Adesk::kFalse:
		pCircle->setLayer(_T("0"));
		break;
	}
	pCircle->setColorIndex(nColor);

	Acad::ErrorStatus es;
	es = pRecord->appendAcDbEntity(lineId, pCircle);
	if (es != Acad::eOk) {
		delete pCircle;
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
		return es;
	}

	es = pCircle->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createArc
//----------------------------------------------------------------
// Arc 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createArc(const AcGePoint3d cpt, const double radius,
					const double sang, const double eang,
					const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbObjectId objId;

	es = createArc(objId, cpt, radius, sang, eang, szLayer, nColor);

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createArc
//----------------------------------------------------------------
// Arc 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createArc(AcDbObjectId& arcId,
					const AcGePoint3d cpt, const double radius,
					const double sang, const double eang,
					const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	AcDbArc* pArc = new AcDbArc;

	if (pArc == NULL)
		return Acad::eOutOfMemory;

	AcDbDatabase *pDb = acdbCurDwg();
	AcGeVector3d normal;
	rxUtils::getZUcs(pDb, normal);

	pArc->setDatabaseDefaults(pDb);
	
	pArc->setNormal(normal);
	pArc->setCenter(cpt);
	pArc->setRadius(radius);
	pArc->setStartAngle(sang);
	pArc->setEndAngle(eang);
	switch(rxSymTbl::isLayerTable(szLayer)) {
	case Adesk::kTrue:
		pArc->setLayer(szLayer);
		break;
	case Adesk::kFalse:
		pArc->setLayer(_T("0"));
		break;
	}
	pArc->setColorIndex(nColor);

	Acad::ErrorStatus es;
	AcDbBlockTable* pTable;
	es = pDb->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		delete pArc;
		return es;
	}

	AcDbBlockTableRecord* pRecord;
	es = pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForWrite);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pTable->close();
		if (es2 != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
		}
		delete pArc;
		return es;
	}

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	es = pRecord->appendAcDbEntity(arcId, pArc);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pRecord->close();
		if (es2 != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
		}
		delete pArc;
		return es;
	}

	es = pRecord->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	es = pArc->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createArc
//----------------------------------------------------------------
// Arc 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createArc(const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3,
					const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbObjectId objId;

	es = createArc(objId, pt1, pt2, pt3, szLayer, nColor);

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createArc
//----------------------------------------------------------------
// Arc 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createArc(AcDbObjectId& arcId,
					const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3,
					const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	double value, rad, ang1, ang2, sang, eang;
	AcGePoint3d cpt;

	rxGeo::arcInfo(pt1, pt2, pt3, cpt, rad);

	ang1 = rxGeo::angle(pt1, pt2);
	ang2 = rxGeo::angle(pt2, pt3);

	value = 2 * rxGeo::kPi - (ang1 - ang2);
	if (value > 2 * rxGeo::kPi) 
		value = value - 2 * rxGeo::kPi;
	if (value >= rxGeo::kPi) {
		sang = rxGeo::angle(cpt, pt3);
		eang = rxGeo::angle(cpt, pt1);
	}
	else {
		sang = rxGeo::angle(cpt, pt1);
		eang = rxGeo::angle(cpt, pt3);
	}

	return rxEntity::createArc(arcId, cpt, rad, sang, eang, szLayer, nColor);
}

//----------------------------------------------------------------
// Function : rxEntity::createArc
//----------------------------------------------------------------
// Arc 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createArc(AcDbBlockTableRecord*& pRecord,
					const AcGePoint3d cpt, const double radius,
					const double sang, const double eang,
					const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbObjectId objId;

	es = createArc(pRecord, objId, cpt, radius, sang, eang, szLayer, nColor);

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createArc
//----------------------------------------------------------------
// Arc 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createArc(AcDbBlockTableRecord*& pRecord,
					AcDbObjectId& arcId,
					const AcGePoint3d cpt, const double radius,
					const double sang, const double eang,
					const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	AcDbArc* pArc = new AcDbArc;

	if (pArc == NULL)
		return Acad::eOutOfMemory;

	AcDbDatabase *pDb = acdbCurDwg();
	AcGeVector3d normal;
	rxUtils::getZUcs(pDb, normal);

	pArc->setDatabaseDefaults(pDb);
	
	pArc->setNormal(normal);
	pArc->setCenter(cpt);
	pArc->setRadius(radius);
	pArc->setStartAngle(sang);
	pArc->setEndAngle(eang);
	switch(rxSymTbl::isLayerTable(szLayer)) {
	case Adesk::kTrue:
		pArc->setLayer(szLayer);
		break;
	case Adesk::kFalse:
		pArc->setLayer(_T("0"));
		break;
	}
	pArc->setColorIndex(nColor);

	Acad::ErrorStatus es;
	es = pRecord->appendAcDbEntity(arcId, pArc);
	if (es != Acad::eOk) {
		delete pArc;
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
		return es;
	}

	es = pArc->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createArc
//----------------------------------------------------------------
// Arc 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createArc(AcDbBlockTableRecord*& pRecord,
					const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3,
					const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbObjectId objId;

	es = createArc(pRecord, objId, pt1, pt2, pt3, szLayer, nColor);

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createArc
//----------------------------------------------------------------
// Arc 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createArc(AcDbBlockTableRecord*& pRecord,
					AcDbObjectId& arcId,
					const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3,
					const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	double value, rad, ang1, ang2, sang, eang;
	AcGePoint3d cpt;

	rxGeo::arcInfo(pt1, pt2, pt3, cpt, rad);

	ang1 = rxGeo::angle(pt1, pt2);
	ang2 = rxGeo::angle(pt2, pt3);

	value = 2 * rxGeo::kPi - (ang1 - ang2);
	if (value > 2 * rxGeo::kPi) 
		value = value - 2 * rxGeo::kPi;
	if (value >= rxGeo::kPi) {
		sang = rxGeo::angle(cpt, pt3);
		eang = rxGeo::angle(cpt, pt1);
	}
	else {
		sang = rxGeo::angle(cpt, pt1);
		eang = rxGeo::angle(cpt, pt3);
	}

	return rxEntity::createArc(pRecord, arcId, cpt, rad, sang, eang, szLayer, nColor);
}

//----------------------------------------------------------------
// Function : rxEntity::createPolyline
//----------------------------------------------------------------
// Polyline 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createPolyline(const AcGePoint2dArray& vertex, const Adesk::Boolean bClosed,
						 const double width, const double thick, const double elev,
						 const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbObjectId objId;

	es = createPolyline(objId, vertex, bClosed, width, thick, elev, szLayer, nColor);

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createPolyline
//----------------------------------------------------------------
// Polyline 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createPolyline(AcDbObjectId& polyId,
						 const AcGePoint2dArray& vertex, const Adesk::Boolean bClosed,
						 const double width, const double thick, const double elev,
						 const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	AcDbPolyline* pPoly = new AcDbPolyline((unsigned int)vertex.length());

	if (pPoly == NULL)
		return Acad::eOutOfMemory;

	AcDbDatabase *pDb = acdbCurDwg();

	pPoly->setDatabaseDefaults(pDb);
		
	for(unsigned int i = 0;i < (unsigned int)vertex.length();i++) 
		pPoly->addVertexAt(i, vertex[i]);	

	pPoly->setConstantWidth(width);
	pPoly->setThickness(thick);
	pPoly->setElevation(elev);
	pPoly->setClosed(bClosed);
	switch(rxSymTbl::isLayerTable(szLayer)) {
	case Adesk::kTrue:
		pPoly->setLayer(szLayer);
		break;
	case Adesk::kFalse:
		pPoly->setLayer(_T("0"));
		break;
	}
	pPoly->setColorIndex(nColor);

	Acad::ErrorStatus es;
	AcDbBlockTable* pTable;
	es = pDb->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		delete pPoly;
		return es;
	}

	AcDbBlockTableRecord* pRecord;
	es = pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForWrite);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pTable->close();
		if (es2 != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
		}
		delete pPoly;
		return es;
	}

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}


	es = pRecord->appendAcDbEntity(polyId, pPoly);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pRecord->close();
		if (es2 != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
		}
		delete pPoly;
		return es;
	}

	es = pRecord->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	es = pPoly->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createPolyline
//----------------------------------------------------------------
// Polyline 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createPolyline(AcDbBlockTableRecord*& pRecord,
						 const AcGePoint2dArray& vertex, const Adesk::Boolean bClosed,
						 const double width, const double thick, const double elev,
						 const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbObjectId objId;

	es = createPolyline(pRecord, objId, vertex, bClosed, width, thick, elev, szLayer, nColor);

	return es;
}

//----------------------------------------------------------------
// Function : rxEntity::createPolyline
//----------------------------------------------------------------
// Polyline 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createPolyline(AcDbBlockTableRecord*& pRecord,
						 AcDbObjectId& polyId,
						 const AcGePoint2dArray& vertex, const Adesk::Boolean bClosed,
						 const double width, const double thick, const double elev,
						 const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	AcDbPolyline* pPoly = new AcDbPolyline((unsigned int)vertex.length());

	if (pPoly == NULL)
		return Acad::eOutOfMemory;

	AcDbDatabase *pDb = acdbCurDwg();

	pPoly->setDatabaseDefaults(pDb);
		
	for(unsigned int i = 0;i < (unsigned int)vertex.length();i++) 
		pPoly->addVertexAt(i, vertex[i]);	

	pPoly->setConstantWidth(width);
	pPoly->setThickness(thick);
	pPoly->setElevation(elev);
	pPoly->setClosed(bClosed);
	switch(rxSymTbl::isLayerTable(szLayer)) {
	case Adesk::kTrue:
		pPoly->setLayer(szLayer);
		break;
	case Adesk::kFalse:
		pPoly->setLayer(_T("0"));
		break;
	}
	pPoly->setColorIndex(nColor);

	Acad::ErrorStatus es;	
	es = pRecord->appendAcDbEntity(polyId, pPoly);
	if (es != Acad::eOk) {
		delete pPoly;
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
		return es;
	}

	es = pPoly->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// 문자(Text) 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createText(const TCHAR* szStyle, const TCHAR* szString, const AcGePoint3d bpt,
					 const double height, const double ang, const rxDefs::TextJustify mode,
					 const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbObjectId objId;

	es = createText(objId, szStyle, szString, bpt, height, ang, mode, szLayer, nColor);

	return es;
}

//----------------------------------------------------------------
// 문자(Text) 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createText(AcDbObjectId& textId,
					 const TCHAR* szStyle, const TCHAR* szString, const AcGePoint3d bpt,
					 const double height, const double ang, const rxDefs::TextJustify mode,
					 const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	AcDbText* pText = new AcDbText;
	if (pText == NULL)
		return Acad::eOutOfMemory;

	Acad::ErrorStatus es;
	AcDbObjectId styleId;
	
	es = rxSymTbl::getTextStyleTableRecord(styleId, szStyle);
	if (es != Acad::eOk) {
		es = pText->close();
		if (es != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
		}
	}

	pText->setDatabaseDefaults();
	pText->setTextStyle(styleId);
	pText->setTextString(szString);		
	pText->setHeight(height);
	pText->setRotation(ang);
	switch(rxSymTbl::isLayerTable(szLayer)) {
	case Adesk::kTrue:
		pText->setLayer(szLayer);
		break;
	case Adesk::kFalse:
		pText->setLayer(_T("0"));
		break;
	}
	pText->setColorIndex(nColor);

	switch(mode) {
	case rxDefs::kCenter:
		pText->setHorizontalMode(AcDb::kTextCenter);
		pText->setVerticalMode(AcDb::kTextBase);
		pText->setAlignmentPoint(bpt);
		break;
	case rxDefs::kMiddle:
		pText->setHorizontalMode(AcDb::kTextMid);
		pText->setVerticalMode(AcDb::kTextBase);
		pText->setAlignmentPoint(bpt);
		break;
	case rxDefs::kRight:
		pText->setHorizontalMode(AcDb::kTextRight);
		pText->setVerticalMode(AcDb::kTextBase);		
		pText->setAlignmentPoint(bpt);
		break;
	case rxDefs::kTopLeft:
		pText->setHorizontalMode(AcDb::kTextLeft);
		pText->setVerticalMode(AcDb::kTextTop);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kTopCenter:
		pText->setHorizontalMode(AcDb::kTextCenter);
		pText->setVerticalMode(AcDb::kTextTop);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kTopRight:
		pText->setHorizontalMode(AcDb::kTextRight);
		pText->setVerticalMode(AcDb::kTextTop);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kMiddleLeft:
		pText->setHorizontalMode(AcDb::kTextLeft);
		pText->setVerticalMode(AcDb::kTextVertMid);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kMiddleCenter:
		pText->setHorizontalMode(AcDb::kTextCenter);
		pText->setVerticalMode(AcDb::kTextVertMid);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kMiddleRight:
		pText->setHorizontalMode(AcDb::kTextRight);
		pText->setVerticalMode(AcDb::kTextVertMid);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kBottomLeft:
		pText->setHorizontalMode(AcDb::kTextLeft);
		pText->setVerticalMode(AcDb::kTextBottom);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kBottomCenter:
		pText->setHorizontalMode(AcDb::kTextCenter);
		pText->setVerticalMode(AcDb::kTextBottom);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kBottomRight:
		pText->setHorizontalMode(AcDb::kTextRight);
		pText->setVerticalMode(AcDb::kTextBottom);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	}

	rxUtils::transformToWcs(pText);

	AcDbBlockTableRecord* blkRec = rxUtils::openModelSpaceBlock(AcDb::kForWrite);

	ASSERT(blkRec != NULL);

	if (blkRec == NULL)
		return Acad::eInvalidInput;

	es = blkRec->appendAcDbEntity(textId, pText);
	
	blkRec->close();

	if (es == Acad::eOk)
		pText->close();
	else
		delete pText;

	return es;
}

//----------------------------------------------------------------
// 문자(Text) 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createText(AcDbBlockTableRecord*& pRecord,
					 const TCHAR* szStyle, const TCHAR* szString, const AcGePoint3d bpt,
					 const double height, const double ang, const rxDefs::TextJustify mode,
					 const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	Acad::ErrorStatus es;
	AcDbObjectId objId;

	es = createText(pRecord, objId, szStyle, szString, bpt, height, ang, mode, szLayer, nColor);

	return es;
}

//----------------------------------------------------------------
// 문자(Text) 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::createText(AcDbBlockTableRecord*& pRecord,
					 AcDbObjectId& textId,
					 const TCHAR* szStyle, const TCHAR* szString, const AcGePoint3d bpt,
					 const double height, const double ang, const rxDefs::TextJustify mode,
					 const TCHAR* szLayer, const Adesk::UInt16 nColor)
{
	AcDbText* pText = new AcDbText;
	if (pText == NULL)
		return Acad::eOutOfMemory;

	Acad::ErrorStatus es;
	AcDbObjectId styleId;
	
	es = rxSymTbl::getTextStyleTableRecord(styleId, szStyle);
	if (es != Acad::eOk) {
		es = pText->close();
		if (es != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
		}
	}

	pText->setDatabaseDefaults();
	pText->setTextStyle(styleId);
	pText->setTextString(szString);		
	pText->setHeight(height);
	pText->setRotation(ang);
	switch(rxSymTbl::isLayerTable(szLayer)) {
	case Adesk::kTrue:
		pText->setLayer(szLayer);
		break;
	case Adesk::kFalse:
		pText->setLayer(_T("0"));
		break;
	}
	pText->setColorIndex(nColor);

	switch(mode) {
	case rxDefs::kCenter:
		pText->setHorizontalMode(AcDb::kTextCenter);
		pText->setVerticalMode(AcDb::kTextBase);
		pText->setAlignmentPoint(bpt);
		break;
	case rxDefs::kMiddle:
		pText->setHorizontalMode(AcDb::kTextMid);
		pText->setVerticalMode(AcDb::kTextBase);
		pText->setAlignmentPoint(bpt);
		break;
	case rxDefs::kRight:
		pText->setHorizontalMode(AcDb::kTextRight);
		pText->setVerticalMode(AcDb::kTextBase);		
		pText->setAlignmentPoint(bpt);
		break;
	case rxDefs::kTopLeft:
		pText->setHorizontalMode(AcDb::kTextLeft);
		pText->setVerticalMode(AcDb::kTextTop);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kTopCenter:
		pText->setHorizontalMode(AcDb::kTextCenter);
		pText->setVerticalMode(AcDb::kTextTop);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kTopRight:
		pText->setHorizontalMode(AcDb::kTextRight);
		pText->setVerticalMode(AcDb::kTextTop);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kMiddleLeft:
		pText->setHorizontalMode(AcDb::kTextLeft);
		pText->setVerticalMode(AcDb::kTextVertMid);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kMiddleCenter:
		pText->setHorizontalMode(AcDb::kTextCenter);
		pText->setVerticalMode(AcDb::kTextVertMid);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kMiddleRight:
		pText->setHorizontalMode(AcDb::kTextRight);
		pText->setVerticalMode(AcDb::kTextVertMid);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kBottomLeft:
		pText->setHorizontalMode(AcDb::kTextLeft);
		pText->setVerticalMode(AcDb::kTextBottom);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kBottomCenter:
		pText->setHorizontalMode(AcDb::kTextCenter);
		pText->setVerticalMode(AcDb::kTextBottom);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	case rxDefs::kBottomRight:
		pText->setHorizontalMode(AcDb::kTextRight);
		pText->setVerticalMode(AcDb::kTextBottom);
		pText->setAlignmentPoint(bpt);
		pText->setPosition(bpt);
		break;
	}

	rxUtils::transformToWcs(pText);

	es = pRecord->appendAcDbEntity(textId, pText);
	
	if (es == Acad::eOk)
		pText->close();
	else
		delete pText;

	return es;
}

//----------------------------------------------------------------
// 라인(Line) 엔티티를 수정한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::modifyLine(const AcDbObjectId objId, 
					 const AcGePoint3d newSpt, const AcGePoint3d newEpt)
{
	AcDbLine* pLine = new AcDbLine;
	if (pLine == NULL)
		return Acad::eOutOfMemory;

	pLine = (AcDbLine*)rxUtils::openAcDbEntity(objId, AcDb::kForWrite);	
	if (pLine != NULL) {
		pLine->setStartPoint(newSpt);
		pLine->setEndPoint(newEpt);
	}
	else
		return Acad::eOutOfMemory;

	Acad::ErrorStatus es = pLine->close();

	return es;
}

//----------------------------------------------------------------
// 라인(Line) 엔티티를 수정한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::modifyLine(AcDbLine* pLine,
					 const AcGePoint3d newSpt, const AcGePoint3d newEpt)
{
	if (pLine != NULL) {
		pLine->setStartPoint(newSpt);
		pLine->setEndPoint(newEpt);
	}

	Acad::ErrorStatus es = pLine->close();

	return es;
}

//----------------------------------------------------------------
// 호(Arc) 엔티티를 수정한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::modifyArc(const AcDbObjectId objId, 
					const AcGePoint3d newSpt, const AcGePoint3d newMpt, const AcGePoint3d newEpt)
{
	AcDbArc* pArc = new AcDbArc;
	if (pArc == NULL)
		return Acad::eOutOfMemory;

	pArc = (AcDbArc*)rxUtils::openAcDbEntity(objId, AcDb::kForWrite);
	if (pArc != NULL) {
		double value, rad, sang, eang, ang1, ang2;
		AcGePoint3d cpt;

		rxGeo::arcInfo(newSpt, newMpt, newEpt, cpt, rad);

		ang1 = rxGeo::angle(newSpt, newMpt);
		ang2 = rxGeo::angle(newMpt, newEpt);

		value = 2 * rxGeo::kPi - (ang1 - ang2);
		if (value > 2 * rxGeo::kPi) 
			value = value - 2 * rxGeo::kPi;
		if (value >= rxGeo::kPi) {
			sang = rxGeo::angle(cpt, newEpt);
			eang = rxGeo::angle(cpt, newSpt);
		}
		else {
			sang = rxGeo::angle(cpt, newSpt);
			eang = rxGeo::angle(cpt, newEpt);
		}

		pArc->setCenter(cpt);
		pArc->setRadius(rad);
		pArc->setStartAngle(sang);
		pArc->setEndAngle(eang);
	}
	else
		return Acad::eOutOfMemory;

	Acad::ErrorStatus es = pArc->close();

	return es;
}

//----------------------------------------------------------------
// 호(Arc) 엔티티를 수정한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::modifyArc(AcDbArc* pArc,
					const AcGePoint3d newSpt, const AcGePoint3d newMpt, const AcGePoint3d newEpt)
{
	if (pArc != NULL) {
		double value, rad, sang, eang, ang1, ang2;
		AcGePoint3d cpt;

		rxGeo::arcInfo(newSpt, newMpt, newEpt, cpt, rad);

		ang1 = rxGeo::angle(newSpt, newMpt);
		ang2 = rxGeo::angle(newMpt, newEpt);

		value = 2 * rxGeo::kPi - (ang1 - ang2);
		if (value > 2 * rxGeo::kPi) 
			value = value - 2 * rxGeo::kPi;
		if (value >= rxGeo::kPi) {
			sang = rxGeo::angle(cpt, newEpt);
			eang = rxGeo::angle(cpt, newSpt);
		}
		else {
			sang = rxGeo::angle(cpt, newSpt);
			eang = rxGeo::angle(cpt, newEpt);
		}

		pArc->setCenter(cpt);
		pArc->setRadius(rad);
		pArc->setStartAngle(sang);
		pArc->setEndAngle(eang);
	}

	Acad::ErrorStatus es = pArc->close();

	return es;
}

//----------------------------------------------------------------
// 라인(Line) 엔티티를 절단한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::breakLine(const AcDbObjectId objId, 
					const AcGePoint3d pt1, const AcGePoint3d pt2,
					AcDbObjectId& objId1, AcDbObjectId& objId2)
{
	AcDbLine* pLine = new AcDbLine;
	if (pLine == NULL)
		return Acad::eOutOfMemory;

	pLine = (AcDbLine*)rxUtils::openAcDbEntity(objId, AcDb::kForWrite);
	if (pLine != NULL) {
		AcGePoint3d spt, ept;
		spt = pLine->startPoint();
		ept = pLine->endPoint();

		TCHAR layer[100];
		Adesk::UInt16 color;
		_stprintf(layer, _T("%s"), pLine->layer());
		color = pLine->colorIndex();

		Acad::ErrorStatus es = pLine->erase();
		if (es != Acad::eOk) {
			Acad::ErrorStatus es2 = pLine->close();
			if (es2 != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
			}
			return es;
		}

		// 새로운 라인을 그려준다.
		AcGeLine3d line;
		line.set(spt, ept);
		if (line.isOn(pt1) && line.isOn(pt2)) {
			double dist1, dist2;
			dist1 = spt.distanceTo(pt1);
			dist2 = spt.distanceTo(pt2);
			if (dist1 <= dist2) {
				rxEntity::createLine(objId1, spt, pt1, layer, color);
				rxEntity::createLine(objId2, pt2, ept, layer, color);
			}
			else {
				rxEntity::createLine(objId1, spt, pt2, layer, color);
				rxEntity::createLine(objId2, pt1, ept, layer, color);
			}
		}
	}

	Acad::ErrorStatus es = pLine->close();

	return es;
}

//----------------------------------------------------------------
// 라인(Line) 엔티티를 절단한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::breakLine(AcDbLine* pLine,
					const AcGePoint3d pt1, const AcGePoint3d pt2,
					AcDbObjectId& objId1, AcDbObjectId& objId2)
{
	if (pLine != NULL) {
		AcGePoint3d spt, ept;
		spt = pLine->startPoint();
		ept = pLine->endPoint();

		TCHAR layer[100];
		Adesk::UInt16 color;
		_stprintf(layer, _T("%s"), pLine->layer());
		color = pLine->colorIndex();

		Acad::ErrorStatus es = pLine->erase();
		if (es != Acad::eOk) {
			Acad::ErrorStatus es2 = pLine->close();
			if (es2 != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
			}
			return es;
		}

		// 새로운 라인을 그려준다.
		AcGeLine3d line;
		line.set(spt, ept);
		if (line.isOn(pt1) && line.isOn(pt2)) {
			double dist1, dist2;
			dist1 = spt.distanceTo(pt1);
			dist2 = spt.distanceTo(pt2);
			if (dist1 <= dist2) {
				rxEntity::createLine(objId1, spt, pt1, layer, color);
				rxEntity::createLine(objId2, pt2, ept, layer, color);
			}
			else {
				rxEntity::createLine(objId1, spt, pt2, layer, color);
				rxEntity::createLine(objId2, pt1, ept, layer, color);
			}
		}
	}

	Acad::ErrorStatus es = pLine->close();

	return es;
}

//----------------------------------------------------------------
// 라인(Line) 엔티티를 절단한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::breakLine(const AcDbObjectId objId, 
					const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3, const AcGePoint3d pt4,
					AcDbObjectId& objId1, AcDbObjectId& objId2, AcDbObjectId& objId3)
{
	AcDbLine* pLine = new AcDbLine;
	if (pLine == NULL)
		return Acad::eOutOfMemory;

	pLine = (AcDbLine*)rxUtils::openAcDbEntity(objId, AcDb::kForWrite);
	if (pLine != NULL) {
		AcGePoint3d spt, ept;
		spt = pLine->startPoint();
		ept = pLine->endPoint();

		TCHAR layer[100];
		Adesk::UInt16 color;
		_stprintf(layer, _T("%s"), pLine->layer());
		color = pLine->colorIndex();

		Acad::ErrorStatus es = pLine->erase();
		if (es != Acad::eOk) {
			Acad::ErrorStatus es2 = pLine->close();
			if (es2 != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
			}
			return es;
		}

		// 새로운 라인을 그려준다.
		AcGeLine3d line;
		line.set(spt, ept);
		if (line.isOn(pt1) && line.isOn(pt4)) {
			double dist1, dist2;
			dist1 = spt.distanceTo(pt1);
			dist2 = spt.distanceTo(pt4);
			if (dist1 <= dist2) {
				rxEntity::createLine(objId1, spt, pt1, layer, color);
				rxEntity::createLine(objId2, pt2, pt3, layer, color);
				rxEntity::createLine(objId3, pt4, ept, layer, color);
			}
			else {
				rxEntity::createLine(objId1, spt, pt4, layer, color);
				rxEntity::createLine(objId2, pt3, pt2, layer, color);
				rxEntity::createLine(objId3, pt1, ept, layer, color);
			}
		}
	}

	Acad::ErrorStatus es = pLine->close();

	return es;
}

//----------------------------------------------------------------
// 라인(Line) 엔티티를 절단한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxEntity::breakLine(AcDbLine* pLine,
					const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3, const AcGePoint3d pt4,
					AcDbObjectId& objId1, AcDbObjectId& objId2, AcDbObjectId& objId3)
{
	if (pLine != NULL) {
		AcGePoint3d spt, ept;
		spt = pLine->startPoint();
		ept = pLine->endPoint();

		TCHAR layer[100];
		Adesk::UInt16 color;
		_stprintf(layer, _T("%s"), pLine->layer());
		color = pLine->colorIndex();

		Acad::ErrorStatus es = pLine->erase();
		if (es != Acad::eOk) {
			Acad::ErrorStatus es2 = pLine->close();
			if (es2 != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
			}
			return es;
		}

		// 새로운 라인을 그려준다.
		AcGeLine3d line;
		line.set(spt, ept);
		if (line.isOn(pt1) && line.isOn(pt4)) {
			double dist1, dist2;
			dist1 = spt.distanceTo(pt1);
			dist2 = spt.distanceTo(pt4);
			if (dist1 <= dist2) {
				rxEntity::createLine(objId1, spt, pt1, layer, color);
				rxEntity::createLine(objId2, pt2, pt3, layer, color);
				rxEntity::createLine(objId3, pt4, ept, layer, color);
			}
			else {
				rxEntity::createLine(objId1, spt, pt4, layer, color);
				rxEntity::createLine(objId2, pt3, pt2, layer, color);
				rxEntity::createLine(objId3, pt1, ept, layer, color);
			}
		}
	}

	Acad::ErrorStatus es = pLine->close();

	return es;
}
