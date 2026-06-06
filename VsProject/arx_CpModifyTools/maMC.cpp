// maMC.cpp: implementation of the maMC class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maMC.h"
#include "resource.h"
//#include "CVar.h"		// added by lado
//#include "CpOsmode.h"	//-- by iknow... 2006.5.12 --//



#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maMC::maMC()
{

}

maMC::~maMC()
{

}

double g_CurrentDistance = 0.0;

void maMC::Run()
{
	CpOsMode::GetPtr()->initialize();
	RunProcess();
	CpOsMode::GetPtr()->restore();
}

void maMC::RunProcess()
{
	ads_name	ss;
	long		lLeng = 0;
	AcDbObjectIdArray	objArr;
	ads_point pt[2];
//	ads_point newPt; //blocked by iknow... unreferenced
//	ads_point pp;
	CString	prompt;
	double dAngle = 0.0; 
	double dDist = 0.0, dTotDist = 0.0;
	int nRet;
//	int osmode; //added by iknow 2002.5.6	//-- by iknow... 2003.12.01 --//

	ads_printf(_T("\n>> 다중 복사 (Multi Copy)..."));	
	if(ads_ssget(NULL,NULL,NULL,NULL,ss) != RTNORM)
	{
		//ads_printf(GetStrRes(IDS_ARXERR_SSGET));
		return;
	}
	if(ads_sslength(ss, (Adesk::Int32*)&lLeng) != RTNORM)
	{
		ads_printf(_T("\n[ERROR] Entity의 갯수를 얻어낼 수 없습니다."));	
		ads_ssfree(ss);
		return;
	}
	if(lLeng <= 0)
	{
		ads_printf(_T("\n[ERROR] 선택된 Entity가 없습니다. 명령을 종료합니다."));	
		return;
	}

	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kNode|CpOsMode::kInt|CpOsMode::kPerp);
	prompt.Format(_T("\n 기준점 : "));	
	if( acedGetPoint(NULL, prompt, pt[0]) != RTNORM )
	{
		ads_ssfree(ss);
		return;
	}
//-- by iknow... 2003.12.01 --//	방향 및 거리를 통합...	
	prompt.Format(_T("\n 복사 방향 및 거리: "));	
	if( acedGetPoint(pt[0], prompt, pt[1]) != RTNORM )
	{
		ads_ssfree(ss);
		return; 
	}
	g_CurrentDistance = dDist = ads_distance(pt[0], pt[1]);
	dAngle = ads_angle(pt[0], pt[1]);

//	prompt.Format("\n 복사방향 : ");
//	if( ads_getpoint(pt[0], prompt, pt[1]) != RTNORM )
//	{
//		ads_ssfree(ss);
//		return; 
//	}
//	dAngle = ads_angle(pt[0], pt[1]);
//	ads_printf("\n angle = %f", dAngle); // blocked by lado
//	VarGetShort("OSMODE", osmode);  // modified by iknow  2002.5.6	//-- by iknow... 2003.12.01 --//
	while(1)
	{
		prompt.Format(_T("\n 복사거리 <%f> :"), g_CurrentDistance);	
		nRet = ads_getreal(prompt, &dDist);
		if( nRet == RTCAN )
		{
			ads_ssfree(ss);
//			VarSetShort("OSMODE", osmode);  // modified by iknow  2002.5.6
			return;
		}
		if (nRet == RTNONE)				// added by iknow 2002.5.6
			dDist = g_CurrentDistance;	// 엔터 입력시 디폴트 숫자가 0으로 초기화 방지.

		if (dDist==0)	break;	//-- by iknow... 2007.5.3 --//

		g_CurrentDistance = dDist;
		dTotDist += dDist;
		ads_polar(pt[0], dAngle, dTotDist, pt[1]);
		/*ads_printf("\n angle = %f", dAngle);
		ads_printf("\n Dist = %f", dDist);
		ads_printf("\n Total Dist = %f", dTotDist);
		ads_printf("\n x=%f, y=%f, z=%f", pt[0][0], pt[0][1], pt[0][2]);*/
		set_var_int(_T("CMDECHO"), 0);	
//-- by iknow... 2003.12.01 --//
		CpOsMode::GetPtr()->addMask(CpOsMode::kMODEOFF);
//		VarSetShort("OSMODE", 0);		// 오스냅 간섭오류 방지.
		ads_command(RTSTR, _T("copy"),	
			RTPICKS, ss,
			RTSTR, _T(""),	
			RTPOINT, pt[0],
			RTPOINT, pt[1],
			RTNONE);
		set_var_int(_T("CMDECHO"), 1);	
	}
	ads_ssfree(ss);
}