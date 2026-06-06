#include "StdAfx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "aced.h"
//#include "adslib.h"
//#include "adsdlg.h"
//#include "Common.h"
//#include "IsActiveCmd.h"
//#include "swLock.h" // blocked for IndeRelease...


#include "WallFunc.h"
#include "WallVariable.h" // global variable이 모여있는 곳...

extern void WallModifyProc(void);
extern void WallCrossTrimProc(void);
extern void WallTeeTrimProc(void);
extern void WallCornerTrimProc(void);
extern void WallCapModifyProc(void);
extern void WallOpenTrimProc(void);

//bool LOCK_OK() { return true; } // for IndeRelease...

void WallModifyMain(void)
{
	ads_printf(_T("\n>> Wall Modify")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if(isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}
	
	cpads_init();

	WallModifyProc();

	cpads_reco();
//	ads_retvoid(); // blocked by lado
}

// Wall Cross Trim
void WallCrossTrim(void)
{
	ads_printf(_T("\n>> Wall Cross Trim")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if(isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}

	cpads_init();

	WallCrossTrimProc();

	cpads_reco();
//	ads_retvoid(); // blocked by lado
}

// Wall Tee Trim
void WallTeeTrim(void)
{
	ads_printf(_T("\n>> Wall Tee Trim")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if(isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);  
		return;
	}

	cpads_init();

	WallTeeTrimProc();

	cpads_reco();
//	ads_retvoid(); // blocked by lado
}

// Wall Corner Trim
void WallCornerTrim(void)
{
	ads_printf(_T("\n>> Wall Corner Trim")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if(isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}

	cpads_init();

	WallCornerTrimProc();

	cpads_reco();
//	ads_retvoid(); // blocked by lado
}

// Wall Cap Modify
void WallCapModify(void)
{
	ads_printf(_T("\n>> Wall Cap Modify")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if(isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}

	cpads_init();

	WallCapModifyProc();

	cpads_reco();
//	ads_retvoid(); // blocked by lado
}

// Wall Open Trim
void WallOpenTrim(void)
{
	ads_printf(_T("\n>> Wall Open Trim")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if(isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}

	cpads_init();

	WallOpenTrimProc();

	cpads_reco();
//	ads_retvoid(); // blocked by lado
}