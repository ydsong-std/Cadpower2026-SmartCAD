// CpObjList.h: interface for the CpObjList class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPOBJLIST_H__BB3A0332_D86A_4BB7_8863_06A77D1D2871__INCLUDED_)
#define AFX_CPOBJLIST_H__BB3A0332_D86A_4BB7_8863_06A77D1D2871__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include "CpObjPtrList.h"	//-- by iknow... 2004.08.19 --//


class CpObjList : public CList<CpDbObject, CpDbObject&>  
{
public:
	bool ResetFlag();
	bool SelectionSet(const AcDbObjectIdArray *pIdArr, CpObjPtrList *pPtrList);
	CpObjList();
	virtual ~CpObjList();

};
/*
template<> void AFXAPI ConstructElements <CpDbObject> (CpDbObject *pObj, int nCount);
template<> void AFXAPI DestructElements <CpDbObject> (CpDbObject *pObj, int nCount);
*/
#endif // !defined(AFX_CPOBJLIST_H__BB3A0332_D86A_4BB7_8863_06A77D1D2871__INCLUDED_)
