#include "stdafx.h"

//----------------------------------------------------------------
// 지정하는 SymbolTable을 open하여 리턴한다.
//----------------------------------------------------------------
AcDbSymbolTable* rg_OpenSymbolTable(AcDbDatabase* pDB, LPCTSTR lpsType, BOOL bWritable)
{
	if(pDB == NULL) return NULL;

    AcDbSymbolTable* symTbl = NULL;
	AcDb::OpenMode openMode = (bWritable ? AcDb::kForWrite : AcDb::kForRead);
	
	CString stype = lpsType;
    if (stype == _T("BLOCK")){
		AcDbBlockTable* symTbl;
		if (pDB->getBlockTable(symTbl, openMode)==Acad::eOk)
			return symTbl;
	}
	else if (stype == _T("DIMSTYLE")){
		AcDbDimStyleTable* dimTbl;
		if (pDB->getDimStyleTable(dimTbl, openMode)==Acad::eOk)
			return dimTbl;
	}
	else if (stype == _T("LAYER")){
		AcDbLayerTable* layerTbl;
		if (pDB->getLayerTable(layerTbl, openMode)==Acad::eOk)
			return layerTbl;
	}
    else if (stype == _T("LINETYPE")){
		AcDbLinetypeTable* ltypeTbl;
		if (pDB->getLinetypeTable(ltypeTbl, openMode)==Acad::eOk)
			return ltypeTbl;
	}
    else if (stype == _T("TEXTSTYLE")){
		AcDbTextStyleTable* textTbl;
		if (pDB->getTextStyleTable(textTbl, openMode)==Acad::eOk)
			return textTbl;
	}
    else if (stype == _T("APPLICATION")){
		AcDbRegAppTable* appTbl;
		if (pDB->getRegAppTable(appTbl, openMode)==Acad::eOk)
			return appTbl;
	}

	return NULL;
}

AcDbSymbolTable* rg_OpenSymbolTable(LPCTSTR lpsType, BOOL bWritable)
{
	AcDbDatabase* pDB = acdbCurDwg();
	return rg_OpenSymbolTable(pDB, lpsType, bWritable);
}

//----------------------------------------------------------------
// 지정하는 SymbolTableRecord을 open하여 리턴한다.
//----------------------------------------------------------------
AcDbSymbolTableRecord* rg_OpenSymbolTableRecord(AcDbObjectId objID, BOOL bWritable, BOOL openErased)
{
	AcDbObject* pObj= rg_OpenObject(objID, bWritable, openErased);
	if (!pObj) return NULL;

	AcDbSymbolTableRecord* pLayRecord = AcDbSymbolTableRecord::cast(pObj);
	
	return pLayRecord;
}

//----------------------------------------------------------------
// 지정하는 이름의 심볼 ObjectID를 리턴한다.
//----------------------------------------------------------------
AcDbObjectId rg_GetSymbolObjectId(AcDbDatabase* pDB, LPCTSTR lpsType, LPCTSTR lpsBlkName)
{
    AcDbSymbolTable* symTbl = rg_OpenSymbolTable(pDB, lpsType, false);
	if (!symTbl) return NULL;

	AcDbObjectId objId = NULL;
	BOOL ret = (symTbl->getAt(lpsBlkName, objId)==Acad::eOk);

    symTbl->close();

	return (ret ? objId : NULL);
}

AcDbObjectId rg_GetSymbolObjectId(LPCTSTR lpsType, LPCTSTR lpsBlkName)
{
	AcDbDatabase* pDB = acdbCurDwg();
	return rg_GetSymbolObjectId(pDB, lpsType, lpsBlkName);
}

//----------------------------------------------------------------
// 지정하는 이름의 심볼이 존재하는지 검사한다.
//----------------------------------------------------------------
bool rg_SymbolExist(AcDbDatabase* pDB, LPCTSTR lpsType, LPCTSTR sName)
{
	AcDbSymbolTable* symTbl = rg_OpenSymbolTable(pDB, lpsType, false);
	if (!symTbl)
		return false;

	bool symExists = symTbl->has(sName);
	symTbl->close();

	return symExists;
}

//----------------------------------------------------------------
// 지정하는 이름의 심볼이 존재하는지 검사한다.
//----------------------------------------------------------------
bool rg_SymbolExist(LPCTSTR lpsType, LPCTSTR sName)
{
	AcDbSymbolTable* symTbl = rg_OpenSymbolTable(lpsType, false);
	if (!symTbl)
		return false;

    bool symExists = symTbl->has(sName);
    symTbl->close();

    return symExists;
}

