/////////////////////////////////////////////////////////////////////////////
//
//	BlockFunc.cpp - implementations of the functions for Block handling.
//		- made by lado - 2002/08/19
//
/////////////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "StdArx.h"
#include "BlockFunc.h"
#include "acestext.h"
#include "ImportFunc.h"
#include "dbidmap.h"
//#include "postToDb.h"			

//-- by iknow... 2004.03.02 --//	버그 수정하여 별도 파일로 분리.
//Acad::ErrorStatus postToDb(AcDbEntity* ent, AcDbObjectId& objId)
//{
//    Acad::ErrorStatus      es;
//    AcDbBlockTable*        pBlockTable;
//    AcDbBlockTableRecord*  pSpaceRecord;
//
//	es = acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead);
//	if (es != Acad::eOk) return es;
//
//	es = pBlockTable->getAt(ACDB_MODEL_SPACE, pSpaceRecord, AcDb::kForWrite);
//	pBlockTable->close();
//	if (es != Acad::eOk) return es;
//
//    es = pSpaceRecord->appendAcDbEntity(objId, ent);
//	pSpaceRecord->close();
//		
//	return es;
//}


bool IsBlockInThisDwg(const TCHAR* pcszBlockName, AcDbObjectId& recordId) 
{
	Acad::ErrorStatus es;
	AcDbBlockTable* pTable;
	es = acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
	//	acrx_abort("에러 발생 !! 'IsBlockInThisDwg' : %s", acadErrorStatusText(es));
		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생 !! 'IsBlockInThisDwg' : %s"), acadErrorStatusText(es)); 
		ads_alert(buf);
		return false;
	}

	es = pTable->getAt(pcszBlockName, recordId);
	pTable->close();
	if (es != Acad::eOk) return false;
	return true;
}
/*
bool GetBlkRefIdArray(const AcDbObjectId& idBlkDef, AcDbObjectIdArray& idArray)
{ // for R14..
	try {
		Acad::ErrorStatus es;
		AcDbBlockTable* pTable;
		es = acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbBlockTableIterator* pTIter;
		es = pTable->newIterator(pTIter);
		if (es != Acad::eOk) { pTable->close(); throw es; }

		AcDbBlockTableRecord* pRecord;
		for (pTIter->start(); !pTIter->done(); pTIter->step()) {
			es = pTIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			if (pRecord->objectId() == idBlkDef) { pRecord->close(); continue; }

			AcDbBlockTableRecordIterator* pRIter;
			es = pRecord->newIterator(pRIter);
			if (es != Acad::eOk) { pRecord->close(); continue; }

			for (pRIter->start(); !pRIter->done(); pRIter->step()) {
				AcDbEntity* pEnt;
				es = pRIter->getEntity(pEnt, AcDb::kForRead);
				if (es != Acad::eOk) continue;

				AcDbObjectId idTemp = AcDbObjectId::kNull;
				if (pEnt->isKindOf(AcDbBlockReference::desc())) {
					if (AcDbBlockReference::cast(pEnt)->blockTableRecord() == idBlkDef)
						idTemp = pEnt->objectId();
				}
				pEnt->close();

				if (idTemp != AcDbObjectId::kNull && !idArray.contains(idTemp)) 
					idArray.append(idTemp);
			}

			delete pRIter;
			pRecord->close();
		}

		delete pTIter;
		pTable->close();

		return true;
	}
	catch (Acad::ErrorStatus es) {
	//	acrx_abort("에러 발생 !! 'GetBlkRefIdArray' : %s", acadErrorStatusText(es));
		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생 !! 'GetBlkRefIdArray' : %s"), acadErrorStatusText(es)); 
		ads_alert(buf);
		return false;
	}
}
*/
bool GetBlkRefIdArray(const AcDbObjectId& idBlkDef, AcDbObjectIdArray& idArray)
{ // for R15..
	try {
		Acad::ErrorStatus es;
		AcDbBlockTableRecord* pRecord;
		es = acdbOpenObject(pRecord, idBlkDef, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbBlockReferenceIdIterator* pIter;
		es = pRecord->newBlockReferenceIdIterator(pIter);
		if (es != Acad::eOk) { pRecord->close(); throw es; }

		for (pIter->start(); !pIter->done(); pIter->step()) {
			AcDbObjectId idBlkRef;
			es = pIter->getBlockReferenceId(idBlkRef);
			if (es != Acad::eOk) {
				delete pIter;
				pRecord->close();
				throw es;
			}

			if (!idArray.contains(idBlkRef)) idArray.append(idBlkRef);
		}

		delete pIter;
		pRecord->close();

		return true;
	}
	catch (Acad::ErrorStatus es) {
	//	acrx_abort("에러 발생 !! 'GetBlkRefIdArray' : %s", acadErrorStatusText(es));
		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생 !! 'GetBlkRefIdArray' : %s"), acadErrorStatusText(es)); 
		ads_alert(buf);
		return false;
	}
}

bool ImportDwgAsBlock(const TCHAR* DwgPath, const TCHAR* ToName, AcDbObjectId& blkDefId)  
{
	TCHAR szToName[64];  
	if (!ToName || !ToName[0]) {
		TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR]; 
		TCHAR fname[_MAX_FNAME], ext[_MAX_EXT]; 
		_tsplitpath(DwgPath, drive, dir, fname, ext);  
		_tcscpy(szToName, fname); 
	} else _tcscpy(szToName, ToName);

	Acad::ErrorStatus es;
	AcDbObjectId idBlock;
	if (IsBlockInThisDwg(szToName, idBlock)) {
		if (AfxMessageBox(_T("이미 도면안에 존재하는 블럭 정의입니다. 재정의하시겠습니까?"), 
			MB_YESNO|MB_ICONQUESTION) == IDNO) {
			blkDefId = idBlock;
			return true;
		}
	}

	try {
		//AcDbDatabase *extDatabase = new AcDbDatabase(Adesk::kFalse); // for R14
		//AcDbDatabase extDatabase(Adesk::kFalse); // for R14
		AcDbDatabase extDatabase(false, true); // for R15

//-- by iknow... 2005.10.5 --//		
		es = extDatabase.readDwgFile(DwgPath, (AcDbDatabase::OpenMode)AcDbDatabase::kForReadAndAllShare);
//		es = extDatabase.readDwgFile(DwgPath);
//
		if (es != Acad::eOk) throw es;

		if (!HandleDictInBlock(extDatabase)) return false;

		AcDbDatabase *pTempDb;
		//es = extDatabase.wblock(pTempDb, list, extDatabase.insbase());
		es = extDatabase.wblock(pTempDb);
		if (es != Acad::eOk) throw es;

		AcDbObjectId newblockId;
		es = acdbCurDwg()->insert(newblockId, szToName, pTempDb);
		delete pTempDb;
		if (es != Acad::eOk) throw es;

		blkDefId = newblockId;

		return true;
	}
	catch (Acad::ErrorStatus es) {
	//	acrx_abort("에러 발생 !! 'ImportDwgAsBlock' : %s", acadErrorStatusText(es));
		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생 !! 'ImportDwgAsBlock' : %s"), acadErrorStatusText(es)); 
		ads_alert(buf);
		return false;
	}
}

