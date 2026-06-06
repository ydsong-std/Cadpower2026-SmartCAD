//----------------------------------------------------------------
//
//  rxSymTbl.cpp
// 
//  Author		: Lim seok woo
//  Description : rxLib symbol table handling module
//
//----------------------------------------------------------------

//-- by iknow... 2006.5.8 --//
#include "stdafx.h"		
//#include "rxLib.h"

//----------------------------------------------------------------
// Function : rxSymTbl::getBlockTable
//----------------------------------------------------------------
// Block Table 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus 
rxSymTbl::getBlockTable(AcDbBlockTable*& pTable, 
						const AcDb::OpenMode mode)
{
	AcDbDatabase *pDb = acdbCurDwg();

	return pDb->getBlockTable(pTable, mode);
}

//----------------------------------------------------------------
// Function : rxSymTbl::getDimStyleTable
//----------------------------------------------------------------
// Dimension Style Table 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus 
rxSymTbl::getDimStyleTable(AcDbDimStyleTable*& pTable, 
						   const AcDb::OpenMode mode)
{
	AcDbDatabase *pDb = acdbCurDwg();

	return pDb->getDimStyleTable(pTable, mode);
}

//----------------------------------------------------------------
// Function : rxSymTbl::getLayerTable
//----------------------------------------------------------------
// Layer Table에 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus 
rxSymTbl::getLayerTable(AcDbLayerTable*& pTable, 
						const AcDb::OpenMode mode)
{
	AcDbDatabase *pDb = acdbCurDwg();

	return pDb->getLayerTable(pTable, mode);
}

//----------------------------------------------------------------
// Function : rxSymTbl::getLinetypeTable
//----------------------------------------------------------------
// Linetype Table에 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus 
rxSymTbl::getLinetypeTable(AcDbLinetypeTable*& pTable, 
						   const AcDb::OpenMode mode)
{
	AcDbDatabase *pDb = acdbCurDwg();

	return pDb->getLinetypeTable(pTable, mode);
}

//----------------------------------------------------------------
// Function : rxSymTbl::getRegAppTable
//----------------------------------------------------------------
// Registered Application Table에 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus 
rxSymTbl::getRegAppTable(AcDbRegAppTable*& pTable, 
						 const AcDb::OpenMode mode)
{
	AcDbDatabase *pDb = acdbCurDwg();

	return pDb->getRegAppTable(pTable, mode);
}

//----------------------------------------------------------------
// Function : rxSymTbl::getTextStyleTable
//----------------------------------------------------------------
// Text Style Table에 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus 
rxSymTbl::getTextStyleTable(AcDbTextStyleTable*& pTable, 
							const AcDb::OpenMode mode)
{
	AcDbDatabase *pDb = acdbCurDwg();

	return pDb->getTextStyleTable(pTable, mode);
}

//----------------------------------------------------------------
// Function : rxSymTbl::getUCSTable
//----------------------------------------------------------------
// User Coordinate System Table에 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus 
rxSymTbl::getUCSTable(AcDbUCSTable*& pTable, 
					  const AcDb::OpenMode mode)
{
	AcDbDatabase *pDb = acdbCurDwg();

	return pDb->getUCSTable(pTable, mode);
}

//----------------------------------------------------------------
// Function : rxSymTbl::getViewportTable
//----------------------------------------------------------------
// Viewport Table에 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus 
rxSymTbl::getViewportTable(AcDbViewportTable*& pTable, 
						   const AcDb::OpenMode mode)
{
	AcDbDatabase *pDb = acdbCurDwg();

	return pDb->getViewportTable(pTable, mode);
}

//----------------------------------------------------------------
// Function : rxSymTbl::getViewTable
//----------------------------------------------------------------
// View Table에 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus 
rxSymTbl::getViewTable(AcDbViewTable*& pTable,
					   const AcDb::OpenMode mode)
{
	AcDbDatabase *pDb = acdbCurDwg();

	return pDb->getViewTable(pTable, mode);
}

//----------------------------------------------------------------
// Function : rxSymTbl::getBlockTableRecord
//----------------------------------------------------------------
// Block Table Record 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getBlockTableRecord(AcDbBlockTableRecord*& pRecord,						
							  const TCHAR* szName,
							  const AcDb::OpenMode mode)
{
	AcDbBlockTable* pTable;
	Acad::ErrorStatus es = getBlockTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, pRecord, mode);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getDimStyleTableRecord