//----------------------------------------------------------------
// 지정하는 SymbolTableRecord의 이름을 리턴한다.
//----------------------------------------------------------------
CString	rg_GetSymbolTableRecordName(AcDbObjectId objID)
{
	CString sName = _T("");
	if (!objID || objID.isNull())
		return sName;

	AcDbSymbolTableRecord* pRecord = NULL;
	pRecord = rg_OpenSymbolTableRecord(objID, false, true);
	if (!pRecord)
		return sName;

    TCHAR* psName = NULL;
	pRecord->getName(psName);
	sName.Format(_T("%s"), psName);

	pRecord->close();

	return sName;
}

//----------------------------------------------------------------
// 지정하는 SymbolTable의 이름 리스트를 리턴한다.
//----------------------------------------------------------------
RgStringArray rg_GetSymbolTableNameList(LPCTSTR lpsType)
{
	AcDbDatabase* pDB = acdbCurDwg();
	return rg_GetSymbolTableNameList(pDB, lpsType);
}

RgStringArray rg_GetSymbolTableNameList(AcDbDatabase* pDB, LPCTSTR lpsType)
{
	AcDbSymbolTable* pTable = rg_OpenSymbolTable(pDB, lpsType, false);

	AcDbSymbolTableIterator *pIterator;
	pTable->newIterator(pIterator);

	RgStringArray slist;
	for( ; !pIterator->done(); pIterator->step())
	{
		AcDbSymbolTableRecord *pTableRecord;
		pIterator->getRecord(pTableRecord, AcDb::kForRead);

		TCHAR* sName;
		pTableRecord->getName(sName);
		slist.Append(sName);

		pTableRecord->close();
	}

	delete pIterator; 

	pTable->close();

	return slist;
}

//----------------------------------------------------------------
// layername에 해당하는 레이어 이름을 다시 설정한다.
//----------------------------------------------------------------
void rg_SetLayerName(AcDbDatabase* pDB, LPCTSTR layername, LPCTSTR newlayername)
{
	Acad::ErrorStatus   es;

	AcDbLayerTable *pLayerTable;
	AcDbLayerTableRecord* pRec;

	rg_LockEnable();

	pDB->getLayerTable(pLayerTable, AcDb::kForWrite);
	es = pLayerTable->getAt(layername, pRec, AcDb::kForWrite, Adesk::kFalse) /*const*/;

	if(es == Acad::eOk)
	{
		pRec->upgradeOpen();
		pRec->setName(newlayername);
		pRec->close();
	}

	pLayerTable->close();

	AcDbLayerStateManager* pLayerState = pDB->getLayerStateManager();
	if(pLayerState != NULL)
	{
		pLayerState->saveLayerState(_T("TEMP_STATE"), AcDbLayerStateManager::kAll, AcDbObjectId::kNull);
		pLayerState->restoreLayerState(_T("TEMP_STATE"));
		pLayerState->deleteLayerState(_T("TEMP_STATE"));
	}

	rg_LockDisable();
}

void rg_SetLayerName(LPCTSTR layername, LPCTSTR newlayername)
{
	AcDbDatabase* pDB = acdbCurDwg();
	rg_SetLayerName(pDB, layername, newlayername);
}

//----------------------------------------------------------------
// layername에 해당하는 레이어 Lock을 설정/해제한다.
//----------------------------------------------------------------
void rg_SetLayerLock(AcDbDatabase* pDB, LPCTSTR layername, bool bLock)
{
	Acad::ErrorStatus   es;

	AcDbLayerTable *pLayerTable;
	AcDbLayerTableRecord* pRec;

	rg_LockEnable();

	pDB->getLayerTable(pLayerTable, AcDb::kForWrite);
	es = pLayerTable->getAt(layername, pRec, AcDb::kForWrite, Adesk::kFalse) /*const*/;

	if(es == Acad::eOk)
	{
		pRec->setIsLocked(bLock);
		pRec->close();
	}

	pLayerTable->close();

	AcDbLayerStateManager* pLayerState = pDB->getLayerStateManager();
	if(pLayerState != NULL)
	{
		pLayerState->saveLayerState(_T("TEMP_STATE"), AcDbLayerStateManager::kAll, AcDbObjectId::kNull);
		pLayerState->restoreLayerState(_T("TEMP_STATE"));
		pLayerState->deleteLayerState(_T("TEMP_STATE"));
	}

	//acDocManager->sendStringToExecute(acDocManager->document(acdbCurDwg()), _T("Regen "));

	rg_LockDisable();
}

void rg_SetLayerLock(LPCTSTR layername, bool bLock)
{
	AcDbDatabase* pDB = acdbCurDwg();
	rg_SetLayerLock(pDB, layername, bLock);
}

