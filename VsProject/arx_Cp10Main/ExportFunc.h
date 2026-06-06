#ifndef _EXPORT_FUNC_H_
#define _EXPORT_FUNC_H_

// Context Menu Function...
extern "C" Adesk::Boolean
addContextMenu(CString strResFile, CString strResName, AcRxClass* pClass);
extern "C" Adesk::Boolean
addDefContextMenu(CString strResFile, CString strResName, CString appName);
extern "C" Adesk::Boolean
remContextMenu(AcRxClass *pClass);
extern "C" Adesk::Boolean
remDefContextMenu(); // 디폴트 클래스 삭제시..
extern "C" Adesk::Boolean
remAllContextMenu();

// Context Help Function...
//extern "C" int CallCpHelp(const char* pszCommand = NULL, const char* pszPath = NULL);

#endif // _EXPORT_FUNC_H_