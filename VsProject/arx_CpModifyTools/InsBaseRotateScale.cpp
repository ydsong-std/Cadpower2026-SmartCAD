// InsBaseRotateScale.cpp: implementation of the InsBaseRotateScale class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "swLock.h"

#include "InsBaseRotateScale.h"


void BaseScale()
{
	InsBaseRotateScale bs;
	bs.BaseScale();
}

void BaseRotate()
{
	InsBaseRotateScale bs;
	bs.BaseRotate();
}


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

InsBaseRotateScale::InsBaseRotateScale()
{

}

InsBaseRotateScale::~InsBaseRotateScale()
{

}

void InsBaseRotateScale::BaseScale()
{
	if (!InitCheck())	return;

	ads_printf(_T("\n>> 삽입점 기준 축척 (Insertion Base Scale)..."));	

	Acad::ErrorStatus es;
	AcDbObjectIdArray idArray;
	es = GetEntitySelection(idArray);
	if (es!=Acad::eOk)	return;

	int ret;
	ads_real fact, dist1, dist2;
	TCHAR buf[16]=_T("\0");	
	ads_initget(RSG_OTHER, _T("Reference"));	
	do {
		ret = ads_getreal(_T("축척 비율 지정 또는 [참조(R)] : "), &fact);	
		if (ret==RTCAN)		return;
		if (ret==RTKWORD) {		// 키워드 일때..
			if (ads_getinput(buf)!=RTNORM)	return;
			if (_tcscmp(buf, _T("Reference")))	return;	

			do {				// 참조 길이 받기..
				ret=GetDist(NULL, _T("참조할 길이 지정 <1>: "), &dist1);	
				if (ret==RTCAN)		return;
				if (ret==RTNONE) {
					dist1 = 1;
					ret=RTNORM;
				}
			} while (ret!=RTNORM);

			do {				// 새로운 길이 받기..
				ret=GetDist(NULL, _T("새로운 길이 지정 <1>: "), &dist2);	
				if (ret==RTCAN)		return;
				if (ret==RTNONE) {
					dist2 = 1;
					ret=RTNORM;
				}
			} while (ret!=RTNORM);

			if(dist2==0)	return;
			fact = dist2/dist1;//-- by iknow... 2004.08.18 --//			fact = dist1/dist2;

			if(fact==1)		return;
		}
	} while(ret!=RTNORM);

	AcGeMatrix3d mat;
	AcGePoint3d ipt;
	AcDbEntity* pEnt;
	long lLen = idArray.length();
	for (long i=0;i<lLen;i++) {
		if (acdbOpenObject(pEnt, idArray.at(i), AcDb::kForWrite)!=Acad::eOk)	continue;
		getPoint(pEnt, ipt);
		mat.setToScaling(fact, ipt);
		pEnt->transformBy(mat);
		pEnt->close();
	}	
}

