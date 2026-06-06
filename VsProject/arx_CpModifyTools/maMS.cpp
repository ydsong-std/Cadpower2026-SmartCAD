// maMS.cpp: implementation of the maMS class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maMS.h"
#include "resource.h"
#include "maarx.h" //added by iknow


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maMS::maMS()
{

}

maMS::~maMS()
{

}


double g_MM_StretchDist = 100.0;	//-- by iknow... 2004.04.29 --// 기본길이 증가.. 0->100
void maMS::Run()
{
	int		nRet;
	long	lLeng;
	TCHAR chPrompt[133] = _T("/0");	
	double dStretchDist = 0.0;
	double dEntAng = 0.0;
	ads_name		ss;
	ads_point		startPt, endPt;
	ads_point		midPt, newPt;
	AcGePoint3d		pt[2];
	AcDbObjectIdArray	idArr;
	AcDbLine			*pLine = NULL;
	AcDbEntity			*pEnt = NULL;

	ads_printf(_T("\n>> 다중 신축 (Multi Stretch)..."));	
	_stprintf(chPrompt, _T("\n>> 신축 길이 <%.2f>"), g_MM_StretchDist);		
	nRet = ads_getreal(chPrompt, &dStretchDist);
	if(nRet != RTNORM && nRet != RTNONE)
	{
		//ads_printf("\n[ERROR] Offset 거리 입력 오류");
		ads_printf(_T("\n[ERROR] 신축 길이 입력 오류")); // modified by lado	
		return;
	}
	else if (nRet == RTNONE) dStretchDist = g_MM_StretchDist;
	else g_MM_StretchDist = dStretchDist;

	while(1)
	{
		if(acedGetPoint(NULL,_T("\n>> 첫번째 코너 : "), startPt) != RTNORM)		
		{
			//ads_printf("\n[ERROR], 좌표가 입력되지 않았습니다");
			return;
		}
		if(acedGetCorner(startPt, _T("\n>> 두번째 코너 : "), endPt) != RTNORM)	
		{
			//ads_printf("\n[ERROR], 좌표가 입력되지 않았습니다");
			return;
		}

		ads_polar(startPt, ads_angle(startPt, endPt), ads_distance(startPt, endPt)/2, midPt);
		//ads_printf("\n x=%f, y=%f", midPt[0], midPt[1]);
		//ads_command(RTSTR, "point",	RTPOINT, midPt, RTNONE);

		if(ads_ssget(_T("C"), startPt, endPt, NULL, ss) !=RTNORM)	
		{
			ads_printf(_T("\n[ERROR] Entity가 선택되지 않았습니다."));	
			return;
		}
		if(!maarx::enameToObjectIdArray(ss, lLeng, idArr))
		{
			ads_ssfree(ss);
			ads_printf(_T("\n[ERROR:maarx] enameToObjectIdArray() 오류."));	
			return;
		}
		ads_ssfree(ss);


		for(int i=0; i<idArr.length(); i++)
		{
			if(acdbOpenObject(pEnt, idArr.at(i), AcDb::kForWrite) != Acad::eOk)
			{
				ads_printf(_T("\n[ERROR] Entity를 Open하지 못했습니다."));	
				return;				
			}
			if(!pEnt->isKindOf(AcDbLine::desc()))
			{
				pEnt->close();
				continue;
			}
			pLine = (AcDbLine *) AcDbLine::cast(pEnt);
			pt[0] = pLine->startPoint();
			pt[1] = pLine->endPoint();
			dEntAng = ads_angle(asDblArray(pt[0]), asDblArray(pt[1]));
			if( ads_distance(asDblArray(pt[0]), midPt) < ads_distance(asDblArray(pt[1]), midPt) )
			{
				ads_polar(asDblArray(pt[0]), dEntAng, -dStretchDist, newPt);
				pLine->setStartPoint(asPnt3d(newPt));
			}
			else
			{
				ads_polar(asDblArray(pt[1]), dEntAng, dStretchDist, newPt);
				pLine->setEndPoint(asPnt3d(newPt));
			}
			pEnt->close();
		}
	}
}
