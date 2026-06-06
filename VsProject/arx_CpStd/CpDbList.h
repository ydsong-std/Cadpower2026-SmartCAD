// CpDbList.h: interface for the CpDbList class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPDBLIST_H__5926B5DF_BBC7_4AF6_9435_86DBBD2DFAC1__INCLUDED_)
#define AFX_CPDBLIST_H__5926B5DF_BBC7_4AF6_9435_86DBBD2DFAC1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
/*
class CpDbList  
{
public:
	CpDbList();
	virtual ~CpDbList();

};*/
// 04032, mania
// 데이터관리를 위한 Database 클래서 선언
#include <afxtempl.h>
typedef class CpDbList CpDbList;
typedef class CpDbListSet CpDbListSet;

class CpDbEntity;
typedef class CList<CpDbEntity*, CpDbEntity*> CpDbListTemplate;
class CpDbList  :public CpDbListTemplate
{
public:
	CpDbList();
	virtual ~CpDbList();
	virtual void RemoveAllData();
};

typedef class CList<CpDbList*, CpDbList*> CpDbListSetTemplate;
class CpDbListSet  :public CpDbListSetTemplate
{
public:
	CpDbListSet();
	virtual ~CpDbListSet();
	virtual void RemoveAllData();
};

#endif // !defined(AFX_CPDBLIST_H__5926B5DF_BBC7_4AF6_9435_86DBBD2DFAC1__INCLUDED_)