void InsBaseRotateScale::BaseRotate()
{
	if (!InitCheck())	return;

	ads_printf(_T("\n>> 삽입점 기준 회전 (Insertion Base Rotate)..."));	

	Acad::ErrorStatus es;
	AcDbObjectIdArray idArray;
	es = GetEntitySelection(idArray);
	if (es!=Acad::eOk)	return;

	int ret;
	ads_real ang, ang1, ang2;
	TCHAR buf[16]=_T("\0");	
	ads_initget(RSG_OTHER, _T("Reference"));	
	do {
		ret = GetAngle(NULL, _T("회전시킬 각도 지정 또는 [참조(R)] : "), &ang);	
		if (ret==RTCAN)		return;
		if (ret==RTKWORD) {		// 키워드 일때..
			if (ads_getinput(buf)!=RTNORM)	return;
			if (_tcscmp(buf, _T("Reference")))	return;	

			do {				// 참조 각도 받기..
				ret=GetAngle(NULL, _T("참조할 각도 지정 <0>: "), &ang1);	
				if (ret==RTCAN)		return;
				if (ret==RTNONE) {
					ang1 = 0;
					ret=RTNORM;
				}
			} while (ret!=RTNORM);

			do {				// 새로운 각도 받기..
				ret=GetAngle(NULL, _T("새로운 각도 지정 <0>: "), &ang2);	
				if (ret==RTCAN)		return;
				if (ret==RTNONE) {
					ang2 = 0;
					ret=RTNORM;
				}
			} while (ret!=RTNORM);
			ang = ang2-ang1;

			if(ang==0)		return;
		}
	} while(ret!=RTNORM);

	AcGeMatrix3d mat;
	AcGePoint3d ipt;
	AcDbEntity* pEnt;
	long lLen = idArray.length();
	for (long i=0;i<lLen;i++) {
		if (acdbOpenObject(pEnt, idArray.at(i), AcDb::kForWrite)!=Acad::eOk)	continue;
		getPoint(pEnt, ipt);
		mat.setToRotation(ang, AcGeVector3d(0,0,1), ipt);
		pEnt->transformBy(mat);
		pEnt->close();
	}	
}

BOOL InsBaseRotateScale::InitCheck()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return FALSE;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return FALSE;
	}

	return TRUE;
}

Acad::ErrorStatus InsBaseRotateScale::GetEntitySelection(AcDbObjectIdArray& idArray)
{
	//-- by iknow... 2007.5.3 --//
	AcRxClass* pDesc[] = { AcDbLine::desc(),
						   AcDbPolyline::desc(),
						   AcDb2dPolyline::desc(),
						   AcDb3dPolyline::desc(),
						   AcDbSpline::desc(),
						   AcDbArc::desc(),
						   AcDbCircle::desc(),
						   AcDbEllipse::desc(),
						   AcDbHatch::desc(),
						   AcDbPoint::desc(),
						   AcDbBlockReference::desc(),
						   AcDbRasterImage::desc(),
						   AcDbText::desc(),
						   AcDbMText::desc(),
						   NULL };

	return ::GetEntitySelection(idArray, pDesc);		// 선택될 객체 종류..
}

void InsBaseRotateScale::getPoint(AcDbEntity* pEnt, AcGePoint3d& ipt)	// 기준점 받아오기.
{
	AcDbLine* pLine;
	AcDbPolyline* pPoly;
	AcDb2dPolyline* p2dPoly;
	AcDb3dPolyline* p3dPoly;
	AcDbSpline* pSpl;
	AcDbArc* pArc;
	AcDbCircle* pCircle;
	AcDbEllipse* pEli;
	AcDbHatch* pHat;
	AcDbPoint* pPnt;
	AcDbBlockReference* pBref;
	AcDbRasterImage* pImg;
	AcDbText* pTxt;
	AcDbMText* pMtxt;

	if ((pLine = AcDbLine::cast(pEnt)) != NULL)
		getPoint(pLine, ipt);
	else if ((pPoly = AcDbPolyline::cast(pEnt)) != NULL)
		getPoint(pPoly, ipt);
	else if ((p2dPoly = AcDb2dPolyline::cast(pEnt)) != NULL)
		getPoint(p2dPoly, ipt);
	else if ((p3dPoly = AcDb3dPolyline::cast(pEnt)) != NULL)
		getPoint(p3dPoly, ipt);
	else if ((pSpl = AcDbSpline::cast(pEnt)) != NULL)
		getPoint(pSpl, ipt);
	else if ((pArc = AcDbArc::cast(pEnt)) != NULL)
		getPoint(pArc, ipt);
	else if ((pCircle = AcDbCircle::cast(pEnt)) != NULL)
		getPoint(pCircle, ipt);
	else if ((pEli = AcDbEllipse::cast(pEnt)) != NULL)
		getPoint(pEli, ipt);
	else if ((pHat = AcDbHatch::cast(pEnt)) != NULL)
		getPoint(pHat, ipt);
	else if ((pPnt = AcDbPoint::cast(pEnt)) != NULL)
		getPoint(pPnt, ipt);
	else if ((pBref = AcDbBlockReference::cast(pEnt)) != NULL)
		getPoint(pBref, ipt);
	else if ((pImg = AcDbRasterImage::cast(pEnt)) != NULL)
		getPoint(pImg, ipt);
	else if ((pTxt = AcDbText::cast(pEnt)) != NULL)
		getPoint(pTxt, ipt);
	else if ((pMtxt = AcDbMText::cast(pEnt)) != NULL)
		getPoint(pMtxt, ipt);
}

