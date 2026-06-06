#include "stdafx.h"
/////////////////////////////////////////////////////////////////////////
// C8-036.lsp에 있던 rr Command를 ADS로 변환한 것임..
//
//				last modified by dochi 98. 7. 6
//
/////////////////////////////////////////////////////////////////////////
#include "header.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpMacro.h"
//#include "common.h"
//#include "cvar.h"
//#include "swlock.h"
//#include "IsActiveCmd.h"


//#include "CpOsMode.h"

//-- by iknow... 2003.12.01 --//
//	CpOsMode 사용을 위해.. 함수 분리..
void ReferenceRotateProc();



extern "C"
void ReferenceRotate()
{
	ads_printf(_T("\n>> Reference Rotate"));  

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

//-- by iknow... 2003.12.01 --//
	CpOsMode::GetPtr()->initialize();
	ReferenceRotateProc();
	CpOsMode::GetPtr()->restore();
}


//-- by iknow... 2003.12.01 --//
void ReferenceRotateProc()
{
	ads_name ent;
	Adesk::Int32 len=0;
	ads_point pt1, pt2, rpt1, rpt2;
	ads_real dist1, dist2, ang1, ang2, refAng;
	TCHAR prompt[10]=_T("\0");  
 
//	struct resbuf osm;	// dd dochi			//-- by iknow... 2003.12.01 --//

//	ads_getvar("osmode", &osm);				//-- by iknow... 2003.12.01 --//
	cpads_init();
	if(ads_ssget(NULL, NULL, NULL, NULL, ent) != RTNORM)
		return;
	
	ads_sslength(ent, &len);
	if( !len )	return;

//-- by iknow... 2003.12.01 --//
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kNode|CpOsMode::kInt|CpOsMode::kPerp);
//	set_var_int("osmode", 1);

	//if (ads_getpoint(NULL, "\n>> Base angle point 1 [1.P] <*END*> : ", pt1) != RTNORM)
	if (GetPoint(NULL, _T("\n기준 각도의 첫번째 점: "), pt1) != RTNORM)   
		return;
	//if (ads_getpoint(pt1, "\n>> Base angle point 2 [2.P] <*END*> : ", pt2) != RTNORM)
	if (GetPoint(pt1, _T("\n기준 각도의 두번째 점: "), pt2) != RTNORM)   
		return;
	//if (ads_getpoint(NULL, "\n>> Reference angle point 1 [3.P] <*END*> : ", rpt1) != RTNORM)
	if (GetPoint(NULL, _T("\n참조 각도의 첫번째 점: "), rpt1) != RTNORM)   
		return;
	//if (ads_getpoint(rpt1, "\n>> Reference angle point 2 [4.P] <*END*> : ", rpt2) != RTNORM)
	if (GetPoint(rpt1, _T("\n참조 각도의 두번째 점: "), rpt2) != RTNORM)   
		return;

	dist1 = ads_distance(pt1, pt2);
	ang1 = ads_angle(pt1, pt2);

	dist2 = ads_distance(rpt1, rpt2);
	ang2 = ads_angle(rpt1, rpt2);

	refAng = RTD(ang2) - RTD(ang1);
	
//-- by iknow... 2005.11.25 --//	R16 에서 동작안하는 문제.해결 + (R14 이하 지원 안함)
	//ads_getvar("acadver", &AcadVer);
	//if (ads_wcmatch(AcadVer.resval.rstring, "15*") == RTNORM)
	//{
		ads_initget(0, _T("Y N"));	  	
		//ads_getkword("\n>> Scale objects to alignment points? [Y/N] <N> : ", prompt);
		ads_getkword(_T("\n축척을 적용할까요 ? <Y/N>: "), prompt);  
		if(_tcscmp(prompt, _T("Y"))==0)  
		{
			ads_command(RTSTR, _T("move"), RTPICKS, ent, RTSTR, _T(""), RTPOINT, pt1, RTPOINT, rpt1,  
						RTNONE);
			ads_command(RTSTR, _T("rotate"), RTPICKS, ent, RTSTR, _T(""), RTPOINT, rpt1,   
						RTREAL, refAng, RTNONE);
			ads_command(RTSTR, _T("scale"), RTPICKS, ent, RTSTR, _T(""), RTPOINT, rpt1,  
						RTSTR, _T("r"), RTREAL, dist1, RTREAL, dist2, RTNONE);  
		}
		else	// scale not change
		{	
			ads_command(RTSTR, _T("move"), RTPICKS, ent, RTSTR, _T(""), RTPOINT, pt1, RTPOINT, rpt1,  
						RTNONE);			
			ads_command(RTSTR, _T("rotate"), RTPICKS, ent, RTSTR, _T(""), RTPOINT, rpt1,   
						RTREAL, refAng, RTNONE);
		}
//-- by iknow... 2005.11.25 --//	 R16 에서 동작안하는 문제.해결 + (R14 이하 지원 안함)
//}
//else	// Acad r12, r13
//{	
//	ads_command(RTSTR, "move", RTPICKS, ent, RTSTR, "", RTPOINT, pt1, RTPOINT, rpt1,
//				RTNONE);			
//	ads_command(RTSTR, "rotate", RTPICKS, ent, RTSTR, "", RTPOINT, rpt1, 
//				RTREAL, refAng, RTNONE);
//}


	cpads_reco();
//	ads_getvar("osmode", &osm);	// dd dochi		//-- by iknow... 2003.12.01 --//
}