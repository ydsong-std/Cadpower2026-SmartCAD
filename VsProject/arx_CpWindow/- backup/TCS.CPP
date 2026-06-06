#include "stdafx.h"
#include "TCS.h"


int transU2W(ads_point p1, ads_point p2)
{
    struct resbuf wcs,ucs;
    wcs.restype     = RTSHORT;
    wcs.resval.rint = 0;
    ucs.restype     = RTSHORT;
    ucs.resval.rint = 1;
    return acedTrans(p1, &ucs, &wcs, 0, p2);
}

int transW2U(ads_point p1, ads_point p2)
{
    struct resbuf wcs,ucs;
    wcs.restype     = RTSHORT;
    wcs.resval.rint = 0;
    ucs.restype     = RTSHORT;
    ucs.resval.rint = 1;
    return acedTrans(p1, &wcs, &ucs, 0, p2);
}

// ads_getpoint, acedGetPoint
int GetPoint(const ads_point pt, const TCHAR* prompt, ads_point result)  // Unicode 2006.05
{
    int rc;
	ads_point tpt;
	if (pt==NULL) {
		if ((rc=acedGetPoint(NULL, prompt, result))!=RTNORM)	return rc;
	}
	else {
		memcpy(tpt, pt, sizeof(ads_point));
		if ((rc=transW2U(tpt, tpt))!=RTNORM)					return rc;
		if ((rc=acedGetPoint(tpt, prompt, result))!=RTNORM)		return rc;
	}
	return transU2W(result, result);
}

// ads_getcorner, acedGetCorner
int GetCorner(const ads_point pt, const TCHAR* prompt, ads_point result)  // Unicode 2006.05
{
    int rc;
	ads_point tpt;
	memcpy(tpt, pt, sizeof(ads_point));
	if ((rc=transW2U(tpt, tpt))!=RTNORM)						return rc;
	if ((rc=acedGetCorner(tpt, prompt, result))!=RTNORM)		return rc;
	return transU2W(result, result);
}

// ads_getangle, acedGetAngle
int GetAngle(const ads_point pt, const TCHAR* prompt, ads_real* result)  // Unicode 2006.05
{
    int rc;
	ads_point tpt;
	memcpy(tpt, pt, sizeof(ads_point));
	if ((rc=transW2U(tpt, tpt))!=RTNORM)					return rc;
	if ((rc=acedGetAngle(tpt, prompt, result))!=RTNORM)		return rc;
	return transU2W(result, result);
}

// ads_getdist, acedGetDist
int GetDist(const ads_point pt, const TCHAR* prompt, ads_real* result)  // Unicode 2006.05
{
    int rc;
	ads_point tpt;
	memcpy(tpt, pt, sizeof(ads_point));
	if ((rc=transW2U(tpt, tpt))!=RTNORM)					return rc;
	if ((rc=acedGetDist(tpt, prompt, result))!=RTNORM)		return rc;
	return transU2W(result, result);
}

// ads_getorient, acedGetOrient
int GetOrient(const ads_point pt, const TCHAR* prompt, ads_real* result)  // Unicode 2006.05
{
    int rc;
	ads_point tpt;
	memcpy(tpt, pt, sizeof(ads_point));
	if ((rc=transW2U(tpt, tpt))!=RTNORM)					return rc;
	if ((rc=acedGetOrient(tpt, prompt, result))!=RTNORM)	return rc;
	return transU2W(result, result);
}

// ads_entsel, acedEntSel
int EntSel(const TCHAR* str, ads_name entres, ads_point ptres)  // Unicode 2006.05
{
    int rc;
	if ((rc=acedEntSel(str, entres, ptres))!=RTNORM)	return rc;
	return transU2W(ptres, ptres);
}

// ads_nentsel, acedNEntSel
int NEntSel(const TCHAR* str, ads_name entres, ads_point ptres, ads_point xformres[4], struct resbuf ** refstkres)  // Unicode 2006.05
{
    int rc;
	if ((rc=acedNEntSel(str, entres, ptres, xformres, refstkres))!=RTNORM)	return rc;
	return transU2W(ptres, ptres);
}

// ads_nentselp, acedNEntSelP
int NEntSelP(const TCHAR* str, ads_name entres, ads_point ptres, int pickflag, ads_matrix xformres, struct resbuf ** refstkres)  // Unicode 2006.05
{
    int rc;
	if ((rc=acedNEntSelP(str, entres, ptres, pickflag, xformres, refstkres))!=RTNORM)	return rc;
	return transU2W(ptres, ptres);
}

// ads_draggen, acedDragGen
int DragGen(const ads_name ss, const TCHAR* pmt, int cursor, int (*scnf) (ads_point pt, ads_matrix mt), ads_point p)  // Unicode 2006.05
{
    int rc;
	if ((rc=acedDragGen(ss, pmt, cursor, scnf, p))!=RTNORM)	return rc;
	return transU2W(p, p);
}

