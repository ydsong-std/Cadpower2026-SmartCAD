//
// ObjectARX defined commands

#include "StdAfx.h"
#include "StdArx.h"
#include "WallOpenData.h"
#include "LibFunc.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "swLock.h"
//#include "isActiveCmd.h"
//#include "CpVersion.h"
//#include "CpCoVariable.h"

#include "CallDlgFunc.h"
#include "LibChgFunc.h"
#include "DataNaming.h"

// This is command 'CPLIBMGR'
void LibMgr()
{
	ads_printf(_T("\n>> 라이브러리 관리자 (Library Manager)..."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return;
	}

	TCHAR LN[256], FN[_MAX_PATH] = _T(""), BN[64], ToName[64], RelPoint[64];	
	int LC;
	BOOL bDirect, bSpec, bScreenScale, bSingleScale;
	double SpecX, SpecY, ScaleX, ScaleY, Angle;
	WALLOPENDATA data;

	CpCoVariable varLastLibPath(_T("CpLibMgr\\LastLibPath"), false);	
	if (varLastLibPath.Type()) _tcscpy(FN, varLastLibPath);	

//-- by iknow... 2003.10.13 --//
//	설치 조건을 반영한 값으로 보이나... 단순 기본값으로 바꿈...
	else _stprintf(FN, _T("%s\\LibNew"), acpxLocation(0));	
//	else strcpy(FN, acpxLocation(9));

	int ret = CallLibDlg(FN, BN, ToName, LN, LC, bSpec, SpecX, SpecY, bDirect, ScaleX, ScaleY, Angle, data, RelPoint, bScreenScale, bSingleScale);

	if (ret>0) {
		TCHAR* pos = _tcsrchr(FN, _T('\\'));	
		TCHAR buf[_MAX_PATH];	
		_tcsncpy(buf, FN, pos-FN);	
		buf[pos-FN] = _T('\0');	
		varLastLibPath = buf;
	}

	if (ret<1) return; // 0:error, 1:normal, 2:into-wall,...
	else if (ret==2) {
		AcadCmdView(FALSE);

		InsertIntoWall(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, data);
		AcadCmdView(TRUE);
		return;
	}

//-- by iknow... 2003.09.01 --//
	//////////////////Insert Block/////////////////////////////
	TCHAR kwd[10];	
	int status;
	ads_point pt1;
	ads_initget(RSG_OTHER, _T("M A"));	
	status = GetPoint(NULL, _T("\n다중(M)/배열(A)/<삽입점 지정>: "), pt1);	
	switch (status) {
	case RTCAN  : return; 
	case RTNORM :
		AcadCmdView(FALSE);
		SingleInsert(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, RelPoint, pt1, bScreenScale, bSingleScale);
		AcadCmdView(TRUE);
		break;
	case RTKWORD :
		AcadCmdView(FALSE);
		status = ads_getinput(kwd);
		if (_tcsicmp(kwd, _T("M"))==0) {	
			OnePointInsert(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, RelPoint);
		} else if (_tcsicmp(kwd, _T("A"))==0) {	
			ArrayInsert(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, RelPoint);
		}
		AcadCmdView(TRUE);
		break;
	default : return; 
	}

//	char kwd[10];
//	int status;
//	//ads_initget(0, "1 2 W A");
//	//status = ads_getkword("\n<한점(1)>/두점(2)/영역(W)/배열(A): ", kwd);
//	ads_initget(0, "1 A");
//	status = ads_getkword("\n<한점(1)>/배열(A): ", kwd);
//	switch (status) {
//	case RTCAN : return;
//	case RTNORM : break;
//	default : strcpy(kwd, "1"); break;
//	}
//	
//	AcadCmdView(FALSE);
//	switch (kwd[0]) {
//	case '1' : //한점 지정일 경우
//		OnePointInsert(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, RelPoint);
//		break;
//	case '2' : //두점 지정일 경우
//		TwoPointInsert(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, RelPoint);
//		break;
//	case 'W' : case 'w':
//		WindowInsert(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, RelPoint);
//		break;
//	case 'A' : case 'a':
//		ArrayInsert(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, RelPoint);
//		break;
//	}
//	AcadCmdView(TRUE);
}

// This is command 'CPDWGFORM'
void DwgForm()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 도면폼 관리자 (DwgForm Manager)..."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) 
	{
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return;
	}

	//////////////////////////////////////////////////////////
	TCHAR LN[256], FN[_MAX_PATH] = _T(""), BN[64], ToName[64], RelPoint[64];	
	int LC;
	BOOL bDirect, bSpec;
	double SpecX, SpecY, ScaleX, ScaleY, Angle;
//	WALLOPENDATA data;
//	strcpy(FN, acpxLocation(9) + "\\FORM");

//	int ret = CallLibDlg(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, data);
	int ret = CallFormDlg(FN, BN, ToName, LN, LC, bSpec, SpecX, SpecY, bDirect, ScaleX, ScaleY, Angle, RelPoint);

	if (ret==1) {
		InsertForm(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, RelPoint);
	} else if (ret==2) {
		AfxMessageBox(_T("벽체에 삽입할 수 없는 블록입니다. 다시 시도하시기 바랍니다."));	
	}
}

