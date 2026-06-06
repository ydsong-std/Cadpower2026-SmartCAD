#ifndef __POSTTODB_H_19990329
#define __POSTTODB_H_19990329


Acad::ErrorStatus postToDb(AcDbEntity* pEnt, const TCHAR* pszBTR = NULL);  // Unicode 2006.05
Acad::ErrorStatus postToDb(AcDbEntity* pEnt, AcDbObjectId& idObj, const TCHAR* pszBTR = NULL);  // Unicode 2006.05


#endif