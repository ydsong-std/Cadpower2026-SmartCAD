// made by lado

#include "StdAfx.h"
#include "StdArx.h"
#include "postToDb.h"
#include "math.h"

//#include "CpCoVariable.h"

bool DrawPoint(AcGePoint3d ptCenter, short nMode, double dSize);

void CenterDrawFunc()
{
	ads_printf("\n>> 중심점 그리기 (Center Point Draw)...");

	ads_name ssname;
	struct resbuf *pRbF = ads_buildlist(
							-4, "<OR",
							RTDXF0, "ARC",
							RTDXF0, "CIRCLE",
							RTDXF0, "ELLIPSE",
							// angular dimension도 넣어야 될까...?
							-4, "OR>", 
							RTNONE);
	int rt = ads_ssget(NULL, NULL, NULL, pRbF, ssname);
	ads_relrb(pRbF);
	if (rt != RTNORM) { ads_ssfree(ssname); return; }

	int nMode;
	double dSize;

	{// 설정값 초기화... - 추후에 이 값들을 미리 저장된 값으로 setting해주자.
		struct resbuf rbMode, rbSize;
		ads_getvar("PDMODE", &rbMode);
		ads_getvar("PDSIZE", &rbSize);

		nMode = rbMode.resval.rint;
		dSize = rbSize.resval.rreal;
	}

//	CpCoVariable varMode("CenterDraw\\Mode", false);
//	if (varMode.Type() != CpCoVariable::VTNONE) nMode = (int)varMode;
//	CpCoVariable varSize("CenterDraw\\Size", false);
//	if (varSize.Type() != CpCoVariable::VTNONE) dSize = (double)varSize;

	char prompt[64];
	sprintf(prompt, "\n>> MODE 입력 <%d>: ", nMode);

	while (1) {
		ads_initget(RSG_NONEG, NULL);
		rt = ads_getint(prompt, &nMode);
		if (rt == RTNONE) ;
		else if (rt != RTNORM) { ads_ssfree(ssname); return; }

		if ((nMode>=0 && nMode<5) ||
			(nMode%32>=0 && nMode%32<5) || 
			(nMode%64>=0 && nMode%64<5) || 
			(nMode%96>=0 && nMode%96<5))
			break;
		else ads_printf("\n>> 유효하지 않은 입력값입니다. 다시 시도하십시요.");
	}

	//sprintf(prompt, "\n>> SIZE 입력 <%.4f>: ", rbSize.resval.rreal);
	char buf[32];
	ads_rtos(dSize, -1, -1, buf);
	sprintf(prompt, "\n>> SIZE 입력 <%s>: ", buf);

//	ads_initget(RSG_NONEG, NULL);
	rt = ads_getreal(prompt, &dSize);
	if (rt == RTNONE) ;
	else if (rt != RTNORM) { ads_ssfree(ssname); return; }

	long lCount = 0l;
	ads_sslength(ssname, &lCount);

	ads_name ename;
	AcDbObjectId idObj;
	AcDbEntity *pEnt;
	AcGePoint3d ptCen;
	for (long i=0l; i<lCount; i++) {
		if (ads_ssname(ssname, i, ename) != RTNORM) continue;

		if (acdbGetObjectId(idObj, ename) != Acad::eOk) continue;

		if (acdbOpenObject(pEnt, idObj, AcDb::kForRead) != Acad::eOk) continue;

		if (pEnt->isA() == AcDbArc::desc())
			ptCen = AcDbArc::cast(pEnt)->center();
		else if (pEnt->isA() == AcDbCircle::desc())
			ptCen = AcDbCircle::cast(pEnt)->center();
		else if (pEnt->isA() == AcDbEllipse::desc())
			ptCen = AcDbEllipse::cast(pEnt)->center();
		else ptCen = AcGePoint3d(0, 0, -1000);
		
		pEnt->close();

		DrawPoint(ptCen, nMode, dSize);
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

//	varMode = nMode;
//	varSize = dSize;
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

