#ifndef __LAYER_H__20020508
#define __LAYER_H__20020508

#include "migrtion.h"
#include "acdb.h"               // acdb definitions
#include "aced.h"               // aced stuff
#include "adslib.h"             // RXADS definitions
#include "dbsymtb.h"

//LAYER_ON은 LAYER_OFF의 마스크 비트임
//따라서 현재 nFlag가 LAYER_OFF 상태를 가지고 있다면..
//nFlag & LAYER_ON으로 LAYER_OFF 상태 비트를 반전시킬수 있음
#define LAYER_OFF			0x01
#define LAYER_ON			~LAYER_OFF
#define LAYER_FREEZE		0x02
#define LAYER_THAW			~LAYER_FREEZE
#define LAYER_LOCK			0x04
#define LAYER_UNLOCK		~LAYER_LOCK

#define LAYER_EXCEPT_OFF	0x80

class acadLayer {
public:
	acadLayer() {}
	// Function Name	: setLayer
	// Description	    : 지정된 이름으로 현재 레이어로 변경
	// Return type		: BOOL 
	// Arguments		: 
	//			char *layer	: 레이어 명
	static BOOL setLayer(TCHAR *layer) 
	{
		AcDbLayerTable *LT=NULL;
		AcDbObjectId id;

		if (acdbCurDwg()->getLayerTable(LT, AcDb::kForRead) != Acad::eOk) return FALSE;
		if (LT->has(layer)) LT->getAt(layer, id, Acad::eOk);
		LT->close();
		if (id && acdbCurDwg()->setClayer(id) != Acad::eOk) {//layer change....
			return FALSE;
		} 
		
		return TRUE;
	}
	static BOOL setLayer(AcDbObjectId id)
	{
		Acad::ErrorStatus es;
		es = acdbCurDwg()->setClayer(id);
		if (es == Acad::eOk) return TRUE;
		return FALSE;
	}