//----------------------------------------------------------------
// layername에 해당하는 레이어 가 Lock되어 있는지 검사
//----------------------------------------------------------------
bool rg_IsLayerLock(AcDbDatabase* pDB, LPCTSTR layername)
{
	Acad::ErrorStatus es;

	AcDbLayerTable *pLayerTable;
	AcDbLayerTableRecord* pRec;

	rg_LockEnable();

	bool isLock = false;

	if(Acad::eOk != pDB->getLayerTable(pLayerTable, AcDb::kForWrite))
	{
		rg_LockDisable();
		return true;
	}

	es = pLayerTable->getAt(layername, pRec, AcDb::kForRead, Adesk::kFalse) /*const*/;

	if(es == Acad::eOk)
	{
		isLock = pRec->isLocked();
		pRec->close();
	}

	pLayerTable->close();

	rg_LockDisable();

	return isLock;
}

bool rg_IsLayerLock(LPCTSTR layername)
{
	AcDbDatabase* pDB = acdbCurDwg();
	return rg_IsLayerLock(pDB, layername);
}

//----------------------------------------------------------------
// layername에 해당하는 레이어 Freez을 설정/해제한다.
//----------------------------------------------------------------
void rg_SetLayerFreez(AcDbDatabase* pDB, LPCTSTR layername, bool bFrozen)
{
	Acad::ErrorStatus   es;

	AcDbLayerTable *pLayerTable;
	AcDbLayerTableRecord* pRec;

	rg_LockEnable();

	pDB->getLayerTable(pLayerTable, AcDb::kForWrite);
	es = pLayerTable->getAt(layername, pRec, AcDb::kForWrite, Adesk::kFalse) /*const*/;

	if(es == Acad::eOk)
	{
		pRec->setIsFrozen(bFrozen);
		pRec->close();
	}

	pLayerTable->close();

	AcDbLayerStateManager* pLayerState = pDB->getLayerStateManager();
	if(pLayerState != NULL)
	{
		pLayerState->saveLayerState(_T("TEMP_STATE"), AcDbLayerStateManager::kAll, AcDbObjectId::kNull);
		pLayerState->restoreLayerState(_T("TEMP_STATE"));
		pLayerState->deleteLayerState(_T("TEMP_STATE"));
	}

	rg_LockDisable();
}

void rg_SetLayerFreez(LPCTSTR layername, bool bFrozen)
{
	AcDbDatabase* pDB = acdbCurDwg();
	rg_SetLayerFreez(pDB, layername, bFrozen);
}

//----------------------------------------------------------------
// layername에 해당하는 레이어 Off을 설정/해제한다.
//----------------------------------------------------------------
void rg_SetLayerOff(AcDbDatabase* pDB, LPCTSTR layername, bool bOff)
{
	Acad::ErrorStatus   es;

	AcDbLayerTable *pLayerTable;
	AcDbLayerTableRecord* pRec;

	rg_LockEnable();

	pDB->getLayerTable(pLayerTable, AcDb::kForWrite);
	es = pLayerTable->getAt(layername, pRec, AcDb::kForWrite, Adesk::kFalse) /*const*/;

	if(es == Acad::eOk)
	{
		pRec->setIsOff(bOff);
		pRec->close();
	}

	pLayerTable->close();

	AcDbLayerStateManager* pLayerState = pDB->getLayerStateManager();
	if(pLayerState != NULL)
	{
		pLayerState->saveLayerState(_T("TEMP_STATE"), AcDbLayerStateManager::kAll, AcDbObjectId::kNull);
		pLayerState->restoreLayerState(_T("TEMP_STATE"));
		pLayerState->deleteLayerState(_T("TEMP_STATE"));
	}

	rg_LockDisable();
}

void rg_SetLayerOff(LPCTSTR layername, bool bOff)
{
	AcDbDatabase* pDB = acdbCurDwg();
	rg_SetLayerOff(pDB, layername, bOff);
}

//----------------------------------------------------------------
// layername에 해당하는 레이어 Color를 설정한다.
//----------------------------------------------------------------
void rg_SetLayerColor(AcDbDatabase* pDB, LPCTSTR layername, int color)
{
	Acad::ErrorStatus   es;

	AcDbLayerTable *pLayerTable;
	AcDbLayerTableRecord* pRec;

	rg_LockEnable();

	pDB->getLayerTable(pLayerTable, AcDb::kForWrite);
	es = pLayerTable->getAt(layername, pRec, AcDb::kForWrite, Adesk::kFalse) /*const*/;

	if(es == Acad::eOk)
	{
		AcCmColor acol;
		acol.setColorIndex((Adesk::UInt16)color);
		pRec->setColor(acol);
		pRec->close();
	}

	pLayerTable->close();

	AcDbLayerStateManager* pLayerState = pDB->getLayerStateManager();
	if(pLayerState != NULL)
	{
		pLayerState->saveLayerState(_T("TEMP_STATE"), AcDbLayerStateManager::kAll, AcDbObjectId::kNull);
		pLayerState->restoreLayerState(_T("TEMP_STATE"));
		pLayerState->deleteLayerState(_T("TEMP_STATE"));
	}

	rg_LockDisable();
}

