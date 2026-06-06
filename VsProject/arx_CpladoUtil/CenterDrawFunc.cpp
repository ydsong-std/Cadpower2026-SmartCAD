// made by lado

#include "StdAfx.h"
#include "StdArx.h"
//#include "postToDb.h"
#include "math.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#ifndef	_LADO_DEBUG_
//#include "CpCoVariable.h"
//#endif



bool DrawPoint(AcGePoint3d ptCenter, short nMode, double dSize);
bool DrawPointCross(AcGePoint3d ptCenter, double dAngle, double dSize);

void CenterDrawFunc()
{
	ads_name ssname;
	struct resbuf *pRbF = ads_buildlist(
							-4, _T("<OR"),	
							RTDXF0, _T("ARC"),	
							RTDXF0, _T("CIRCLE"),	
							RTDXF0, _T("ELLIPSE"),	
							// angular dimension도 넣어야 될까...?
							-4, _T("OR>"),	
							RTNONE);
	int rt = ads_ssget(NULL, NULL, NULL, pRbF, ssname);
	ads_relrb(pRbF);
	if (rt != RTNORM) { ads_ssfree(ssname); return; }

	double dAngle;
	double dSize;
	{// 설정값 초기화... - 추후에 이 값들을 미리 저장된 값으로 setting해주자.
		dAngle = 0;
		dSize = 0.1;
	}

#ifndef	_LADO_DEBUG_
	CpCoVariable varAngle(_T("CenterDraw\\Angle"), false);	
	if (varAngle.Type() != CpCoVariable::VTNONE) dAngle = (double)varAngle;
	CpCoVariable varSize(_T("CenterDraw\\Size"), false);	
	if (varSize.Type() != CpCoVariable::VTNONE) dSize = (double)varSize;
#endif

	TCHAR prompt[64];	
	TCHAR buf[32];	

	ads_angtos(dAngle, -1, -1, buf);
	_stprintf(prompt, _T("\n>> Angle 입력 <%s>: "), buf);	

	TCHAR result[133];	
	ads_initget(0, NULL);
	rt = ads_getstring(0, prompt, result);
	//if (rt == RTKWORD) ;
	//else if (rt != RTNORM) { ads_ssfree(ssname); return; }
	if (rt != RTNORM) { ads_ssfree(ssname); return; }
	else ads_angtof(result, -1, &dAngle);

	_stprintf(prompt, _T("\n>> SIZE 입력 <%.0f%%>: "), dSize*100.0);	

	ads_initget(RSG_NONEG, NULL);
	rt = ads_getreal(prompt, &dSize);
	if (rt == RTNONE) ;
	else if (rt != RTNORM) { ads_ssfree(ssname); return; }
	else dSize /= 100.0;

	Adesk::Int32 lCount = 0l;
	ads_sslength(ssname, (Adesk::Int32*)&lCount);

	ads_name ename;
	AcDbObjectId idObj;
	AcDbEntity *pEnt;
	AcGePoint3d ptCen;
	double dRadius;
	for (long i=0l; i<lCount; i++) {
		if (ads_ssname(ssname, i, ename) != RTNORM) continue;

		if (acdbGetObjectId(idObj, ename) != Acad::eOk) continue;

		if (acdbOpenObject(pEnt, idObj, AcDb::kForRead) != Acad::eOk) continue;

		if (pEnt->isA() == AcDbArc::desc()) {
			ptCen = AcDbArc::cast(pEnt)->center();
			dRadius = AcDbArc::cast(pEnt)->radius();
		} else if (pEnt->isA() == AcDbCircle::desc()) {
			ptCen = AcDbCircle::cast(pEnt)->center();
			dRadius = AcDbCircle::cast(pEnt)->radius();
		} else if (pEnt->isA() == AcDbEllipse::desc()) {
			ptCen = AcDbEllipse::cast(pEnt)->center();
			dRadius = AcDbEllipse::cast(pEnt)->majorAxis().length();
		} else {
			ptCen = AcGePoint3d(0, 0, -1000);
			dRadius = 0.0;
		}
		
		pEnt->close();

		DrawPointCross(ptCen, dAngle, dSize*dRadius);
	}

	ads_ssfree(ssname);

	/*{
		struct resbuf rbMode, rbSize;
		rbMode.restype = RTSHORT;
		rbMode.resval.rint = nMode;
		ads_setvar("PDMODE", &rbMode);
		rbSize.restype = RTREAL;
		rbSize.resval.rreal = dSize;
		ads_setvar("PDSIZE", &rbSize);
	}*/
#ifndef	_LADO_DEBUG_
	varAngle = dAngle;
	varSize = dSize;
#endif
}