//----------------------------------------------------------------
// Dimension Style Table Record 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getDimStyleTableRecord(AcDbDimStyleTableRecord*& pRecord, 						   
								 const TCHAR* szName,
								 const AcDb::OpenMode mode)
{
	AcDbDimStyleTable* pTable;
	Acad::ErrorStatus es = getDimStyleTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, pRecord, mode);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getLayerTableRecord
//----------------------------------------------------------------
// Layer Table Record 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getLayerTableRecord(AcDbLayerTableRecord*& pRecord, 						
							  const TCHAR* szName,
							  const AcDb::OpenMode mode)
{
	AcDbLayerTable* pTable;
	Acad::ErrorStatus es = getLayerTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, pRecord, mode);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getLinetypeTableRecord
//----------------------------------------------------------------
// Linetype Table Record 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getLinetypeTableRecord(AcDbLinetypeTableRecord*& pRecord, 						   
								 const TCHAR* szName,
								 const AcDb::OpenMode mode)
{
	AcDbLinetypeTable* pTable;
	Acad::ErrorStatus es = getLinetypeTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, pRecord, mode);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getRegAppTableRecord
//----------------------------------------------------------------
// Registered Application Table Record 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getRegAppTableRecord(AcDbRegAppTableRecord*& pRecord, 						 
							   const TCHAR* szName,
							   const AcDb::OpenMode mode)
{
	AcDbRegAppTable* pTable;
	Acad::ErrorStatus es = getRegAppTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, pRecord, mode);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getTextStyleTableRecord
//----------------------------------------------------------------
// Text Style Table Record 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getTextStyleTableRecord(AcDbTextStyleTableRecord*& pRecord, 							
								  const TCHAR* szName,
								  const AcDb::OpenMode mode)
{
	AcDbTextStyleTable* pTable;
	Acad::ErrorStatus es = getTextStyleTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, pRecord, mode);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getUCSTableRecord
//----------------------------------------------------------------
// User Coordinate System Table Record 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getUCSTableRecord(AcDbUCSTableRecord*& pRecord, 					  
							const TCHAR* szName,
							const AcDb::OpenMode mode)
{
	AcDbUCSTable* pTable;
	Acad::ErrorStatus es = getUCSTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, pRecord, mode);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getViewportTableRecord
//----------------------------------------------------------------
// Viewport Table Record 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getViewportTableRecord(AcDbViewportTableRecord*& pRecord, 						   
								 const TCHAR* szName,
								 const AcDb::OpenMode mode)
{
	AcDbViewportTable* pTable;
	Acad::ErrorStatus es = getViewportTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, pRecord, mode);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getViewTableRecord
//----------------------------------------------------------------
// View Table Record 대한 포인터를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getViewTableRecord(AcDbViewTableRecord*& pRecord, 
							 const TCHAR* szName,
							 const AcDb::OpenMode mode)
{
	AcDbViewTable* pTable;
	Acad::ErrorStatus es = getViewTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, pRecord, mode);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getBlockTableRecord
//----------------------------------------------------------------
// Block Table Record 대한 Object Id를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getBlockTableRecord(AcDbObjectId& objId,
							  const TCHAR* szName)
{
	AcDbBlockTable* pTable;
	Acad::ErrorStatus es = getBlockTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, objId);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getDimStyleTableRecord
//----------------------------------------------------------------
// Dimension Style Table Record 대한 Object Id를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getDimStyleTableRecord(AcDbObjectId& objId,
								 const TCHAR* szName)
{
	AcDbDimStyleTable* pTable;
	Acad::ErrorStatus es = getDimStyleTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, objId);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getLayerTableRecord
//----------------------------------------------------------------
// Layer Table Record 대한 Object Id를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getLayerTableRecord(AcDbObjectId& objId,
							  const TCHAR* szName)
{
	AcDbLayerTable* pTable;
	Acad::ErrorStatus es = getLayerTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, objId);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getLinetypeTableRecord
//----------------------------------------------------------------
// Linetype Table Record 대한 Object Id를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getLinetypeTableRecord(AcDbObjectId& objId,
								 const TCHAR* szName)
{
	AcDbLinetypeTable* pTable;
	Acad::ErrorStatus es = getLinetypeTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, objId);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getRegAppTableRecord