void rg_SetLayerColor(LPCTSTR layername, int color)
{
	AcDbDatabase* pDB = acdbCurDwg();
	rg_SetLayerColor(pDB, layername, color);
}

//----------------------------------------------------------------
// layername에 해당하는 레이어 LineType를 설정한다.
//----------------------------------------------------------------
void rg_SetLayerLineType(AcDbDatabase* pDB, LPCTSTR layername, AcDbObjectId ltID)
{
	Acad::ErrorStatus   es;

	AcDbLayerTable *pLayerTable;
	AcDbLayerTableRecord* pRec;

	rg_LockEnable();

	pDB->getLayerTable(pLayerTable, AcDb::kForWrite);
	es = pLayerTable->getAt(layername, pRec, AcDb::kForWrite, Adesk::kFalse) /*const*/;

	if(es == Acad::eOk)
	{
		pRec->setLinetypeObjectId(ltID);
		pRec->close();
	}

	pLayerTable->close();

	AcDbLayerStateManager* pLayerState = pDB->getLayerStateManager();
	if(pLayerState != NULL)
	{
		pLayerState->saveLayerState(_T("TEMP_STATE"), AcDbLayerStateManager::kAll, AcDbObjectId::kNull);
		pLayerState->restoreLayerState(_T("TEMP_STATE"));
		pLayerState->deleteLayerState(_T("TEMP_STATE"));
	}

	rg_LockDisable();
}

void rg_SetLayerLineType(LPCTSTR layername, AcDbObjectId ltID)
{
	AcDbDatabase* pDB = acdbCurDwg();
	rg_SetLayerLineType(pDB, layername, ltID);
}

//----------------------------------------------------------------
// layername에 해당하는 레이어 LineWeight를 다시 설정한다.
//----------------------------------------------------------------
void rg_SetLayerLineWeight(AcDbDatabase* pDB, LPCTSTR layername, AcDb::LineWeight lweight)
{
	Acad::ErrorStatus   es;

	AcDbLayerTable *pLayerTable;
	AcDbLayerTableRecord* pRec;

	rg_LockEnable();

	acdbCurDwg()->getLayerTable(pLayerTable, AcDb::kForWrite);
	es = pLayerTable->getAt(layername, pRec, AcDb::kForWrite, Adesk::kFalse) /*const*/;

	if(es == Acad::eOk)
	{
		pRec->setLineWeight(lweight);
		pRec->close();
	}

	pLayerTable->close();

	AcDbLayerStateManager* pLayerState = acdbCurDwg()->getLayerStateManager();
	if(pLayerState != NULL)
	{
		pLayerState->saveLayerState(_T("TEMP_STATE"), AcDbLayerStateManager::kAll, AcDbObjectId::kNull);
		pLayerState->restoreLayerState(_T("TEMP_STATE"));
		pLayerState->deleteLayerState(_T("TEMP_STATE"));
	}

	rg_LockDisable();
}

void rg_SetLayerLineWeight(LPCTSTR layername, AcDb::LineWeight lweight)
{
	AcDbDatabase* pDB = acdbCurDwg();
	rg_SetLayerLineWeight(pDB, layername, lweight);
}

void rg_GetLayerProp(AcDbDatabase* pDB, TCHAR* layname, int& icolor, CString& ltype)
{
	Acad::ErrorStatus   es;

	AcDbObjectId objId;
	AcDbLayerTable *pLayerTable;
	AcDbLayerTableRecord *pRec;

	icolor=7;
	ltype=_T("CONTINUOUS");

	pDB->getLayerTable(pLayerTable, AcDb::kForRead);

	if(pLayerTable->has(layname)==Adesk::kTrue) {
		if((es = pLayerTable->getAt(layname, pRec, AcDb::kForRead, Adesk::kFalse))== Acad::eOk){/*const*/;
		icolor = pRec->color().colorIndex();
		objId = pRec->linetypeObjectId();
		ltype = rg_GetSymbolTableRecordName(objId);
		pRec->close();
		}
	}
	pLayerTable->close();	
}

