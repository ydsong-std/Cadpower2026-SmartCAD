#include "stdafx.h"
#include "acadentmake.h"

BOOL MakeVertex(ads_point p, double width)
{
	struct resbuf *ent;

	ent = ads_buildlist(RTDXF0, _T("VERTEX"), 
						10, p, 
						40, width,
						41, width,
						RTNONE);
	if (ent == NULL) {
		ads_fail(_T(" Unable to create polyline list.\n")); 
		return FALSE;
	}
	if (ads_entmake(ent) != RTNORM) {
		ads_relrb(ent);
		ads_fail(_T(" Unable to create polyline entity.\n")); 
		return FALSE;
	}
	ads_relrb(ent);
	return TRUE;
}

BOOL MakeLine(ads_point spt, ads_point ept)
{
	struct resbuf *ent;
	ads_point p210 = {0.0, 0.0, 1.0};

	ent = ads_buildlist(RTDXF0, _T("LINE"), 
						10, spt,
						11, ept,
						210, p210,
						RTNONE);
	if (ent == NULL) {
		ads_fail(_T(" Unable to create line list.\n")); 
		return FALSE;
	}
	if (ads_entmake(ent) != RTNORM) {
		ads_relrb(ent);
		ads_fail(_T(" Unable to create line entity.\n")); 
		return FALSE;
	}
	ads_relrb(ent);
	return TRUE;
}

BOOL MakePolyRect(ads_point lt, ads_point rb, double width)
{
	struct resbuf *ent;
	ads_point p;

	//////Head
	ent = ads_buildlist(RTDXF0, _T("POLYLINE"), 
						66, 1, //follow vertex
						70, 1, //closed polyline
						RTNONE);
	if (ent == NULL) {
		ads_fail(_T(" Unable to create polyline list.\n")); 
		return FALSE;
	}
	if (ads_entmake(ent) != RTNORM) {
		ads_relrb(ent);
		ads_fail(_T(" Unable to create polyline entity.\n")); 
		return FALSE;
	}
	ads_relrb(ent);
	////MakePoint
	if (!MakeVertex(lt, width)) return FALSE;
	p[X] = rb[X]; p[Y] = lt[Y]; p[Z] = 0.0;
	if (!MakeVertex(p, width)) return FALSE;
	if (!MakeVertex(rb, width)) return FALSE;
	p[Y] = rb[Y]; p[X] = lt[X]; p[Z] = 0.0;
	if (!MakeVertex(p, width)) return FALSE;
	/////End Mark
	ent = ads_buildlist(RTDXF0, _T("SEQEND"), RTNONE); 
	if (ent == NULL) {
		ads_fail(_T(" Unable to create polyline list.\n")); 
		return FALSE;
	}
	if (ads_entmake(ent) != RTNORM) {
		ads_relrb(ent);
		ads_fail(_T(" Unable to create polyline entity.\n")); 
		return FALSE;
	}
	ads_relrb(ent);
	return TRUE;
}

BOOL MakePolyLine(ads_point spt, ads_point ept, double width)
{
	struct resbuf *ent;

	//////Head
	ent = ads_buildlist(RTDXF0, _T("POLYLINE"), 
						66, 1,
						RTNONE);
	if (ent == NULL) {
		ads_fail(_T(" Unable to create polyline list.\n")); 
		return FALSE;
	}
	if (ads_entmake(ent) != RTNORM) {
		ads_relrb(ent);
		ads_fail(_T(" Unable to create polyline entity.\n")); 
		return FALSE;
	}
	ads_relrb(ent);
	////StartPoint
	if (!MakeVertex(spt, width)) return FALSE;
	////End Point
	if (!MakeVertex(ept, width)) return FALSE;
	/////End Mark
	ent = ads_buildlist(RTDXF0, _T("SEQEND"), RTNONE); 
	if (ent == NULL) {
		ads_fail(_T(" Unable to create polyline list.\n")); 
		return FALSE;
	}
	if (ads_entmake(ent) != RTNORM) {
		ads_relrb(ent);
		ads_fail(_T(" Unable to create polyline entity.\n")); 
		return FALSE;
	}
	ads_relrb(ent);
	return TRUE;
}