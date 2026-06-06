// made by lado

#include "StdAfx.h"
#include "StdArx.h"

Acad::ErrorStatus TS_String2Id(const TCHAR* pStr, AcDbObjectId& id)	
{
	//  Get a pointer to the drawing's textstyle table
    //
    AcDbTextStyleTable* pTextStyleTable;
    Acad::ErrorStatus err;
	err = acdbCurDwg()->getTextStyleTable(pTextStyleTable, AcDb::kForRead);
    if (err != Acad::eOk) return err;

    // Get the id of the textstyle with the name in 'pStr' (even if it's
    // erased) and place it in 'id'.  
    //
    err = pTextStyleTable->getAt(pStr, id, Adesk::kTrue);

    pTextStyleTable->close();

    return err;
}

Acad::ErrorStatus TS_Id2String(AcDbObjectId id, TCHAR* pStr)	
{
	AcDbTextStyleTableRecord* pRecord;
	Acad::ErrorStatus err;
	err = acdbOpenObject(pRecord, id, AcDb::kForRead);
	if (err != Acad::eOk) return err;

	TCHAR* pName = NULL;	
	err = pRecord->getName(pName);
	if (err == Acad::eOk) {
		_tcscpy(pStr, pName);	
		free(pName);
	}
	pRecord->close();

	return err;
}
