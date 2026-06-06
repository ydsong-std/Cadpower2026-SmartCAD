// CpDbList.cpp: implementation of the CpDbList class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "resource.h"	//-- by iknow... 2006.5.12 --//
#include "CpDbList.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpDbList::CpDbList()
{

}

CpDbList::~CpDbList()
{

}
void CpDbList::RemoveAllData()
{
	POSITION pos = GetHeadPosition();
	if(!pos) return;
//-- by iknow... 2007.5.2 --// ¼Ò¸ê ¾ÈµÅ´Â ¹®Á¦..
	while(pos)
	{
		CpDbEntity *pObj = NULL;
		pObj = (CpDbEntity *)GetNext(pos);
		delete pObj;
	}
	//CpDbEntity *pObj;
	//while(pos)
	//	delete (CpDbEntity *) GetNext(pos);
//
	RemoveAll();
}

CpDbListSet::CpDbListSet()
{

}

CpDbListSet::~CpDbListSet()
{

}
void CpDbListSet::RemoveAllData()
{
/*	POSITION pos = GetHeadPosition();
	if(!pos) return;
	CpDbEntity *pObj;
	while(pos)
		delete GetNext(pos);
	RemoveAll();*/
}
