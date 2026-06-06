#include "stdafx.h"
#include "textstyle.h"

AcDbObjectId getTextStyleId(CString textstyle)
{
	Acad::ErrorStatus      es;
	AcDbTextStyleTable *pTable;
	AcDbTextStyleTableIterator *pIter;
	AcDbTextStyleTableRecord *pRecord;
	es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForWrite);
	if (es != Acad::eOk) return NULL;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return NULL;	
	}
	TCHAR *str=NULL;	
	AcDbObjectId objId = NULL;
	for( ; !pIter->done(); pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForWrite);
		if (es != Acad::eOk) {
			delete pIter;
			pTable->close();
			return NULL;
		}
		pRecord->getName(str);
		
		if (!textstyle.CompareNoCase(str)) {
			delete pIter;
			objId = pRecord->objectId();
			pRecord->close();
			pTable->close();
			return objId;
		}
		pRecord->close();
	}
	delete pIter;
	pTable->close();
	return NULL;
}