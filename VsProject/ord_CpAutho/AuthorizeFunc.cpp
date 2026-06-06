#include "StdAfx.h"
#include "AuthorizeFunc.h"


static TCHAR GetSumChar(int nExclude, LPCTSTR str, int nDiv)
{
	int nLength = _tcslen(str);
	TCHAR data = 0;

	for (int i=0; i<nLength; i++) {
		if (i == nExclude) continue;
		data += (str[i] - _T('0'));
	}

	data = abs(data) % nDiv;
	switch (nDiv) {
	case 10 : data += _T('0'); break;
	case 26 : data += _T('A'); break;
	}

	return data;
}

static int GetAuthoCodeOld(LPCTSTR lpszSN, LPCTSTR lpszAC, LPTSTR lpszRet)
{
	if (_tcslen(lpszSN) != 9 || _tcslen(lpszAC) != 10) return -1;

	TCHAR tmp[] = _T("ladoiscap");
	TCHAR data;

	// 0
	data = (lpszAC[1] - _T('0')) + (lpszSN[1] - _T('0'));
	data = data % 10;
	tmp[0] = data + _T('0');

	// 1
	data = (lpszAC[2] - _T('0')) + (lpszSN[2] - _T('0'));
	data = data % 10;
	tmp[1] = data + _T('0');

	// 2
	data = (lpszAC[3] - _T('0')) + (lpszSN[4] - _T('0'));
	data = data % 10;
	tmp[2] = data + _T('0');

	// 3
	data = (lpszAC[4] - _T('0')) + (lpszSN[0] - _T('0'));
	data = data % 10;
	tmp[3] = data + _T('0');

	// 4
	data = (lpszAC[5] - _T('0')) + (lpszSN[3] - _T('0'));
	data = data % 10;
	tmp[4] = data + _T('0');

	// 5
	data = (lpszAC[6] - _T('0')) + (lpszSN[5] - _T('0'));
	data = data % 10;
	tmp[5] = data + _T('0');

	// 6
	data = (lpszAC[7] - _T('0')) + (lpszSN[7] - _T('0'));
	data = data % 10;
	tmp[6] = data + _T('0');

	// 7
	data = (lpszAC[8] - _T('0')) + (lpszSN[6] - _T('0'));
	data = data % 10;
	tmp[7] = data + _T('0');

	// 8
	data = (lpszAC[9] - _T('0')) + (lpszSN[8] - _T('0'));
	data = data % 10;
	tmp[8] = data + _T('0');

	int nLength = _tcslen(tmp);
	_tcscpy(lpszRet, tmp);

	int i;  // 2007.1 x64 Migration
	for (i=0; i<nLength; i++) {
		switch (i) {
		case 3 : case 4 :
			lpszRet[i] = GetSumChar(i, tmp, 26);
			break;
		default:
			lpszRet[i] = GetSumChar(i, tmp, 10);
			break;
		}
	}
	lpszRet[i] = _T('\0');

	return 1;
}

