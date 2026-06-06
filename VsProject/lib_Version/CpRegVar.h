#ifndef _CP_REG_VAR_H_
#define _CP_REG_VAR_H_



BOOL GetVariable(CString strName, CString strSubPath, DWORD& value);
BOOL SetVariable(CString strName, CString strSubPath, DWORD value);
BOOL GetVariable(CString strName, CString strSubPath, double& value);
BOOL SetVariable(CString strName, CString strSubPath, double value);
BOOL GetVariable(CString strName, CString strSubPath, CString& value);
BOOL SetVariable(CString strName, CString strSubPath, CString value);



#endif // _CP_REG_VAR_H_