// CpObjPtrList.h: interface for the CpObjPtrList class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPOBJPTRLIST_H__5A7D6DBE_D7B4_49AE_91FF_62EFB917BF85__INCLUDED_)
#define AFX_CPOBJPTRLIST_H__5A7D6DBE_D7B4_49AE_91FF_62EFB917BF85__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//CTypedPtrList Ã· ½áº»´Ù...
class CpObjPtrList : public CTypedPtrList<CObList, CpDbObject*>
//class CpObjPtrList : public CObList  
{
public:
	bool RemoveObject(CpDbObject *pObj);
	bool IsAllLines();

	CpObjPtrList();
	virtual ~CpObjPtrList();

};

#endif // !defined(AFX_CPOBJPTRLIST_H__5A7D6DBE_D7B4_49AE_91FF_62EFB917BF85__INCLUDED_)
