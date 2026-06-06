#include "stdafx.h"


//-- by iknow... 2004.12.13 --//	refactoring...
#include "dbsymtb.h"
#include "aced.h"
#include "adslib.h"
#include "layer.h"

#ifndef _ACR14
#include "dbapserv.h"
#include "migrtion.h"
#endif


Acad::ErrorStatus getLayerIdFromString(const TCHAR* pStr, AcDbObjectId& id)
{
    //  Get a pointer to the drawing's layer table
    //
    AcDbLayerTable* pLayerTable;
    Acad::ErrorStatus err = acdbCurDwg()->getLayerTable(pLayerTable,
        AcDb::kForRead);
    if (err != Acad::eOk)
        return err;

    // Get the id of the layer with the name in 'pStr' (even if it's
    // erased) and place it in 'id'.  
    //
    err = pLayerTable->getAt(pStr, id, Adesk::kTrue);

    pLayerTable->close();

    return err;
}

//------------------------------------------------------------------------------------------------//
//주어진 문자열로 시작해야 한다.
Acad::ErrorStatus getLayerIdFromPartialString(const TCHAR* pStr, AcDbObjectId& id)
{
    AcDbLayerTable* pLayerTable;
    Acad::ErrorStatus err = acdbCurDwg()->getLayerTable(pLayerTable,
        AcDb::kForRead);
    if (err != Acad::eOk)
        return err;

	//정확하게 일치하는지 부터 찾는다
    err = pLayerTable->getAt(pStr, id, Adesk::kTrue);

	BOOL FIND = FALSE;
	if (err != Acad::eOk) { //없다면 하나하나 비교해서 부분적으로 일치되는 첫번째 ID 획득
		AcDbLayerTableIterator *pIter=NULL;
		err = pLayerTable->newIterator(pIter);
		if (err == Acad::eOk) {
			AcDbLayerTableRecord *pRecord;

			TCHAR *name=NULL, layer[50]=_T("\0"), flayer[50]=_T("\0");
			_tcscpy(flayer, pStr);
			_tcsupr(flayer);

			for (;!pIter->done();pIter->step()) {
				err = pIter->getRecord(pRecord, AcDb::kForRead);
				if (err != Acad::eOk) continue;

				pRecord->getName(name);
				id = pRecord->objectId();
				pRecord->close();
				_tcscpy(layer, name);
				_tcsupr(layer);
				free(name);

				if (_tcscspn(layer, flayer) != -1) {
					FIND = TRUE;
					break;
				}
			}
		}
		delete pIter;
		if (!FIND) err = Acad::eKeyNotFound;
	}
    pLayerTable->close();
    return err;
}

/*
//주어진 문자열로 시작해야 한다.
Acad::ErrorStatus getLayerIdFromPartialString(const char* pStr, AcDbObjectId& id)
{
    AcDbLayerTable* pLayerTable;
    Acad::ErrorStatus err = acdbCurDwg()->getLayerTable(pLayerTable,
        AcDb::kForRead);
    if (err != Acad::eOk)
        return err;

	//정확하게 일치하는지 부터 찾는다
    err = pLayerTable->getAt(pStr, id, Adesk::kTrue);

	BOOL FIND = FALSE;
	if (err != Acad::eOk) { //없다면 하나하나 비교해서 부분적으로 일치되는 첫번째 ID 획득
		AcDbLayerTableIterator *pIter=NULL;
		err = pLayerTable->newIterator(pIter);
		if (err == Acad::eOk) {
			AcDbLayerTableRecord *pRecord;
			CString layer, fLayer;
			char *name = NULL;
			fLayer.Format("%s", pStr);
			fLayer.MakeUpper();
			for (;!pIter->done();pIter->step()) {
				err = pIter->getRecord(pRecord, AcDb::kForRead);
				if (err != Acad::eOk) continue;
				pRecord->getName(name);
				id = pRecord->objectId();
				pRecord->close();
				layer.Format("%s", name);
				layer.MakeUpper();
				if (layer.Find(fLayer) == 0) {
					FIND = TRUE;
					break;
				}
			}
		}
		delete pIter;
		if (!FIND) err = Acad::eKeyNotFound;
	}

    pLayerTable->close();

    return err;
}

*/
//------------------------------------------------------------------------------------------------//

AcDbObjectId getLayerId(AcDbObjectId objId)
{
	AcDbEntity *pEnt=NULL;
	Acad::ErrorStatus es;
	es = acdbOpenObject(pEnt, objId, AcDb::kForRead);
	if (es != Acad::eOk) return 0;
	AcDbObjectId layerId = pEnt->layerId();
	pEnt->close();

    return layerId;
}

