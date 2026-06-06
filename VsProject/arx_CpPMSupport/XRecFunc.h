#ifndef _XREC_FUNC_H_
#define _XREC_FUNC_H_

bool CreateXRec(const TCHAR* pszRegApp);	
bool GetXRec(const TCHAR* pszRegApp, resbuf** ppRb);	
bool SetXRec(const TCHAR* pszRegApp, resbuf* pRb); 
bool AppendXRec(const TCHAR* pszRegApp, const TCHAR* pszData); 
bool AppendXRec(const TCHAR* pszRegApp, const AcDbObjectId& idData);  
bool DelXRec(const TCHAR* pszRegApp);  

#endif // _XREC_FUNC_H_