static int GetAuthoCodeN(LPCTSTR lpszSN, LPCTSTR lpszAC, LPTSTR lpszRet)
{
	if (_tcslen(lpszSN) != 7 || _tcslen(lpszAC) != 10) return -1;

	TCHAR tmp[] = _T("ladoiscap");
	TCHAR data;

	// 0
	data = (lpszAC[1] - _T('0')) + (lpszSN[1] - _T('0'));
	data = data % 10;
	tmp[0] = data + _T('0');

	// 1
	data = (lpszAC[2] - _T('0')) + (lpszSN[2] - _T('0'));
	data = data % 10;
	tmp[1] = data + _T('0');

	// 2
	data = (lpszAC[3] - _T('0')) + (lpszSN[4] - _T('0'));
	data = data % 10;
	tmp[2] = data + _T('0');

	// 3
	data = (lpszAC[4] - _T('0')) + (lpszSN[0] - _T('0'));
	data = data % 10;
	tmp[3] = data + _T('0');

	// 4
	data = (lpszAC[5] - _T('0')) + (lpszSN[3] - _T('0'));
	data = data % 10;
	tmp[4] = data + _T('0');

	// 5
	data = (lpszAC[6] - _T('0')) + (lpszSN[5] - _T('0'));
	data = data % 10;
	tmp[5] = data + _T('0');

	// 6
	data = (lpszAC[7] - _T('0')) + (lpszSN[2] - _T('0'));
	data = data % 10;
	tmp[6] = data + _T('0');

	// 7
	data = (lpszAC[8] - _T('0')) + (lpszSN[6] - _T('0'));
	data = data % 10;
	tmp[7] = data + _T('0');

	// 8
	data = (lpszAC[9] - _T('0')) + (lpszSN[4] - _T('0')); // 신규 식별 코드 'n' 버전
	data = data % 10;
	tmp[8] = data + _T('0');

	int nLength = _tcslen(tmp);
	_tcscpy(lpszRet, tmp);

	int i;   // 2007.1 x64 Migration
	for (i=0; i<nLength; i++) {
		switch (i) {
		case 3 : case 4 :
			lpszRet[i] = GetSumChar(i, tmp, 26);
			break;
		default:
			lpszRet[i] = GetSumChar(i, tmp, 10);
			break;
		}
	}
	lpszRet[i] = _T('\0');

	return 1;
}

static int GetAuthoCodeP(LPCTSTR lpszSN, LPCTSTR lpszAC, LPTSTR lpszRet)
{
	if (_tcslen(lpszSN) != 7 || _tcslen(lpszAC) != 10) return -1;

	TCHAR tmp[] = _T("ladoiscap");
	TCHAR data;

	TCHAR nProductCode = (lpszAC[0] - _T('0'));

	// 0
	data = (lpszAC[1] - _T('0')) + (lpszSN[1] - _T('0'));
	data = data % 10;
	tmp[0] = data + _T('0');

	// 1
	data = (lpszAC[2] - _T('0')) + (lpszSN[2] - _T('0'));
	data = data % 10;
	tmp[1] = data + _T('0');

	// 2
	data = (lpszAC[3] - _T('0')) + (lpszSN[4] - _T('0'));
	data = data % 10;
	tmp[2] = data + _T('0');

	// 3
	data = (lpszAC[4] - _T('0')) + (lpszSN[0] - _T('0'));
	data = data % 10;
	tmp[3] = data + _T('0');

	// 4
	data = (lpszAC[5] - _T('0')) + (lpszSN[3] - _T('0'));
	data = data % 10;
	tmp[4] = data + _T('0');

	// 5
	data = (lpszAC[6] - _T('0')) + (lpszSN[5] - _T('0'));
	data = data % 10;
	tmp[5] = data + _T('0');

	// 6
	data = (lpszAC[7] - _T('0')) + (lpszSN[2] - _T('0'));
	data = data % 10;
	tmp[6] = data + _T('0');

	// 7
	data = (lpszAC[8] - _T('0')) + (lpszSN[6] - _T('0'));
	data = data % 10;
	tmp[7] = data + _T('0');

	// 8
	data = nProductCode*nProductCode + (lpszSN[4] - _T('0')); // 신규 식별 코드 'p' 버전
	data = data % 10;
	tmp[8] = data + _T('0');

	int nLength = _tcslen(tmp);
	_tcscpy(lpszRet, tmp);

	int i;
	for (i=0; i<nLength; i++) {
		switch (i) {
		case 3 : case 4 :
			lpszRet[i] = GetSumChar(i, tmp, 26);
			break;
		default:
			lpszRet[i] = GetSumChar(i, tmp, 10);
			break;
		}
	}
	lpszRet[i] = _T('\0');

	return 1;
}
/*
static int twist(int nNumber)
{
	int arr[10] = { 6,2,9,0,7,4,1,8,3,5 };
	int nIndex = abs(nNumber) % 10;

	return arr[nIndex];
}
*/