//------------------------------------------------------------------------------------------------//

void getLayer(AcDbObjectId objId, LPTSTR str)
{
	AcDbEntity *pEnt=NULL;
	Acad::ErrorStatus es;
	es = acdbOpenObject(pEnt, objId, AcDb::kForRead);
	if (es != Acad::eOk)
		return;
	TCHAR *layer = pEnt->layer();
	pEnt->close();

	_tcscpy(str,layer);
	free(layer);
}

//------------------------------------------------------------------------------------------------//

BOOL isLayerExist(const TCHAR *layer)
{
	AcDbLayerTable *LT=NULL;
	Acad::ErrorStatus es;
	BOOL isexist;

	es = acdbCurDwg()->getLayerTable(LT, AcDb::kForRead);
	if (es != Acad::eOk) return FALSE;
	isexist = LT->has(layer);
	LT->close();
	return isexist;
}

//------------------------------------------------------------------------------------------------//

BOOL addLayer(const TCHAR *layer)
{
	AcDbLayerTable *LT=NULL;
	Acad::ErrorStatus es;
	BOOL isexist;
	AcDbObjectId id;

	es = acdbCurDwg()->getLayerTable(LT, AcDb::kForRead);
	if (es != Acad::eOk) return FALSE;
	isexist = LT->has(layer);
	if (isexist) {
		LT->close();
		return TRUE;
	} else { //layer 추가
		AcDbLayerTableRecord *LTR = new AcDbLayerTableRecord;
		LTR->setName(layer); //레이어 레코드 생성후 초기화
		//레이어 레코드 라인타입 초기화
		AcDbLinetypeTable *LineTT; 
		acdbCurDwg()->getLinetypeTable(LineTT, AcDb::kForRead);
		AcDbObjectId linetypeid;
		LineTT->getAt(_T("CONTINUOUS"), linetypeid);
		LineTT->close();
		LTR->setLinetypeObjectId(linetypeid);
		/////////////////////////////////////////
		LT->upgradeOpen();
		LT->add(LTR); //레이어 테이블에 추가....
		LTR->close();
	}
	LT->close();
	
    return TRUE;
}

//------------------------------------------------------------------------------------------------//

BOOL setLayer(const TCHAR *layer)
{
	AcDbLayerTable *LT=NULL;
	Acad::ErrorStatus es;
	BOOL isexist;
	AcDbObjectId id;

	es = acdbCurDwg()->getLayerTable(LT, AcDb::kForRead);
	if (es != Acad::eOk) return FALSE;
	isexist = LT->has(layer);
	if (isexist) {
		LT->getAt(layer, id, Acad::eOk);
		acdbCurDwg()->setClayer(id); //layer change....
	} else { //layer 추가
		AcDbLayerTableRecord *LTR = new AcDbLayerTableRecord;
		LTR->setName(layer); //레이어 레코드 생성후 초기화
		//레이어 레코드 라인타입 초기화
		AcDbLinetypeTable *LineTT; 
		acdbCurDwg()->getLinetypeTable(LineTT, AcDb::kForRead);
		AcDbObjectId linetypeid;
		LineTT->getAt(_T("CONTINUOUS"), linetypeid);
		LineTT->close();
		LTR->setLinetypeObjectId(linetypeid);
		/////////////////////////////////////////
		LT->upgradeOpen();
		LT->add(LTR); //레이어 테이블에 추가....
		LTR->close();
	}
	LT->close();
	
    return TRUE;
}

//------------------------------------------------------------------------------------------------//

BOOL setLayer(AcDbObjectId id)
{
	Acad::ErrorStatus es;
	es = acdbCurDwg()->setClayer(id);
	if (es == Acad::eOk) return TRUE;
	return FALSE;
}


//------------------------------------------------------------------------------------------------//

int getLayerColor(const TCHAR *layer)
{
	AcDbLayerTable *LT=NULL;
	Acad::ErrorStatus es;
	BOOL isexist;
	AcDbObjectId id;

	es = acdbCurDwg()->getLayerTable(LT, AcDb::kForRead);
	if (es != Acad::eOk) return -1;
	isexist = LT->has(layer);
	if (!isexist) {
		LT->close();
		return -1;
	}
	LT->getAt(layer, id, Acad::eOk);
	LT->close();
	AcDbLayerTableRecord *LTR;
	es = acdbOpenObject(LTR, id, AcDb::kForRead);
	if (es != Acad::eOk) return -1;
	AcCmColor cc = LTR->color();
	LTR->close();
	return cc.colorIndex();
}