void rg_GetLayerProp(TCHAR* layname, int& icolor, CString& ltype)
{
	AcDbDatabase* pDB = acdbCurDwg();
	rg_GetLayerProp(pDB, layname, icolor, ltype);
}


bool rg_HasLayer(AcDbDatabase* pDb, TCHAR* layname)
{
	Acad::ErrorStatus   es;

	AcDbLayerTable* pLT;

	if((es = pDb->getLayerTable(pLT, AcDb::kForRead)) != Acad::eOk) 
	{
		return false;
	}

	AcDbLayerTableRecord* pLTR;
	if((es = pLT->getAt(layname, pLTR, AcDb::kForRead)) != Acad::eOk)
	{
		pLT->close();
		return false;
	}

	pLTR->close();
	pLT->close();

	return true;
}

bool rg_HasLayer(TCHAR* layname)
{
	AcDbDatabase* pDB = acdbCurDwg();
	return rg_HasLayer(pDB, layname);
}

//----------------------------------------------------------------
// 새로운 레이어를 만든다.
//----------------------------------------------------------------
void rg_CreateLayer(TCHAR* layname)
{
	AcDbLayerTable *pLayerTable;

	rg_LockEnable();

	acdbCurDwg()->getLayerTable(pLayerTable, AcDb::kForWrite);

	AcDbLayerTableRecord *pLayerTableRecord = new AcDbLayerTableRecord;
	pLayerTableRecord->setName(layname);

	AcDbLinetypeTable *pLinetypeTbl;
	acdbCurDwg()->getLinetypeTable(pLinetypeTbl, AcDb::kForRead);

	AcDbObjectId ltypeObjId;
	pLinetypeTbl->getAt(_T("CONTINUOUS"), ltypeObjId);
	pLinetypeTbl->close();
	pLayerTableRecord->setLinetypeObjectId(ltypeObjId);

	pLayerTable->add(pLayerTableRecord);
	pLayerTable->close();
	pLayerTableRecord->close();

	rg_LockDisable(); 
}

bool rg_CreateLayer(LPCTSTR sName, int color, CString linetype, AcDb::LineWeight lineweight)
{
	//--- 이미 존재하면
	if (rg_SymbolExist(_T("LAYER"), sName))
	{
		rg_SetLayerColor(sName, color);
		
		AcDbObjectId linetypeId = rg_GetSymbolObjectId(_T("LINETYPE"), linetype);
		if(linetypeId == NULL) linetypeId = rg_LoadLineType(linetype);

		rg_SetLayerLineType(sName, linetypeId);
		rg_SetLayerLineWeight(sName, lineweight);

		return true;
	}

	rg_LockEnable();

    AcDbLayerTableRecord* newRec = new AcDbLayerTableRecord;
	if (newRec->setName(sName)!=Acad::eOk)
	{
        newRec->close();
		rg_LockDisable();
		delete newRec;
		return false;
	}

    AcCmColor cmColor;
    cmColor.setColorIndex(color);
    newRec->setColor(cmColor);
	
	AcDbObjectId linetypeId = rg_GetSymbolObjectId(_T("LINETYPE"), linetype);
	if(linetypeId == NULL){
		linetypeId = rg_LoadLineType(linetype);
		newRec->setLinetypeObjectId(linetypeId);
	}else{
		newRec->setLinetypeObjectId(linetypeId);
	}
	
	newRec->setLineWeight(lineweight);

    newRec->setIsFrozen(false);
    newRec->setIsOff(false);
    newRec->setVPDFLT(false);
    newRec->setIsLocked(false);
	
	AcDbSymbolTable* pTable = rg_OpenSymbolTable(_T("LAYER"), true);
	if (!pTable){
		rg_LockDisable();
		delete newRec;
		return false;
	}
	if (pTable->add(newRec) != Acad::eOk){
		pTable->close();
		rg_LockDisable();
        delete newRec;
		return false;
	}

	newRec->close();
	pTable->close();

	rg_LockDisable();

	return true;
}

