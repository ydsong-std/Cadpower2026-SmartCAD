#ifndef __RG_SYSTEM_H__
#define __RG_SYSTEM_H__

 BOOL		rg_setVar(LPCTSTR varName, const resbuf* newVal);
 BOOL		rg_getSysVar(LPCTSTR varName, int& val);
 BOOL		rg_getSysVar(LPCTSTR varName, double& val);
 BOOL		rg_getSysVar(LPCTSTR varName, CString& val);
 BOOL		rg_getSysVar(LPCTSTR varName, RgPoint& val);
 BOOL		rg_setSysVar(LPCTSTR varName, int val);
 BOOL		rg_setSysVar(LPCTSTR varName, double val);
 BOOL		rg_setSysVar(LPCTSTR varName, const TCHAR* val);

 BOOL		rg_isPaperSpace(AcDbDatabase* pDb=NULL);
#endif
