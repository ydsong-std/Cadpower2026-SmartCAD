#ifndef _XREC_FUNC_H_
#define _XREC_FUNC_H_

bool CreateXRec(const TCHAR* pszRegApp); // Unicode 2006.05
bool GetXRec(const TCHAR* pszRegApp, resbuf** ppRb); // Unicode 2006.05
bool SetXRec(const TCHAR* pszRegApp, resbuf* pRb); // Unicode 2006.05
bool AppendXRec(const TCHAR* pszRegApp, const TCHAR* pszData); // Unicode 2006.05
bool AppendXRec(const TCHAR* pszRegApp, const AcDbObjectId& idData); // Unicode 2006.05
bool DelXRec(const TCHAR* pszRegApp);

#endif // _XREC_FUNC_H_