//----------------------------------------------------------------
// Registered Application Table Record 대한 Object Id를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getRegAppTableRecord(AcDbObjectId& objId,
							   const TCHAR* szName)
{
	AcDbRegAppTable* pTable;
	Acad::ErrorStatus es = getRegAppTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, objId);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getTextStyleTableRecord
//----------------------------------------------------------------
// Text Style Table Record 대한 Object Id를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getTextStyleTableRecord(AcDbObjectId& objId,
								  const TCHAR* szName)
{
	AcDbTextStyleTable* pTable;
	Acad::ErrorStatus es = getTextStyleTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, objId);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getUCSTableRecord
//----------------------------------------------------------------
// User Coordinate System Table Record 대한 Object Id를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getUCSTableRecord(AcDbObjectId& objId,
							const TCHAR* szName)
{
	AcDbUCSTable* pTable;
	Acad::ErrorStatus es = getUCSTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, objId);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getViewportTableRecord
//----------------------------------------------------------------
// Viewport Table Record 대한 Object Id를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getViewportTableRecord(AcDbObjectId& objId,
								 const TCHAR* szName)
{
	AcDbViewportTable* pTable;
	Acad::ErrorStatus es = getViewportTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, objId);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::getViewTableRecord
//----------------------------------------------------------------
// View Table Record 대한 Object Id를 얻어온다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::getViewTableRecord(AcDbObjectId& objId,
							 const TCHAR* szName)
{
	AcDbViewTable* pTable;
	Acad::ErrorStatus es = getViewTable(pTable);
    if (es != Acad::eOk) {
        return es;
    }

	es = pTable->getAt(szName, objId);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
        return es;
    }

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::isBlockTable
//----------------------------------------------------------------
// Block Table에 해당 심볼이 존재하는지의 여부를 리턴한다.
//----------------------------------------------------------------
Adesk::Boolean
rxSymTbl::isBlockTable(const TCHAR* sym)
{
	Adesk::Boolean bHas = Adesk::kFalse;
	AcDbBlockTable* pTable;

	Acad::ErrorStatus es = acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead);
    if (es != Acad::eOk) {
        return bHas;
    }

	bHas = pTable->has(sym);

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}		

	return bHas;
}

//----------------------------------------------------------------
// Function : rxSymTbl::isDimStyleTable
//----------------------------------------------------------------
// Dimension Style Table에 해당 심볼이 존재하는지의 여부를 리턴한다.
//----------------------------------------------------------------
Adesk::Boolean
rxSymTbl::isDimStyleTable(const TCHAR* sym)
{
	Adesk::Boolean bHas = Adesk::kFalse;
	AcDbDimStyleTable* pTable;

	Acad::ErrorStatus es = acdbCurDwg()->getDimStyleTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		return bHas;
	}

	bHas = pTable->has(sym);

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return bHas;
}

//----------------------------------------------------------------
// Function : rxSymTbl::isLayerTable
//----------------------------------------------------------------
// Layer Table에 해당 심볼이 존재하는지의 여부를 리턴한다.
//----------------------------------------------------------------
Adesk::Boolean
rxSymTbl::isLayerTable(const TCHAR* sym)
{
	Adesk::Boolean bHas = Adesk::kFalse;
	AcDbLayerTable* pTable;

	Acad::ErrorStatus es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		return bHas;
	}

	bHas = pTable->has(sym);

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return bHas;
}

//----------------------------------------------------------------
// Function : rxSymTbl::isLinetypeTable
//----------------------------------------------------------------
// Linetype Table에 해당 심볼이 존재하는지의 여부를 리턴한다.
//----------------------------------------------------------------
Adesk::Boolean
rxSymTbl::isLinetypeTable(const TCHAR* sym)
{
	Adesk::Boolean bHas = Adesk::kFalse;
	AcDbLinetypeTable* pTable;

	Acad::ErrorStatus es = acdbCurDwg()->getLinetypeTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		return bHas;
	}

	bHas = pTable->has(sym);

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return bHas;
}

//----------------------------------------------------------------
// Function : rxSymTbl::isRegAppTable
//----------------------------------------------------------------
// Registered Application Table에 해당 심볼이 존재하는지의 여부를 리턴한다.
//----------------------------------------------------------------
Adesk::Boolean
rxSymTbl::isRegAppTable(const TCHAR* sym)
{
	Adesk::Boolean bHas = Adesk::kFalse;
	AcDbRegAppTable* pTable;

	Acad::ErrorStatus es = acdbCurDwg()->getRegAppTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		return bHas;
	}

	bHas = pTable->has(sym);

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return bHas;
}

