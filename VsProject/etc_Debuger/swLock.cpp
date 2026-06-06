#include "stdafx.h"
#include "swLock.h"



const TCHAR* szErrorMsg[] =
{
	_T("15"),	// 배열 크기
		_T("AutoCAD(LT)가 설치되어 있지 않습니다."),
		_T("해당 AutoCAD(LT)는 현재 지원되지 않습니다."),
		_T("AutoCAD(LT)설치 정보를 찾지 못했습니다."),
		_T("프로그램 설치 정보를 찾지 못했습니다."),
		_T("프로그램 설치 정보에 오류가 있습니다."),
		_T("프로그램 권한 관리 정보를 찾지 못했습니다."),
		_T("프로그램 권한 관리 정보가 손상되었습니다."),
		_T("프로그램 자체 저장 정보를 찾지 못했습니다."),
		_T("프로그램 자체 저장 정보가 손상되었습니다."),
		_T("프로그램 유효 기간 정보가 손상되었습니다."),
		_T("Loader 설정 중에 오류가 발생하였습니다."),
		_T("Unknown Error"),
		_T("Unknown Error"),
		_T("Unknown Error"),
		_T("Unknown Error"),
		NULL,
};


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

// 락 디버그...

int CallWizard(int selection, LPCTSTR lpszAcKey, int nValidDay)
{
	//-- by iknow... 2005.5.19 --// For test...
	CString strPath = _T("E:\\- Work\\CADPOWER 2006\\VsProject\\com_CpInfo\\Release_4D\\CpInfo.dll");
//	CString strPath = acpxComnLocation() + _T("\\") + LOCK_FILE_NAME;
//	CString strPath = _T("E:\\- Work\\CADPOWER 2006\\VsProject\\Common\\CpInfo\\Release_4D\\CpInfo.dll");
	typedef int (*CallFunc)(int, LPCTSTR, int);

	HINSTANCE hDll = NULL;	

	hDll = ::LoadLibrary(strPath);
	if (!hDll) {
		return -100;
	}

	CallFunc lpCallFunc;
	lpCallFunc = (CallFunc)::GetProcAddress(hDll, _T("CpCallWizard")); // Unicode 2006.05
	if (!lpCallFunc) {
		::FreeLibrary(hDll);
		return -101;
	}

	//CString tmp;
	//tmp.Format("%d - %d", SCRAMBLE_KEY_PCODE, SCRAMBLE_KEY_VNUM);
	//AfxMessageBox(tmp);

	selection += (SCRAMBLE_KEY_PCODE + SCRAMBLE_KEY_VNUM)*10;	
	if (nValidDay == 30) nValidDay = 1;
	else if (nValidDay == 60) nValidDay = 2;
	else if	(nValidDay == 7) nValidDay = 3;		
	else if	(nValidDay == 14) nValidDay = 4;

	SYSTEMTIME systime;
	::GetLocalTime(&systime); // lock module에서 얻어내는 값과 최대한 가깝게 하기 위해 여기서 호출한다.
	int add = (int)systime.wDay;
	add = add % SCRAMBLE_KEY_VNUM + SCRAMBLE_KEY_PCODE;
	add = (-2)^add;

	// 사용자 마다 다른값이어야지 사용자
	int code = lpCallFunc(selection, lpszAcKey, nValidDay);

	::FreeLibrary(hDll);

	code = code - add;
	return code;
}

void LOCK_ERROR_MSG(int value)
{
	if ((1 <= value) && (value <= _ttoi(szErrorMsg[0])) )
		AfxMessageBox(szErrorMsg[value], MB_ICONSTOP);
}

//////////////////////////////////////////////////////////////////////////

BOOL LOCK_WIZ(LPCTSTR lpszAcKey)
{
	srand( (unsigned)time( NULL ) );
	int selection = SCRAMBLE_KEY_PCODE + rand() * SCRAMBLE_KEY_VNUM;
	selection %= 10;

	int code = CallWizard(selection, lpszAcKey, NUM_EVAL_DAY);	//-- by iknow... 2004.03.18 --//

	switch (code) {
	case -100 : // failed to find the lock module
		LOCK_ERROR_MSG(6);
		return FALSE;
	case -101 : // lock module was corrupted.
	case -6 : // lock module verbusion doesn't match.
		LOCK_ERROR_MSG(7);
		return FALSE;
	case -5 :
	case -4 : // registry data open failure
		LOCK_ERROR_MSG(4);
		return FALSE;
	case -3 : // time modified by someone
		LOCK_ERROR_MSG(10);
		return FALSE;
	case -2 : // data file error
		LOCK_ERROR_MSG(9);
		return FALSE;
	case -1 : // not exist CpData.dll
		LOCK_ERROR_MSG(8);
		return FALSE;
	case 11 : // R14
	case 12 : // R15
	case 13 : // R16
	case 1 : // 위자드 정상 종료
		return TRUE;
	default: // case 0 포함...
		return FALSE;
	}
}

BOOL LOCK_OK(BOOL bHardCheck)
{
	//-- by iknow... 2005.5.19 --// For test...
//	CString filename = _T("E:\\- Work\\CADPOWER 2006\\VsProject\\com_CpInfo\\Release_4D\\CpInfo.dll");
	CString filename = acpxComnLocation() + _T("\\") + LOCK_FILE_NAME;
//	CString filename = _T("E:\\- Work\\CADPOWER 2006\\VsProject\\Common\\CpInfo\\Release_4D\\CpInfo.dll");	

	typedef int (*CallFunc)(int, int);
	HINSTANCE hDll=0;
	hDll = ::LoadLibrary(filename);
	if (!hDll) return FALSE;
	CallFunc lpCallFunc;
	lpCallFunc = (CallFunc)::GetProcAddress(hDll, _T("CheckAuthorization"));// Unicode 2006.05
	if (!lpCallFunc) {
		::FreeLibrary(hDll);
		return FALSE;
	}

	if (bHardCheck) {
		int nType = (SCRAMBLE_KEY_PCODE + SCRAMBLE_KEY_VNUM)*10; // 2 for R15

		int nValidDay = NUM_EVAL_DAY;
		if (nValidDay == 30) nValidDay = 1;
		else if (nValidDay == 60) nValidDay = 2;
		else if	(nValidDay == 7) nValidDay = 3;		
		else if	(nValidDay == 14) nValidDay = 4;

		SYSTEMTIME systime;
		::GetLocalTime(&systime); // lock module에서 얻어내는 값과 최대한 가깝게 하기 위해 여기서 호출한다.
		int add = (int)systime.wDay;
		add = add % SCRAMBLE_KEY_VNUM + SCRAMBLE_KEY_PCODE;
		add = (-2)^add;

		int code = lpCallFunc(nType, nValidDay); // 1 for 30-days

		::FreeLibrary(hDll);

		code -= add;
		if (code > 0) code %= 100;
		if (code < 11 || code == 20 || code > 22)
			return FALSE;
	}
	else
		::FreeLibrary(hDll);

	return TRUE;
}

