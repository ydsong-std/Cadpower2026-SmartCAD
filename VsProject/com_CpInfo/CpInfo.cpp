// CpInfo.cpp : 해당 DLL의 초기화 루틴을 정의합니다.
//

#include "stdafx.h"
#include "CpInfo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

//
//	참고:
//
//		이 DLL이 MFC DLL에 대해 동적으로 링크되어 있는 경우
//		해당 DLL에서 내보내고 MFC로 호출하는 모든 함수의
//		시작 부분에
//		AFX_MANAGE_STATE 매크로가 들어 있어야 합니다.
//
//		예:
//
//		extern "C" BOOL PASCAL EXPORT ExportedFunction()
//		{
//			AFX_MANAGE_STATE(AfxGetStaticModuleState());
//			// 함수의 나머지 본문은 여기에 옵니다.
//		}
//
//		이 매크로는 MFC로 호출하기 전에
//		각 함수에 반드시 들어 있어야 합니다.
//		즉, 매크로는 함수의 첫 번째 문이어야 하며 
//		개체 변수의 생성자가 MFC DLL로
//		호출할 수 있으므로 개체 변수가 선언되기 전에
//		나와야 합니다.
//
//		자세한 내용은
//		MFC Technical Note 33 및 58을 참조하십시오.
//

// CCpInfoApp

BEGIN_MESSAGE_MAP(CCpInfoApp, CWinApp)
END_MESSAGE_MAP()


// CCpInfoApp 생성

CCpInfoApp::CCpInfoApp()
{
	// TODO: 여기에 생성 코드를 추가합니다.
	// InitInstance에 모든 중요한 초기화 작업을 배치합니다.
}


// 유일한 CCpInfoApp 개체입니다.

CCpInfoApp theApp;

HINSTANCE _hdllInstance;	//-- by iknow... 2006.6.27 --// dll의 경로확인 위해 arx 동일 사용 필수.


// CCpInfoApp 초기화

