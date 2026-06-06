// made by lado

#include "stdafx.h"
#include "stdarx.h"
#include "DimBlkFunc.h"
#include "acestext.h"

static bool getDimBlkName(const AcDbObjectId& idExt, TCHAR* buf)	
{
	if (idExt == AcDbObjectId::kNull) return false;

	Acad::ErrorStatus es;

	try {
	//	AcDbBlockReference* pBlkRef;
	//	es = acdbOpenObject(pBlkRef, idExt, AcDb::kForRead);
	//	if (es != Acad::eOk) throw es;
	//	AcDbObjectId idBlkDef = pBlkRef->blockTableRecord();
	//	pBlkRef->close();

		AcDbBlockTableRecord* pRecord;
		es = acdbOpenObject(pRecord, idExt, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		TCHAR* pBuf;	
		es = pRecord->getName(pBuf);
		if (es != Acad::eOk) { pRecord->close(); throw es; }

		_tcscpy(buf, pBuf);	
		free(pBuf);
		pRecord->close();

		return true;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생!! 'getDimBlkName' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return false;
	}
}

static bool getDimBlkId(AcDbDatabase* pDatabase, const TCHAR* pszName, AcDbObjectId& idExt)	
{
	if (pszName == NULL) return false;

	Acad::ErrorStatus es;

	try {
		AcDbBlockTable* pTable;
		es = pDatabase->getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;
/*
		AcDbBlockTableIterator* pIter;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) throw es;

		AcDbObjectId idBlkDef;
		AcDbBlockTableRecord* pRecord;
		for (pIter->start(); !pIter->done(); pIter->step()) {
			es = pIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			char* buf;
			pRecord->getName(buf);
			if (stricmp(buf, pszName)==0) idBlkDef = pRecord->objectId();
			free(buf);
			pRecord->close();
		}

		delete pIter;
		pTable->close();
		if (idBlkDef == AcDbObjectId::kNull) throw Acad::eInvalidInput;
*/
		AcDbObjectId idBlkDef;
		es = pTable->getAt(pszName, idExt);
		pTable->close();
		if (es != Acad::eOk) throw es;

		return true;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생!! 'getDimBlkId' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return false;
	}
}

static const TCHAR buf[][16] = {	
	_T("_ArchTick"),	
	_T("_BoxBlank"),	
	_T("_BoxFilled"),	
	_T("_Closed"),	
	_T("_ClosedBlank"),	
	_T("_DatumBlank"),	
	_T("_DatumFilled"),	
	_T("_Dot"),	
	_T("_DotBlank"),	
	_T("_DotSmall"),	
	_T("_Integral"),	
	_T("_None"),	
	_T("_Oblique"),	
	_T("_Open"),	
	_T("_Open30"),	
	_T("_Open90"),	
	_T("_Origin"),	
	_T("_Origin2"), // for R15	
	_T("_Small"),	
	_T("*"),	
};

bool IsPredefinedDimBlock(const TCHAR* pBlockName)	
{
	for (int i=0; _tcsicmp(buf[i], _T("*"))!=0; i++)	
		if (_tcsicmp(pBlockName, buf[i])==0)	
			return true;

	return false;
}

static bool IsBlockInThisDwg(AcDbDatabase* pDatabase, const TCHAR* pcszBlockName, AcDbObjectId& recordId)	
{
	Acad::ErrorStatus es;
	AcDbBlockTable* pTable;
	es = pDatabase->getBlockTable(pTable, AcDb::kForRead);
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

bool ImportDimBlock(AcDbDatabase* pTargetDB,
					AcDbDatabase* pSourceDB,
					const TCHAR* pBlockName,	
					AcDbObjectId& blkDefId,
					bool bOverwrite)
{
	if (_tcslen(pBlockName) < 1) return false;	

	if (!bOverwrite && IsBlockInThisDwg(pTargetDB, pBlockName, blkDefId)) return true;

	if (IsPredefinedDimBlock(pBlockName)) return true;

	AcDbObjectId idBlkDef;
	if (!getDimBlkId(pSourceDB, pBlockName, idBlkDef)) return false;

	Acad::ErrorStatus es;

	try {
	/*	// 이걸 해야 dimblk가 제대로 들어온다.
		AcDbObjectId idStyle = pSourceDB->dimstyle();
		pSourceDB->setDimstyle(AcDbObjectId::kNull);
		AcDbObjectId dimblk = pSourceDB->dimblk(); // for R15
		pSourceDB->setDimblk(AcDbObjectId::kNull);
		AcDbObjectId dimblk1 = pSourceDB->dimblk1(); // for R15
		pSourceDB->setDimblk1(AcDbObjectId::kNull);
		AcDbObjectId dimblk2 = pSourceDB->dimblk2(); // for R15
		pSourceDB->setDimblk2(AcDbObjectId::kNull);
		AcDbObjectId dimldrblk = pSourceDB->dimldrblk(); // for R15
		pSourceDB->setDimldrblk(AcDbObjectId::kNull);

		AcDbDatabase *pTempDb;
		es = pSourceDB->wblock(pTempDb, idBlkDef);
		if (es != Acad::eOk) {
			pSourceDB->setDimstyle(idStyle);
			pSourceDB->setDimblk(dimblk);
			pSourceDB->setDimblk1(dimblk1);
			pSourceDB->setDimblk2(dimblk2);
			pSourceDB->setDimldrblk(dimldrblk);
			throw es;
		}

		AcDbObjectId newblockId;
		es = pTargetDB->insert(newblockId, pBlockName, pTempDb);
		delete pTempDb;
		if (es != Acad::eOk) {
			pSourceDB->setDimstyle(idStyle);
			pSourceDB->setDimblk(dimblk);
			pSourceDB->setDimblk1(dimblk1);
			pSourceDB->setDimblk2(dimblk2);
			pSourceDB->setDimldrblk(dimldrblk);
			throw es;
		}

		blkDefId = newblockId;

		pSourceDB->setDimstyle(idStyle);
		pSourceDB->setDimblk(dimblk);
		pSourceDB->setDimblk1(dimblk1);
		pSourceDB->setDimblk2(dimblk2);
		pSourceDB->setDimldrblk(dimldrblk);
	*/
		AcDbObjectIdArray idArr;
		idArr.append(idBlkDef);

		AcDbObjectId idTable;
		AcDbBlockTable* pTable;
		es = pTargetDB->getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;
		idTable = pTable->objectId();
		pTable->close();

		AcDbIdMapping idMap;
		es = pTargetDB->wblockCloneObjects(idArr, idTable, idMap, AcDb::kDrcReplace);
		if (es != Acad::eOk) throw es;

		return true;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생!! 'ImportDimBlock' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return false;
	}
}

bool ImportDimBlock(AcDbDatabase* pTargetDB,
					AcDbDatabase* pSourceDB,
					AcDbObjectId idBlkDef,
					AcDbObjectId& blkDefId,
					bool bOverwrite)
{
	if (idBlkDef == AcDbObjectId::kNull) return false;

	TCHAR pBlockName[64];	
	if (!getDimBlkName(idBlkDef, pBlockName)) return false;

	if (!bOverwrite && IsBlockInThisDwg(pTargetDB, pBlockName, blkDefId)) return true;

	if (IsPredefinedDimBlock(pBlockName)) return true;

	Acad::ErrorStatus es;

	try {
	/*	// 이걸 해야 dimblk가 제대로 들어온다.
		AcDbObjectId idStyle = pSourceDB->dimstyle();
		pSourceDB->setDimstyle(AcDbObjectId::kNull);
		AcDbObjectId dimblk = pSourceDB->dimblk(); // for R15
		pSourceDB->setDimblk(AcDbObjectId::kNull);
		AcDbObjectId dimblk1 = pSourceDB->dimblk1(); // for R15
		pSourceDB->setDimblk1(AcDbObjectId::kNull);
		AcDbObjectId dimblk2 = pSourceDB->dimblk2(); // for R15
		pSourceDB->setDimblk2(AcDbObjectId::kNull);
		AcDbObjectId dimldrblk = pSourceDB->dimldrblk(); // for R15
		pSourceDB->setDimldrblk(AcDbObjectId::kNull);

		AcDbDatabase *pTempDb;
		es = pSourceDB->wblock(pTempDb, idBlkDef);
		if (es != Acad::eOk) {
			pSourceDB->setDimstyle(idStyle);
			pSourceDB->setDimblk(dimblk);
			pSourceDB->setDimblk1(dimblk1);
			pSourceDB->setDimblk2(dimblk2);
			pSourceDB->setDimldrblk(dimldrblk);
			throw es;
		}

		AcDbObjectId newblockId;
		es = pTargetDB->insert(newblockId, pBlockName, pTempDb);
		delete pTempDb;
		if (es != Acad::eOk) {
			pSourceDB->setDimstyle(idStyle);
			pSourceDB->setDimblk(dimblk);
			pSourceDB->setDimblk1(dimblk1);
			pSourceDB->setDimblk2(dimblk2);
			pSourceDB->setDimldrblk(dimldrblk);
			throw es;
		}

		blkDefId = newblockId;

		pSourceDB->setDimstyle(idStyle);
		pSourceDB->setDimblk(dimblk);
		pSourceDB->setDimblk1(dimblk1);
		pSourceDB->setDimblk2(dimblk2);
		pSourceDB->setDimldrblk(dimldrblk);
	*/
		AcDbObjectIdArray idArr;
		idArr.append(idBlkDef);

		AcDbObjectId idTable;
		AcDbBlockTable* pTable;
		es = pTargetDB->getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;
		idTable = pTable->objectId();
		pTable->close();

		AcDbIdMapping idMap;
		es = pTargetDB->wblockCloneObjects(idArr, idTable, idMap, AcDb::kDrcReplace);
		if (es != Acad::eOk) throw es;

		return true;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생!! 'ImportDimBlock' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return false;
	}
}