// 캐드파워 2004 제품군
static int GetAuthoCodeA(LPCTSTR lpszSN, LPCTSTR lpszAC, LPTSTR lpszRet)
{
	if (_tcslen(lpszSN) != 7 || _tcslen(lpszAC) != 10) return -1;

	TCHAR tmp[] = _T("ladoiscap");
	TCHAR data;

	TCHAR nProductCode = (lpszAC[0] - _T('0'));

	// 0
	data = (lpszAC[1] - _T('0')) + (lpszSN[1] - _T('0'));
	data = data % 10;
	tmp[0] = data + _T('0');

	// 1
	data = (lpszAC[2] - _T('0')) + (lpszSN[2] - _T('0'));
	data = data % 10;
	tmp[1] = data + _T('0');

	// 2
	data = (lpszAC[3] - _T('0')) + (lpszSN[4] - _T('0'));
	data = data % 10;
	tmp[2] = data + _T('0');

	// 3
	data = (lpszAC[4] - _T('0')) + (lpszSN[0] - _T('0'));
	data = data % 10;
	tmp[3] = data + _T('0');

	// 4
	data = (lpszAC[5] - _T('0')) + (lpszSN[3] - _T('0'));
	data = data % 10;
	tmp[4] = data + _T('0');

	// 5
	data = (lpszAC[6] - _T('0')) + (lpszSN[5] - _T('0'));
	data = data % 10;
	tmp[5] = data + _T('0');

	// 6
	data = (lpszAC[7] - _T('0')) + (lpszAC[9] % 10); // 신규 식별 코드 'a' 버전
	data = data % 10;
	tmp[6] = data + _T('0');

	// 7
	data = (lpszAC[8] - _T('0')) + (lpszSN[6] - _T('0'));
	data = data % 10;
	tmp[7] = data + _T('0');

	// 8
	data = nProductCode*nProductCode;// 신규 식별 코드 'a' 버전
	data = data % 10;
	tmp[8] = data + _T('0');

	int nLength = _tcslen(tmp);
	_tcscpy(lpszRet, tmp);

	int i;
	for (i=0; i<nLength; i++) {
		switch (i) {
		case 3 : case 4 :
			lpszRet[i] = GetSumChar(i, tmp, 26);
			break;
		default:
			lpszRet[i] = GetSumChar(i, tmp, 10);
			break;
		}
	}

	lpszRet[i] = _T('\0');

	return 1;
}

// 신규 식별 코드 'b' 버전		//-- by iknow... 2004.06.28 --//
// 캐드파워 2005 제품군
static int GetAuthoCodeB(LPCTSTR lpszSN, LPCTSTR lpszAC, LPTSTR lpszRet)
{
	if (_tcslen(lpszSN) != 7 || _tcslen(lpszAC) != 10) return -1;

	TCHAR tmp[] = _T("whoareyou");
	TCHAR data;

	TCHAR nProductCode = (lpszAC[0] - _T('0'));

	// 0
	data = (lpszAC[1] - _T('0')) + (lpszSN[1] - _T('0'));
	data = data % 10;
	tmp[0] = data + _T('0');

	// 1
	data = (lpszAC[6] - _T('0')) + (lpszSN[5] - _T('0'));
	data = data % 10;
	tmp[1] = data + _T('0');

	// 2
	data = (lpszAC[5] - _T('0')) + (lpszSN[3] - _T('0'));
	data = data % 10;
	tmp[2] = data + _T('0');

	// 3
	data = (lpszAC[3] - _T('0')) + (lpszSN[4] - _T('0'));
	data = data % 10;
	tmp[3] = data + _T('0');

	// 4
	data = (lpszAC[8] - _T('0')) + (lpszSN[6] - _T('0'));
	data = data % 10;
	tmp[4] = data + _T('0');

	// 5
	data = (lpszAC[4] - _T('0')) + (lpszSN[0] - _T('0'));
	data = data % 10;
	tmp[5] = data + _T('0');

	// 6
	data = (lpszAC[2] - _T('0')) + (lpszSN[2] - _T('0'));
	data = data % 10;
	tmp[6] = data + _T('0');

	// 7
	data = (lpszAC[7] - _T('0')) + (lpszAC[9] % 10); // 신규 식별 코드 'b' 버전		//-- by iknow... 2004.06.28 --//
	data = data % 10;
	tmp[7] = data + _T('0');

	// 8
	data = nProductCode*nProductCode;	// 신규 식별 코드 'b' 버전		//-- by iknow... 2004.06.28 --//
	data = data % 10;
	tmp[8] = data + _T('0');

	int nLength = _tcslen(tmp);
	_tcscpy(lpszRet, tmp);

	int i;
	for (i=0; i<nLength; i++) {
		switch (i) {
		case 3 : case 4 :
			lpszRet[i] = GetSumChar(i, tmp, 26);
			break;
		default:
			lpszRet[i] = GetSumChar(i, tmp, 10);
			break;
		}
	}

	lpszRet[i] = _T('\0');

	return 1;
}

