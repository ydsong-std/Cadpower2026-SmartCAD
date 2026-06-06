// maMO.cpp: implementation of the maMO class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maMO.h"
#include "resource.h"

//#include "CVar.h" // added by lado

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maMO::maMO()
{

}

maMO::~maMO()
{

}

double g_MM_OffsetDist = 0.0;
void maMO::Run()
{
	int nRet;
	TCHAR chPrompt[133] = _T("/0");	
	double dOffsetDist = 0.0, OffsetSum = 0.0;
	ads_name	ename;
	ads_point	basePt, offsetPt;

	ads_printf(_T("\n>> 다중 간격띄우기 (Multi Offset)..."));	

	if(acedEntSel(_T("\n>> 객체 선택 : "), ename, basePt) != RTNORM)	
	{
		//ads_printf("\n[ERROR] Entity가 선택되지 않았습니다.");
		return;
	}
	ads_redraw(ename, 3);
	if(acedGetPoint(NULL, _T("\n>> 간격띄우기 방향 : "), offsetPt) != RTNORM)	//-- by iknow... 2004.10.11 --// basePt -> NULL		
	{
		ads_redraw(ename, 4);
		//ads_printf("\n[ERROR] 방향값이 입력되지 않았습니다.");
		return;
	}
	ads_redraw(ename, 4);

	while(1)
	{
//-- by iknow... 2004.10.11 --//	옵셋 거리를 직접 지정으로 입력 받을수 있게.. 정밀도 표현 수정.
		TCHAR buf[256] = _T("\0");		
		ads_rtos(g_MM_OffsetDist, -1, -1, buf);
		_stprintf(chPrompt, _T("\n\n>> 간격띄우기 거리입력, 혹은 직접 지정 <%s> :"), buf);	
		ads_initget(RSG_OTHER, _T(""));	
		nRet = acedGetPoint(NULL, chPrompt, basePt);
		if(nRet == RTCAN)	return;
		else if(nRet == RTNONE)
			dOffsetDist = g_MM_OffsetDist;
		else if(nRet == RTKWORD) {
			if (ads_getinput(buf)!=RTNORM)	continue;			
			dOffsetDist = _tstof(buf);
		}
		else if(nRet == RTNORM) {
			_stprintf(chPrompt, _T("\n>> 간격띄우기 거리 지정 <%s> :"), buf);	
			nRet = acedGetDist(basePt, chPrompt, &dOffsetDist);
			if(nRet == RTCAN) return;
			if(nRet == RTERROR)		continue;			
		}
		else {
			ads_printf(_T("\n[ERROR] 간격띄우기 거리 입력 오류"));	
			return;
		}

		if(dOffsetDist <= 0) {
			ads_printf(_T("\n[ERROR] 거리값은 0보다 큰값을 입력하세요."));	
			continue;
		}
		g_MM_OffsetDist = dOffsetDist;

//		sprintf(chPrompt, "\n>> 간격띄우기 거리 <%.2f>", g_MM_OffsetDist); 
//		nRet = ads_getreal(chPrompt, &dOffsetDist);
//		if(nRet == RTCAN) return;
//		if(nRet == RTERROR)
//		{
//			ads_printf("\n[ERROR] 간격띄우기 거리 입력 오류");
//			return;
//		}
//		else if(nRet == RTNONE) dOffsetDist = g_MM_OffsetDist;
//		else if(dOffsetDist <= 0) return; // added by lado
//		else g_MM_OffsetDist = dOffsetDist;

		OffsetSum += dOffsetDist;

		set_var_int(_T("CMDECHO"), 0);	
		if(ads_command(RTSTR, _T("offset"),	
			RTREAL, OffsetSum,
			RTENAME, ename,
			RTPOINT, offsetPt,
			RTSTR, _T(""),	
			RTNONE) != RTNORM)
		{
			set_var_int(_T("CMDECHO"), 1);	
			return;
		}
		set_var_int(_T("CMDECHO"), 1);	
		ads_ssfree(ename);
	}
}
