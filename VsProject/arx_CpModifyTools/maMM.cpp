// maMM.cpp: implementation of the maMM class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"

//#include "CpMacro.h"
//#include "CVar.h" // added by lado

//#include "CpOsMode.h"	//-- by iknow... 2006.5.12 --//
#include "maMM.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maMM::maMM()
{

}

maMM::~maMM()
{

}

double g_MM_MoveDist = 0.0;

//-- by iknow... 2003.12.02 --//
void maMM::Run()
{
	CpOsMode::GetPtr()->initialize();
	RunProcess();
	CpOsMode::GetPtr()->restore();
}

void maMM::RunProcess()
{
	ads_name	ss;
	long		lLeng = 0;
	AcDbObjectIdArray	objArr;
	ads_point pt[2];
	CString	prompt;
	double dAngle = 0.0; 
	double dDist = 0.0, dTotDist = 0.0;
	int nRet;

	ads_printf(_T("\n>> 다중 이동 (Multi Move)..."));	
	if(ads_ssget(NULL,NULL,NULL,NULL,ss) != RTNORM)
	{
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

	prompt.Format(_T("\n 이동 방향 및 거리: "));	
	if( acedGetPoint(pt[0], prompt, pt[1]) != RTNORM )
	{
		ads_ssfree(ss);
		return; 
	}
	g_MM_MoveDist = dDist = ads_distance(pt[0], pt[1]);
	dAngle = ads_angle(pt[0], pt[1]);

	while(1)
	{
		prompt.Format(_T("\n 이동 거리 <%f> :"), g_MM_MoveDist);	
		nRet = ads_getreal(prompt, &dDist);
		if( nRet == RTCAN )
		{
			ads_ssfree(ss);
			return;
		}
		if (nRet == RTNONE)
			dDist = g_MM_MoveDist;

//-- by iknow... 2007.5.3 --//
		if (dDist==0)	break;
		g_MM_MoveDist = dDist;
		ads_polar(pt[0], dAngle, g_MM_MoveDist, pt[1]);
		//g_MM_MoveDist = dDist;
		//dTotDist += dDist;
		//ads_polar(pt[0], dAngle, dTotDist, pt[1]);

		set_var_int(_T("CMDECHO"), 0);	
		CpOsMode::GetPtr()->addMask(CpOsMode::kMODEOFF);	// 오스냅 간섭오류 방지.
		ads_command(RTSTR, _T("move"),	
			RTPICKS, ss,
			RTSTR, _T(""),	
			RTPOINT, pt[0],
			RTPOINT, pt[1],
			RTNONE);
		set_var_int(_T("CMDECHO"), 1);	
	}
	ads_ssfree(ss);
}

//void maMC::Run()
//{
//	int nRet;
//	char chPrompt[133] = "/0";
//	double dMoveDist = 0.0;
//	double dAngle = 0.0;
//	ads_name	ssname;
//	ads_point	basePt, movePt;
//	int osmode; //added by iknow 2002.5.6
//
//
//	ads_printf("\n>> 다중 이동 (Multi Move)...");
//	sprintf(chPrompt, "\n>> 이동거리 <%.2f>", g_MM_MoveDist); 
//	nRet = ads_getreal(chPrompt, &dMoveDist);
//	if(nRet != RTNORM && nRet != RTNONE)
//	{
//		ads_printf("\n[ERROR] 이동거리 입력 오류");
//		return;
//	}
//	else if(nRet == RTNONE) dMoveDist = g_MM_MoveDist;
//	else g_MM_MoveDist = dMoveDist;
//
//	VarGetShort("OSMODE", osmode);  // modified by iknow  2002.5.6 
//	while(1)
//	{
//		VarSetShort("OSMODE", osmode);  // modified by iknow  2002.5.6
//		if(ads_ssget(NULL, NULL, NULL, NULL, ssname) != RTNORM) {
//			ads_printf("\n[ERROR] Entity가 선택되지 않았습니다.");
//			return;
//		}
//		if(ads_entsel("\n>> Entity 선택 : ", ename, basePt) != RTNORM)
//		{
//			ads_printf("\n[ERROR] Entity가 선택되지 않았습니다.");
//			return;
//		}
//		//ads_redraw(ssname, 3);
//		nRet = ads_getpoint(NULL, "\n>> 기준점: ", basePt);
//		if(nRet!=RTNORM) return;
//		sprintf(chPrompt, "\n>> 방향(각도) <%.2f>", g_MM_DirAngle); 
//		nRet = ads_getangle(basePt, chPrompt, &dAngle);
//		if(nRet != RTNORM && nRet != RTNONE)
//		{
//			//ads_redraw(ssname, 4);
//			ads_printf("\n[ERROR] 방향값이 입력되지 않았습니다.");
//			return;
//		}
//		else if(nRet == RTNONE) dAngle = DTR(g_MM_DirAngle); // ads_getangle은 RTNONE이 그냥 먹는다.
//		else g_MM_DirAngle = RTD(dAngle);
//		//ads_redraw(ssname, 4);
//
//	//	ads_polar(basePt, DTR(g_MM_DirAngle), g_MM_MoveDist, movePt);
//		ads_polar(basePt, dAngle, dMoveDist, movePt);
//		set_var_int("CMDECHO", 0);
//		VarSetShort("OSMODE", 0);		// 오스냅 간섭오류 방지.
//		if(ads_command(RTSTR, "move",
//			RTPICKS, ssname,
//		//	RTENAME, ename,
//			RTSTR, "",
//			RTPOINT, basePt,
//			RTPOINT, movePt,
//			RTNONE) != RTNORM)
//		{
//			set_var_int("CMDECHO", 1);
//			VarSetShort("OSMODE", osmode);  // modified by iknow  2002.5.6
//			return;
//		}
//		set_var_int("CMDECHO", 1);
//		ads_ssfree(ssname);
//	}
//}