//////////////////////////////////////////////////////////////////////////
// 캐드파워 2006, 파워 플롯 1.0, 파워 페인트 1.0,  파워 뷰 2.0 
// 캐드파워 2007
static int GetAuthoCodeMay2005(LPCTSTR lpszSN, LPCTSTR lpszAC, LPTSTR lpszRet, int nPcode, int nVnum)
{
	if (_tcslen(lpszSN) != 7 || _tcslen(lpszAC) != 10) return -1;

	TCHAR tmp[] = _T("whoareyou");
	TCHAR data;

	TCHAR nProductCode = (lpszAC[0] - _T('0'));

	// 0
	data = (lpszAC[1] - _T('0')) + (lpszSN[1] - _T('0'));
	data = data % 10;
	tmp[0] = data + _T('0');

	// 1
	data = (lpszAC[6] - _T('0')) + (lpszSN[5] - _T('0'));
	data = data % 10;
	tmp[1] = data + _T('0');

	// 2
	data = (lpszAC[5] - _T('0')) + (lpszSN[3] - _T('0'));
	data = data % 10;
	tmp[2] = data + _T('0');

	//-- by iknow... 2005.5.20 --//
	TCHAR szPcode[8] = {0}, szVnum[8] = {0};
	_itot(nPcode, szPcode, 10);
	_itot(nVnum, szVnum, 10);	
	// 3
	data = (szPcode[0] - _T('0')) + (szVnum[0] - _T('0'));	// 제품 코드별 자동 변경..
	data = data % 10;
	tmp[3] = data + _T('0');

	// 4
	data = (lpszAC[8] - _T('0')) + (lpszSN[6] - _T('0'));
	data = data % 10;
	tmp[4] = data + _T('0');

	// 5
	data = (lpszAC[4] - _T('0')) + (lpszSN[0] - _T('0'));
	data = data % 10;
	tmp[5] = data + _T('0');	
	
	// 6
	data = (szVnum[0] - _T('0')) + (szPcode[0] - _T('0'));	// 제품 코드별 자동 변경..
	data = data % 10;
	tmp[6] = data + _T('0');

	// 7
	data = (lpszAC[7] - _T('0')) + (lpszAC[9] % 10);
	data = data % 10;
	tmp[7] = data + _T('0');

	// 8
	data = nProductCode*nProductCode;
	data = data % 10;
	tmp[8] = data + _T('0');

	int nLength = _tcslen(tmp);
	_tcscpy(lpszRet, tmp);

	int i;
	for (i=0; i<nLength; i++) {
		switch (i) {
		case 3 : case 4 :
			lpszRet[i] = GetSumChar(i, tmp, 26);
			break;
		default:
			lpszRet[i] = GetSumChar(i, tmp, 10);
			break;
		}
	}

	lpszRet[i] = _T('\0');

	return 1;
}

