#ifndef _AUTHORIZE_FUNC_H_
#define _AUTHORIZE_FUNC_H_




// MIS 및 내부용 키생성루틴과. 모듈에 포함될 루틴을 전처리기로 구분할것.

//-- by iknow... 2007.5.30 --// 테스트를 위해..
extern "C" __declspec(dllexport) int GetAuthoCode(LPCTSTR lpszSN, LPCTSTR lpszAC, LPTSTR lpszRet);
//int __declspec(dllexport) GetAuthoCode(LPCTSTR lpszSN, LPCTSTR lpszAC, LPTSTR lpszRet);
//int GetAuthoCode(LPCTSTR lpszSN, LPCTSTR lpszAC, LPTSTR lpszRet);


#endif // _AUTHORIZE_FUNC_H_