//

#include "stdafx.h"
#include "LayerReactor.h"
#include <adslib.h>
#include <dbsymtb.h>
#include <dbmain.h>
#include <adeskabb.h>

#include "WorkLayerDlg.h"
#include "WorkSelectDlg.h"
#include "WorkPaletteMan.h"

//////////////////////////////////////////////////////////////////////////
// Database에 AcDbObject가 추가된 후에 호출된다.
void CStdLayerReactor::objectAppended(const AcDbDatabase* db, const AcDbObject* pObj)
{
	if (_tcscmp(pObj->isA()->name(), _T("AcDbLayerTableRecord")) != 0) return;	

	AcDbObjectId objectId = pObj->objectId();
	if (objectId == AcDbObjectId::kNull) return;
	
	WorkPaletteMan::ModifyLayerToLayerDlg(pObj);
}

//////////////////////////////////////////////////////////////////////////
// Database의 AcDbObject가 수정된 후에 호출된다.
void CStdLayerReactor::objectModified(const AcDbDatabase* db, const AcDbObject* pObj)
{
    if (_tcscmp(pObj->isA()->name(), _T("AcDbLayerTableRecord")) != 0) return;	

	AcDbObjectId objectId = pObj->objectId();
	if (objectId == AcDbObjectId::kNull) return;

	WorkPaletteMan::ModifyLayerToLayerDlg(pObj);
}

//////////////////////////////////////////////////////////////////////////
// Database에서 AcDbObject가 Erase되거나 UnErase된 후에 호출된다.
// pErased가 true이면 Erase된것이고, false이면 UnErase된 것이다.
void CStdLayerReactor::objectErased(const AcDbDatabase* db, const AcDbObject* pObj, Adesk::Boolean pErased)
{
	if (_tcscmp(pObj->isA()->name(), _T("AcDbLayerTableRecord")) != 0) return;	

	AcDbObjectId objectId = pObj->objectId();
	if (objectId == AcDbObjectId::kNull) return;
	
	WorkPaletteMan::ModifyLayerToLayerDlg(NULL);
}

//////////////////////////////////////////////////////////////////////////
// 시스템 변수를 바꿀려고 시도할때 호출된다. 이것은 실제 값이 바뀌지 않아도 호출된다.
// bSuccess가 false이면 값이 바뀌지 않은 것이고 true이면 값이 바뀐것이다.
void CStdLayerReactor::headerSysVarChanged(const AcDbDatabase* dwg, 
		const TCHAR* name, Adesk::Boolean bSuccess)	
{
	WorkPaletteMan::ModifyLayerToLayerDlg(NULL);
}

//void CStdLayerReactor::objectUnAppended(const AcDbDatabase* dwg, const AcDbObject* pObj)
//{
//	if (_tcscmp(pObj->isA()->name(), _T("AcDbLayerTableRecord")) != 0) return;	
//
//	AcDbObjectId objectId = pObj->objectId();
//	if (objectId == AcDbObjectId::kNull) return;
//
//	WorkPaletteMan::ModifyLayerToLayerDlg(NULL);
//}	
//
//void CStdLayerReactor::objectReAppended(const AcDbDatabase* dwg, const AcDbObject* pObj)
//{
//	if (_tcscmp(pObj->isA()->name(), _T("AcDbLayerTableRecord")) != 0) return;	
//
//	AcDbObjectId objectId = pObj->objectId();
//	if (objectId == AcDbObjectId::kNull) return;
//
//WorkPaletteMan::ModifyLayerToLayerDlg(NULL);
//}
//
//void CStdLayerReactor::objectOpenedForModify(const AcDbDatabase* dwg, const AcDbObject* pObj)
//{
//	if (_tcscmp(pObj->isA()->name(), _T("AcDbLayerTableRecord")) != 0) return;	
//
//	AcDbObjectId objectId = pObj->objectId();
//	if (objectId == AcDbObjectId::kNull) return;
//
//WorkPaletteMan::ModifyLayerToLayerDlg(NULL);
//}
    
