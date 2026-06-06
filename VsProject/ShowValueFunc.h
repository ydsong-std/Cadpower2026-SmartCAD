#pragma once


//-- by iknow... 2007.2.5 --//  mbcs, unicode 동시 지원고려 할것..
//#define swva(val) _swva(val, CA2T(#val))

#ifdef _UNICODE

#define swva(val) _swva(val, CA2T(#val))
inline void _swva(LPCTSTR pszFormat, ...) 
{
	if (pszFormat==NULL)	return;

	TCHAR szMsg[512] = _T("\0");
	va_list argList;
	va_start(argList, pszFormat);
	_vstprintf(szMsg, pszFormat, argList);
	va_end(argList);

	AfxMessageBox(szMsg);
}
inline void _swva(int Val, LPCTSTR lpszName)			{ _swva(_T("%s : %d"), lpszName, Val); }
inline void _swva(long Val, LPCTSTR lpszName)			{ _swva(_T("%s : %d"), lpszName, Val); }
inline void _swva(UINT Val, LPCTSTR lpszName)			{ _swva(_T("%s : %d"), lpszName, Val); }
inline void _swva(DWORD Val, LPCTSTR lpszName)			{ _swva(_T("%s : %d"), lpszName, Val); }
inline void _swva(float Val, LPCTSTR lpszName)			{ _swva(_T("%s : %f"), lpszName, Val); }
inline void _swva(double Val, LPCTSTR lpszName)			{ _swva(_T("%s : %f"), lpszName, Val); }
inline void _swva(LPCTSTR Val, LPCTSTR lpszName)		{ _swva(_T("%s : %s"), lpszName, Val); }
#ifdef _WIN64
inline void _swva(INT_PTR Val, LPCTSTR lpszName)		{ _swva(_T("%s : %u"), lpszName, Val); }
#endif


#else

#define swva(val) _swva(val, #val)
inline void _swva(LPCTSTR pszFormat, ...) 
{
	if (pszFormat==NULL)	return;

	TCHAR szMsg[512] = _T("\0");
	va_list argList;
	va_start(argList, pszFormat);
	_vstprintf(szMsg, pszFormat, argList);
	va_end(argList);

	AfxMessageBox(szMsg);
}
inline void _swva(int Val, LPCTSTR lpszName)		{ _swva(_T("%s : %d"), lpszName, Val); }
inline void _swva(long Val, LPCTSTR lpszName)		{ _swva(_T("%s : %d"), lpszName, Val); }
inline void _swva(UINT Val, LPCTSTR lpszName)		{ _swva(_T("%s : %d"), lpszName, Val); }
inline void _swva(DWORD Val, LPCTSTR lpszName)		{ _swva(_T("%s : %d"), lpszName, Val); }
inline void _swva(float Val, LPCTSTR lpszName)		{ _swva(_T("%s : %f"), lpszName, Val); }
inline void _swva(double Val, LPCTSTR lpszName)		{ _swva(_T("%s : %f"), lpszName, Val); }
inline void _swva(LPCTSTR Val, LPCTSTR lpszName)	{ _swva(_T("%s : %s"), lpszName, Val); }

#endif
