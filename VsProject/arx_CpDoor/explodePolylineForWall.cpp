#include "stdafx.h"
//#include "aced.h"
//#include "adslib.h"

BOOL getWallEntities(const ads_point spt, const ads_point ept, 
					 const TCHAR option[4], ads_name& ssname)	
{
	struct resbuf *filter=NULL;
//-- by iknow... 2005.12.1 --//
	TCHAR szCol[64]=_T("\0"), szWal[64]=_T("\0"), szFin[64]=_T("\0");	
	Check_Layer(_T("C02"), szCol);	
	Check_Layer(_T("C05"), szWal);	
	Check_Layer(_T("C12"), szFin);	
	filter = ads_buildlist(-4, _T("<or"), 8, szCol, 8, szWal, 8, szFin, -4, _T("or>"), RTDXF0, _T("LINE"), 0);	
	//filter = ads_buildlist(-4, "<or", 8, "WAL*", 8, "COL*", 8, "FIN*", -4, "or>", RTDXF0, "LINE", 0);
//
	ads_point pt1, pt2;
	ads_point_set(spt, pt1);
	ads_point_set(ept, pt2);
	if (filter == NULL) return FALSE;
	int status = ads_ssget(option, pt1, pt2, filter, ssname);
	ads_relrb(filter);
	if (status != RTNORM) return FALSE;
	return TRUE;
}

//벽체 작업을 하기 전 이 함수를 부르면
//해당 영역 내의 벽체용 레이어를 대상으로 Polyline이 존재하면 
//explode를 시켜준다.
void explodePolylineForWall(const ads_point spt, const ads_point ept)
{
	struct resbuf *filter=NULL;
//-- by iknow... 2005.12.1 --//
	TCHAR szCol[64]=_T("\0"), szWal[64]=_T("\0"), szFin[64]=_T("\0");	
	Check_Layer(_T("C02"), szCol);	
	Check_Layer(_T("C05"), szWal);	
	Check_Layer(_T("C12"), szFin);	
	filter = ads_buildlist(-4, _T("<or"), 8, szCol, 8, szWal, 8, szFin, -4, _T("or>"), -4, _T("<or"), RTDXF0, _T("LWPOLYLINE"), RTDXF0, _T("POLYLINE"), -4, _T("or>"), 0);	
//	filter = ads_buildlist(-4, "<or", 8, "WAL*", 8, "COL*", 8, "FIN*", -4, "or>", -4, "<or", RTDXF0, "LWPOLYLINE", RTDXF0, "POLYLINE", -4, "or>", 0);
//
	if (filter == NULL) return;
	ads_name ssname;
	int status = ads_ssget(_T("C"), spt, ept, filter, ssname);	
	ads_relrb(filter);
	if (status != RTNORM) return;
	Adesk::Int32 count;
	ads_sslength(ssname, (Adesk::Int32*)&count);
	ads_name ename;
	for (int i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);
		ads_command(RTSTR, _T("_explode"), RTENAME, ename, 0);	
	}
	ads_ssfree(ssname);
}