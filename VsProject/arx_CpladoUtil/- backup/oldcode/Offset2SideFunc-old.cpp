// made by lado

#include "StdAfx.h"
#include "StdArx.h"
#include "postToDb.h"

void Offset2SideFunc()
{
	ads_printf("\n>> 양방향 Offset (Offset Both Side)...");

	ads_name ssname;
	struct resbuf *pRbF = ads_buildlist(
							-4, "<OR",
							RTDXF0, "LINE",
							RTDXF0, "ARC",
							RTDXF0, "CIRCLE",
							RTDXF0, "ELLIPSE",
							RTDXF0, "POLYLINE",
							RTDXF0, "LWPOLYLINE",
							-4, "OR>", 
							RTNONE);
	int rt = ads_ssget(NULL, NULL, NULL, pRbF, ssname);
	ads_relrb(pRbF);
	if (rt != RTNORM) { ads_ssfree(ssname); return; }

	char prompt[64];
	struct resbuf rb;
	ads_getvar("OFFSETDIST", &rb);
	if (rb.resval.rreal < 0.0)
		//strcpy(prompt, "\n>> Specify offset distance or [Through] <Through>: ");
		rb.resval.rreal = 1.0;
	//else sprintf(prompt, "\n>> Specify offset distance or [Through] <%.4f>: ", rb.resval.rreal);
	char buf[32];
	ads_rtos(rb.resval.rreal, -1, -1, buf);
	//sprintf(prompt, "\n>> Specify offset distance <%s>: ", buf);
	sprintf(prompt, "\n>> offset 거리 <%s>: ", buf);

	double dDist = rb.resval.rreal;
//	ads_initget(6, "Through");
	rt = ads_getreal(prompt, &dDist);
//	if (rt == RTKWORD) {
//		ads_point thru_pt;
//		if (ads_getpoint(NULL, "\n>> Specify through point: ", thru_pt) != RTNORM) return;
//	}
//	else if (rt == RTNONE) dDist = rb.resval.rreal;
//	else if (rt != RTNORM) return;
	if (rt == RTNONE) dDist = rb.resval.rreal;
	else if (rt != RTNORM) return;

	long lCount = 0l;
	ads_sslength(ssname, &lCount);

	ads_name ename;
	AcDbObjectId idObj;
	AcDbCurve *pCurve;
	for (long i=0l; i<lCount; i++) {
		if (ads_ssname(ssname, i, ename) != RTNORM) continue;

		if (acdbGetObjectId(idObj, ename) != Acad::eOk) continue;

		if (acdbOpenObject(pCurve, idObj, AcDb::kForRead) != Acad::eOk) continue;

		AcDbVoidPtrArray arrCurvePos, arrCurveNeg;
		pCurve->getOffsetCurves(dDist, arrCurvePos);
		pCurve->getOffsetCurves(-dDist, arrCurveNeg);

		pCurve->close();

		int j;
		for (j=0; j<arrCurvePos.length(); j++)
			if (postToDb((AcDbCurve*)(arrCurvePos[j])) != Acad::eOk)
				delete arrCurvePos[j];

		for (j=0; j<arrCurveNeg.length(); j++)
			if (postToDb((AcDbCurve*)(arrCurveNeg[j])) != Acad::eOk)
				delete arrCurveNeg[j];
	}

	ads_ssfree(ssname);

	rb.resval.rreal = dDist;
	ads_setvar("OFFSETDIST", &rb);
}
