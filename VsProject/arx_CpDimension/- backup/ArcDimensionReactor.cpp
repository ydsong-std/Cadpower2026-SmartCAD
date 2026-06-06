// ArcDimensionReactor.cpp: implementation of the ArcDimensionReactor class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "CpDimensionFunc.h"



#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif



ACRX_CONS_DEFINE_MEMBERS(ArcDimensionReactor, AcDbObjectReactor, 0);

extern AsdkDataManager<CDocData> *gpDocVars;
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


ArcDimensionReactor::ArcDimensionReactor(const bool storeInDocVars, AcApDocument* pDoc)
{
	if (storeInDocVars) {
		assert(gpDocVars->docData(pDoc).m_ArcDimReactor == NULL);
		m_pDoc = pDoc;
		gpDocVars->docData(pDoc).m_ArcDimReactor = this;
		acDocManager->lockDocument(m_pDoc); 		
		addArcDimReactor();		// Xdata 붙은 치수 객체에 리액터 붙이기.
		acDocManager->unlockDocument(m_pDoc);
	}
	else
		m_pDoc = NULL;
}

ArcDimensionReactor::~ArcDimensionReactor()
{
	if (m_pDoc)
		this->delFromAll();

/*
	if (m_pDoc) {		
		ArcDimensionReactor* pDimReactor = gpDocVars->docData(m_pDoc).m_ArcDimReactor;
		if (pDimReactor != NULL) {
			pDimReactor->delFromAll();
			pDimReactor = NULL;			
		}		
	}
*/
}

bool ArcDimensionReactor::addToObject(AcDbObject* obj)
{
    ASSERT(obj != NULL);
    ASSERT(obj->isWriteEnabled() == Adesk::kTrue);

    if (m_objList.contains(obj->objectId()))
        return false;
    else {
        obj->addReactor(this);
        m_objList.append(obj->objectId());
        return true;
    }
}

bool ArcDimensionReactor::delFromObject(AcDbObject* obj)
{
    ASSERT(obj != NULL);
    ASSERT(obj->isWriteEnabled() == Adesk::kTrue);

    int index;
    if (m_objList.find(obj->objectId(), index)) {
        obj->removeReactor(this);
        m_objList.removeAt(index);
        return true;
    }
    else
        return false;
}

void ArcDimensionReactor::delFromAll()
{
    AcDbObject* obj;
    Acad::ErrorStatus es;

	acDocManager->lockDocument(m_pDoc);
    int length = m_objList.length();
    for (int i=0; i<length; i++) {
            // must open erased entities too!
        es = acdbOpenObject(obj, m_objList[i], AcDb::kForWrite, true);
        if (es == Acad::eOk) {
            obj->removeReactor(this);
            obj->close();
        }
        else
			acutPrintf(_T("\n\n <*ERROR*>호 목록을 지우는데 실패했습니다!\n"));	// Unicode 2006.05
    }
    m_objList.setLogicalLength(0);
	acDocManager->lockDocument(m_pDoc);
}

void ArcDimensionReactor::modified(const AcDbObject* dbObj) 
{
	AcDbObjectId dbId = dbObj->objectId();
	if (!dbId.isValid())
		return;
	if (!m_updateList.contains(dbId))
		m_updateList.append(dbId);
}

void ArcDimensionReactor::objectClosed(const AcDbObjectId objId)
{
//	acutPrintf("objectClosed");
}

// 이 리액터는 카피되어도 계속 유지
void ArcDimensionReactor::copied(const AcDbObject* dbObj, const AcDbObject* newObj)
{
	AcDbObjectId newId = newObj->objectId();
	if (newId.isValid()) {
		if (m_objList.contains(newId))
			return;
		newObj->addReactor(this);
		m_objList.append(newId);
	}
}

void ArcDimensionReactor::erased(const AcDbObject* dbObj,
                             Adesk::Boolean pErasing)
{
	// goodbye시만 리액터 목록에서 빼구. 여기서는 그냥 둘것. UNDO 때문.
}

void ArcDimensionReactor::goodbye(const AcDbObject* dbObj)
{
	AcDbObjectId dbId = dbObj->objectId();
	if (!dbId.isValid())
		return;

	dbObj->removeReactor(this);

	if (m_objList.contains(dbId))
		m_objList.remove(dbId);

	if (m_updateList.contains(dbId))
		m_updateList.remove(dbId);
}