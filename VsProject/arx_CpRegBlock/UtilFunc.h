#ifndef _UTIL_FUNC_H_
#define _UTIL_FUNC_H_

//-- by iknow... 2004.03.02 --//	버그 수정하여 별도 파일로 분리.
//Acad::ErrorStatus postToDb(AcDbEntity* ent, AcDbObjectId& objId);
bool ExtractJustify(const TCHAR* strJustify, enum AcDb::TextHorzMode &eHorzMode, enum AcDb::TextVertMode &eVertMode); 
bool GenJustify(enum AcDb::TextHorzMode eHorzMode, enum AcDb::TextVertMode eVertMode, TCHAR* strJustify); 

bool GetSysVar(const TCHAR* name, TCHAR* result); 
bool GetMyPath(TCHAR* strPath); 

#endif // _UTIL_FUNC_H_