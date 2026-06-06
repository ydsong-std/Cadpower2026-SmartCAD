#ifndef __SWLOCK_H
#define __SWLOCK_H


//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2005.5.2 --//
// 
// COSPEC_PRODUCT_CODE, CP_VERSION_NUMBER 가 버전 제한적이라
// 조작을 거쳐 LT 모듈과 바이너리 호환성을 같도록 다음으로 수정..
// CP2006_KEY_PCODE
// CP2006_KEY_VNUM

//////////////////////////////////////////////////////////////////////////



// 기본 사항 설정..
//////////////////////////////////////////////////////////////////////////

#define STRING_PRODUCT		_T("Cadpower")
#define	STRING_PRODUCT_EXE	_T("Cadpower.exe")

#define	UPDATE_EXE_NAME	_T("LiveUpdate.exe")	// 업데이터..
#define	UPDATE_DLL_DEF	_T("UpdateFunc.dll")	// 복사되어 사용될 원본.
#define	UPDATE_DLL_INST	_T("IupdateFunc.dll")	// 실제 실행되는 파일명.

#define LOCK_FILE_NAME	_T("CPINFO.DLL")
#define DATA_FILE_NAME	_T("CPDATA.DLL")
#define USER_FILE_NAME	_T("CPUSERINFO.DLL")

#define INI_FILE_NAME	_T("CPDAT.INI")
#define ARX_LIST_NAME	_T("CADPOWER.DAT")

#define SCRAMBLE_KEY_PCODE	CP2006_KEY_PCODE
#define SCRAMBLE_KEY_VNUM	CP2006_KEY_VNUM

#define AUTHO_POL_STR		CP2006_AUTHO_CHAR1

#define SERIAL_POL_STR1		CP2006_SERIAL_POL1
#define SERIAL_POL_STR2		CP2006_SERIAL_POL2

#define NUM_EVAL_DAY		EVAL_DAY_30


extern const TCHAR* szErrorMsg[];

//////////////////////////////////////////////////////////////////////////
// 실행모듈 사용함수.
//////////////////////////////////////////////////////////////////////////

void	LOCK_ERROR_MSG(int value);
BOOL	LOCK_WIZ(LPCTSTR lpszAcKey);	//BOOL	LOCK_WIZ(LPCTSTR szAcadSN);
BOOL	LOCK_OK(BOOL bHardCheck = TRUE);


#endif//__SWLOCK_H