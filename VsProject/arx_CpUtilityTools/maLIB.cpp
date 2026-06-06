// maLIB.cpp: implementation of the maLIB class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maLIB.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maLIB::maLIB()
{

}

maLIB::~maLIB()
{

}

void maLIB::Run()
{
//	ads_name	ename;
	CString			stName;
	AcDbObjectId	objId;
//	AcDbEntity		*pEnt;	//blocked by iknow ....unreferenced
	AcDbObject				*pObj;
	AcDbBlockReference		*pBlockRef;
	AcDbBlockTableRecord	*pBlockRec;
	if(maarx::selectOneEnt(CString(_T(">>Entity 선택 :")), objId)) 
	{
		if(acdbOpenObject(pObj, objId, AcDb::kForRead) != Acad::eOk)
		{
			ads_printf(_T("\n[ERROR] Block Reference Object를 열 수 없습니다.")); 
			return;
		}

		if(pObj->isKindOf(AcDbBlockReference::desc()))
			pBlockRef = AcDbBlockReference::cast(pObj);
		else
		{
			pObj->close();
			ads_printf(_T("\n[ERROR] 선택된 객체가 Block Reference가 아닙니다.")); 
			return;
		}
		AcDbObjectId blockRecId = pBlockRef->blockTableRecord();
		pObj->close();


		if(acdbOpenObject(pBlockRec, blockRecId, AcDb::kForRead) != Acad::eOk)
		{
			ads_printf(_T("\n[ERROR] Block Record Object를 열 수 없습니다.")); 
			return;
		}

		TCHAR *pChar; 
		pBlockRec->getName(pChar);
		ads_printf(_T("\n>>선택된 name의 이름은[%s]입니다."), pChar); 
		acdbFree(pChar);

		pBlockRec->close();
	}
}