void rg_SetCLayer(TCHAR* layname)
{
	Acad::ErrorStatus   es;

	TCHAR* clayname;
	AcCmColor color;
	CString lineType;

	AcDbLayerTable* pLT;

	rg_LockEnable();

	if ((es = acdbCurDwg()->getLayerTable(pLT, AcDb::kForWrite)) != Acad::eOk) 
	{
		ads_alert(_T("Error getting LayerTable of DWG"));
		rg_LockDisable(); 

		return;
	}

	AcDbLayerTableIterator* pLIT;
	if (Acad::eOk != pLT->newIterator(pLIT, Adesk::kTrue, Adesk::kTrue )) 
	{
		ads_alert(_T("Error iterating model space of DWG"));
		pLT->close();
		rg_LockDisable(); 

		return;
	}
	AcDbObjectId layerid,linetyId;
	AcDbLayerTableRecord* pLTR;
	for ( ; !pLIT->done(); pLIT->step(Adesk::kTrue, Adesk::kTrue)) 
	{
		if (Acad::eOk == pLIT->getRecord(pLTR, AcDb::kForRead, Adesk::kFalse))
		{
			pLTR->getName(clayname);

			if(_tcscmp(layname, clayname) == 0)
			{
				layerid = pLTR->id();
				color = pLTR->color();
				linetyId = pLTR->linetypeObjectId();

				pLTR->close();
				delete pLIT;
				pLT->close();

				acdbCurDwg()->setClayer(layerid);
				acdbCurDwg()->setCecolor(color);
				acdbCurDwg()->setCeltype(linetyId);

				rg_LockDisable(); 

				return;
			}
			pLTR->close();
		}
	}
	delete pLIT;
	pLT->close();
	rg_LockDisable(); 

	rg_CreateLayer(layname);

	return;
}

bool rg_PurgeLayer(AcDbDatabase* pDb)
{
	Acad::ErrorStatus   es;

	AcDbLayerTable *pLayerTable;

	if((es = pDb->getLayerTable(pLayerTable, AcDb::kForRead)) != Acad::eOk)
	{
		AfxMessageBox(_T("Couldn't get the layer table"));
		return false;
	}

	AcDbLayerTableIterator* pLT_Iterator;
	if((es = pLayerTable->newIterator(pLT_Iterator)) != Acad::eOk)
	{
		AfxMessageBox(_T("Couldn't get a new layer table iterator"));
		pLayerTable->close();
		return false;
	}

	pLayerTable->close();
	AcDbObjectIdArray LayerNotRefAry;
	AcDbObjectId id;
	for(; !pLT_Iterator->done(); pLT_Iterator->step())
	{
		if((es = pLT_Iterator->getRecordId(id)) != Acad::eOk)
			continue;
		LayerNotRefAry.append(id);
	}
	delete pLT_Iterator;

	if(pDb->purge(LayerNotRefAry) != Acad::eOk)
	{
		AfxMessageBox(_T("Purge failed !"));
		return false;
	}

	for (int i =0 ; i < LayerNotRefAry.length () ; i++ )
	{ 
		if(pLayerTable->has(LayerNotRefAry[i]))
		{	
			AcDbLayerTableRecord* pRecord;
			CString layname = rg_GetSymbolTableRecordName(LayerNotRefAry[i]);
			pLayerTable->getAt(layname.GetBuffer(layname.GetLength()-1), pRecord, AcDb::kForWrite);
			if(pRecord)
			{
				pRecord->erase(Adesk::kTrue);
				pRecord->close();
			}
		}
	}

	return true;
}

//----------------------------------------------------------------
// file_name에서 linetype을 로드한다.
//----------------------------------------------------------------
AcDbObjectId rg_LoadLineType(AcDbDatabase* pDB, LPCTSTR linetype, CString file_name)
{
	Acad::ErrorStatus es;
	AcDbLinetypeTable* pLTable;

	if(file_name.IsEmpty())
	{
		CString sProduct;

		LPCTSTR pRegKey = NULL;
#if (defined(_ACR19)||defined(_ACR23))
		pRegKey = acdbHostApplicationServices()->getMachineRegistryProductRootKey();
#else
		pRegKey = acrxProductKey();
#endif

		file_name = _T("acad.lin");

		rg_GetRegValue(HKEY_LOCAL_MACHINE, pRegKey, _T("ProductName"), sProduct);

		if(sProduct.Find(_T("LT"))>=0 || sProduct.Find(_T("lt"))>=0)
		{

#if	(defined(_ACR15) || defined(_ACR16))
			file_name = _T("aclt.lin"); 
#else
			file_name = _T("acadlt.lin"); 
#endif
		}
	}

	rg_LockEnable();

	es=pDB->getLinetypeTable(pLTable,AcDb::kForWrite);
	if (pLTable->has(linetype)!=Adesk::kTrue) 
	{
		pLTable->close();
		if ((es=acdbLoadLineTypeFile(linetype, file_name.GetBuffer(file_name.GetLength()), pDB)) != Acad::eOk) { 
			ads_printf(_T("error : %s"), acadErrorStatusText(es)); 
			pLTable->close();
			rg_LockDisable();
			return NULL;
		}
	}
	else
	{
		AcDbObjectId linetypeId;
		es = pLTable->getAt(linetype,linetypeId);
		pLTable->close();

		rg_LockDisable();
		return linetypeId;
	}
	
	rg_LockDisable();

	return NULL;
}

