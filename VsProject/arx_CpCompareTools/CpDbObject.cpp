// CpDbObject.cpp: implementation of the CpDbObject class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "stdarx.h"
#include "resource.h"
#include "CpDbObject.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNCREATE(CpDbObject, CObject)

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpDbObject::CpDbObject()
{
	m_eCheck = UNCHECKED;
	m_eCheckOld = UNCHECKED;
	m_nMatch = 0;
	m_nMatchOld = 0;
	m_ObjectId = AcDbObjectId::kNull;
	m_bVPScale = true;
	m_bNMDim = false;
	m_bIsExpDim = false;
	m_bNMConnect = false;

	m_nID = 0;
}

CpDbObject::CpDbObject(const AcDbObjectId objectId)
	: m_ObjectId(objectId)
{
	m_eCheck = UNCHECKED;
	m_eCheckOld = UNCHECKED;
	m_nMatch = (UINT)NM_NONE;
	m_nMatchOld = (UINT)NM_NONE;
	m_bVPScale = true;
	m_bNMDim = false;
	m_bIsExpDim = false;
	m_bNMConnect = false;

	m_nID = 0;
}

CpDbObject::~CpDbObject()
{

}

CpDbObject& CpDbObject::operator=(const CpDbObject& obj)
{
	if (this==&obj) return *this;
	m_eCheck = obj.m_eCheck;
	m_eCheckOld = obj.m_eCheckOld;
	m_nMatch = obj.m_nMatch;
	m_nMatchOld = obj.m_nMatchOld;
	m_ObjectId = obj.m_ObjectId;
	m_bVPScale = obj.m_bVPScale;
	m_bNMDim = obj.m_bNMDim;
	m_bIsExpDim = obj.m_bIsExpDim;
	m_bNMConnect = obj.m_bNMConnect;

	m_nID = obj.m_nID;
	return *this;
}

/////////////////////////////////////////////////////////////////////
// CpDbObject diagnostics
/////////////////////////////////////////////////////////////////////

#ifdef _DEBUG
void CpDbObject::AssertValid() const
{
	CObject::AssertValid();
}

void CpDbObject::Dump(CDumpContext& dc) const
{
	CObject::Dump(dc);

	switch(m_eCheck) {
	case UNCHECKED:
		dc << _T("UNCHECKED") << _T("\t"); break;	
	case MATCHED:
		dc << _T("MATCHED") << _T("\t"); break;	
	case NONMATCHED:
		dc << _T("NONMATCHED") << _T("\t");	
	}
	dc << (m_ObjectId.isNull()? _T("ObjectId is Null"):_T("ObjectId is Valid")) << _T("\n");	
}

#endif //_DEBUG

Acad::ErrorStatus CpDbObject::GetEntityPtr(AcDbEntity *&pEnt, AcDb::OpenMode mode)
{
	return acdbOpenAcDbEntity(pEnt, m_ObjectId, mode);
}

AcDbEntity *CpDbObject::EntityPtr()
{
	AcDbEntity *pEnt = NULL;
	if (GetEntityPtr(pEnt) == Acad::eOk) return pEnt;
	else return NULL;
}