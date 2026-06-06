#ifndef __POSTTODB_H_19990329
#define __POSTTODB_H_19990329


//
//-- by iknow... 2004.01.15 --//
//	기존 ModelSpace 일괄 저정에서....Layout 별 저장이 가능 하도록 수정.

Acad::ErrorStatus postToDb(AcDbEntity* pEnt, const TCHAR* pszBTR = NULL);
Acad::ErrorStatus postToDb(AcDbEntity* pEnt, AcDbObjectId& idObj, const TCHAR* pszBTR = NULL);

//Acad::ErrorStatus postToDb(AcDbEntity* ent);
//Acad::ErrorStatus postToDb(AcDbEntity* ent, AcDbObjectId& objId);

#endif