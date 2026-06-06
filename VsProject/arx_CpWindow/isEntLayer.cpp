#include "stdafx.h"
#include "isEntlayer.h"

//개체의 레이어 내부에 str를 포함하고 있다면 TRUE를 돌려준다
BOOL __isLayer(AcDbObjectId objId, CString str)
{
	AcDbEntity *pEnt=NULL;
	Acad::ErrorStatus es;
	es = acdbOpenObject(pEnt, objId, AcDb::kForRead);
	if (es != Acad::eOk) return FALSE;
	CString layer;
	layer =  pEnt->layer(); // x64...
	pEnt->close();
	str.MakeUpper();
	layer.MakeUpper();
	if (layer.Find(str) == 0) return TRUE; 
	return FALSE;
}

BOOL isFinLayer(AcDbObjectId objId)
{
	return __isLayer(objId, _T("FIN")); 
} 

BOOL isFinLayer(ads_name& ename)
{
	AcDbObjectId objId;
	acdbGetObjectId(objId, ename);

	return isFinLayer(objId);
}

BOOL isWalLayer(AcDbObjectId objId)
{
	return __isLayer(objId, _T("WAL")); 
}

BOOL isWalLayer(ads_name& ename)
{
	AcDbObjectId objId;
	acdbGetObjectId(objId, ename);

	return isWalLayer(objId);
}

BOOL isColLayer(AcDbObjectId objId)
{
	return __isLayer(objId, _T("COL")); 
}

BOOL isColLayer(ads_name& ename)
{
	AcDbObjectId objId;
	acdbGetObjectId(objId, ename);

	return isColLayer(objId);
}