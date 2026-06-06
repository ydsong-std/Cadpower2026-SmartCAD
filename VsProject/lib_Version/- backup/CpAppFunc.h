#ifndef _CP_APP_FUNC_H_
#define _CP_APP_FUNC_H_


CString GetCpAppPath(int selection, CString AppName);
BOOL AddCPApp(int selection, CString AppName, CString ModulePath, 
				CString Group = _T(""), CString Command = _T(""));


#endif // _CP_APP_FUNC_H_