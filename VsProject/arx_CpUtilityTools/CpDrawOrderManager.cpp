// CpDrawOrderManager.cpp: implementation of the CpDrawOrderManager class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CpDrawOrderManager.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpDrawOrderManager::CpDrawOrderManager()
{
	m_pSortentsTable = NULL;
}

CpDrawOrderManager::~CpDrawOrderManager()
{
	if(m_pSortentsTable!=NULL) m_pSortentsTable;
}

BOOL CpDrawOrderManager::Init()
{
	ConfigureSortents();
	m_pSortentsTable=GetSortentsTable();
	
	if(m_pSortentsTable==NULL) return FALSE;

	return TRUE;
}

AcDbSortentsTable* CpDrawOrderManager::GetSortentsTable()
{
	AcDbBlockTable *pBlockTable;
    acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead);
 
    AcDbBlockTableRecord *pRec;
    pBlockTable->getAt(ACDB_MODEL_SPACE, pRec,AcDb::kForRead);
    pBlockTable->close();
     
   /*
    AcDbObjectId owner_id = pEnt->ownerId();
    if (AcDbObjectId::kNull == owner_id)
        return NULL;
	
    AcDbBlockTableRecord *pRec;
    if (Acad::eOk != acdbOpenObject( pRec, owner_id, AcDb::kForRead ))
        return NULL;
	*/

    AcDbObjectId ext_id = pRec->extensionDictionary();
    if (AcDbObjectId::kNull == ext_id)
    {
        if (Acad::eOk != pRec->upgradeOpen())
        {
            pRec->close();
            return NULL;
        }
        pRec->createExtensionDictionary();
        ext_id = pRec->extensionDictionary();
        if (AcDbObjectId::kNull == ext_id)
        {
            pRec->close();
            return NULL;
        }
    }

    AcDbDictionary *pExt;
	Acad::ErrorStatus es = acdbOpenObject( pExt, ext_id, AcDb::kForRead );

    pRec->close();
    if (Acad::eOk != es) return NULL;
	
    AcDbObject *pObj;
    if (Acad::eOk != pExt->getAt( _T("ACAD_SORTENTS"), pObj, AcDb::kForWrite )) 
    {
        if (Acad::eOk != pExt->upgradeOpen())
        {
            pExt->close();
            return NULL;
        }
        AcDbSortentsTable *pSt = new AcDbSortentsTable;
        if (NULL == pSt)
        {
            pExt->close();
            return NULL;
        }
//-- by iknow... 2006.1.9 --//
// ads_printf("\n444444444444444441111111111111111");
        AcDbObjectId new_id;
        if (Acad::eOk != pExt->setAt( _T("ACAD_SORTENTS"), pSt, new_id )) 
        {
            delete pSt;
            pExt->close();
            return NULL;
        }

        pSt->setBlockId(pRec->objectId());
        pObj = pSt;
    }

    pExt->close();

    if (!pObj->isKindOf( AcDbSortentsTable::desc() ))
    {
        pObj->close();
        return NULL;
    }

    return (AcDbSortentsTable*)pObj;
}


void CpDrawOrderManager::SetSortentsBits( int bits )
{
    resbuf rb;
    rb.restype = RTSHORT;
    rb.resval.rint = bits;
    ads_setvar( _T("SORTENTS"), &rb ); 
}


void CpDrawOrderManager::ConfigureSortents()
{
    resbuf rb;
    const int nSortentsMask = (1 | 2 | 4 | 8 | 16 | 32 | 64);

    ads_getvar( _T("SORTENTS"), &rb ); 

    if (nSortentsMask != (rb.resval.rint & nSortentsMask))
        SetSortentsBits( rb.resval.rint | nSortentsMask );
}

void CpDrawOrderManager::MoveToBottom(AcDbObjectIdArray idArr)
{
	if(m_pSortentsTable==NULL) return;

	m_pSortentsTable->moveToBottom(idArr);
    m_pSortentsTable->close();

}
void CpDrawOrderManager::MoveToBottom(AcDbObjectId eid)
{
	if(m_pSortentsTable==NULL) return;

    AcDbObjectIdArray idArr;
    idArr.append(eid);
	
    m_pSortentsTable->moveToBottom(idArr);
    m_pSortentsTable->close();	
}

void CpDrawOrderManager::MoveToTop(AcDbObjectIdArray idArr)
{
	if(m_pSortentsTable==NULL) return;

	m_pSortentsTable->moveToTop(idArr);
    m_pSortentsTable->close();
}

void CpDrawOrderManager::MoveToTop(AcDbObjectId eid)
{
	if(m_pSortentsTable==NULL) return;

    AcDbObjectIdArray idArr;
    idArr.append(eid);
	
    m_pSortentsTable->moveToTop(idArr);
    m_pSortentsTable->close();	
}

void CpDrawOrderManager::MoveBelow(AcDbObjectIdArray idArr,AcDbObjectId target)
{
	if(m_pSortentsTable==NULL) return;
	
	m_pSortentsTable->moveBelow(idArr,target);
    m_pSortentsTable->close();	
}

void CpDrawOrderManager::MoveBelow(AcDbObjectId eid,AcDbObjectId target)
{
	if(m_pSortentsTable==NULL) return;

    AcDbObjectIdArray idArr;
    idArr.append(eid);
	
    m_pSortentsTable->moveBelow(idArr,target);
    m_pSortentsTable->close();	
}

void CpDrawOrderManager::MoveAbove(AcDbObjectIdArray idArr,AcDbObjectId target)
{
	if(m_pSortentsTable==NULL) return;
	
	m_pSortentsTable->moveAbove(idArr,target);
    m_pSortentsTable->close();
}

void CpDrawOrderManager::MoveAbove(AcDbObjectId eid,AcDbObjectId target)
{
	if(m_pSortentsTable==NULL) return;

    AcDbObjectIdArray idArr;
    idArr.append(eid);
	
    m_pSortentsTable->moveAbove(idArr,target);
    m_pSortentsTable->close();	
}