//----------------------------------------------------------------
// Function : rxSymTbl::isTextStyle
//----------------------------------------------------------------
// Text Style Table에 해당 심볼이 존재하는지의 여부를 리턴한다.
//----------------------------------------------------------------
Adesk::Boolean
rxSymTbl::isTextStyleTable(const TCHAR* sym)
{
	Adesk::Boolean bHas = Adesk::kFalse;
	AcDbTextStyleTable* pTable;

	Acad::ErrorStatus es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		return bHas;
	}

	bHas = pTable->has(sym);

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return bHas;
}

//----------------------------------------------------------------
// Function : rxSymTbl::isUCSTable
//----------------------------------------------------------------
// User Coordinate System Table에 해당 심볼이 존재하는지의 여부를 리턴한다.
//----------------------------------------------------------------
Adesk::Boolean
rxSymTbl::isUCSTable(const TCHAR* sym)
{
	Adesk::Boolean bHas = Adesk::kFalse;
	AcDbUCSTable* pTable;

	Acad::ErrorStatus es = acdbCurDwg()->getUCSTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		return bHas;
	}

	bHas = pTable->has(sym);

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return bHas;
}

//----------------------------------------------------------------
// Function : rxSymTbl::isViewportTable
//----------------------------------------------------------------
// Viewport Table에 해당 심볼이 존재하는지의 여부를 리턴한다.
//----------------------------------------------------------------
Adesk::Boolean
rxSymTbl::isViewportTable(const TCHAR* sym)
{
	Adesk::Boolean bHas = Adesk::kFalse;
	AcDbViewportTable* pTable;

	Acad::ErrorStatus es = acdbCurDwg()->getViewportTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		return bHas;
	}

	bHas = pTable->has(sym);

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return bHas;
}

//----------------------------------------------------------------
// Function : rxSymTbl::isViewTable
//----------------------------------------------------------------
// View Table에 해당 심볼이 존재하는지의 여부를 리턴한다.
//----------------------------------------------------------------
Adesk::Boolean
rxSymTbl::isViewTable(const TCHAR* sym)
{
	Adesk::Boolean bHas = Adesk::kFalse;
	AcDbViewTable* pTable;

	Acad::ErrorStatus es = acdbCurDwg()->getViewTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		return bHas;
	}

	bHas = pTable->has(sym);

	es = pTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	return bHas;
}

