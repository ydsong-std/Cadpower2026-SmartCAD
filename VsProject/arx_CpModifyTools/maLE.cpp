// maLE.cpp: implementation of the maLE class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maLE.h"
#include "resource.h"
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maLE::maLE()
{

}

maLE::~maLE()
{

}

void maLE::Run()
{
	ads_point	pt;
	ads_name	ename;
	CString		stSelLayer;
	CString		stLayer;
	AcDbEntity				*pEnt = NULL;
	AcDbObjectId			objId;
	AcDbBlockTable			*pBlockTable = NULL;
	AcDbBlockTableRecord	*pBlockRecord = NULL;
	AcDbBlockTableRecordIterator	*pRecordIter = NULL;

	ads_printf(_T("\n>> 도면층별 삭제 (Layer Erase)..."));	
	if(EntSel(_T("\n>> 삭제할 Entity선택 : "), ename, pt) != RTNORM)	
	{
		ads_printf(_T("\n[ERROR] Entity를 선택되지 않았습니다."));	
		return;
	}
	if(acdbGetObjectId(objId, ename) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] ename to ObjectId 오류"));	
		ads_ssfree(ename);
		return;
	}
	ads_ssfree(ename);
	if(acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] acdbOpenObject 오류"));	
		return;
	}
	stSelLayer =  pEnt->layer();		// x64...
	pEnt->close();


	if(acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForWrite) != Acad::eOk)	{
		ads_printf(_T("\n[ERROR] Block Table 획득 오류"));	
		return;
	}
	if(pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockRecord, AcDb::kForWrite) != Acad::eOk)
	{
		pBlockTable->close();
		ads_printf(_T("\n[ERROR] Table Record 획득 오류"));	
		return;	
	}
	pBlockTable->close();


	if(pBlockRecord->newIterator(pRecordIter) != Acad::eOk)
	{
		pBlockRecord->close();
		ads_printf(_T("\n[ERROR] Block Record Iterator 오류"));	
		return;
	}
	for(; !pRecordIter->done(); pRecordIter->step())
	{
		if(pRecordIter->getEntity(pEnt, AcDb::kForWrite) != Acad::eOk)
		{
			delete pRecordIter;
			pBlockRecord->close();
			ads_printf(_T("\n[ERROR] Iterator Entity 획득 오류"));	
			return;
		}
		stLayer =  pEnt->layer();		// x64...
		if(stSelLayer == stLayer)
			pEnt->erase(true);
		pEnt->close();
	}
	delete pRecordIter;
	pBlockRecord->close();
}
