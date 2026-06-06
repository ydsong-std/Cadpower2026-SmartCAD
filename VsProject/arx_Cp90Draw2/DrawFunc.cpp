#include "StdAfx.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "aced.h"
//#include "adslib.h"
//#include "adsdlg.h"
//#include "common.h"
//#include "swlock.h"
//#include "IsActiveCmd.h"

#include "DrawFunc.h"      

void ColumnDrawProc();
void ParkingDrawProc();
void StairPlanProc();
void SiteDrawProc();


extern struct resbuf cu_ltscl;



void ColumnDraw(void)
{
	ads_printf(_T("\n>> Column Draw"));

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

	ColumnDrawProc();

	cpads_reco();
//	ads_retvoid(); // blocked by lado
}

void ParkingDraw(void)
{
	ads_printf(_T("\n>> Parking Draw"));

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

	ParkingDrawProc();
	
	cpads_reco();
//	ads_retvoid(); // blocked by lado
}

void StairPlanDraw(void)
{
	ads_printf(_T("\n>> Stair Plan Draw"));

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

	StairPlanProc();
	
	cpads_reco();
//	ads_retvoid(); // blocked by lado
}

void SiteDraw(void)
{
	ads_printf(_T("\n>> Site Draw")); 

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

	SiteDrawProc();

	cpads_reco();
//	ads_retvoid(); // blocked by lado
}