BOOL CCpInfoApp::InitInstance()
{
	CWinApp::InitInstance();

	_hdllInstance = m_hInstance;	//-- by iknow... 2006.6.27 --//

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////


// 
//	Return Value
//
//		-4 : Registry data don't exist.
//		-3 : File Create/Modify Time is modified by someone.
//		-2 : "CpData.dll" file error.
//		-1 : "CpData.dll" file does not exist.
//		 0 : default (may not occur)
//			11 : Authorization is valid in R14.
//			12 : Authorization is valid in R15.
//			13 : Authorization is valid in ADT.
//		20 : Setup Date is later than the present.
//		21 : In a term of validity.
//		22 : In a term of validity. (the last day)
//		23 : Expired. 
//
// 날짜 되돌려 사용가능 버그 수정...
// 최대일, 최소일 저장.
int CheckAutho(int nValidDay, CAuthorizationCode& AC)
{	
	int ret = AC.IsExistInfo();		// 데이터 저장이 돼어있는지 확인..
	

	if (ret < 0)	{		
		return ret;		// 파일 에러..
	}

	if (ret == 0)					// 새파일.
	{			
		AC.Initialize();
		AC.SaveInfo();
	}
	else if (ret == 1)	// 정보 존재..
	{	
		if (!AC.IsAuthorize())
		{			
			AC.SaveInfo();
		}
		else
		{			
			if ((AC.GetSerialNumber().Mid(2, 1) == DAOU_EDITION_SN_KEYNUM_5)
			|| (AC.GetSerialNumber().Mid(2, 1) == DAOU_EDITION_SN_KEYNUM_7)
			|| (AC.GetSerialNumber().Mid(2, 1) == DAOU_EDITION_SN_KEYNUM_9))
			{
				
			}
			else
				return 11;
		}
	}

	int dllday = AC.GetPassDay();
	int iniday = AC.GetHiddenPassDay2(); 

	
	//-- by iknow... 2007.4.25 --// 프로모션 한정판....    설치후 1년 까지 사용가능..
	if (AC.GetSerialNumber().Mid(2, 1)==DAOU_EDITION_SN_KEYNUM_5)
	{
		
		long lMaxDay = max(dllday, iniday);
		long lMinDay = min(dllday, iniday);

		CString strMsg;
		if (lMinDay < 0)
		{
			strMsg.Format(_T("%s\r\n\r\n%s(%d일)"), LIMITED_EDITION_MSG_1()
				, _T("- 설치일 및 현재일이 올바르지않습니다...."), lMinDay);
			AfxMessageBox(strMsg);
			return -100;
		}
		if (lMaxDay > 376)
		{
			strMsg.Format(_T("%s\r\n\r\n%s(%d일)"), LIMITED_EDITION_MSG_1()
				, _T("- 최초 설치후 1년이 초과되었습니다...."), lMaxDay);
			AfxMessageBox(strMsg);
			return -100;
		}

		return 11;
	}
	else if (AC.GetSerialNumber().Mid(2, 1) == DAOU_EDITION_SN_KEYNUM_7)
	{

		long lMaxDay = max(dllday, iniday);
		long lMinDay = min(dllday, iniday);

		CString strMsg;
		if (lMinDay < 0)
		{
			strMsg.Format(_T("%s\r\n\r\n%s(%d일)"), LIMITED_EDITION_MSG_2()
				, _T("- 설치일 및 현재일이 올바르지않습니다...."), lMinDay);
			AfxMessageBox(strMsg);
			return -100;
		}
		if (lMaxDay > 741)
		{
			strMsg.Format(_T("%s\r\n\r\n%s(%d일)"), LIMITED_EDITION_MSG_2()
				, _T("- 최초 설치후 2년이 초과되었습니다...."), lMaxDay);
			AfxMessageBox(strMsg);
			return -100;
		}

		return 11;
	}
	else if (AC.GetSerialNumber().Mid(2, 1) == DAOU_EDITION_SN_KEYNUM_9)
	{

		long lMaxDay = max(dllday, iniday);
		long lMinDay = min(dllday, iniday);

		CString strMsg;
		if (lMinDay < 0)
		{
			strMsg.Format(_T("%s\r\n\r\n%s(%d일)"), LIMITED_EDITION_MSG_3()
				, _T("- 설치일 및 현재일이 올바르지않습니다...."), lMinDay);
			AfxMessageBox(strMsg);
			return -100;
		}
		if (lMaxDay > 1106)
		{
			strMsg.Format(_T("%s\r\n\r\n%s(%d일)"), LIMITED_EDITION_MSG_3()
				, _T("- 최초 설치후 3년이 초과되었습니다...."), lMaxDay);
			AfxMessageBox(strMsg);
			return -100;
		}

		return 11;
	}

	

	if (dllday < 0 || iniday < 0)	{
		AfxMessageBox(_T("설치날짜 변경됨1"));
		return 20;	// 설치날짜 변경됨.
	}

	long day = max(dllday, iniday);
	if (day < 0){
		AfxMessageBox(_T("설치날짜 변경됨2"));
		return 20;					// 설치날짜 변경됨.
	}

	nValidDay--;
	if (day > nValidDay){
		AfxMessageBox(_T("사용 가능일수 초과"));
		return 23;	// 사용 가능일수 초과.
	}

	if (day == nValidDay){
		AfxMessageBox(_T("마지막 사용일"));
		return 22;	// 마지막 사용일.
	}

	return ((day+1)*100 + 21);			// 정상 사용일
}

// 
//	Return Value
//
//		1(TRUE) : wizard finished properly.
//		0(FALSE) : wizard finished non-properly.
//
int CallDlg(LPCTSTR lpszAcKey, int result, CAuthorizationCode& AC)
{
	
	CString buf;
	BOOL bAllowRunning=TRUE;
	switch (result%100) {
	case 20 : buf= STRING_DISPLAY_ERROR; bAllowRunning = FALSE; break;
	case 21 : buf.Format(STRING_DISPLAY_NORMAL, result/100); bAllowRunning = TRUE; break;
	case 22 : buf = STRING_DISPLAY_LAST; bAllowRunning = TRUE; break;
	case 23 : buf = STRING_DISPLAY_EXPIRE; bAllowRunning = FALSE; break;
	default : return FALSE;
	}

	HBITMAP bmpHeader = ::LoadBitmap(theApp.m_hInstance, MAKEINTRESOURCE(IDB_BANAR1));
	HBITMAP bmpWater = ::LoadBitmap(theApp.m_hInstance, MAKEINTRESOURCE(IDB_WATER1));



	CWizardSheet propSheet(STRING_PROPSHT_CAPTION, NULL, 0, bmpWater, NULL, bmpHeader);


	propSheet.m_Page1.m_bAllowRunnig = bAllowRunning;
	CString disp1, disp2, disp3;
	disp1.Format(_T("%s를 사용해 주셔서 감사합니다."), acpxProductName());	//-- by iknow... 2007.3.12 --// 문자열처리 제외..
	disp2.Format(_T("권한코드 입력없이 %d일 동안 사용이 가능합니다."), NUM_EVAL_DAY);
	disp3.Format(_T("원하시는 작업을 선택하세요!"));


	propSheet.m_Page1.m_strDisplay1 = disp1;
	propSheet.m_Page1.m_strDisplay2 = buf;
	propSheet.m_Page1.m_strDisplay3 = disp2;
	propSheet.m_Page1.m_strDisplay4 = disp3;	

	propSheet.m_Page2.m_pAC = &AC;
	propSheet.m_Page2.m_strAcKey = lpszAcKey;

	BOOL ret = (propSheet.DoModal() == ID_WIZFINISH);

	return (int)ret;
}

// 
//	Return Value
//
//		-6 : Input value is invalid.
//		-5 : CpReg***.dll initialization failure.
//

//extern "C" __declspec(dllexport) int CheckAuthorization(int nType, int nValidDay)
int __declspec(dllexport) CheckAuthorization(int nType, int nValidDay)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState( ))

	SYSTEMTIME systime;
	::GetLocalTime(&systime);
	int add = (int)systime.wDay;
	add = add % SCRAMBLE_KEY_VNUM + SCRAMBLE_KEY_PCODE;
	add = (-2)^add;

	if (nValidDay == 1) nValidDay = 30;
	else if (nValidDay == 2) nValidDay = 60;
	else if	(nValidDay == 3) nValidDay = 7;		
	else if	(nValidDay == 4) nValidDay = 14;	
	else return (add-6);

	nType -= (SCRAMBLE_KEY_PCODE + SCRAMBLE_KEY_VNUM)*10;
	if (nType < 0 || nType > 9) return (add-6);

	CAuthorizationCode AC;
	int ret = CheckAutho(nValidDay, AC);
	return ret+add;
}