static int GetAuthoCodeMay2012(LPCTSTR lpszSN, LPCTSTR lpszAC, LPTSTR lpszRet, int nPcode, int nVnum)
{

	if (_tcslen(lpszSN) != 7 || _tcslen(lpszAC) != 10) return -1;

	TCHAR tmp[] = _T("bymakencp");
	TCHAR data;

	TCHAR nProductCode = (lpszAC[0] - _T('0'));

	// 0
	data = (lpszAC[1] - _T('0')) + (lpszSN[1] - _T('0'));
	data = data % 10;
	tmp[0] = data + _T('0');

	// 1
	data = (lpszAC[6] - _T('0')) + (lpszSN[5] - _T('0'));
	data = data % 10;
	tmp[1] = data + _T('0');

	// 2
	data = (lpszAC[5] - _T('0')) + (lpszSN[3] - _T('0'));
	data = data % 10;
	tmp[2] = data + _T('0');

	TCHAR szPcode[8] = {0}, szVnum[8] = {0};
	_itot(nPcode, szPcode, 10);
	_itot(nVnum, szVnum, 10);	

	// 3
	data = (szPcode[0] - _T('0')) + (szVnum[0] - _T('0'));	// 제품 코드별 자동 변경..
	data = data % 10;
	tmp[3] = data + _T('0');

	// 4
	data = (lpszAC[8] - _T('0')) + (lpszSN[6] - _T('0'));
	data = data % 10;
	tmp[4] = data + _T('0');

	// 5
	data = (lpszAC[4] - _T('0')) + (lpszSN[0] - _T('0'));
	data = data % 10;
	tmp[5] = data + _T('0');	

	// 6
	data = (szVnum[0] - _T('0')) + (szPcode[0] - _T('0'));	// 제품 코드별 자동 변경..
	data = data % 10;
	tmp[6] = data + _T('0');

	// 7
	data = (lpszAC[7] - _T('0')) + (lpszAC[9] % 10);
	data = data % 10;
	tmp[7] = data + _T('0');

	// 8
	data = nProductCode*nProductCode;
	data = data % 10;
	tmp[8] = data + _T('0');

	int nLength = _tcslen(tmp);
	_tcscpy(lpszRet, tmp);

	int i;
	for (i=0; i<nLength; i++) {
		switch (i) {
		case 3 : case 4 :
			lpszRet[i] = GetSumChar(i, tmp, 26);
			break;
		default:
			lpszRet[i] = GetSumChar(i, tmp, 10);
			break;
		}
	}

	lpszRet[i] = _T('\0');

	return 1;
}

//////////////////////////////////////////////////////////////////////////


