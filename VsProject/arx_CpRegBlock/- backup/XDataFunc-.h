#ifndef _XDATA_FUNC_H_
#define _XDATA_FUNC_H_

bool AppendXData(const TCHAR* pszRegApp, AcDbObjectId idObj, const TCHAR* pszData); // Unicode 2006.05
bool DelXData(const TCHAR* pszRegApp, AcDbObjectId idObj); // Unicode 2006.05
bool CreateXRec(const TCHAR* pszRegApp); // Unicode 2006.05
bool AppendXRec(const TCHAR* pszRegApp, const TCHAR* pszData); // Unicode 2006.05
bool GetXRec(const TCHAR* pszRegApp, resbuf** ppRb); // Unicode 2006.05
bool DelXRec(const TCHAR* pszRegApp);

#endif // _XDATA_FUNC_H_