// 
//	Return Value
//
//		-6 : Input value is invalid.
//		-5 : CpReg***.dll initialization failure.
//


//-- by iknow... 2007.4.25 --//
// MBCS 및 UNICODE 모률의 공통 사용을 위해.. 파라미터를 MBCS 로 고정..
// 호출시, UNICODE 모듈 경우를 위해, CT2A 매크로 사용...
int __declspec(dllexport) CpCallWizard(int selection, LPCSTR lpszAcKey, int nValidDay)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState( ))

	SYSTEMTIME systime;
	::GetLocalTime(&systime);
	int add = (int)systime.wDay;

	CString str;
	add = add % SCRAMBLE_KEY_VNUM + SCRAMBLE_KEY_PCODE;
	add = (-2)^add;

	

	if (nValidDay == 1) nValidDay = 30;
	else if (nValidDay == 2) nValidDay = 60;
	else if	(nValidDay == 3) nValidDay = 7;		
	else if	(nValidDay == 4) nValidDay = 14;	
	else return (add-6);

	selection -= (SCRAMBLE_KEY_PCODE + SCRAMBLE_KEY_VNUM)*10;
	

	if (selection < 0 || selection > 9) {  // selection은 항상 0부터 9까지의 값을 갖도록 되어 있다.		
		return (add-6);
	}

	CAuthorizationCode AC;

	int ret = CheckAutho(nValidDay, AC);

	
	if (ret<15)	{			// 권한 받은경우.
		return ret+add;
	}


	ret = CallDlg(CA2T(lpszAcKey), ret, AC);
	return ret+add;
}


//-- by iknow... 2007.4.13 --// 최초 설치시에 dll 기록.. 이때 권한상승 요구됨...
int __declspec(dllexport) CpInitialize()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState( ))

	CAuthorizationCode::GetHiddenPassDay2(FALSE);

	return 1;
}


