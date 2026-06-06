// maCE.cpp: implementation of the maCE class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maCE.h"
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

maCE::maCE()
{

}

maCE::~maCE()
{

}


void maCE::Run()
{
	AcDbEntity		*pEnt;
	AcDbObjectId	objId;
	int nCol, nnCol;
	CString msg;

	// 1. Select entity and Get Entity Color.
	ads_printf(_T("\n>> 색상별 삭제 (Color Erase)..."));	
	if(!maarx::selectOneEnt(CString(_T("\n>> Entity 선택 :")), objId))	
		return;

	if(acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] acdbOpenObject 오류"));	
		return;
	}

	nCol = pEnt->colorIndex();

	if(nCol == 256)	// ByLayer;
	{
		if(!maarx::GetObjectColorByLayer(nCol, pEnt->layerId()))
		{
			pEnt->close();
			ads_printf(_T("\n[ERROR:maarx] Layer Table을 얻지 못했습니다."));	
			return;
		}
	}
#ifdef _MANIA_DEBUG
	ads_printf(_T("\n>> Color = %d"), nCol);	
#endif
	pEnt->close();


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
			if(pBlockIter->getEntity(pEnt, AcDb::kForWrite) != Acad::eOk)
				continue;

			nnCol = pEnt->colorIndex();
			if(nnCol == 256)	// ByLayer;
			{
				if(!maarx::GetObjectColorByLayer(nnCol, pEnt->layerId()))
				{
					pEnt->close();
					delete pBlockIter;
					pBlockTableRecord->close();
					ads_printf(_T("\n[ERROR] Entity의 ByLayer값을 얻을수 없습니다."));	
					return;
				}
			}

			if(nCol == nnCol)	// Delete Process
			{
				//pEnt->upgradeOpen();
				pEnt->erase();
			}

			pEnt->close();
/*
			ads_point pt;
			ads_getpoint(NULL, "\nnew point", pt);
			if(pBlockIter->getEntity(pEnt, AcDb::kForWrite, TRUE) != Acad::eOk)
				continue;
			pEnt->erase(false);
			pEnt->close();
*/
		}
		delete pBlockIter;
		pBlockTableRecord->close();
 	}

}
