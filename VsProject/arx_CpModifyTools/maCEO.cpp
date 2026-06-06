// maCEO.cpp: implementation of the maCEO class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maCEO.h"
#include "maarx.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#include "resource.h"
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maCEO::maCEO()
{

}

maCEO::~maCEO()
{

}

void maCEO::Run()
{
	AcDbEntity		*pEnt;
	AcDbObjectId	objId;
	int nCol, nnCol;
	CString msg;

	// 1. Select entity and Get Entity Color.
	ads_printf(_T("\n>> 색상 선택 반전 끄기 (Color Except Off)..."));	
	if(!maarx::selectOneEnt(CString(_T("\n>> Entity 선택 :")), objId))	
		return;

	if(acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] acdbOpenObject() 오류"));	
		return;
	}

	nCol = pEnt->colorIndex();

	if(nCol == 256)	// ByLayer;
	{
		if(!maarx::GetObjectColorByLayer(nCol, pEnt->layerId()))
		{
			pEnt->close();
			ads_printf(_T("\n[ERROR:maarx] Entity의 Color를 획득하지 못했습니다."));	
			return;
		}
	}
#ifdef _MANIA_DEBUG
	ads_printf(_T("\n>> Color = %d"), nCol);	
#endif
	pEnt->close();

//-- by iknow... 2004.04.26 --//
//	Get Locked Layer List....
	AcDbObjectIdArray lIdArray;
	AcDbLayerTable *pTbl;
	if (acdbCurDwg()->getLayerTable(pTbl, AcDb::kForRead)==Acad::eOk) {
		AcDbLayerTableRecord *pRec;
		AcDbLayerTableIterator *pIt;
		if (pTbl->newIterator(pIt)==Acad::eOk) {			
			for(pIt->start();!pIt->done();pIt->step()) {
				if (pIt->getRecord(pRec, AcDb::kForRead)==Acad::eOk) {
					if(pRec->isLocked()) {
						const TCHAR* pLayer;	
						pRec->getName(pLayer);
//-- by iknow... 2005.11.30 --//	메시지 수정..
						ads_printf(_T("\n[Info] %s레이어가 잠겨 있습니다!"), pLayer); //ads_printf("\n[ERROR] %s레이어가 잠겨 있습니다!", pLayer);	
						lIdArray.append(pRec->objectId());
					}
					pRec->close();
				}
			}
			delete pIt;
		}
		pTbl->close();
	}
//

	AcDbObjectIdArray objIdArr;
	AcDbObjectId	recObjId;
	AcDbBlockTable	*pBlockTable;
	AcDbBlockTableRecord *pBlockTableRecord;
	AcDbBlockTableRecordIterator	*pBlockIter;
	// 2. Erase Same Color Entit
	if (acdbCurDwg()->getBlockTable (pBlockTable, AcDb::kForWrite) == Acad::eOk ) {
		if(pBlockTable->getAt(ACDB_MODEL_SPACE, recObjId) != Acad::eOk)
		{
			pBlockTable->close();
			ads_printf(_T("\n[ERROR] Block Table Record Id 를 얻을 수 없습니다."));	
			return;
		}
		pBlockTable->close();

		if(acdbOpenObject(pBlockTableRecord, recObjId, AcDb::kForRead) != Acad::eOk)
		{
			ads_printf(_T("\n[ERROR] Block Table Record를 얻을 수 없습니다."));	
			return;
		}


		if(pBlockTableRecord->newIterator(pBlockIter) != Acad::eOk)
		{
			ads_printf(_T("\n[ERROR] Block Table를 Iterate할 수 없습니다."));	
			pBlockTableRecord->close();
			return;
		}
		for(; !pBlockIter->done();pBlockIter->step())
		{
			if(pBlockIter->getEntity(pEnt, AcDb::kForRead) != Acad::eOk)
				continue;

			nnCol = pEnt->colorIndex();
			if(nnCol == 256)	// ByLayer;
				if(!maarx::GetObjectColorByLayer(nnCol, pEnt->layerId()))
					continue;

			if(nCol != nnCol)
			{
//-- by iknow... 2004.04.26 --//
// 잠긴 레이어일경우 건너 뛰기.
				if (lIdArray.contains(pEnt->layerId()))	continue;

				objIdArr.append(pEnt->objectId());
				pEnt->upgradeOpen();

				pEnt->setVisibility(AcDb::kInvisible);	 // modified by iknow.
//				pEnt->erase();
			}
			pEnt->close();
		}

//		if(!objIdArr.isEmpty())
//			g_eraseItemList.AddTail(nCol, objIdArr);


		delete pBlockIter;
		pBlockTableRecord->close();
 	}
}
