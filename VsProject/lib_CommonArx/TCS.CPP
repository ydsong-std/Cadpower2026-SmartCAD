#include "stdafx.h"
#include "TCS.h"


int transU2W(const ads_point p1, ads_point p2)
{
    struct resbuf wcs,ucs;
    wcs.restype     = RTSHORT;
    wcs.resval.rint = 0;
    ucs.restype     = RTSHORT;
    ucs.resval.rint = 1;
    return acedTrans(p1, &ucs, &wcs, 0, p2);
}

int transW2U(const ads_point p1, ads_point p2)
{
    struct resbuf wcs,ucs;
    wcs.restype     = RTSHORT;
    wcs.resval.rint = 0;
    ucs.restype     = RTSHORT;
    ucs.resval.rint = 1;
    return acedTrans(p1, &wcs, &ucs, 0, p2);
}

//////////////////////////////////////////////////////////////////////////
// ads_getpoint, acedGetPoint
int GetPoint(const ads_point pt, const TCHAR* prompt, ads_point result)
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

int GetPoint(const AcGePoint3d& pt, const TCHAR* prompt, AcGePoint3d& result)
{
	return GetPoint(asDblArray(pt), prompt, asDblArray(result));	
}

int GetPoint(const TCHAR* prompt, AcGePoint3d& result)	// NULL 파라미터를 위해..
{
	return GetPoint(NULL, prompt, asDblArray(result));
}

//////////////////////////////////////////////////////////////////////////
// ads_getcorner, acedGetCorner
int GetCorner(const ads_point pt, const TCHAR* prompt, ads_point result)
{
//-- by iknow... 2007.1.24 --// pt NULL 지원..... 
	int rc;
	ads_point tpt;
	if (pt==NULL) {
		if ((rc=acedGetCorner(NULL, prompt, result))!=RTNORM)	return rc;
	}
	else {
		memcpy(tpt, pt, sizeof(ads_point));
		if ((rc=transW2U(tpt, tpt))!=RTNORM)					return rc;
		if ((rc=acedGetCorner(tpt, prompt, result))!=RTNORM)	return rc;
	}
	return transU2W(result, result);
	//int rc;
	//ads_point tpt;
	//memcpy(tpt, pt, sizeof(ads_point));
	//if ((rc=transW2U(tpt, tpt))!=RTNORM)						return rc;
	//if ((rc=acedGetCorner(tpt, prompt, result))!=RTNORM)		return rc;
	//return transU2W(result, result);
}

int GetCorner(const AcGePoint3d& pt, const TCHAR* prompt, AcGePoint3d& result)
{
	return GetCorner(asDblArray(pt), prompt, asDblArray(result));
}

//////////////////////////////////////////////////////////////////////////
// ads_getangle, acedGetAngle
int GetAngle(const ads_point pt, const TCHAR* prompt, ads_real* result)
{
//-- by iknow... 2007.1.24 --// pt NULL 지원..,  리턴값 버그수정..
	int rc;
	ads_point tpt;
	if (pt==NULL) {
		if ((rc=acedGetAngle(NULL, prompt, result))!=RTNORM)		return rc;
	}
	else {
		memcpy(tpt, pt, sizeof(ads_point));
		if ((rc=transW2U(tpt, tpt))!=RTNORM)					return rc;
		if ((rc=acedGetAngle(tpt, prompt, result))!=RTNORM)		return rc;
	}
	return rc;
	//int rc;
	//ads_point tpt;
	//memcpy(tpt, pt, sizeof(ads_point));
	//if ((rc=transW2U(tpt, tpt))!=RTNORM)					return rc;
	//if ((rc=acedGetAngle(tpt, prompt, result))!=RTNORM)		return rc;
	//return transU2W(result, result);
}

int GetAngle(const AcGePoint3d& pt, const TCHAR* prompt, double& result)
{
	return GetAngle(asDblArray(pt), prompt, &result);
}


