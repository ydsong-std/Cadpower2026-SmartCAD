// CpObjPtrList.cpp: implementation of the CpObjPtrList class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "CpDbObject.h"
#include "CpObjPtrList.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpObjPtrList::CpObjPtrList()
{

}

CpObjPtrList::~CpObjPtrList()
{

}

bool CpObjPtrList::IsAllLines()
{
	if(IsEmpty()) return false;
	POSITION pos = GetHeadPosition();
	if(!pos) return false;
	CpDbObject	*pObj;
	AcDbEntity	*pEnt;

	while(pos)
	{
		//pObj = (CpDbObject *) GetNext(pos);
		pObj = GetNext(pos);
		if(acdbOpenAcDbEntity(pEnt, pObj->GetObjectId(), AcDb::kForRead) != Acad::eOk)
			return false;
		if(!pEnt->isKindOf(AcDbLine::desc()))
			return false;
		pEnt->close();
	}
	return true;
}

bool CpObjPtrList::RemoveObject(CpDbObject *pObj)
{
	if (IsEmpty()) return false;

	CpDbObject *pTempObj;
	POSITION pos = GetHeadPosition(), oldpos;
	if (!pos) return false;
	while (pos) {
		oldpos = pos;
		pTempObj = GetNext(pos);
		if (pTempObj == pObj) RemoveAt(oldpos);
	}

	return true;
}