// This is command 'CPLIBRARYBLOCKCHANGE'
void LibraryBlockChange()
{
	ads_printf(_T("\n>> Library Block Change.."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return;
	}

	Library_Block_Change();
}
/*
// This is command 'CPBLOCKCHANGETO3D'
void BlockChangeTo3D()
{
	// TODO: Implement the command
	ads_printf("\n>> Block Change to 3D..");

	if (!LOCK_OK()) {
		ads_printf("\n<*ERROR*> 해당 캐드파워 명령 사용 권한이 없습니다.");
		return;
	}

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf("\n도면 [%s]에서 이미 사용중입니다.", DwgName);
		return;
	}

	_3D_Block_Change();
}
*/
// This is command 'CPDETAILTOSIMPLE'
void DetailToSimple()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> Detail to Simple.."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return;
	}

	Detail_To_Simple();
}

// This is command 'CPSIMPLETODETAIL'
void SimpleToDetail()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> Simple to Detail.."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return;
	}

	Simple_To_Detail();
}

//-- by iknow... 2003.09.02 --//
// LIBMGR 과 LIBRARY 명령을 다르게 수정  LIBRARY는 라이브러리 폴더만 보이게 함.

// This is command 'CPLIBRARY'
void Library()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 라이브러리 분류별 삽입 (Library)..."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return;
	}

	TCHAR prompt[64] = {0};
	CpCoVariable varLastLibCode(_T("CpLibMgr\\LastLibCode"), false);	
	if (varLastLibCode.Type() && _tcslen(varLastLibCode)>0)	
		_stprintf(prompt, _T("\n분류 코드 입력 <%s>: "), (const TCHAR*)varLastLibCode);	
	else _tcscpy(prompt, _T("\n분류 코드 입력 : "));	

	TCHAR buf[133] = {0};
	if (ads_getstring(0, prompt, buf) != RTNORM) return;

	if (_tcslen(buf)<1 && varLastLibCode.Type() && _tcslen(varLastLibCode)>0)	
		_tcscpy(buf, varLastLibCode);	

	TCHAR LN[256], FN[_MAX_PATH] = _T(""), BN[64], ToName[64], RelPoint[64];	
	int LC;
	BOOL bDirect, bSpec;
	double SpecX, SpecY, ScaleX, ScaleY, Angle;
	WALLOPENDATA data;

//	CpCoVariable varLastLibPath("CpLibMgr\\LastLibPath", false);
//	if (varLastLibPath.Type()) strcpy(FN, varLastLibPath);
//	else strcpy(FN, acpxLocation(9));
	int ret = CallLibDlgWithCode(buf, FN, BN, ToName, LN, LC, bSpec, SpecX, SpecY, bDirect, ScaleX, ScaleY, Angle, data, RelPoint);

	if (ret>0) {
//		char* pos = strrchr(FN, '\\');
//		char buf[_MAX_PATH];
//		strncpy(buf, FN, pos-FN);
//		buf[pos-FN] = '\0';
//		varLastLibPath = buf;
		varLastLibCode = buf;
	}

	if (ret<1) return; // 0:error, 1:normal, 2:into-wall,...
	else if (ret==2) {
		AcadCmdView(FALSE);
		InsertIntoWall(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, data);
		AcadCmdView(TRUE);
		return;
	}

//-- by iknow... 2003.09.01 --//
	//////////////////Insert Block/////////////////////////////
	TCHAR kwd[10];	
	int status;
	ads_point pt1;
	ads_initget(RSG_OTHER, _T("M A"));	
	status = GetPoint(NULL, _T("\n다중(M)/배열(A)/<삽입점 지정>: "), pt1);	
	switch (status) {
	case RTCAN  : return; 
	case RTNORM :
		AcadCmdView(FALSE);
		SingleInsert(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, RelPoint, pt1, FALSE, FALSE);
		AcadCmdView(TRUE);
		break;
	case RTKWORD :
		AcadCmdView(FALSE);
		status = ads_getinput(kwd);
		if (_tcsicmp(kwd, _T("M"))==0) {	
			OnePointInsert(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, RelPoint);
		} else if (_tcsicmp(kwd, _T("A"))==0) {	
			ArrayInsert(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, RelPoint);
		}
		AcadCmdView(TRUE);
		break;
	default : return; 
	}
//	char kwd[10];
//	int status;
//	//ads_initget(0, "1 2 W A");
//	//status = ads_getkword("\n<한점(1)>/두점(2)/영역(W)/배열(A): ", kwd);
//	ads_initget(0, "1 A");
//	status = ads_getkword("\n<한점(1)>/배열(A): ", kwd);
//	switch (status) {
//	case RTCAN : return;
//	case RTNORM : break;
//	default : strcpy(kwd, "1"); break;
//	}
//	
//	AcadCmdView(FALSE);
//	switch (kwd[0]) {
//	case '1' : //한점 지정일 경우
//		OnePointInsert(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, RelPoint);
//		break;
//	case '2' : //두점 지정일 경우
//		TwoPointInsert(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, RelPoint);
//		break;
//	case 'W' : case 'w':
//		WindowInsert(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, RelPoint);
//		break;
//	case 'A' : case 'a':
//		ArrayInsert(FN, BN, ToName, LN, LC, bDirect, ScaleX, ScaleY, Angle, RelPoint);
//		break;
//	}
//	AcadCmdView(TRUE);
}