//////////////////////////////////////////////////////////////////////////
// ads_getdist, acedGetDist
int GetDist(const ads_point pt, const TCHAR* prompt, ads_real* result)
{
//-- by iknow... 2007.1.24 --// pt NULL 지원..,  리턴값 버그수정..
	int rc;
	ads_point tpt;
	if (pt==NULL) {
		if ((rc=acedGetDist(NULL, prompt, result))!=RTNORM)		return rc;
	}
	else {
		memcpy(tpt, pt, sizeof(ads_point));
		if ((rc=transW2U(tpt, tpt))!=RTNORM)					return rc;
		if ((rc=acedGetDist(tpt, prompt, result))!=RTNORM)		return rc;
	}
	return rc;
	//int rc;
	//ads_point tpt;
	//memcpy(tpt, pt, sizeof(ads_point));
	//if ((rc=transW2U(tpt, tpt))!=RTNORM)					return rc;
	//if ((rc=acedGetDist(tpt, prompt, result))!=RTNORM)		return rc;
	//return transU2W(result, result);
//
}

int GetDist(const AcGePoint3d& pt, const TCHAR* prompt, double& result)
{
	return GetDist(asDblArray(pt), prompt, &result);
}

//////////////////////////////////////////////////////////////////////////
// ads_getorient, acedGetOrient
int GetOrient(const ads_point pt, const TCHAR* prompt, ads_real* result)
{
    int rc;
	ads_point tpt;
	memcpy(tpt, pt, sizeof(ads_point));
	if ((rc=transW2U(tpt, tpt))!=RTNORM)					return rc;
	if ((rc=acedGetOrient(tpt, prompt, result))!=RTNORM)	return rc;
	return transU2W(result, result);
}

int GetOrient(const AcGePoint3d& pt, const TCHAR* prompt, double& result)
{
	return GetOrient(asDblArray(pt), prompt, &result);
}

//////////////////////////////////////////////////////////////////////////
// ads_entsel, acedEntSel
int EntSel(const TCHAR* str, ads_name entres, ads_point ptres)
{
    int rc;
	if ((rc=acedEntSel(str, entres, ptres))!=RTNORM)	return rc;
	return transU2W(ptres, ptres);
}

int EntSel(const TCHAR* str, AcDbObjectId& entres, AcGePoint3d& ptres)
{
	ads_name ename;
	int ret = EntSel(str, ename, asDblArray(ptres));
	acdbGetObjectId(entres, ename);
	return ret;
}

//-- by iknow... 2006.11.16 --// ptres 의 NULL 값을 위해..
int EntSel(const TCHAR* str, AcDbObjectId& entres)
{
	ads_name ename;
	ads_point ptres;
	int ret = EntSel(str, ename, ptres);
	acdbGetObjectId(entres, ename);
	return ret;
}


//////////////////////////////////////////////////////////////////////////
// ads_nentsel, acedNEntSel
int NEntSel(const TCHAR* str, ads_name entres, ads_point ptres, ads_point xformres[4], struct resbuf ** refstkres)
{
    int rc;
	if ((rc=acedNEntSel(str, entres, ptres, xformres, refstkres))!=RTNORM)	return rc;
	return transU2W(ptres, ptres);
}

int NEntSel(const TCHAR* str, AcDbObjectId& entres, AcGePoint3d& ptres, ads_point xformres[4], struct resbuf ** refstkres)
{
	ads_name ename;
	int ret = NEntSel(str, ename, asDblArray(ptres), xformres, refstkres);
	acdbGetObjectId(entres, ename);
	return ret;
}

//////////////////////////////////////////////////////////////////////////
// ads_nentselp, acedNEntSelP
int NEntSelP(const TCHAR* str, ads_name entres, ads_point ptres, int pickflag, ads_matrix xformres, struct resbuf ** refstkres)
{
    int rc;
	if ((rc=acedNEntSelP(str, entres, ptres, pickflag, xformres, refstkres))!=RTNORM)	return rc;
	return transU2W(ptres, ptres);
}

int NEntSelP(const TCHAR* str, AcDbObjectId& entres, AcGePoint3d& ptres, int pickflag, ads_matrix xformres, struct resbuf ** refstkres)
{
	ads_name ename;
	int ret = NEntSelP(str, ename, asDblArray(ptres), pickflag, xformres, refstkres);
	acdbGetObjectId(entres, ename);
	return ret;
}


//////////////////////////////////////////////////////////////////////////
// ads_draggen, acedDragGen
int DragGen(const ads_name ss, const TCHAR* pmt, int cursor, int (*scnf) (ads_point pt, ads_matrix mt), ads_point p)
{
    int rc;
	if ((rc=acedDragGen(ss, pmt, cursor, scnf, p))!=RTNORM)	return rc;
	return transU2W(p, p);
}
