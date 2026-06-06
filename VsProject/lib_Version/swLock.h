#pragma once


extern const TCHAR* szErrorMsg[];

//////////////////////////////////////////////////////////////////////////
// 실행모듈 사용함수.
//////////////////////////////////////////////////////////////////////////

void	LOCK_ERROR_MSG(int value);
BOOL	LOCK_WIZ(LPCTSTR lpszAcKey);	//BOOL	LOCK_WIZ(LPCTSTR szAcadSN);
BOOL	LOCK_OK(BOOL bHardCheck = TRUE);
BOOL	LOCK_ISAUTHO();		// 통합 패키지 추가함수...


//-- by iknow... 2007.4.25 --// 프로모션 한정판 을 위한 함수..
//////////////////////////////////////////////////////////////////////////
//BOOL IS_LIMITED_EDITION(BOOL bHardCheck = TRUE);	// 한정판 인지 여부를 리턴..
inline CString LIMITED_EDITION_SUFFIX()		{ return CString(DAOU_EDITION_NAME_SUFFIX); }
inline CString LIMITED_EDITION_MSG_1()		{ return CString(DAOU_EDITION_INFO_MSG_1); }
inline CString LIMITED_EDITION_MSG_2() { return CString(DAOU_EDITION_INFO_MSG_2); }
inline CString LIMITED_EDITION_MSG_3() { return CString(DAOU_EDITION_INFO_MSG_3); }