bool DrawPoint(AcGePoint3d ptCenter, short nMode, double dSize)
{
	if (ptCenter == AcGePoint3d(0, 0, -1000)) return false;

	dSize = fabs(dSize);

	unsigned short nM1 = nMode%32;
	unsigned short nM2 = nMode/32;

	if (nM1==0) ;
	else if (nM1==1) ;
	else if (nM1==2) {
		AcDbLine *pLineH = new AcDbLine(ptCenter - AcGeVector3d(dSize, 0, 0), ptCenter + AcGeVector3d(dSize, 0, 0));
		if (postToDb(pLineH) != Acad::eOk) delete pLineH;
		AcDbLine *pLineV = new AcDbLine(ptCenter - AcGeVector3d(0, dSize, 0), ptCenter + AcGeVector3d(0, dSize, 0));
		if (postToDb(pLineV) != Acad::eOk) delete pLineV;
	}
	else if (nM1==3) {
		AcGeMatrix3d matrix;
		matrix.setToRotation(PI*0.25, AcGeVector3d(0,0,1), ptCenter);

		AcDbLine *pLineH = new AcDbLine(ptCenter - AcGeVector3d(dSize, 0, 0), ptCenter + AcGeVector3d(dSize, 0, 0));
		pLineH->transformBy(matrix);
		if (postToDb(pLineH) != Acad::eOk) delete pLineH;
		AcDbLine *pLineV = new AcDbLine(ptCenter - AcGeVector3d(0, dSize, 0), ptCenter + AcGeVector3d(0, dSize, 0));
		pLineV->transformBy(matrix);
		if (postToDb(pLineV) != Acad::eOk) delete pLineV;
	}
	else if (nM1==4) {
		AcDbLine *pLineV = new AcDbLine(ptCenter, ptCenter + AcGeVector3d(0, dSize*0.5, 0));
		if (postToDb(pLineV) != Acad::eOk) delete pLineV;
	}

	if (nM2==0) ;
	else if (nM2==1) {
		AcDbCircle *pCircle = new AcDbCircle(ptCenter, AcGeVector3d(0,0,1), dSize*0.5);
		if (postToDb(pCircle) != Acad::eOk) delete pCircle;
	}
	else if (nM2==2) {
		AcGePoint2d pt[4];
		pt[0].x = ptCenter.x - dSize*0.5; pt[0].y = ptCenter.y - dSize*0.5;
		pt[1].x = ptCenter.x - dSize*0.5; pt[1].y = ptCenter.y + dSize*0.5;
		pt[2].x = ptCenter.x + dSize*0.5; pt[2].y = ptCenter.y + dSize*0.5;
		pt[3].x = ptCenter.x + dSize*0.5; pt[3].y = ptCenter.y - dSize*0.5;

		AcDbPolyline *pPline = new AcDbPolyline(4);
		pPline->addVertexAt(0, pt[0]);
		pPline->addVertexAt(1, pt[1]);
		pPline->addVertexAt(2, pt[2]);
		pPline->addVertexAt(3, pt[3]);
		pPline->setClosed(Adesk::kTrue);
		if (postToDb(pPline) != Acad::eOk) delete pPline;
	}
	else if (nM2==3) {
		AcDbCircle *pCircle = new AcDbCircle(ptCenter, AcGeVector3d(0,0,1), dSize*0.5);
		if (postToDb(pCircle) != Acad::eOk) delete pCircle;

		AcGePoint2d pt[4];
		pt[0].x = ptCenter.x - dSize*0.5; pt[0].y = ptCenter.y - dSize*0.5;
		pt[1].x = ptCenter.x - dSize*0.5; pt[1].y = ptCenter.y + dSize*0.5;
		pt[2].x = ptCenter.x + dSize*0.5; pt[2].y = ptCenter.y + dSize*0.5;
		pt[3].x = ptCenter.x + dSize*0.5; pt[3].y = ptCenter.y - dSize*0.5;

		AcDbPolyline *pPline = new AcDbPolyline(4);
		pPline->addVertexAt(0, pt[0]);
		pPline->addVertexAt(1, pt[1]);
		pPline->addVertexAt(2, pt[2]);
		pPline->addVertexAt(3, pt[3]);
		pPline->setClosed(Adesk::kTrue);
		if (postToDb(pPline) != Acad::eOk) delete pPline;
	}

	return true;
}

bool DrawPointCross(AcGePoint3d ptCenter, double dAngle, double dSize)
{
	if (ptCenter == AcGePoint3d(0, 0, -1000)) return false;

	dSize = fabs(dSize);

	AcGeMatrix3d matrix;
	matrix.setToRotation(dAngle, AcGeVector3d(0,0,1), ptCenter);

	AcDbLine *pLineH = new AcDbLine(ptCenter - AcGeVector3d(dSize, 0, 0), ptCenter + AcGeVector3d(dSize, 0, 0));
	pLineH->transformBy(matrix);
	if (postToDb(pLineH) != Acad::eOk) delete pLineH;
	AcDbLine *pLineV = new AcDbLine(ptCenter - AcGeVector3d(0, dSize, 0), ptCenter + AcGeVector3d(0, dSize, 0));
	pLineV->transformBy(matrix);
	if (postToDb(pLineV) != Acad::eOk) delete pLineV;

	return true;
}
