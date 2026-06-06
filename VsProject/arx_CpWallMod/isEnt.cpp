#include "stdafx.h"
#include "isEnt.h"

BOOL isArc(AcDbObjectId objId)
{
	AcDbEntity* pEnt=NULL;
	BOOL status;

	if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) return FALSE;

	if (pEnt->isKindOf(AcDbArc::desc())) status = TRUE;
	else status = FALSE;
	pEnt->close();

	return status;
}

BOOL isArc(ads_name ename)
{
	AcDbObjectId objId;

	acdbGetObjectId(objId, ename);
	
	return isArc(objId);
}

BOOL isLine(AcDbObjectId objId)
{
	AcDbEntity* pEnt=NULL;
	BOOL status;

	if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) return FALSE;

	if (pEnt->isKindOf(AcDbLine::desc())) status = TRUE;
	else status = FALSE;
	pEnt->close();

	return status;
}

BOOL isLine(ads_name ename)
{
	AcDbObjectId objId;

	acdbGetObjectId(objId, ename);
	
	return isLine(objId);
}