	// Function Name	: changeBlock
	// Description	    : 블럭 내부의 개체들을 수정한다.
	//					  Lock or Freeze된 레이어의 개체들은 무시된다.
	// Return type		: 성공하면 1을 리턴한다.
	// Arguments		: 
	//			AcDbObjectIdArray idArray	: 레이어 목록
	//			int nFlag					: 삭제(1)/합병(0) 여부
	//			AcDbObjectId targetId		: 합병시 대상 레이어이다.
	static int changeBlockEntities(AcDbObjectIdArray idArray, int nFlag, 
								   AcDbObjectId targetId = AcDbObjectId::kNull)
	{
		AcDbBlockTable*        pBlockTable=NULL;
		AcDbBlockTableRecord*  pBlock=NULL;

		if (acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead) != Acad::eOk) 
			return 0;
		AcDbBlockTableIterator *pIter=NULL;
		if (pBlockTable->newIterator(pIter) != Acad::eOk) {
			pBlockTable->close();
			return 0;
		}
		pBlockTable->close();
		for( ; !pIter->done(); pIter->step()) {
			if (pIter->getRecord(pBlock, AcDb::kForWrite) != Acad::eOk) {
				delete pIter;
				return 0;
			}
			TCHAR *sName=NULL; 
			pBlock->getName(sName);
			if (*sName == _T('*')) { //시스템이 사용하는 블럭들이다. 
				free(sName);
				pBlock->close();
				continue;
			}
			CString sBlockName = sName;
			free(sName);
			AcDbBlockTableRecordIterator *pSubIter=NULL;
			pBlock->newIterator(pSubIter);
			pBlock->close();
			BOOL bDelete = nFlag ? TRUE : FALSE;
			BOOL bModified = FALSE;
			for (; !pSubIter->done(); pSubIter->step()) {
				//해당 개체의 레이어가 Lock or Freezon 상태이면 무시
				AcDbObjectId entId;
				pSubIter->getEntityId(entId);
				int status = getLayerStatusFromEntity(entId);
				if (status & (LAYER_LOCK | LAYER_FREEZE)) continue;
				AcDbEntity *pEnt=NULL;
				if (pSubIter->getEntity(pEnt, AcDb::kForWrite) != Acad::eOk) {
					delete pIter; 
					delete pSubIter;
					pBlock->close();
					return 0;
				}
				if (idArray.contains(pEnt->layerId())) { //목록에 존재하는 레이어
					bModified = TRUE;
					if (nFlag) //레이어 개체 삭제
						pEnt->erase();
					else pEnt->setLayer(targetId);
				} else bDelete=FALSE;
				pEnt->close();
			}
			delete pSubIter;
			if (bModified) ads_printf(_T("\n블럭 \"%s\" 재정의됨(해당 레이어 존재)"), sBlockName); 
			
			if (bDelete) {
				pIter->getRecord(pBlock, AcDb::kForWrite);
				ads_printf(_T("\n블럭 \"%s\" 삭제됨(내부 개체 없음)"), sBlockName); 
				pBlock->erase();
				pBlock->close();
			}
		}
		delete pIter;
		return 1;
	}

	// Function Name	: deleteLayerEntities
	// Description	    : 주어진 레이어 목록의 개체들을 삭제하고, 해당 레이어도 삭제
	// Return type		: 정상이면 1이 리턴됨
	// Arguments		: 
	//			AcDbObjectIdArray idArray : 레이어 ID 목록
	static int deleteLayerEntities(AcDbObjectIdArray idArray)
	{
		AcDbBlockTable*        pBlockTable;
		AcDbBlockTableRecord*  pSpaceRecord;

		if (acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead) != Acad::eOk) 
			return 0;
		if (pBlockTable->getAt(ACDB_MODEL_SPACE, pSpaceRecord, AcDb::kForRead) != Acad::eOk) 
			return 0;
		pBlockTable->close();
		AcDbBlockTableRecordIterator *pIter=NULL;
		if (pSpaceRecord->newIterator(pIter) != Acad::eOk) {
			pSpaceRecord->close();
			return 0;
		}
		pSpaceRecord->close();
		for( ; !pIter->done(); pIter->step()) {
			AcDbEntity *pEnt=NULL;
			if (pIter->getEntity(pEnt, AcDb::kForWrite) != Acad::eOk) {
				delete pIter;
				return 0;
			}
			if (idArray.contains(pEnt->layerId())) pEnt->erase();
			pEnt->close();
		}
		delete pIter;
		for (long i=0; i<idArray.length(); i++) {
			AcDbLayerTableRecord *pRecord=NULL;
			if (acdbOpenObject(pRecord, idArray[i], AcDb::kForWrite) != Acad::eOk) 
				return 0;
			TCHAR *sName=NULL; 
			pRecord->getName(sName);
			if (_tcsicmp(sName, _T("0"))) {//"0" 레이어가 아니라면.. 
				pRecord->erase();
				ads_printf(_T("\n\"%s\" 레이어가 삭제됨."), sName); 
			}
			free(sName);
			pRecord->close();
		}
		return 1;
	}

	// Function Name	: changeLayerStatus
	// Description	    : 레이어의 상태를 변경시킨다.
	// Return type		: 정상 여부
	// Arguments		: 
	//			AcDbObjectId layerId	: 해당 레이어
	//			int nFlag				: 레이어 작업 플래그
	static int changeLayerStatus(AcDbObjectId layerId, int nFlag)
	{
		AcDbLayerTableRecord* pRecord=NULL;
		if (nFlag & LAYER_EXCEPT_OFF) {
			AcDbLayerTable* pTable=NULL;
			if (acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead) != Acad::eOk) 
				return 0;
			AcDbLayerTableIterator* pIter=NULL;
			if (pTable->newIterator(pIter) != Acad::eOk) {
				pTable->close();
				return 0;	
			}
			pTable->close();

			for( ; !pIter->done(); pIter->step()) {
				if (pIter->getRecord(pRecord, AcDb::kForWrite) != Acad::eOk) {
					delete pIter;
					return 0;
				}
				if (layerId != pRecord->objectId()) 
					pRecord->setIsOff(true);
				pRecord->close();
			}
			delete pIter;
			nFlag &= LAYER_ON; //선택된 레이어가 꺼져있을 수도 있으므로, 켜지도록 유도
		}
		if (acdbOpenObject(pRecord, layerId, AcDb::kForWrite)!=Acad::eOk) return 0;
		pRecord->setIsOff((nFlag&LAYER_OFF) ? true : false);
		pRecord->setIsFrozen((nFlag&LAYER_FREEZE) ? true : false);
		pRecord->setIsLocked((nFlag&LAYER_LOCK) ? true : false);
		pRecord->close();
		return 1;
	}

	// Function Name	: getLayerStatus
	// Description	    : 해당 레이어 레코드의 상태를 구한다.
	// Return type		: static int 
	// Arguments		: 
	//			AcDbObjectId layerId
	static int getLayerStatus(AcDbObjectId layerId)
	{
		AcDbLayerTableRecord *pRec=NULL;
		if (acdbOpenObject(pRec, layerId, AcDb::kForRead)!=Acad::eOk) return -1;
		int status = 0;
		if (pRec->isOff()) status |= LAYER_OFF;
		else status &= LAYER_ON;
		if (pRec->isFrozen()) status |= LAYER_FREEZE;
		else status &= LAYER_THAW;
		if (pRec->isLocked()) status |= LAYER_LOCK;
		else status &= LAYER_UNLOCK;
		pRec->close();
		return status;
	}

	// Function Name	: getLayerStatusFromEntity
	// Description	    : 주어진 개체의 레이어의 상태를 획득한다.(Lock/Frozen)
	// Return type		: 실패시 -1이 리턴된다
	static int getLayerStatusFromEntity(AcDbObjectId objId) 
	{
		AcDbEntity *pEnt=NULL;
		if (acdbOpenObject(pEnt, objId, AcDb::kForRead)!=Acad::eOk) return -1;
		AcDbObjectId layerId = pEnt->layerId();
		pEnt->close();

		return getLayerStatus(layerId);
	}
	static int getLayerStatusFromEntity(ads_name ename) 
	{
		AcDbObjectId objId;
		if (acdbGetObjectId(objId, ename)!=Acad::eOk) return -1;
		return getLayerStatusFromEntity(objId);
	}

	// Function Name	: getLayerIdFromString
	// Description	    : 주어진 이름의 ID를 획득한다.
	// Return type		: static Acad::ErrorStatus 
	// Input Arguments	: 
	//			const char* pStr	: 레이어 명
	// Output Arguments	:
	//			AcDbObjectId& id	: 획득된 레이어 ID
	static Acad::ErrorStatus getLayerIdFromString(const TCHAR* pStr, AcDbObjectId& id) 
	{
		AcDbLayerTable* pLayerTable;
		Acad::ErrorStatus err = acdbCurDwg()->getLayerTable(pLayerTable,
			AcDb::kForRead);
		if (err != Acad::eOk)
			return err;
		err = pLayerTable->getAt(pStr, id, Adesk::kTrue);
		pLayerTable->close();
		return err;
	}

	//주어진 문자열로 시작해야 한다.
	// Function Name	: getLayerIdFromPartialString
	// Description	    : 주어진 문자열의 레이어가 존재하는지 찾는다.
	//					  일치하는 레이어가 없다면, 비슷한 레이어를 찾는다.
	// Return type		: Acad::ErrorStatus 
	// Input Arguments	: 
	//			const char* pStr	: 레이어 명
	// Output Arguments	:
	//			AcDbObjectId& id	: 획득된 레이어 ID
	static Acad::ErrorStatus getLayerIdFromPartialString(const TCHAR* pStr, AcDbObjectId& id) 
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
				TCHAR *name = NULL; 
				fLayer =  pStr; // x64...
				fLayer.MakeUpper();
				for (;!pIter->done();pIter->step()) {
					err = pIter->getRecord(pRecord, AcDb::kForRead);
					if (err != Acad::eOk) continue;
					pRecord->getName(name);
					id = pRecord->objectId();
					pRecord->close();
					layer =  name; // x64...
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

	// Function Name	: getLayerId
	// Description	    : 주어진 개체의 레이어 ID를 획득한다.
	// Return type		: static AcDbObjectId 
	// Arguments		: 
	//			AcDbObjectId objId
	static AcDbObjectId getLayerId(AcDbObjectId objId)
	{
		AcDbEntity *pEnt=NULL;
		if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) return 0;
		AcDbObjectId layerId = pEnt->layerId();
		pEnt->close();

		return layerId;
	}
	static AcDbObjectId getLayerId(ads_name ename)
	{
		AcDbObjectId objId;
		if (acdbGetObjectId(objId, ename) != Acad::eOk) return 0;
		return getLayerId(objId);
	}

	// Function Name	: *getLayer
	// Description	    : 주어진 개체의 레이어 명을 획득한다.
	//					  획득된 문자열의 메모리 해제는 필요 없다.
	// Return type		: static char 
	// Arguments		: 
	//			AcDbObjectId objId
	static TCHAR *getLayer(AcDbObjectId objId) 
	{
		AcDbEntity *pEnt=NULL;
		if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) return 0;
		TCHAR *layer = pEnt->layer(); 
		pEnt->close();
		//-- by iknow... 2007.5.2 --// 지역변수 리턴 오류 수정.
		static TCHAR sLayer[_MAX_PATH] = {0}; 
		//TCHAR sLayer[_MAX_PATH]; 
		_stprintf(sLayer, _T("%s"), layer); 
		free(layer);

		return sLayer;
	}
	static TCHAR *getLayer(ads_name ename)  
	{
		AcDbObjectId objId;
		if (acdbGetObjectId(objId, ename) != Acad::eOk) return 0;
		return getLayer(objId);
	}

	// Function Name	: makeLayer
	// Description	    : 레이어가 존재하면 존재하는 레이어의 ID를, 존재하지 않으면
	//					  만들어서 리턴한다.
	// Return type		: static AcDbObjectId 생성된 레이어 ID
	// Arguments		: 
	//			char *layer		: 레이어 명
	//			int color		: 색상
	//			char *lineType	: 라인 타입
	static AcDbObjectId makeLayer(TCHAR *layer, int color=7, TCHAR *lineType=_T("CONTINUOUS")) 
	{
		AcDbLayerTable *LT=NULL;
		Acad::ErrorStatus es;
		BOOL bExist;
		AcDbObjectId layerId;

		es = acdbCurDwg()->getLayerTable(LT, AcDb::kForRead);
		if (es != Acad::eOk) return FALSE;
		bExist = LT->has(layer);
		if (bExist) {
			LT->getAt(layer, layerId, Acad::eOk);
		} else { //layer 추가
			AcDbLayerTableRecord *LTR = new AcDbLayerTableRecord;
			//레이어 명 초기화
			LTR->setName(layer); 
			//레이어 색상 초기화
			AcCmColor COLOR;
			COLOR.setColorIndex(color);
			LTR->setColor(COLOR);
			//레이어 레코드 라인타입 초기화
			AcDbLinetypeTable *LineTT; 
			acdbCurDwg()->getLinetypeTable(LineTT, AcDb::kForRead);
			AcDbObjectId lineTypeId;
			if (LineTT->getAt(lineType, lineTypeId) != Acad::eOk) 
				LineTT->getAt(_T("CONTINUOUS"), lineTypeId); 
			LineTT->close();
			if (lineTypeId) LTR->setLinetypeObjectId(lineTypeId);
			/////////////////////////////////////////
			LT->upgradeOpen();
			LT->add(layerId, LTR); //레이어 테이블에 추가....
			LTR->close();
		}
		LT->close();
		
		return layerId;
	}

	// Function Name	: getCurrentLayer
	// Description	    : 현재의 레이어 ID를 리턴한다.
	// Return type		: static AcDbObjectId 
	// Arguments		: 
	static AcDbObjectId getCurrentLayer()
	{
		return acdbCurDwg()->clayer();
	}

	// Function Name	: getLayerColor
	// Description	    : 주어진 레이어의 색상을 리턴한다.
	// Return type		: static int 
	// Arguments		: 
	//			char *layer
	static int getLayerColor(TCHAR *layer) 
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
		return getLayerColor(id);
	}
	static int getLayerColor(AcDbObjectId layerId)
	{
		AcDbLayerTableRecord *LTR;
		if (acdbOpenObject(LTR, layerId, AcDb::kForRead) != Acad::eOk) return 7;
		AcCmColor cc = LTR->color();
		LTR->close();
		return cc.colorIndex();
	}

	// Function Name	: isLayerExist
	// Description	    : 주어진 레이어명의 레이어가 존재하는지 검사한다.
	// Return type		: BOOL 
	// Arguments		: 
	//			char *layer
	static BOOL isLayerExist(TCHAR *layer) 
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
};