AcDbObjectId rg_LoadLineType(LPCTSTR linetype, CString file_name)
{
	AcDbDatabase* pDB = acdbCurDwg();
	return rg_LoadLineType(pDB, linetype, file_name);
}

AcDbObjectId rg_LoadLineType(AcDbDatabase* pDB, LPCTSTR linetype, RgStringArray& fileNameList)
{
	Acad::ErrorStatus es;
	AcDbLinetypeTable* pLTable;

	rg_LockEnable();

	es=pDB->getLinetypeTable(pLTable,AcDb::kForWrite);
	if (pLTable->has(linetype)!=Adesk::kTrue) {
		pLTable->close();
		for(int in=0; in<fileNameList.Length(); in++)
		{
			if ((es=acdbLoadLineTypeFile(linetype, fileNameList[in], pDB)) == Acad::eOk) { 
				es=pDB->getLinetypeTable(pLTable,AcDb::kForWrite);
				AcDbObjectId linetypeId;
				pLTable->getAt(linetype,linetypeId);
				pLTable->close();				

				rg_LockDisable(); 
				return linetypeId;
			}
		}
	}else{
		
		AcDbObjectId linetypeId;
		pLTable->getAt(linetype,linetypeId);
		pLTable->close();

		rg_LockDisable(); 
		return linetypeId;
	}

	rg_LockDisable(); 
	return NULL;
}

AcDbObjectId rg_LoadLineType(LPCTSTR linetype, RgStringArray& fileNameList)
{
	AcDbDatabase* pDB = acdbCurDwg();
	return rg_LoadLineType(pDB, linetype, fileNameList);
}

int rg_GetLineTypeList(AcDbDatabase* pDb, RgLineTypeArray* linetypelist)
{
	AcDbLinetypeTable* pLtTable = (AcDbLinetypeTable*)rg_OpenSymbolTable(pDb, _T("LINETYPE"), false);

	AcDbLinetypeTableIterator *pLtIterator;
	pLtTable->newIterator(pLtIterator);

	linetypelist->RemoveAll();

	RgStringArray slist;
	for( ; !pLtIterator->done(); pLtIterator->step())
	{
		AcDbLinetypeTableRecord *pLtTableRecord;
		pLtIterator->getRecord(pLtTableRecord, AcDb::kForRead);

		TCHAR* sName, *sDesc;
		pLtTableRecord->getName(sName);
		pLtTableRecord->asciiDescription(sDesc);

		RLINE_TYPE lt;
		lt.sName.Format(_T("%s"), sName);
		lt.sDescription.Format(_T("%s"), sDesc);
		linetypelist->Append(lt);

		pLtTableRecord->close();
	}

	delete pLtIterator; 

	pLtTable->close();

	return 0;
}

bool rg_HasLineType(AcDbDatabase* pDb, TCHAR* linetype)
{
	Acad::ErrorStatus es;
	AcDbLinetypeTable* pLTable;
	bool ret = true;

	es=pDb->getLinetypeTable(pLTable,AcDb::kForRead);
	if (pLTable->has(linetype)!=Adesk::kTrue) {
		ret = false;	
	}

	pLTable->close();

	return ret;
}

bool rg_SetLineTypeName(TCHAR* linetype, TCHAR* newlinetype)
{
	Acad::ErrorStatus   es;

	AcDbLinetypeTable* pLT;

	if((es = acdbCurDwg()->getLinetypeTable(pLT, AcDb::kForRead)) != Acad::eOk) 
	{
		ads_alert(_T("Error getting LineTypeTable of DWG"));
		return false;
	}

	AcDbLinetypeTableRecord* pLTR;
	if((es = pLT->getAt(linetype, pLTR, AcDb::kForRead)) != Acad::eOk)
	{
		ads_alert(_T("Error getting LineTypeTableRecord of DWG"));
		pLT->close();
		return false;
	}

	es = pLTR->upgradeOpen();
	if((es = pLTR->setName(newlinetype)) != Acad::eOk)
	{
		acutPrintf (_T("Error Change LineType!"));  
	}

	pLTR->close();
	pLT->close();

	return true;
}