//-- by iknow... 2007.5.30 --// 테스트를 위해..
extern "C" __declspec(dllexport) int GetAuthoCode(LPCTSTR lpszSN, LPCTSTR lpszAC, LPTSTR lpszRet)
//int __declspec(dllexport) GetAuthoCode(LPCTSTR lpszSN, LPCTSTR lpszAC, LPTSTR lpszRet)
//int GetAuthoCode(LPCTSTR lpszSN, LPCTSTR lpszAC, LPTSTR lpszRet)
{
	// 끝자리가 숫자일경우는 캐드파워 초기버전으로 MIS 상 고객코드가 사용됨..
	// 구현시.. 크래커의 캐드파워 키 생성기로
	// 다른제품의 키까지 생성되는것을 막을것....

//#if defined(AUTHO_CODE_GEN)	// MIS 및 키 생성기 시스템일 경우만 모두 포함..
	
	//if (lpszAC[9] >= _T('0') && lpszAC[9] <= _T('9'))
	//	return GetAuthoCodeOld(lpszSN, lpszAC, lpszRet);
	//else if (lpszAC[9] == _T('N') || lpszAC[9] == _T('n'))
	//	return GetAuthoCodeN(lpszSN, lpszAC, lpszRet);
	//else if (lpszAC[9] == _T('P') || lpszAC[9] == _T('p'))
	//	return GetAuthoCodeP(lpszSN, lpszAC, lpszRet);
	//else if (lpszAC[9] == _T('A') || lpszAC[9] == _T('a')) // 캐드파워 2004 제품군
	//	return GetAuthoCodeA(lpszSN, lpszAC, lpszRet);
	//else if (lpszAC[9] == _T('B') || lpszAC[9] == _T('b')) // 캐드파워 2005 제품군
	//	return GetAuthoCodeB(lpszSN, lpszAC, lpszRet);


	// AUTHO_CODE_C 사용....
	if (CP2026X_AUTHO_CHAR1 == lpszAC[9] || CP2026X_AUTHO_CHAR2 == lpszAC[9])					//o, O
		return GetAuthoCodeMay2012(lpszSN, lpszAC, lpszRet, CP2026X_KEY_PCODE, CP2026X_KEY_VNUM);
	if (CP2022X_AUTHO_CHAR1 == lpszAC[9] || CP2022X_AUTHO_CHAR2 == lpszAC[9])					//n, N
		return GetAuthoCodeMay2012(lpszSN, lpszAC, lpszRet, CP2022X_KEY_PCODE, CP2022X_KEY_VNUM);
	//else if (CP2020X_AUTHO_CHAR1 == lpszAC[9] || CP2020X_AUTHO_CHAR2 == lpszAC[9])					//l, L
	//	return GetAuthoCodeMay2012(lpszSN, lpszAC, lpszRet, CP2020X_KEY_PCODE, CP2020X_KEY_VNUM);
	//else if (CP2019X_AUTHO_CHAR1 == lpszAC[9] || CP2019X_AUTHO_CHAR2 == lpszAC[9])					//b, B
	//	return GetAuthoCodeMay2012(lpszSN, lpszAC, lpszRet, CP2019X_KEY_PCODE, CP2019X_KEY_VNUM);
	//else if (CP2018X_AUTHO_CHAR1 == lpszAC[9] || CP2018X_AUTHO_CHAR2 == lpszAC[9])					//j, J
	//	return GetAuthoCodeMay2012(lpszSN, lpszAC, lpszRet, CP2018X_KEY_PCODE, CP2018X_KEY_VNUM);
	//else if (CP2015X_AUTHO_CHAR1 == lpszAC[9] || CP2015X_AUTHO_CHAR2 == lpszAC[9])					//u, U
	//	return GetAuthoCodeMay2012(lpszSN, lpszAC, lpszRet, CP2015X_KEY_PCODE, CP2015X_KEY_VNUM);
	//else if (CP2014X_AUTHO_CHAR1 == lpszAC[9] || CP2014X_AUTHO_CHAR2 == lpszAC[9])					//w, W
	//	return GetAuthoCodeMay2012(lpszSN, lpszAC, lpszRet, CP2014X_KEY_PCODE, CP2014X_KEY_VNUM);
	//else if (CP2013X_AUTHO_CHAR1 == lpszAC[9] || CP2013X_AUTHO_CHAR2 == lpszAC[9])					//t, T
	//	return GetAuthoCodeMay2012(lpszSN, lpszAC, lpszRet, CP2013X_KEY_PCODE, CP2013X_KEY_VNUM);
	//else if (CP2012X_AUTHO_CHAR1 == lpszAC[9] || CP2012X_AUTHO_CHAR2 == lpszAC[9])					//s, S
	//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, CP2012X_KEY_PCODE, CP2012X_KEY_VNUM);
	//else if (CP2011X_AUTHO_CHAR1 == lpszAC[9] || CP2011X_AUTHO_CHAR2 == lpszAC[9])					//m, M
	//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, CP2011X_KEY_PCODE, CP2011X_KEY_VNUM);
	//else if (CP2010X_AUTHO_CHAR1 == lpszAC[9] || CP2010X_AUTHO_CHAR2 == lpszAC[9])					//f, F
	//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, CP2010X_KEY_PCODE, CP2010X_KEY_VNUM);
	//else if (CP2009X_AUTHO_CHAR1 == lpszAC[9] || CP2009X_AUTHO_CHAR2 == lpszAC[9])					//y, Y
	//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, CP2009X_KEY_PCODE, CP2009X_KEY_VNUM);		
	//else if (CP2008_AUTHO_CHAR1 == lpszAC[9] || CP2008_AUTHO_CHAR2 == lpszAC[9])					//x, X
	//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, CP2008_KEY_PCODE, CP2008_KEY_VNUM);		
	//else if (PPLOT40_AUTHO_CHAR1 == lpszAC[9] || PPLOT40_AUTHO_CHAR2 == lpszAC[9])					//l, L
	//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, PPLOT40_KEY_PCODE, PPLOT40_KEY_VNUM);
	//else if (PPLOT30_AUTHO_CHAR1 == lpszAC[9] || PPLOT30_AUTHO_CHAR2 == lpszAC[9])					//r, R
	//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, PPLOT30_KEY_PCODE, PPLOT30_KEY_VNUM);
	//else if (PPLOT20_AUTHO_CHAR1 == lpszAC[9] || PPLOT20_AUTHO_CHAR2 == lpszAC[9])					//k, K
	//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, PPLOT20_KEY_PCODE, PPLOT20_KEY_VNUM);
	//else if (CP2007_AUTHO_CHAR1 == lpszAC[9] || CP2007_AUTHO_CHAR2 == lpszAC[9])					//d, D
	//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, CP2007_KEY_PCODE, CP2007_KEY_VNUM);
	//else if (CP2006_AUTHO_CHAR1 == lpszAC[9] || CP2006_AUTHO_CHAR2 == lpszAC[9])					//c, C
	//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, CP2006_KEY_PCODE, CP2006_KEY_VNUM);
	//else if (PVIEW20_AUTHO_CHAR1 == lpszAC[9] || PVIEW20_AUTHO_CHAR2 == lpszAC[9])					//j, J					
	//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, PVIEW20_KEY_PCODE, PVIEW20_KEY_VNUM);	
	//else if (PPNT10_AUTHO_CHAR1 == lpszAC[9] || PPNT10_AUTHO_CHAR2 == lpszAC[9])					//h, H
	//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, PPNT10_KEY_PCODE, PPNT10_KEY_VNUM);
	//else if (PPLOT10_AUTHO_CHAR1 == lpszAC[9] || PPLOT10_AUTHO_CHAR2 == lpszAC[9])					//g, G
	//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, PPLOT10_KEY_PCODE, PPLOT10_KEY_VNUM);
	//else if (PWIMP_AUTHO_CHAR1 == lpszAC[9] || PWIMP_AUTHO_CHAR2 == lpszAC[9])						//i, I
	//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, PWIMP_KEY_PCODE, PWIMP_KEY_VNUM);
	//else if (CPDFC_AUTHO_CHAR1 == lpszAC[9] || CPDFC_AUTHO_CHAR2 == lpszAC[9])						//q, Q
	//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, CPDFC_KEY_PCODE, CPDFC_KEY_VNUM);

//#elif defined(AUTHO_CODE_A)	// 캐드파워 2004
//
//	return GetAuthoCodeA(lpszSN, lpszAC, lpszRet);
//
//#elif defined(AUTHO_CODE_B)	// 캐드파워 2005
//
//	return GetAuthoCodeB(lpszSN, lpszAC, lpszRet);
//	
//#elif defined(AUTHO_CODE_C)	// 캐드파워 2007, 캐드파워 2006, 파워 플롯 1.0, 파워 페인트 1.0,  파워 뷰 2.0 
//
//	return GetAuthoCodeMay2005(lpszSN, lpszAC, lpszRet, SCRAMBLE_KEY_PCODE, SCRAMBLE_KEY_VNUM);
//
//#endif

	return 0;
}