//----------------------------------------------------------------
// Function : rxSymTbl::iterateBlockTable
//----------------------------------------------------------------
// Block Table에 존재하는 모든 블럭 이름을 리턴한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::iterateBlockTable(rxSortedStrList& strList)
{
	AcDbBlockTable* pTable;
	
	Acad::ErrorStatus es = getBlockTable(pTable);
	if (es != Acad::eOk) 
		return es;

	AcDbBlockTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
		return es;	
	}

	AcDbBlockTableRecord* pRecord;	
	TCHAR* szName;
	for( ;!pIter->done();pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		es = pRecord->getName(szName);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		
		// 심볼 이름을 리스트에 추가한다.
		strList.Insert(szName);

		es = pRecord->close();
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}

		free(szName);
	}

	delete pIter;
	if (pTable->close() != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
    }

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::iterateDimStyleTable
//----------------------------------------------------------------
// DimStyle Table에 존재하는 모든 블럭 이름을 리턴한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::iterateDimStyleTable(rxSortedStrList& strList)
{
	AcDbDimStyleTable* pTable;
	
	Acad::ErrorStatus es = getDimStyleTable(pTable);
	if (es != Acad::eOk) 
		return es;

	AcDbDimStyleTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
		return es;	
	}

	AcDbDimStyleTableRecord* pRecord;	
	TCHAR* szName;
	for( ;!pIter->done();pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		es = pRecord->getName(szName);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		
		// 심볼 이름을 리스트에 추가한다.
		strList.Insert(szName);

		es = pRecord->close();
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}

		free(szName);
	}

	delete pIter;
	if (pTable->close() != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
    }

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::iterateLayerTable
//----------------------------------------------------------------
// Layer Table에 존재하는 모든 블럭 이름을 리턴한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::iterateLayerTable(rxSortedStrList& strList)
{
	AcDbLayerTable* pTable;
	
	Acad::ErrorStatus es = getLayerTable(pTable);
	if (es != Acad::eOk) 
		return es;

	AcDbLayerTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
		return es;	
	}

	AcDbLayerTableRecord* pRecord;	
	TCHAR* szName;
	for( ;!pIter->done();pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		es = pRecord->getName(szName);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		
		// 심볼 이름을 리스트에 추가한다.
		strList.Insert(szName);

		es = pRecord->close();
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}

		free(szName);
	}

	delete pIter;
	if (pTable->close() != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
    }

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::iterateLinetypeTable
//----------------------------------------------------------------
// Linetype Table에 존재하는 모든 블럭 이름을 리턴한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::iterateLinetypeTable(rxSortedStrList& strList)
{
	AcDbLinetypeTable* pTable;
	
	Acad::ErrorStatus es = getLinetypeTable(pTable);
	if (es != Acad::eOk) 
		return es;

	AcDbLinetypeTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
		return es;	
	}

	AcDbLinetypeTableRecord* pRecord;	
	TCHAR* szName;
	for( ;!pIter->done();pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		es = pRecord->getName(szName);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		
		// 심볼 이름을 리스트에 추가한다.
		strList.Insert(szName);

		es = pRecord->close();
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}

		free(szName);
	}

	delete pIter;
	if (pTable->close() != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
    }

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::iterateRegAppTable
//----------------------------------------------------------------
// RegApp Table에 존재하는 모든 블럭 이름을 리턴한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::iterateRegAppTable(rxSortedStrList& strList)
{
	AcDbRegAppTable* pTable;
	
	Acad::ErrorStatus es = getRegAppTable(pTable);
	if (es != Acad::eOk) 
		return es;

	AcDbRegAppTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
		return es;	
	}

	AcDbRegAppTableRecord* pRecord;	
	TCHAR* szName;
	for( ;!pIter->done();pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		es = pRecord->getName(szName);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		
		// 심볼 이름을 리스트에 추가한다.
		strList.Insert(szName);

		es = pRecord->close();
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}

		free(szName);
	}

	delete pIter;
	if (pTable->close() != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
    }

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::iterateTextStyleTable
//----------------------------------------------------------------
// TextStyle Table에 존재하는 모든 블럭 이름을 리턴한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::iterateTextStyleTable(rxSortedStrList& strList)
{
	AcDbTextStyleTable* pTable;
	
	Acad::ErrorStatus es = getTextStyleTable(pTable);
	if (es != Acad::eOk) 
		return es;

	AcDbTextStyleTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
		return es;	
	}

	AcDbTextStyleTableRecord* pRecord;	
	TCHAR* szName;
	for( ;!pIter->done();pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		es = pRecord->getName(szName);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		
		// 심볼 이름을 리스트에 추가한다.
		strList.Insert(szName);

		es = pRecord->close();
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}

		free(szName);
	}

	delete pIter;
	if (pTable->close() != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
    }

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::iterateUCSTable
//----------------------------------------------------------------
// UCS Table에 존재하는 모든 블럭 이름을 리턴한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::iterateUCSTable(rxSortedStrList& strList)
{
	AcDbUCSTable* pTable;
	
	Acad::ErrorStatus es = getUCSTable(pTable);
	if (es != Acad::eOk) 
		return es;

	AcDbUCSTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
		return es;	
	}

	AcDbUCSTableRecord* pRecord;	
	TCHAR* szName;
	for( ;!pIter->done();pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		es = pRecord->getName(szName);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		
		// 심볼 이름을 리스트에 추가한다.
		strList.Insert(szName);

		es = pRecord->close();
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}

		free(szName);
	}

	delete pIter;
	if (pTable->close() != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
    }

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::iterateViewportTable
//----------------------------------------------------------------
// Viewport Table에 존재하는 모든 블럭 이름을 리턴한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::iterateViewportTable(rxSortedStrList& strList)
{
	AcDbViewportTable* pTable;
	
	Acad::ErrorStatus es = getViewportTable(pTable);
	if (es != Acad::eOk) 
		return es;

	AcDbViewportTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
		return es;	
	}

	AcDbViewportTableRecord* pRecord;	
	TCHAR* szName;
	for( ;!pIter->done();pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		es = pRecord->getName(szName);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		
		// 심볼 이름을 리스트에 추가한다.
		strList.Insert(szName);

		es = pRecord->close();
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}

		free(szName);
	}

	delete pIter;
	if (pTable->close() != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
    }

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::iterateViewTable
//----------------------------------------------------------------
// View Table에 존재하는 모든 블럭 이름을 리턴한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::iterateViewTable(rxSortedStrList& strList)
{
	AcDbViewTable* pTable;
	
	Acad::ErrorStatus es = getViewTable(pTable);
	if (es != Acad::eOk) 
		return es;

	AcDbViewTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		if (pTable->close() != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
        }
		return es;	
	}

	AcDbViewTableRecord* pRecord;	
	TCHAR* szName;
	for( ;!pIter->done();pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		es = pRecord->getName(szName);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}
		
		// 심볼 이름을 리스트에 추가한다.
		strList.Insert(szName);

		es = pRecord->close();
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
			}
			return es;
		}

		free(szName);
	}

	delete pIter;
	if (pTable->close() != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
    }

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::createLayer
//----------------------------------------------------------------
// 새로운 레이어를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::createLayer(const TCHAR* szName, const Adesk::UInt16 nColor,  const TCHAR* szLinetype)
{
	AcDbObjectId layerId;
	AcDbLayerTable* pLayerTable;
	Acad::ErrorStatus es = rxSymTbl::getLayerTable(pLayerTable);
	if (es != Acad::eOk)
		return es;

	// 같은 레이어가 존재하는 경우
	if (pLayerTable->has(szName)) {
		AcDbLayerTableRecord* pLayerRecord;
		es = rxSymTbl::getLayerTableRecord(pLayerRecord, szName, AcDb::kForWrite);
		if (es != Acad::eOk) {
			Acad::ErrorStatus es2 = pLayerTable->close();
			if (es2 != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
			}
			return es2;
		}
		
		// 색상 수정
		AcCmColor cmColor;
		cmColor.setColorIndex(nColor);
		pLayerRecord->setColor(cmColor);

		// 선 유형 수정
		AcDbObjectId ltypeId;
		es = rxSymTbl::getLinetypeTableRecord(ltypeId, szLinetype);
		if (es != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
		}
		pLayerRecord->setLinetypeObjectId(ltypeId);

		es = pLayerRecord->close();
		if (es != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
		}
	}
	// 새롭게 레이어를 생성하는 경우
	else {
		es = pLayerTable->upgradeOpen();
		if (es != Acad::eOk) {
			Acad::ErrorStatus es2 = pLayerTable->close();
			if (es2 != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
			}
			return es2;
		}

		AcDbLayerTableRecord* pNewRecord = new AcDbLayerTableRecord;
		if (pNewRecord == NULL) {
			Acad::ErrorStatus es2 = pLayerTable->close();
			if (es2 != Acad::eOk) {
				//-- by iknow... 2006.5.2 --//
				ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
			}
			return Acad::eOutOfMemory;
		}

		// 레이어 이름
		pNewRecord->setName(szName);

		// 레이어 색상
		AcCmColor cmColor;
		cmColor.setColorIndex(nColor);
		pNewRecord->setColor(cmColor);

		// 선 유형
		AcDbObjectId ltypeId;
		es = rxSymTbl::getLinetypeTableRecord(ltypeId, szLinetype);
		if (es != Acad::eOk) {
			es = rxSymTbl::getLinetypeTableRecord(ltypeId, rxAcadString::continuous);
			if (es != Acad::eOk) {
				delete pNewRecord;
				Acad::ErrorStatus es2 = pLayerTable->close();
				if (es2 != Acad::eOk) {
					//-- by iknow... 2006.5.2 --//
					ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));
				}
				return es2;
			}
		}
		pNewRecord->setLinetypeObjectId(ltypeId);

		es = pLayerTable->add(pNewRecord);
		if (es != Acad::eOk)
			delete pNewRecord;
		else
			pNewRecord->close();		
	}

	es = pLayerTable->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));
	}

	es = getLayerTableRecord(layerId, szName);
	acdbCurDwg()->setClayer(layerId);

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::changeLayer
//----------------------------------------------------------------
// 레이어를 변경한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::changeLayer(const AcDbObjectId& objId,
					  const TCHAR* szLayer)
{
    AcDbEntity *pEntity;

	Acad::ErrorStatus es = acdbOpenObject(pEntity, objId, AcDb::kForWrite);
    es = pEntity->setLayer(szLayer);
    es = pEntity->close();

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::createTextStyle
//----------------------------------------------------------------
// 새로운 문자유형을 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::createTextStyle(const TCHAR* szStyle, 
						  const Adesk::Boolean bBigFont,
						  const TCHAR* szEngFont, 
						  const TCHAR* szHanFont,
						  const double height, 
						  const double width, 
						  const Adesk::UInt16 angle,
						  const Adesk::Boolean bReverse,
						  const Adesk::Boolean bUpDown, 
						  const Adesk::Boolean bVertical)
{
	Acad::ErrorStatus es;
	AcDbObjectId objId;

	es = createTextStyle(objId, 
						 szStyle,
						 bBigFont,
						 szEngFont,
						 szHanFont,
						 height,
						 width,
						 angle,
						 bReverse,
						 bUpDown,
						 bVertical);

	return es;
}

