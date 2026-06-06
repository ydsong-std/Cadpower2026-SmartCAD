#include "stdafx.h"
#include "CpAcLib.h"

//#define ROUND(a)    ((a>0)? floor(a+0.5): ceil(a-0.5))
//#define ROUNDN(a,n) (ROUND(a*pow((double)10,n))/pow((double)10,n))
//

#define XPI				3.141592653589793238462643383279502884197169399375105820974944
#define XDTR(d)			(XPI/180.0)*d
#define XRTD(r)			(180.0/XPI)*r


//////////////////////////////////////////////////////////////////////////
cputVarRecover::cputVarRecover()
{
	VarSetShort(_T("CMDECHO"), 0);
	VarGetShort(_T("OSMODE"), osmode);	
	VarGetShort(_T("ORTHOMODE"), ortho);
	VarGetString(_T("CLAYER"), strLayer);		
}
cputVarRecover::~cputVarRecover()
{
	VarSetShort(_T("CMDECHO"), 1);
	VarSetShort(_T("OSMODE"), osmode);	
	VarSetShort(_T("ORTHOMODE"), ortho);
	VarSetString(_T("CLAYER"), strLayer);		
}	

double cpgxDistance(const AcGePoint3d& pt1, const AcGePoint3d& pt2)
{
	return acutDistance(asDblArray(pt1),asDblArray(pt2));
}

double cpgxAngle(const AcGePoint3d& pt1, const AcGePoint3d& pt2)
{	
	return acutAngle(asDblArray(pt1), asDblArray(pt2));
}

void cpgxPolar(const AcGePoint3d& pt, double angle, double dist, AcGePoint3d& rpt)
{
	acutPolar(asDblArray(pt),angle,dist,asDblArray(rpt));
}

void cpgxPolar(const AcGePoint3d& spt, const AcGePoint3d& ept, double dist, AcGePoint3d& rpt)
{
	cpgxPolar(spt, cpgxAngle(spt, ept), dist,rpt);
}

//-- by iknow... 2008.9.25 --//
void cpgxPolar(const AcGePoint3dArray& rArray, double angle, double dist, AcGePoint3dArray& rResArray)
{
	int nLen = rArray.length();

	if (rResArray.length()!=nLen)
		rResArray.setLogicalLength(nLen);

	for (int i=0;i<nLen;i++)
	{
		cpgxPolar(rArray[i], angle, dist, rResArray[i]);
	}
}


AcGePoint3d cpgxPolar(const AcGePoint3d& pt, double angle, double dist)
{
	AcGePoint3d rpt;
	acutPolar(asDblArray(pt),angle,dist,asDblArray(rpt));
	return rpt;
}

int cpgxInters(const AcGePoint3d& sp1,const AcGePoint3d& ep1, const AcGePoint3d& sp2,
			   const AcGePoint3d& ep2,int mode, AcGePoint3d& rp)
{
	return acdbInters(asDblArray(sp1), asDblArray(ep1), asDblArray(sp2), asDblArray(ep2),
		mode, asDblArray(rp));
}

void cpgxMidPoint(const AcGePoint3d& sp, const AcGePoint3d& ep, AcGePoint3d& mp)
{
	mp = sp + 0.5 * (ep-sp);
}

AcGePoint3d	cpgxMidPoint(const AcGePoint3d& sp, const AcGePoint3d& ep)
{
	AcGePoint3d mp;
	cpgxMidPoint(sp, ep, mp);
	return mp;
}

void cpgxPerpPoint(const AcGePoint3d& sp, const AcGePoint3d& ep, const AcGePoint3d& pt, AcGePoint3d& rp)
{
	double ang = cpgxAngle(sp, ep) + XDTR(90.0);
	AcGePoint3d tp;
	cpgxPolar(pt, ang, 1.0, tp);

	AcGeLine3d line1, line2;
	line1.set(sp, ep);
	line2.set(pt, tp);
	line1.intersectWith(line2, rp);
}

double cpgxPerpDist(const AcGePoint3d& sp, const AcGePoint3d& ep, const AcGePoint3d& pt)
{
	AcGePoint3d rp;
	cpgxPerpPoint(sp, ep, pt, rp);
	return pt.distanceTo(rp);
}

AcGePoint3d cpgxDelta(const AcGePoint3d& bpt, const AcGePoint3d& tpt, double dx, double dy)
{
	return cpgxDelta(bpt, cpgxAngle(bpt, tpt), dx, dy);
}

AcGePoint3d cpgxDelta(const AcGePoint3d& bpt, double dAng, double dx, double dy)
{
	AcGePoint3d rpt(bpt);

	double xang,yang;
	if(dx<0) xang=dAng+XDTR(180.0);
	else xang=dAng;

	if(dy>0) yang=dAng+XDTR(90.0);
	else     yang=dAng-XDTR(90.0);

	if(fabs(dx)>0.000001) cpgxPolar(rpt,xang,fabs(dx),rpt);
	if(fabs(dy)>0.000001) cpgxPolar(rpt,yang,fabs(dy),rpt);    

	return rpt;
}

AcGePoint3d cpgxDelta(const AcGePoint3d& bpt, double ax, double ay, double dx, double dy)
{
	AcGePoint3d tpt;
	cpgxPolar(bpt, ax, dx, tpt);
	cpgxPolar(tpt, ay, dy, tpt);
	return tpt;
}

void cpgxGrDraw(const AcGePoint3d& sp, const AcGePoint3d& ep, int nClr, int nHi)
{
	acedGrDraw(asDblArray(sp), asDblArray(ep), nClr, nHi);
}

void cpgxGrDraw(const AcGePoint3dArray& pa, int color, BOOL bClosed, int nClr, int nHi)
{
	int nLen = pa.length();
	if (nLen<2)		return;

	for(int i=0;i<nLen-1;i++)
		cpgxGrDraw(pa[i], pa[i+1], nClr, nHi);

	if(bClosed)
		cpgxGrDraw(pa[0], pa[nLen-1], nClr, nHi);
}


//////////////////////////////////////////////////////////////////////////

int cpcxUndoBegin()
{
	return ads_command(RTSTR, _T("undo"), RTSTR, _T("g"), RTNONE);
}
int cpcxUndoEnd()
{
	return ads_command(RTSTR, _T("undo"), RTSTR, _T("e"), RTNONE);
}

int cpcxUndo(int nStep)
{
	return ads_command(RTSTR, _T("undo"), RTSHORT, nStep, RTNONE);
}

void cpdxErase(AcDbObjectId idObject)
{
	AcDbObjectPointer <AcDbObject> Obj (idObject, AcDb::kForWrite);
	if (Obj.openStatus()==Acad::eOk)	Obj->erase();
}

void cpdxErase(const AcDbObjectIdArray& idArray)
{
	int nLen = idArray.length();
	for (int i=0;i<nLen;i++)
		cpdxErase(idArray[i]);
}

//////////////////////////////////////////////////////////////////////////

BOOL cpexSSGet(LPCTSTR lpszPrompt, AcDbObjectIdArray& rIdArray)
{
	ads_name  ssname;
	acutPrintf(lpszPrompt);	
	if(acedSSGet(NULL, NULL, NULL, NULL, ssname)!=RTNORM)		return FALSE;

	long i = 0L;
	ads_name ename;
	while(acedSSName(ssname, i, ename)==RTNORM)
	{
		AcDbObjectId  objId;
		if(acdbGetObjectId(objId, ename)!=Acad::eOk)	continue;
		rIdArray.append(objId);
		i++;
	}
	acedSSFree(ssname);
	return TRUE;
}
