// pDbEntity.cpp: implementation of the CpDbEntity class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "resource.h"	//-- by iknow... 2006.5.12 --//
#include "CpDbEntity.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpDbEntity::CpDbEntity()
{

}

CpDbEntity::~CpDbEntity()
{

}

void CpDbEntity::SetKind(CPDB_KIND kind)
{
	m_kind = kind;
}

CPDB_KIND CpDbEntity::GetKind()
{
	return m_kind;
}
