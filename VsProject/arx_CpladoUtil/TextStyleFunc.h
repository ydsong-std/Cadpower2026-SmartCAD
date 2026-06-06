#ifndef _TEXT_STYLE_FUNC_
#define _TEXT_STYLE_FUNC_

Acad::ErrorStatus TS_String2Id(const TCHAR* pStr, AcDbObjectId& id);	
Acad::ErrorStatus TS_Id2String(AcDbObjectId id, TCHAR* pStr);	

#endif // _TEXT_STYLE_FUNC_