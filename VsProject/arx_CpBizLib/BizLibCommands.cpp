//
// ObjectARX defined commands

#include "StdAfx.h"
#include "StdArx.h"
#include "Resource.h"
#include "BizLibDlg.h"
#include "WallOpenData.h"
#include "LibFunc.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "swLock.h"


void AcadCmdView(BOOL status)
{
	struct resbuf rb;

	rb.restype = RTSHORT;
	rb.resval.rint = (status ? 1 : 0); //명령어 메세지가 보이게 하거나 안보이게한다.
	ads_setvar(_T("cmdecho"), &rb); 
}

void BizLib()
{
	ads_printf(_T("\n>> 상용 라이브러리(Business Library)...")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	TCHAR LN[256] = {0}, FN[_MAX_PATH] = {0}, BN[64] = {0}, ToName[64] = {0}, RelPoint[64] = {0};
	int LC;
	BOOL bDirect;
	double dScaleX, dScaleY, dAngle;
	WALLOPENDATA data;

	CAcModuleResourceOverride override;
	CBizLibDlg dlg;

	if (dlg.DoModal() != IDOK) return;

	_tcscpy(FN, dlg.m_strSelFileName); 
	_tcscpy(ToName, dlg.m_strToName);
	_tcscpy(LN, dlg.m_strLayer);		   // _tcscpy(LN, dlg.m_cbLayer.GetName()); 
	LC = dlg.m_nColorIndex;
	bDirect = dlg.m_bDirect;
	dScaleX = dlg.m_dScaleX;
	dScaleY = dlg.m_dScaleY;
	dAngle = dlg.m_dAngle;
	if (dlg.m_bRelPoint) 
		_tcscpy(RelPoint, dlg.m_strRelPoint); 
	else
		memset(RelPoint, 0, sizeof(RelPoint));
	if (dlg.m_bIntoWall) 
	{
	//	data = dlg.m_WallOpenData; // 나중에..
		AcadCmdView(FALSE);
		InsertIntoWall(FN, BN, ToName, LN, LC, bDirect, dScaleX, dScaleY, dAngle, data);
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
		SingleInsert(FN, BN, ToName, LN, LC, bDirect, dScaleX, dScaleY, dAngle, RelPoint, pt1);
		AcadCmdView(TRUE);
		break;
	case RTKWORD :
		AcadCmdView(FALSE);
		status = ads_getinput(kwd);
		if (_tcsicmp(kwd, _T("M"))==0)
			OnePointInsert(FN, BN, ToName, LN, LC, bDirect, dScaleX, dScaleY, dAngle, RelPoint);
		else if (_tcsicmp(kwd, _T("A"))==0) 
			ArrayInsert(FN, BN, ToName, LN, LC, bDirect, dScaleX, dScaleY, dAngle, RelPoint);		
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
//		OnePointInsert(FN, BN, ToName, LN, LC, bDirect, dScaleX, dScaleY, dAngle, RelPoint);
//		break;
//	case '2' : //두점 지정일 경우
//		TwoPointInsert(FN, BN, ToName, LN, LC, bDirect, dScaleX, dScaleY, dAngle, RelPoint);
//		break;
//	case 'W' : case 'w':
//		WindowInsert(FN, BN, ToName, LN, LC, bDirect, dScaleX, dScaleY, dAngle, RelPoint);
//		break;
//	case 'A' : case 'a':
//		ArrayInsert(FN, BN, ToName, LN, LC, bDirect, dScaleX, dScaleY, dAngle, RelPoint);
//		break;
//	}
//	AcadCmdView(TRUE);
}

