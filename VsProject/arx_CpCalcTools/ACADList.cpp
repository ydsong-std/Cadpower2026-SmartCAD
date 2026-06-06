#include "stdafx.h"
#include "AcadList.h"

CList<LayerRecord*, LayerRecord*> g_LayerList;
CStringList g_TextStyleList;

void GetLayerList(CList<LayerRecord *, LayerRecord *>& List)
{
	List.RemoveAll(); //aswk 020109 수정...
	AcDbLayerTable *pTable=NULL;
	if (acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead) != Acad::eOk) {
		ads_printf(_T("\n<*ERROR*> fail to open layer table."));	
		return;
	}
	AcDbLayerTableIterator *pIter=NULL;
	pTable->newIterator(pIter);
	AcDbLayerTableRecord *pRecord=NULL;
	for (; !pIter->done(); pIter->step()) {
		AcCmColor cm;
		pIter->getRecord(pRecord, AcDb::kForRead);
		TCHAR *name = NULL;	
		pRecord->getName(name);
		cm = pRecord->color();
		{
			LayerRecord *LR = new LayerRecord;
			LR->Name = name;		// x64...
			LR->ByLayer = cm.colorIndex();
			LR->ByBlock = 0;
			List.AddTail(LR);
		}
		delete name;
		pRecord->close();
	}
	delete pIter;
	pTable->close();
}

void GetTextStyleList(CStringList& List)
{
	List.RemoveAll(); //aswk 020109 수정...
	AcDbTextStyleTable *pTable=NULL;
	if (acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead) != Acad::eOk) {
		ads_printf(_T("\n<*ERROR*> fail to open layer table."));	
		return;
	}
	AcDbTextStyleTableIterator *pIter=NULL;
	pTable->newIterator(pIter);
	AcDbTextStyleTableRecord *pRecord=NULL;
	for (; !pIter->done(); pIter->step()) {
		pIter->getRecord(pRecord, AcDb::kForRead);
		TCHAR *name = NULL;	
		pRecord->getName(name);
		CString Name;
		Name = name;		// x64...
		List.AddTail(Name);
		delete name;
		pRecord->close();
	}
	delete pIter;
	pTable->close();
}