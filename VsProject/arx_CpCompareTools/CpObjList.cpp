// CpObjList.cpp: implementation of the CpObjList class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"

#include "CpDbObject.h"
#include "CpObjPtrList.h"
#include "CpObjList.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpObjList::CpObjList()
{

}

CpObjList::~CpObjList()
{

}

bool CpObjList::SelectionSet(const AcDbObjectIdArray *pIdArr, CpObjPtrList *pPtrList)
{
	if (IsEmpty()) return false;
	POSITION pos  = GetHeadPosition();
	if(!pos) return false;
	CpDbObject	*pObj = NULL;
	int			idx;

	while(pos)
	{
		pObj = &GetNext(pos);
		if( !pIdArr || (pIdArr && pIdArr->find(pObj->GetObjectId(), idx)) )
			pPtrList->AddTail(pObj);
	//	if (!pIdArr) { pPtrList->AddTail(pObj); continue; }
	//	if (pIdArr->find(pObj->GetObjectId(), idx)) pPtrList->AddTail(pObj);
	}
	return true;
}

bool CpObjList::ResetFlag()
{
	if (IsEmpty()) return false;
	POSITION pos = GetHeadPosition();
	if (!pos) return false;
	CpDbObject *pObj = NULL;

	while (pos)
	{
		pObj = &GetNext(pos);
		pObj->SetCheckFlag(UNCHECKED);
		pObj->SetMatchFlag(0);
	}

	return true;
}
/*
template<> void AFXAPI ConstructElements <CpDbObject> (CpDbObject *pObj, int nCount)
{
	// first do bit-wise zero initialization
	memset((void*)pObj, 0, nCount * sizeof(CpDbObject));

	// then allocate to the heap, and call the constructor(s)
	for (; nCount--; pObj++)
		pObj = new CpDbObject;
}

template<> void AFXAPI DestructElements <CpDbObject> (CpDbObject *pObj, int nCount)
{
	// deallocate from the heap, and call the destructor(s)
//	for (; nCount--; pObj++) {
//		pObj->~CpDbObject();
//		delete pObj;
//	}
}
*/