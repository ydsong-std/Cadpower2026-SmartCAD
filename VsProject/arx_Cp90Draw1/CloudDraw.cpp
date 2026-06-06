// added by lado

#include "StdAfx.h"
#include "aced.h"
#include "adslib.h"
#include "adsdlg.h"
#include "dbsymtb.h"
#include "dbpl.h"
#include "geassign.h"
#include "math.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "common.h"
//#include "swLock.h"
//#include "postToDb.h"



#define PI  3.14159265358979323846

void CreateBulgePolyline(AcGePoint3dArray& pa, double bul,
						 const TCHAR* pszLayer = NULL, int nColor = 256, const TCHAR* pszLType = NULL);  

static ads_real dDia = 0.0;

extern "C" 
void CloudDraw()
{
	ads_printf(_T("\n>> Cloud Draw..."));  

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	if (dDia == 0.0) {
		struct resbuf rb;
		if (ads_getvar(_T("LTSCALE"), &rb) == RTNORM)  
			dDia = rb.resval.rreal*50.0; 
	}

	TCHAR prompt[64] = {0};  // 2007.1 x64 Migration 초기화T_("") --> {0}
	ads_real dTemp;
	_stprintf(prompt, _T("\n호 지름 <%.2f> : "), dDia);  
	int rc = ads_getreal(prompt, &dTemp);
	if (rc == RTNORM) dDia = dTemp;
	else if (rc != RTNONE) return;

	
//-- by iknow... 2004.10.12 --//
	ads_point tp1, tp2, pt1, pt2; 
	rc = GetPoint(NULL, _T("\n첫 번째 구석점 지정 : "), tp1);  
	if (rc != RTNORM) return;
	rc = GetCorner(tp1, _T("\n반대쪽 구석점 지정 : "), tp2);  
	if (rc != RTNORM) return;
	pt1[0]=tp1[0]<tp2[0]?tp1[0]:tp2[0];
	pt1[1]=tp1[1]<tp2[1]?tp1[1]:tp2[1];
	pt2[0]=tp1[0]<tp2[0]?tp2[0]:tp1[0];
	pt2[1]=tp1[1]<tp2[1]?tp2[1]:tp1[1];
//	ads_point pt1, pt2;
//	rc = ads_getpoint(NULL, "\n좌측 하단점 : ", pt1);
//	if (rc != RTNORM) return;
//	rc = ads_getcorner(pt1, "\n우측 상단점 : ", pt2);
//	if (rc != RTNORM) return;

	ads_real dWidth = fabs(pt2[0] - pt1[0]);
	ads_real dHeight = fabs(pt2[1] - pt1[1]);
	int nHCount = int(dWidth/dDia) + 1;
	if (nHCount<2) nHCount = 2;
	int nVCount = int(dHeight/dDia) + 1;
	if (nVCount<2) nVCount = 2;
	AcGePoint3dArray pa;
	ads_point ptTemp;
	int i;

	ptTemp[0] = pt1[0]; ptTemp[1] = pt1[1]; ptTemp[2] = pt1[2];
	pa.append(asPnt3d(ptTemp));
	for (i=0; i<nHCount; i++) {
		ads_real dDist = dDia;
		if (i==0 || i==nHCount-1) dDist = (dWidth-(nHCount-2)*dDia)*0.5;
		ads_polar(ptTemp, 0, dDist, ptTemp);
		pa.append(asPnt3d(ptTemp));
	}

	ptTemp[0] = pt2[0]; ptTemp[1] = pt1[1]; ptTemp[2] = pt1[2];
	pa.append(asPnt3d(ptTemp));
	for (i=0; i<nVCount; i++) {
		ads_real dDist = dDia;
		if (i==0 || i==nVCount-1) dDist = (dHeight-(nVCount-2)*dDia)*0.5;
		ads_polar(ptTemp, PI*0.5, dDist, ptTemp);
		pa.append(asPnt3d(ptTemp));
	}

	ptTemp[0] = pt2[0]; ptTemp[1] = pt2[1]; ptTemp[2] = pt2[2];
	pa.append(asPnt3d(ptTemp));
	for (i=0; i<nHCount; i++) {
		ads_real dDist = dDia;
		if (i==0 || i==nHCount-1) dDist = (dWidth-(nHCount-2)*dDia)*0.5;
		ads_polar(ptTemp, PI, dDist, ptTemp);
		pa.append(asPnt3d(ptTemp));
	}

	ptTemp[0] = pt1[0]; ptTemp[1] = pt2[1]; ptTemp[2] = pt2[2];
	pa.append(asPnt3d(ptTemp));
	for (i=0; i<nVCount; i++) {
		ads_real dDist = dDia;
		if (i==0 || i==nVCount-1) dDist = (dHeight-(nVCount-2)*dDia)*0.5;
		ads_polar(ptTemp, PI*1.5, dDist, ptTemp);
		pa.append(asPnt3d(ptTemp));
	}

	//ryu code --> 레이어 명이 정해져 있지 않기 때문에 현재 선택한 레이어로 작성이 되도록 변경
	TCHAR szLayer[40] = {0};  // 2007.1 x64 Migration
	//Check_Layer(_T("C28"), szLayer);  

	if (pa.length()>2)
		CreateBulgePolyline(pa,	0.5, _tcslen(szLayer)>0 ? szLayer : NULL);  

	ads_command(RTSTR, _T("redraw"), RTNONE);  
}

void CreateBulgePolyline(AcGePoint3dArray& pa, double bul,
						 const TCHAR* pszLayer, int nColor, const TCHAR* pszLType)  
{
    AcDbPolyline *pNewPline = new AcDbPolyline();
	pNewPline->setDatabaseDefaults();
	if (pszLayer) pNewPline->setLayer(pszLayer);
	pNewPline->setColorIndex(nColor);
	if (pszLType) pNewPline->setLinetype(pszLType);

	pNewPline->setClosed(Adesk::kTrue);

	for(int i=0;i<pa.length();i++) {
		pNewPline->addVertexAt(i, AcGePoint2d(pa[i].x,pa[i].y), bul);
	}
//-- by iknow... 2004.03.02 --//
	postToDb(pNewPline);
//    AcDbBlockTable *pBlockTable;
//    acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead);
//
//    AcDbBlockTableRecord *pBlockTableRecord;
//    pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord,AcDb::kForWrite);
//    pBlockTable->close();
//
//    AcDbObjectId plineObjId;
//    pBlockTableRecord->appendAcDbEntity(plineObjId, pNewPline);
//    pBlockTableRecord->close();
//
//    pNewPline->close();

}
