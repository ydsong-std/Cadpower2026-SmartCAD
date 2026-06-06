#include "StdAfx.h"
#include "Joint.h"
#include "adsdlg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "common.h"
//#include "IsActiveCmd.h"
//#include "swlock.h"


#include "ModFunc.h"


void MultiJoint(void)
{
	ads_printf(_T("\n>> Multi Joint"));  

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

	MultiJointProc();

	cpads_reco();
//	ads_retvoid(); // blocked by lado
}

void MultiJointCenter(void)
{
	ads_printf(_T("\n>> Multi Joint Center"));  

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

	MultiJointCenterProc();

	cpads_reco();
//	ads_retvoid(); // blocked by lado
}

void MultiJointLayer(void)
{
	ads_printf(_T("\n>> Multi Joint Layer"));  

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

	MultiJointLayerProc();

	cpads_reco();
//	ads_retvoid(); // blocked by lado
}

void ArcToJoint(void)
{
	ads_printf(_T("\n>> Arc To Joint"));  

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

	ArcJointProc();

	cpads_reco();
//	ads_retvoid(); // blocked by lado
}

void ErasePurgeTools(void)
{
	ads_printf(_T("\n>> Erase Purge Tools"));  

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

	ErasePurgeProc();

	cpads_reco();
//	ads_retvoid(); // blocked by lado
}