//----------------------------------------------------------------
// 새로운 문자스타일을 만든다.
//----------------------------------------------------------------
bool rg_CreateTextstyle(LPCTSTR sName, LPCTSTR sEngFont, LPCTSTR sKorFont, double rTxsz)
{
	//--- 이미 존재하면
	if (rg_SymbolExist(_T("TEXTSTYLE"), sName)){
		return true;
	}

	rg_LockEnable();

    AcDbTextStyleTableRecord* newRec = new AcDbTextStyleTableRecord;
	if (newRec->setName(sName)!=Acad::eOk){
        newRec->close();
		rg_LockDisable();
		delete newRec;
		return false;
	}

	if (newRec->setFileName(sEngFont)!=Acad::eOk){
		rg_LockDisable();
		delete newRec;
		return false;
	}

	if (sKorFont != _T("") && newRec->setBigFontFileName(sKorFont)!=Acad::eOk)
	{
		rg_LockDisable();
		delete newRec;
		return false;
	}

    newRec->setTextSize(rTxsz);
    newRec->setObliquingAngle(0.0);
    newRec->setXScale(1.0);

	AcDbSymbolTable* pTable = rg_OpenSymbolTable(_T("TEXTSTYLE"), true);
	if (!pTable){
		rg_LockDisable();
		delete newRec;
		return false;
	}
	if (pTable->add(newRec) != Acad::eOk){
		pTable->close();
		rg_LockDisable();
        delete newRec;
		return false;
	}

	newRec->close();
	pTable->close();

	rg_LockDisable();

	return true;
}

//----------------------------------------------------------------
// 새로운 치수스타일을 만든다.
//----------------------------------------------------------------
bool rg_CreateDimstyle(LPCTSTR sName, int color, int colorT, LPCTSTR sArowBlk, LPCTSTR sStyleTxt, double scale,
					 double rTxsz, double rArowSz, double rEXE, double	rEXO)
{
	//--- 이미 존재하면
	if (rg_SymbolExist(_T("DIMSTYLE"), sName))
	{
		return true;
	}

	rg_LockEnable();

    AcDbDimStyleTableRecord* newRec = new AcDbDimStyleTableRecord;
	if (newRec->setName(sName)!=Acad::eOk){
        newRec->close();
		rg_LockDisable();
		delete newRec;
		return false;
	}

	AcCmColor acol;
	acol.setColorIndex(color);		
	newRec->setDimclrd(acol);
	newRec->setDimclre(acol);
	acol.setColorIndex(colorT);
	newRec->setDimclrt(acol);
	newRec->setDimblk(sArowBlk);
	newRec->setDimtxt(rTxsz);
	newRec->setDimgap(rTxsz/2.0);
	newRec->setDimexe(rEXE);
	newRec->setDimexo(rEXO);
	newRec->setDimasz(rArowSz);
	newRec->setDimtih(0);
	newRec->setDimdec(0);
	newRec->setDimtad(1);
	newRec->setDimtoh(0);

	AcDbObjectId objID = rg_GetSymbolObjectId(_T("TEXTSTYLE"), sStyleTxt);
	if (!objID.isNull())
		newRec->setDimtxsty(objID);

	newRec->setDimscale(scale);

	AcDbSymbolTable* pTable = rg_OpenSymbolTable(_T("DIMSTYLE"), true);
	if (!pTable){
		delete newRec;
		rg_LockDisable();
		return false;
	}
	if (pTable->add(newRec) != Acad::eOk){
		pTable->close();
        delete newRec;
		rg_LockDisable();
		return false;
	}

	newRec->close();
	pTable->close();

	rg_LockDisable();

	return true;
}


TCHAR*  rg_GetLayoutName(AcDbEntity* pEnt)
{
	AcDbSymbolTableRecord* pSBR = rg_OpenSymbolTableRecord(pEnt->blockId(), false);
	if(!pSBR){ 
		pEnt->close(); return NULL;
	}

	AcDbBlockTableRecord* pBTR = AcDbBlockTableRecord::cast(pSBR);
	if(!pBTR){ 
		pEnt->close(); 
		pSBR->close(); 
		return NULL;
	}

	AcDbObject* pObj = rg_OpenObject(pBTR->getLayoutId(), false);
	if(!pObj){ 
		pEnt->close();
		pBTR->close(); 
		return NULL;
	}

	AcDbLayout* playout =  AcDbLayout::cast(pObj);
	if(!playout){ 
		pEnt->close(); pBTR->close(); pObj->close(); 
		return _T(""); 
	}

	TCHAR* layName = NULL;
	playout->getLayoutName(layName);

	playout->close();
	pBTR->close();

	return layName;
}

TCHAR* rg_GetLayoutName(AcDbObjectId EntId)
{
	AcDbEntity* pEnt = rg_OpenEntity(EntId, false, false);
	if(pEnt) 
		return NULL;

	TCHAR* layName = rg_GetLayoutName(pEnt);
	pEnt->close();

	return layName;
}
