#include "stdafx.h"

void ApCmdHideObject();
void ApCmdShowObject();
void ApCmdLayerOff();
void ApCmdLayerOn();
void ApCmdLayerAllOn();
void ApCmdColorOff();
void ApCmdColorOn();
void ApCmdColorAllOn();


void ApSetEntityVisibility(AcDbEntity* pEnt,BOOL bVisible);
void ApSetEntityVisibility(AcDbObjectId eId,BOOL bVisible);
void ApSetEntityVisibility(AcDbObjectIdArray idArr,BOOL bVisible);
void ApSetEntityVisibility(AcDbObjectId beId,BOOL bVisible,BOOL bExclusive);
void ApSetColorVisibility(int nColor,BOOL bVisible,BOOL bExclusive);
void ApSetColorVisibility(BOOL bAllVisible);
void ApSetEntVisibility(BOOL bAllVisible);
BOOL ApGetEntityLayer(AcDbObjectId eId,AcDbObjectId& layerRecord);
void ApLayerOff(AcDbObjectId layerRecord);
void ApLayerOn(AcDbObjectId layerRecord);
void ApLayerAllOn();

void ApCmdHideObject()
{	
	ads_printf(_T("\n선택 객체 끄기..."));	

	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction())	return;

	for(;;){
		AcDbObjectIdArray idArr;

		if(!xacSelectEntList(_T("\n>> 엔터티를 선택하세요:"),idArr)) return;	
		ApSetEntityVisibility(idArr,FALSE);
	}
}

void ApCmdShowObject()
{
	ads_printf(_T("\n객체 모두 켜기..."));	

	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction())	return;

	ApSetEntVisibility(TRUE);
}



void ApCmdLayerOff()
{
	AcDbObjectId eId,layerRecord;
	AcGePoint3d pt;
	
	for(;;){
		short ret;
		if(xacSelectEntity(_T("\n>> 레이어를 읽어올 기준 요소를 선택하세요."),eId,pt,ret)) break;	
		else{
			if(ret==RTCAN) return;
		}
	}
	
	if(!ApGetEntityLayer(eId,layerRecord)) return;
	
	ApLayerOff(layerRecord);	
}

void ApCmdLayerOn()
{
	AcDbObjectId eId,layerRecord;
	AcGePoint3d pt;
	

	for(;;){
		short ret;

		if(xacSelectEntity(_T("\n>> 레이어를 읽어올 기준 요소를 선택하세요."),eId,pt,ret)) break;	
		else{
			if(ret==RTCAN) return;
		}
	}
	
	if(!ApGetEntityLayer(eId,layerRecord)) return;
	
	ApLayerOn(layerRecord);	
}

void ApCmdLayerAllOn()
{
	ApLayerAllOn();	
}

void ApCmdColorOff()
{
	AcDbObjectId eId;
	AcGePoint3d pt;
	int nColor;

	for(;;){
		short ret;
		if(xacSelectEntity(_T("\n>> 색상을 읽어올 기준 요소를 선택하세요."),eId,pt,ret)) break;	
		else{
			if(ret==RTCAN) return;
		}
	}
	
	nColor=xacGetEntityColor(eId);

	ApSetColorVisibility(nColor,FALSE,FALSE);
}

void ApCmdColorOn()
{
	AcDbObjectId eId;
	AcGePoint3d pt;
	int nColor;

	for(;;){
		short ret;
		if(xacSelectEntity(_T("\n>> 색상을 읽어올 기준 요소를 선택하세요."),eId,pt,ret)) break;	
		else{
			if(ret==RTCAN) return;
		}
	}
	
	nColor=xacGetEntityColor(eId);
	
	ApSetColorVisibility(nColor,FALSE,TRUE);
}

void ApCmdColorAllOn()
{
	ApSetEntVisibility(TRUE);
}


void ApSetEntityVisibility(AcDbEntity* pEnt,BOOL bVisible)
{
	if(bVisible) pEnt->setVisibility(AcDb::kVisible);
	else		 pEnt->setVisibility(AcDb::kInvisible);
}


void ApSetEntityVisibility(AcDbObjectId eId,BOOL bVisible)
{
	AcDbEntity* pEnt;
	if(acdbOpenObject(pEnt, eId, AcDb::kForWrite)!= Acad::eOk) return;
	if(pEnt==NULL) return;
	
	ApSetEntityVisibility(pEnt,bVisible);
	pEnt->close();
}

