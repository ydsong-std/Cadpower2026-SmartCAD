// ElevationRemove.cpp: implementation of the ElevationRemove class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "swLock.h"
#include "ElevationRemove.h"




void ElevRemove()
{
	ElevationRemove el;
	el.Run();
}

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

ElevationRemove::ElevationRemove()
{

}

ElevationRemove::~ElevationRemove()
{

}

void ElevationRemove::Run()
{
	ads_printf(_T("\n>> 높이값 없애기(Elevation Remove)..."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return;
	}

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
						   NULL	};
	AcDbObjectIdArray idArray;
	Acad::ErrorStatus es = GetEntitySelection(idArray, pDesc);	// 선택될 객체 종류..
	if (es != Acad::eOk)	return;

	AcDbEntity* pEnt;
	long lLen = idArray.length();
	for (long i=0;i<lLen;i++) {
		if (acdbOpenObject(pEnt, idArray.at(i), AcDb::kForWrite)!=Acad::eOk)	continue;

		if ((pLine = AcDbLine::cast(pEnt)) != NULL)
			elevRem(pLine);
		else if ((pPoly = AcDbPolyline::cast(pEnt)) != NULL)
			elevRem(pPoly);
		else if ((p2dPoly = AcDb2dPolyline::cast(pEnt)) != NULL)
			elevRem(p2dPoly);
		else if ((p3dPoly = AcDb3dPolyline::cast(pEnt)) != NULL)
			elevRem(p3dPoly);
		else if ((pSpl = AcDbSpline::cast(pEnt)) != NULL)
			elevRem(pSpl);
		else if ((pArc = AcDbArc::cast(pEnt)) != NULL)
			elevRem(pArc);
		else if ((pCircle = AcDbCircle::cast(pEnt)) != NULL)
			elevRem(pCircle);
		else if ((pEli = AcDbEllipse::cast(pEnt)) != NULL)
			elevRem(pEli);
		else if ((pHat = AcDbHatch::cast(pEnt)) != NULL)
			elevRem(pHat);
		else if ((pPnt = AcDbPoint::cast(pEnt)) != NULL)
			elevRem(pPnt);
		else if ((pBref = AcDbBlockReference::cast(pEnt)) != NULL)
			elevRem(pBref);
		else if ((pImg = AcDbRasterImage::cast(pEnt)) != NULL)
			elevRem(pImg);
		else if ((pTxt = AcDbText::cast(pEnt)) != NULL)
			elevRem(pTxt);
		else if ((pMtxt = AcDbMText::cast(pEnt)) != NULL)
			elevRem(pMtxt);
		pEnt->close();
	}
}

void ElevationRemove::elevRem(AcDbLine* pObj)
{
	AcGePoint3d spt = pObj->startPoint();
	AcGePoint3d ept = pObj->endPoint();
	spt[2] = 0;
	ept[2] = 0;
	pObj->setStartPoint(spt);
	pObj->setEndPoint(ept);
}

void ElevationRemove::elevRem(AcDb2dPolyline* pObj)
{
	pObj->setElevation(0);
}

void ElevationRemove::elevRem(AcDb3dPolyline* pObj)
{	
	AcDbObjectId vId;
	AcGePoint3d vpt;
	AcDb3dPolylineVertex* pVert;
	AcDbObjectIterator *pIter = pObj->vertexIterator();
	for (;!pIter->done(); pIter->step()) {
		vId = pIter->objectId();
		if (acdbOpenObject(pVert, vId, AcDb::kForWrite)==Acad::eOk) {
			vpt = pVert->position();
			vpt[2] = 0;
			pVert->setPosition(vpt);
			pVert->close();
		}
	}
	delete pIter;
}

void ElevationRemove::elevRem(AcDbSpline* pObj)
{
	AcGePoint3d cpt;
	int nNum = pObj->numFitPoints();
	for (int i=0;i<nNum;i++) {
		pObj->getControlPointAt(i, cpt);
		cpt[2] = 0;
		pObj->setControlPointAt(i, cpt);
	}
}

void ElevationRemove::elevRem(AcDbPolyline* pObj)
{
	pObj->setElevation(0);
}

void ElevationRemove::elevRem(AcDbArc* pObj)
{
	AcGePoint3d cpt = pObj->center();
	cpt[2] = 0;
	pObj->setCenter(cpt);
}

void ElevationRemove::elevRem(AcDbCircle* pObj)
{
	AcGePoint3d cpt = pObj->center();
	cpt[2] = 0;
	pObj->setCenter(cpt);
}

void ElevationRemove::elevRem(AcDbEllipse* pObj)
{
	AcGePoint3d cpt = pObj->center();
	cpt[2] = 0;
	pObj->setCenter(cpt);
}

void ElevationRemove::elevRem(AcDbHatch* pObj)
{
	pObj->setElevation(0);
}

void ElevationRemove::elevRem(AcDbPoint* pObj)
{
	AcGePoint3d cpt = pObj->position();
	cpt[2] = 0;
	pObj->setPosition(cpt);
}

void ElevationRemove::elevRem(AcDbBlockReference* pObj)
{
	AcGePoint3d cpt = pObj->position();
	cpt[2] = 0;
	pObj->setPosition(cpt);
}

void ElevationRemove::elevRem(AcDbRasterImage* pObj)
{
	AcGePoint3d opt;
	AcGeVector3d u, v;
	pObj->getOrientation(opt, u, v);
	opt[2] = 0;
	pObj->setOrientation(opt, u, v);
}

void ElevationRemove::elevRem(AcDbText* pObj)
{
	AcGePoint3d cpt = pObj->position();
	cpt[2] = 0;
	pObj->setPosition(cpt);
}

void ElevationRemove::elevRem(AcDbMText* pObj)
{
	AcGePoint3d cpt = pObj->location();
	cpt[2] = 0;
	pObj->setLocation(cpt);
}