void InsBaseRotateScale::getPoint(AcDbLine* pObj, AcGePoint3d& ipt)
{
	AcGePoint3d spt = pObj->startPoint();
	AcGePoint3d ept = pObj->endPoint();
	AcGeLineSeg3d seg(spt, ept);
	ipt = seg.midPoint();
}

void InsBaseRotateScale::getPoint(AcDbPolyline* pObj, AcGePoint3d& ipt)
{
	pObj->getPointAt(0, ipt);
}

void InsBaseRotateScale::getPoint(AcDb2dPolyline* pObj, AcGePoint3d& ipt)
{
	AcDbObjectId vId;
	AcGePoint3d vpt;
	AcDb2dVertex* pVert;
	AcDbObjectIterator *pIter = pObj->vertexIterator();
	for (;!pIter->done(); pIter->step()) {
		vId = pIter->objectId();
		if (acdbOpenObject(pVert, vId, AcDb::kForRead)==Acad::eOk) {
			ipt = pVert->position();
			pVert->close();
			return;
		}
	}
	delete pIter;
}

void InsBaseRotateScale::getPoint(AcDb3dPolyline* pObj, AcGePoint3d& ipt)
{
	AcDbObjectId vId;
	AcGePoint3d vpt;
	AcDb3dPolylineVertex* pVert;
	AcDbObjectIterator *pIter = pObj->vertexIterator();
	for (;!pIter->done(); pIter->step()) {
		vId = pIter->objectId();
		if (acdbOpenObject(pVert, vId, AcDb::kForRead)==Acad::eOk) {
			ipt = pVert->position();
			pVert->close();
			return;
		}
	}
	delete pIter;
}

void InsBaseRotateScale::getPoint(AcDbSpline* pObj, AcGePoint3d& ipt)
{
	pObj->getControlPointAt(0, ipt);
}

void InsBaseRotateScale::getPoint(AcDbArc* pObj, AcGePoint3d& ipt)
{
	ipt = pObj->center();
}

void InsBaseRotateScale::getPoint(AcDbCircle* pObj, AcGePoint3d& ipt)
{
	ipt = pObj->center();
}

void InsBaseRotateScale::getPoint(AcDbEllipse* pObj, AcGePoint3d& ipt)
{
	ipt = pObj->center();
}

void InsBaseRotateScale::getPoint(AcDbHatch* pObj, AcGePoint3d& ipt)
{
	// not implementaion	
}

void InsBaseRotateScale::getPoint(AcDbPoint* pObj, AcGePoint3d& ipt)
{
	// not implementaion
}

void InsBaseRotateScale::getPoint(AcDbBlockReference* pObj, AcGePoint3d& ipt)
{
	ipt = pObj->position();
}

void InsBaseRotateScale::getPoint(AcDbRasterImage* pObj, AcGePoint3d& ipt)
{
	AcGePoint3d opt;
	AcGeVector3d u, v;
	pObj->getOrientation(ipt, u, v);
}

void InsBaseRotateScale::getPoint(AcDbText* pObj, AcGePoint3d& ipt)
{
	ipt = pObj->position();
}

void InsBaseRotateScale::getPoint(AcDbMText* pObj, AcGePoint3d& ipt)
{
	ipt = pObj->location();
}