void ApSetEntityVisibility(AcDbObjectIdArray idArr,BOOL bVisible)
{	
	for(int i=0;i<idArr.length();i++){
		AcDbEntity *pEnt=NULL;
		acdbOpenObject(pEnt, idArr[i],AcDb::kForWrite);
		if(pEnt!=NULL){
			ApSetEntityVisibility(pEnt,bVisible);
			pEnt->close();
		}
	}
}


void ApSetColorVisibility(int nColor,BOOL bVisible,BOOL bExclusive)
{
    AcDbDatabase *pDb = acdbHostApplicationServices()->workingDatabase();    

    AcDbBlockTable *pBlkTbl;
    pDb->getBlockTable(pBlkTbl, AcDb::kForRead);

    AcDbBlockTableRecord *pBlkTblRcd;
    pBlkTbl->getAt(ACDB_MODEL_SPACE, pBlkTblRcd, AcDb::kForRead);
    pBlkTbl->close();

    AcDbBlockTableRecordIterator *pBlkTblRcdItr;
    pBlkTblRcd->newIterator(pBlkTblRcdItr);

    AcDbEntity *pEnt;
	int entCol;

	for (pBlkTblRcdItr->start(); !pBlkTblRcdItr->done(); pBlkTblRcdItr->step())
    {
		Acad::ErrorStatus status;

		//잠겨져 있는 레이어의 엔터티를 open한 경우에는 eOnLockedLayer(87)을 리턴함.
        status=pBlkTblRcdItr->getEntity(pEnt,AcDb::kForWrite);              
		if(pEnt!=NULL && status == Acad::eOk){ 
			entCol=xacGetEntityColor(pEnt);
			
			if(bExclusive){
				if(entCol!=nColor) ApSetEntityVisibility(pEnt,bVisible);
			}
			else{				
				if(entCol==nColor) ApSetEntityVisibility(pEnt,bVisible);
			}
			
			pEnt->close();
						
		}
		
	}
	pBlkTblRcd->close();
    delete pBlkTblRcdItr;
}

void ApSetEntityVisibility(AcDbObjectId beId,BOOL bVisible,BOOL bExclusive)
{
    AcDbDatabase *pDb = acdbHostApplicationServices()->workingDatabase();    

    AcDbBlockTable *pBlkTbl;
    pDb->getBlockTable(pBlkTbl, AcDb::kForRead);

    AcDbBlockTableRecord *pBlkTblRcd;
    pBlkTbl->getAt(ACDB_MODEL_SPACE, pBlkTblRcd, AcDb::kForRead);
    pBlkTbl->close();

    AcDbBlockTableRecordIterator *pBlkTblRcdItr;
    pBlkTblRcd->newIterator(pBlkTblRcdItr);

    AcDbEntity *pEnt;
	

    for (pBlkTblRcdItr->start(); !pBlkTblRcdItr->done(); pBlkTblRcdItr->step())
    {
		Acad::ErrorStatus status;
		//잠겨져 있는 레이어의 엔터티를 open한 경우에는 eOnLockedLayer(87)을 리턴함.
        status=pBlkTblRcdItr->getEntity(pEnt,AcDb::kForWrite);              
		if(pEnt!=NULL && status == Acad::eOk){        		
			if(bExclusive){
				if(pEnt->objectId()!=beId) ApSetEntityVisibility(pEnt,bVisible);
			}
			else{				
				if(pEnt->objectId()==beId) ApSetEntityVisibility(pEnt,bVisible);
			}
			
			pEnt->close();
						
		}
	}
	pBlkTblRcd->close();
    delete pBlkTblRcdItr;
}