bool ImportBlockInDwg(const TCHAR* DwgPath, const TCHAR* BlockName, const TCHAR* ToName, AcDbObjectId& blkDefId) 
{
	TCHAR szToName[64]; 
	if (!ToName || !ToName[0])
		_tcscpy(szToName, BlockName); 
	else _tcscpy(szToName, ToName); 

	Acad::ErrorStatus es;
	AcDbObjectId idBlock;
	if (IsBlockInThisDwg(szToName, idBlock)) {
		if (AfxMessageBox(_T("이미 도면안에 존재하는 블럭 정의입니다. 재정의하시겠습니까?"), 
			MB_YESNO|MB_ICONQUESTION) == IDNO) {
			blkDefId = idBlock;
			return true;
		}
	}

	try {
		//AcDbDatabase *extDatabase = new AcDbDatabase(Adesk::kFalse); // for R14
		//AcDbDatabase extDatabase(Adesk::kFalse); // for R14
		AcDbDatabase extDatabase(false, true); // for R15
//-- by iknow... 2005.10.5 --//		
		es = extDatabase.readDwgFile(DwgPath, (AcDbDatabase::OpenMode)AcDbDatabase::kForReadAndAllShare);
//		es = extDatabase.readDwgFile(DwgPath);
//
		if (es != Acad::eOk) throw es;

		AcDbBlockTable *pBT;
		es = extDatabase.getBlockTable(pBT, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbObjectId idBlock;
		es = pBT->getAt(BlockName, idBlock);
		pBT->close();
		if (es != Acad::eOk) throw es;

	// 문제는, dim block으로 쓰이는 녀석을 가져올 때이다.
	// type A의 경우, R14에서는 잘 되지만, R15에서는 여전히 eSelfReference 에러가 발생한다.
	// 그래서 R15에서는 type B와 같이 AcDbDatabase::wblockCloneObjects() 함수를 사용하였다.
	/*
		// type A ...
		AcDbObjectId idStyle = extDatabase.dimstyle();
		extDatabase.setDimstyle(AcDbObjectId::kNull);
		AcDbObjectId dimblk = extDatabase.dimblk(); // for R15
		extDatabase.setDimblk(AcDbObjectId::kNull);
		AcDbObjectId dimblk1 = extDatabase.dimblk1(); // for R15
		extDatabase.setDimblk1(AcDbObjectId::kNull);
		AcDbObjectId dimblk2 = extDatabase.dimblk2(); // for R15
		extDatabase.setDimblk2(AcDbObjectId::kNull);
		AcDbObjectId dimldrblk = extDatabase.dimldrblk(); // for R15
		extDatabase.setDimldrblk(AcDbObjectId::kNull);

		AcDbDatabase *pTempDb;
		es = extDatabase.wblock(pTempDb, idBlock);
		if (es != Acad::eOk) {
			extDatabase.setDimstyle(idStyle);
			extDatabase.setDimblk(dimblk);
			extDatabase.setDimblk1(dimblk1);
			extDatabase.setDimblk2(dimblk2);
			extDatabase.setDimldrblk(dimldrblk);
			throw es;
		}

		AcDbObjectId newblockId;
		es = acdbCurDwg()->insert(newblockId, szToName, pTempDb);
		delete pTempDb;
		if (es != Acad::eOk) {
			extDatabase.setDimstyle(idStyle);
			extDatabase.setDimblk(dimblk);
			extDatabase.setDimblk1(dimblk1);
			extDatabase.setDimblk2(dimblk2);
			extDatabase.setDimldrblk(dimldrblk);
			throw es;
		}

		blkDefId = newblockId;

		extDatabase.setDimstyle(idStyle);
		extDatabase.setDimblk(dimblk);
		extDatabase.setDimblk1(dimblk1);
		extDatabase.setDimblk2(dimblk2);
		extDatabase.setDimldrblk(dimldrblk);
	*/
		// type B ...
		AcDbObjectIdArray idArr;
		idArr.append(idBlock);

		AcDbObjectId idTable;
		AcDbBlockTable* pTable;
		es = acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;
		idTable = pTable->objectId();
		pTable->close();

		AcDbIdMapping idMap;
		es = acdbCurDwg()->wblockCloneObjects(idArr, idTable, idMap, AcDb::kDrcReplace);
		if (es != Acad::eOk) throw es;

		return true;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생 !! 'ImportBlockInDwg' : %s"), acadErrorStatusText(es)); 
		ads_alert(buf);
		return false;
	}
}

// There is a bug in ARX that causes extension dictionaries
// to appear to be soft owners of their contents.  This causes
// the contents to be skipped during wblock.  To fix this we
// must explicitly tell the extension dictionary to be a hard
// owner of it's entries.
//
bool HandleDictInBlock(AcDbDatabase& extDatabase)
{	
	try {
		Acad::ErrorStatus es;
		AcDbBlockTable* pBT;
		es = extDatabase.getBlockTable(pBT, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbBlockTableRecord* pBTR;
		es = pBT->getAt(ACDB_MODEL_SPACE, pBTR, AcDb::kForRead);
		pBT->close();
		if (es != Acad::eOk) throw es;

		AcDbBlockTableRecordIterator* pIT;
		es = pBTR->newIterator(pIT);
		if (es != Acad::eOk) {
			pBTR->close();
			throw es;
		}

		AcDbObjectId id;
	//	AcDbObjectIdArray list;
		for ( ; !pIT->done(); pIT->step()) 
		{
			if (Acad::eOk == pIT->getEntityId(id)) 
			{
			//	list.append(id);
				AcDbEntity *pEnt;
				if ( Acad::eOk == pIT->getEntity(pEnt, AcDb::kForRead)) 
				{
					AcDbObjectId obj;
					if ((obj = pEnt->extensionDictionary()) != AcDbObjectId::kNull)
					{
						AcDbDictionary *pDict = NULL;
						acdbOpenObject(pDict, obj, AcDb::kForWrite);
						if (pDict)
						{
							pDict->setTreatElementsAsHard(Adesk::kTrue);
							pDict->close();
						}
					}
					pEnt->close();
				}
			}
		}

		delete pIT;
		pBTR->close();
		return true;
	}
	catch (Acad::ErrorStatus es) {
	//	acrx_abort("에러 발생 !! 'HandleDictInBlock' : %s", acadErrorStatusText(es));
		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생 !! 'HandleDictInBlock' : %s"), acadErrorStatusText(es)); 
		ads_alert(buf);
		return false;
	}
}

bool DeleteBlockDef(AcDbObjectId idBlkDef)
{
	try {
		Acad::ErrorStatus es;
		AcDbObjectIdArray idarrBlkRef;
		if (!GetBlkRefIdArray(idBlkDef, idarrBlkRef)) return false;

		if (idarrBlkRef.isEmpty() == Adesk::kFalse) {// Block Reference를 하나 이상 가지고 있다면..
			if (AfxMessageBox(_T("하나 이상의 블럭 참조가 존재합니다. 그래도 삭제하시겠습니까?"), 
				MB_YESNO|MB_ICONQUESTION) == IDNO) return true; // ...

			AcDbObjectIdArray idArr;
			int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
			for (i=0; i<idarrBlkRef.length(); i++) {
				AcDbBlockReference *pRef;
				es = acdbOpenObject(pRef, idarrBlkRef[i], AcDb::kForWrite);
				if (es != Acad::eOk) throw es;

				AcDbObjectId idTemp = pRef->ownerId();
				if (!idArr.contains(idTemp)) idArr.append(idTemp);

				es = pRef->erase();
				if (es != Acad::eOk) throw es;

				pRef->close();
			}

			for (i=0; i<idArr.length(); i++) {
				AcDbEntity* pEnt;
				if (acdbOpenObject(pEnt, idArr[i], AcDb::kForWrite) != Acad::eOk)
					continue;

				if (_tcsicmp(pEnt->isA()->name(), _T("CpAoOpening"))==0) 
					pEnt->erase();
				pEnt->close();
			}
		}

		AcDbBlockTableRecord* pRecord;
		es = acdbOpenObject(pRecord, idBlkDef, AcDb::kForWrite);
		if (es != Acad::eOk) throw es;

		es = pRecord->erase();
		if (es != Acad::eOk) throw es;

		pRecord->close();

		return true;
	}
	catch (Acad::ErrorStatus es) {
	//	acrx_abort("에러 발생 !! 'DeleteBlockDef' : %s", acadErrorStatusText(es));
		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생 !! 'DeleteBlockDef' : %s"), acadErrorStatusText(es)); 
		ads_alert(buf);
		return false;
	}
}

bool ReplaceBlockDef(AcDbObjectId idFrom, AcDbObjectId idTo)
{
	if (idFrom == idTo) return true;

	bool ret = true;
	AcDbObjectIdArray idarrBlkRef;
	if (!GetBlkRefIdArray(idFrom, idarrBlkRef)) return false;

	for (int i=0; i<idarrBlkRef.length(); i++) {
		if (!ModifyBlockRef(idarrBlkRef[i], idTo)) {
			ret = false;
			break;
		}
	}

	return ret;
}

bool GetBlockDef(AcDbObjectId idBlkRef, AcDbObjectId& idBlkDef)
{
	try {
		Acad::ErrorStatus es;
		AcDbEntity* pEnt;
		AcDbBlockReference *pBlkRef;
		es = acdbOpenObject(pEnt, idBlkRef, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		if (_tcsicmp(pEnt->isA()->name(), _T("CpAoOpening"))==0) { 
			pEnt->close();

			AcDbObjectId idSubEnt;
			if (!cpaoGetSubEntId(idBlkRef, idSubEnt)) return false;
			return GetBlockDef(idSubEnt, idBlkDef);
		}

		if (!pEnt->isKindOf(AcDbBlockReference::desc())) {
			pEnt->close();
			throw Acad::eNotThatKindOfClass;
		}
		pBlkRef = AcDbBlockReference::cast(pEnt);
		idBlkDef = pBlkRef->blockTableRecord();
		pBlkRef->close();

		return true;
	}
	catch (Acad::ErrorStatus es) {
	//	acrx_abort("에러 발생 !! 'GetBlockDef' : %s", acadErrorStatusText(es));
		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생 !! 'GetBlockDef' : %s"), acadErrorStatusText(es)); 
		ads_alert(buf);
		return false;
	}
}

bool ModifyBlockRef(AcDbObjectId idBlkRef, AcDbObjectId idBlkDef)
{
	AcDbObjectId idTemp;
	if (!GetBlockDef(idBlkRef, idTemp)) return false;
	if (idBlkDef == idTemp) return true;

	try {
		Acad::ErrorStatus es;
		AcDbEntity* pEnt;
		AcDbBlockReference *pBlkRef;
		es = acdbOpenObject(pEnt, idBlkRef, AcDb::kForWrite);
		if (es != Acad::eOk) throw es;

		if (_tcsicmp(pEnt->isA()->name(), _T("CpAoOpening"))==0) { 
			pEnt->close();

			AcDbObjectId idSubEnt;
			if (!cpaoGetSubEntId(idBlkRef, idSubEnt)) return false;
			return ModifyBlockRef(idSubEnt, idBlkDef);
		}

		if (!pEnt->isKindOf(AcDbBlockReference::desc())) {
			pEnt->close();
			throw Acad::eNotThatKindOfClass;
		}
		pBlkRef = AcDbBlockReference::cast(pEnt);
		AcDbObjectId idOwner = pBlkRef->ownerId();
		es = pBlkRef->setBlockTableRecord(idBlkDef);
		pBlkRef->close();
		if (es != Acad::eOk) throw es;

		AcDbObject* pObj;
		es = acdbOpenObject(pObj, idOwner, AcDb::kForRead);
		if (es != Acad::eOk) throw es;
		if (_tcsicmp(pObj->isA()->name(), _T("CpAoOpening"))==0) { 
			pObj->upgradeOpen();
			AcDbEntity::cast(pObj)->recordGraphicsModified();
		}
		pObj->close();

		return true;
	}
	catch (Acad::ErrorStatus es) {
	//	acrx_abort("에러 발생 !! 'ModifyBlockRef' : %s", acadErrorStatusText(es));
		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생 !! 'ModifyBlockRef' : %s"), acadErrorStatusText(es)); 
		ads_alert(buf);
		return false;
	}
}

bool GetBlockDefName(AcDbObjectId idBlkRef, AcDbObjectId& idBlkDef, TCHAR* pszName) 
{
	if (!GetBlockDef(idBlkRef, idBlkDef)) return false;

	try {
		Acad::ErrorStatus es;
		AcDbBlockTableRecord *pBlkDef;
		es = acdbOpenObject(pBlkDef, idBlkDef, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		TCHAR *temp; 
		es = pBlkDef->getName(temp);
		if (es != Acad::eOk) {
			pBlkDef->close();
			throw es;
		}

		_tcscpy(pszName, temp); 
		free(temp);

		pBlkDef->close();
		return true;
	}
	catch (Acad::ErrorStatus es) {
	//	acrx_abort("에러 발생 !! 'GetBlockDefName' : %s", acadErrorStatusText(es));
		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생 !! 'GetBlockDefName' : %s"), acadErrorStatusText(es)); 
		ads_alert(buf);
		return false;
	}
}

bool CreateBlockRef(AcDbObjectId idBlkDef
					, AcDbObjectId& idBlkRef
					, AcGePoint3d ptBase
					, AcGeScale3d scale
					, double dAngle // radian
					, const TCHAR* LN, int LC 
					)
{
	try {
		Acad::ErrorStatus es;
		AcDbBlockReference *pBlock = new AcDbBlockReference(ptBase, idBlkDef);
		es = pBlock->setScaleFactors(scale);
		if (es != Acad::eOk) { delete pBlock; throw es; }
		es = pBlock->setRotation(dAngle);
		if (es != Acad::eOk) { delete pBlock; throw es; }
		es = pBlock->setLayer(LN);
		if (es != Acad::eOk) { delete pBlock; throw es; }
		es = pBlock->setColorIndex(LC);
		if (es != Acad::eOk) { delete pBlock; throw es; }
		es = postToDb(pBlock, idBlkRef);
		if (es != Acad::eOk) { delete pBlock; throw es; }
		pBlock->close();
		return true;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생 !! 'CreateBlockRef' : %s"), acadErrorStatusText(es)); 
		ads_alert(buf);
		return false;
	}
}

AcDbObjectId InsertBlock(const TCHAR* pszFilename, 
						 const TCHAR* pszToName, 
						 AcGePoint3d ipt,
						 TCHAR LN[256], 
						 int LC,
						 AcGeScale3d scale,
						 double dAngle) // radian
{
	AcDbObjectId idBlock;
	if (!ImportDwgAsBlock(pszFilename, pszToName, idBlock)) return AcDbObjectId::kNull;

	AcDbObjectId objId;
	if (!CreateBlockRef(idBlock, objId, ipt, scale, dAngle, LN, LC)) return AcDbObjectId::kNull;

	return objId;
}