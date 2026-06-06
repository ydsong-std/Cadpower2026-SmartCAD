//

#include "stdafx.h"
#include "LayerReactor.h"
#include <adslib.h>
#include <dbsymtb.h>
#include <dbmain.h>
#include <adeskabb.h>
#include "LayerMgrDlg.h"


extern CLayerMgrDlg* pDlg;


//////////////////////////////////////////////////////////////////////////
// Called whenever an object is added to the database
void CLayerReactor::objectAppended(const AcDbDatabase* db, const AcDbObject* pObj)
{
	if (_tcscmp(pObj->isA()->name(), _T("AcDbLayerTableRecord")) != 0) return;	
	
	AcDbObjectId objectId = pObj->objectId();
	if (objectId == AcDbObjectId::kNull) return;
	
	if (pDlg != NULL) {
#ifdef _DEBUG
		ads_printf(_T("\nObject Appended...(Called AddDwgLayerList)"));	
#endif
		pDlg->AddDwgLayerList(objectId);
	}

}


// Called whenever an object in the database is modified
void CLayerReactor::objectModified(const AcDbDatabase* db, const AcDbObject* pObj)
{
    if (_tcscmp(pObj->isA()->name(), _T("AcDbLayerTableRecord")) != 0) return;	

	AcDbObjectId objectId = pObj->objectId();
	if (objectId == AcDbObjectId::kNull) return;
	
	if (pDlg != NULL) {
#ifdef _DEBUG
		ads_printf(_T("\nObject Modified...(Called ModifyDwgLayerList)"));	
#endif
		pDlg->ModifyDwgLayerList(objectId);
	}

}


// Called whenever an object is erased from the database
void CLayerReactor::objectErased(const AcDbDatabase* db, const AcDbObject* pObj, 
								 Adesk::Boolean pErased)
{
	if (_tcscmp(pObj->isA()->name(), _T("AcDbLayerTableRecord")) != 0) return;	

	AcDbObjectId objectId = pObj->objectId();
	if (objectId == AcDbObjectId::kNull) return;
	
	if (pDlg != NULL) {
#ifdef _DEBUG
		ads_printf(_T("\nObject Erased...(Called DeleteDwgLayerList)"));	
#endif
		if (pErased) pDlg->DeletedDwgLayerList(objectId);
	}

}

void CLayerReactor::headerSysVarChanged(const AcDbDatabase* dwg, 
		const TCHAR* name, Adesk::Boolean bSuccess)	
{
	if (_tcsicmp(name, _T("CLAYER"))!=0) return;	
	AcDbObjectId objectId = acdbCurDwg()->clayer();
	if (pDlg != NULL) {
#ifdef _DEBUG
		ads_printf(_T("\nCLayer var changed...(Called ModifyDwgLayerList)"));	
#endif
		pDlg->ModifyDwgLayerList(objectId);
	}
}