////////////////////////////////////////////////////
//BOOL addLayer(char *layer, Adesk::UInt16 newColor)
//{
//	AcDbLayerTable *LT=NULL;
//	Acad::ErrorStatus es;
//	BOOL isexist;
//	AcDbObjectId id;
//	AcCmColor	cmColor;
//	
//	es = acdbCurDwg()->getLayerTable(LT, AcDb::kForRead);
//	if (es != Acad::eOk) return FALSE;
//	isexist = LT->has(layer);
//	if (isexist) {
//		LT->close();
//		return TRUE;
//	} else { //layer 추가
//		AcDbLayerTableRecord *LTR = new AcDbLayerTableRecord;
//		LTR->setName(layer); //레이어 레코드 생성후 초기화
//		cmColor.setColorIndex(newColor);
//		LTR->setColor(cmColor);
//		//레이어 레코드 라인타입 초기화
//		AcDbLinetypeTable *LineTT; 
//		acdbCurDwg()->getLinetypeTable(LineTT, AcDb::kForRead);
//		AcDbObjectId linetypeid;
//		LineTT->getAt("CONTINUOUS", linetypeid);
//		LineTT->close();
//		LTR->setLinetypeObjectId(linetypeid);
//		/////////////////////////////////////////
//		LT->upgradeOpen();
//		LT->add(LTR); //레이어 테이블에 추가....
//		LTR->close();
//	}
//	LT->close();
//	
//    return TRUE;
//}
//
//BOOL setLayer(char *layer)
//{
//	AcDbLayerTable *LT=NULL;
//	Acad::ErrorStatus es;
//	BOOL isexist;
//	AcDbObjectId id;
//
//	es = acdbCurDwg()->getLayerTable(LT, AcDb::kForRead);
//	if (es != Acad::eOk) return FALSE;
//	isexist = LT->has(layer);
//	if (isexist) {
//		LT->getAt(layer, id, Acad::eOk);
//		acdbCurDwg()->setClayer(id); //layer change....
//	} else { //layer 추가
//		AcDbLayerTableRecord *LTR = new AcDbLayerTableRecord;
//		LTR->setName(layer); //레이어 레코드 생성후 초기화
//		//레이어 레코드 라인타입 초기화
//		AcDbLinetypeTable *LineTT; 
//		acdbCurDwg()->getLinetypeTable(LineTT, AcDb::kForRead);
//		AcDbObjectId linetypeid;
//		LineTT->getAt("CONTINUOUS", linetypeid);
//		LineTT->close();
//		LTR->setLinetypeObjectId(linetypeid);
//		/////////////////////////////////////////
//		LT->upgradeOpen();
//		LT->add(LTR); //레이어 테이블에 추가....
//		LTR->close();
//	}
//	LT->close();
//	
//    return TRUE;
//}
//
//BOOL setLayer(AcDbObjectId id)
//{
//	Acad::ErrorStatus es;
//	es = acdbCurDwg()->setClayer(id);
//	if (es == Acad::eOk) return TRUE;
//	return FALSE;
//}

#endif //__LAYER_H__20020508