//----------------------------------------------------------------
// Function : rxSymTbl::createTextStyle
//----------------------------------------------------------------
// 새로운 문자유형을 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
rxSymTbl::createTextStyle(AcDbObjectId& objId,
						  const TCHAR* szStyle, 
						  const Adesk::Boolean bBigFont,
						  const TCHAR* szEngFont, 
						  const TCHAR* szHanFont,
						  const double height, 
						  const double width, 
						  const Adesk::UInt16 angle,
						  const Adesk::Boolean bReverse,
						  const Adesk::Boolean bUpDown, 
						  const Adesk::Boolean bVertical)
{
	AcDbTextStyleTableRecord* pTextStyleTblRcd = new AcDbTextStyleTableRecord;
	if (pTextStyleTblRcd == NULL)
		return Acad::eOutOfMemory;

	Acad::ErrorStatus es = pTextStyleTblRcd->setName(szStyle);
	if (es != Acad::eOk) {
		delete pTextStyleTblRcd;
		return es;
	}
	
	AcDbTextStyleTable* pTextStyleTbl;
	es = acdbCurDwg()->getTextStyleTable(pTextStyleTbl, AcDb::kForWrite);
	if (es != Acad::eOk) {
		delete pTextStyleTblRcd;
		return es;
	}

	if (bBigFont == Adesk::kTrue) {
		// BigFont 파일을 지정한다.
		es = pTextStyleTblRcd->setBigFontFileName(szHanFont);
		if (es != Acad::eOk) {
			delete pTextStyleTblRcd;
			return es;
		}
	}

	// UniFont 파일을 지정한다.
	es = pTextStyleTblRcd->setFileName(szEngFont);
	if (es != Acad::eOk) {
		delete pTextStyleTblRcd;
		return es;
	}

	// 높이(Height)를 지정한다.
	es = pTextStyleTblRcd->setTextSize(height);
	if (es != Acad::eOk) {
		delete pTextStyleTblRcd;
		return es;
	}

	// 폭 요인(Width Factor)를 지정한다.
	es = pTextStyleTblRcd->setXScale(width);
	if (es != Acad::eOk) {
		delete pTextStyleTblRcd;
		return es;
	}

	// 기울기 각도(Obliquing Angle)를 지정한다.
	es = pTextStyleTblRcd->setObliquingAngle(angle);
	if (es != Acad::eOk) {
		delete pTextStyleTblRcd;
		return es;
	}

	Adesk::UInt8 flag;
	// 거꾸로 여부(Reverse)를 지정한다.
	if (bReverse == Adesk::kTrue) {
		flag = flag | 0x04;
	}

	// 위아래로 뒤집힘 여부(Up-Down)를 지정한다.
	if (bUpDown == Adesk::kTrue) {
		flag = flag | 0x06;
	}

	pTextStyleTblRcd->setFlagBits(flag);	

	// 수직 여부(Vertical)를 지정한다.
	pTextStyleTblRcd->setIsVertical(bVertical);

	es = pTextStyleTbl->add(objId, pTextStyleTblRcd);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pTextStyleTbl->close();
		if (es2 != Acad::eOk) {
			//-- by iknow... 2006.5.2 --//
			ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es2));			
		}
		delete pTextStyleTblRcd;
		return es2;
	}
	
	es = pTextStyleTbl->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));			
	}

	es = pTextStyleTblRcd->close();
	if (es != Acad::eOk) {
		//-- by iknow... 2006.5.2 --//
		ads_printf(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"), acadErrorStatusText(es));			
	}

	return es;
}