void ApSetColorVisibility(BOOL bAllVisible)
{
    AcDbDatabase *pDb = acdbHostApplicationServices()->workingDatabase();    

    AcDbBlockTable *pBlkTbl;
    pDb->getBlockTable(pBlkTbl, AcDb::kForRead);

    AcDbBlockTableRecord *pBlkTblRcd;
    pBlkTbl->getAt(ACDB_MODEL_SPACE, pBlkTblRcd, AcDb::kForRead);
    pBlkTbl->close();

    AcDbBlockTableRecordIterator *pBlkTblRcdItr;
    pBlkTblRcd->newIterator(pBlkTblRcdItr);

    AcDbEntity *pEnt;

    for (pBlkTblRcdItr->start(); !pBlkTblRcdItr->done(); pBlkTblRcdItr->step())
    {
		Acad::ErrorStatus status;
		//잠겨져 있는 레이어의 엔터티를 open한 경우에는 eOnLockedLayer(87)을 리턴함.
        status=pBlkTblRcdItr->getEntity(pEnt,AcDb::kForWrite);              
		if(pEnt!=NULL && status == Acad::eOk){         
			ApSetEntityVisibility(pEnt,bAllVisible);
			pEnt->close();				
		}
	}
	pBlkTblRcd->close();
    delete pBlkTblRcdItr;
}

void ApSetEntVisibility(BOOL bAllVisible)
{
    AcDbDatabase *pDb = acdbHostApplicationServices()->workingDatabase();    

    AcDbBlockTable *pBlkTbl;
    pDb->getBlockTable(pBlkTbl, AcDb::kForRead);

    AcDbBlockTableRecord *pBlkTblRcd;
    pBlkTbl->getAt(ACDB_MODEL_SPACE, pBlkTblRcd, AcDb::kForRead);
    pBlkTbl->close();

    AcDbBlockTableRecordIterator *pBlkTblRcdItr;
    pBlkTblRcd->newIterator(pBlkTblRcdItr);

    AcDbEntity *pEnt;

    for (pBlkTblRcdItr->start(); !pBlkTblRcdItr->done(); pBlkTblRcdItr->step())
    {
		Acad::ErrorStatus status;
		//잠겨져 있는 레이어의 엔터티를 open한 경우에는 eOnLockedLayer(87)을 리턴함.
        status=pBlkTblRcdItr->getEntity(pEnt,AcDb::kForWrite);              
		if(pEnt!=NULL && status == Acad::eOk){ 
        	ApSetEntityVisibility(pEnt,bAllVisible);
			pEnt->close();				
		}
	}
	pBlkTblRcd->close();
    delete pBlkTblRcdItr;
}

BOOL ApGetEntityLayer(AcDbObjectId eId,AcDbObjectId& layerRecord)
{
	AcDbEntity *pEnt=NULL;
	acdbOpenObject(pEnt, eId,AcDb::kForRead);
	if(pEnt!=NULL){
		layerRecord=pEnt->layerId();		
		pEnt->close();
		return TRUE;
	}
	return FALSE;
}

void ApLayerOff(AcDbObjectId layerRecord)
{
	AcDbLayerTableRecord *pRecord=NULL;
	acdbOpenObject(pRecord, layerRecord,AcDb::kForWrite);
	if(pRecord!=NULL){
		pRecord->setIsOff(true);		
		pRecord->close();	
	}	
}

void ApLayerOn(AcDbObjectId layerRecord)
{
	AcDbDatabase *pDb = acdbHostApplicationServices()->workingDatabase();    
	AcDbLayerTable *pLayerTable;
    pDb->getLayerTable(pLayerTable,AcDb::kForRead);
    
    AcDbLayerTableIterator *pIterator;
    pLayerTable->newIterator(pIterator);
    
    AcDbLayerTableRecord *pLayerTableRecord;
    
    for (; !pIterator->done(); pIterator->step()) {
        pIterator->getRecord(pLayerTableRecord, AcDb::kForWrite);
		if(pLayerTableRecord->objectId()!=layerRecord) pLayerTableRecord->setIsOff(true);
        pLayerTableRecord->close();		
    }
    delete pIterator;
    pLayerTable->close();	
}

void ApLayerAllOn()
{
	AcDbDatabase *pDb = acdbHostApplicationServices()->workingDatabase();    
	AcDbLayerTable *pLayerTable;
    pDb->getLayerTable(pLayerTable,AcDb::kForRead);
    
    AcDbLayerTableIterator *pIterator;
    pLayerTable->newIterator(pIterator);
    
    AcDbLayerTableRecord *pLayerTableRecord;
    
    for (; !pIterator->done(); pIterator->step()) {
        pIterator->getRecord(pLayerTableRecord, AcDb::kForWrite);
		pLayerTableRecord->setIsOff(false);
        pLayerTableRecord->close();		
    }
    delete pIterator;
    pLayerTable->close();	
}