#include "stdafx.h"
#include "CadFunc.h"
#include "dbsymtb.h"
#include "gelnsg3d.h"
#include "gepnt2d.h"
#include "geassign.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "cvar.h"
//#include "postToDb.h"
//#include "adslib.h"


BOOL ptOnLine(AcGePoint3d pt, AcGePoint3d spt, AcGePoint3d ept)
{
	AcGeLineSeg3d line(spt, ept);
	AcGeTol tol;
	tol.setEqualPoint(0.00001);

	return line.isOn(pt);
}

BOOL ptInArea(AcGePoint3d pt, AcGePoint3d pt1, AcGePoint3d pt2)
{
	double xMax, xMin, yMax, yMin;
	if (pt1.x < pt2.x) {
		xMax = pt2.x;
		xMin = pt1.x;
	} else {
		xMax = pt1.x;
		xMin = pt2.x;
	}
	if (pt1.y < pt2.y) {
		yMax = pt2.y;
		yMin = pt1.y;
	} else {
		yMax = pt1.y;
		yMin = pt2.y;
	}

	if (pt.x <= xMax && pt.x >= xMin 
		&& pt.y <= yMax && pt.y >= yMin) return TRUE;
	return FALSE;
}

double distancePL(AcGePoint3d pt, AcDbObjectId objId)
{
	AcGePoint3d spt, ept;
	if (!getPointOfLine(spt, ept, objId)) return -1;
	AcGeLine3d line(spt, ept);
	AcGeTol tol;
	return line.distanceTo(pt, tol);
}

double distanceLL(AcDbObjectId id1, AcDbObjectId id2)
{
	AcGePoint3d spt, ept;
	if (!getPointOfLine(spt, ept, id1)) return -1;
	return distancePL(spt, id2);
}

BOOL getPointOfLine(AcGePoint3d& spt, AcGePoint3d& ept, AcDbObjectId objId)
{
	AcDbEntity *pEnt=NULL;
	AcDbLine *pLine=NULL;
	Acad::ErrorStatus es = acdbOpenObject(pEnt, objId, AcDb::kForRead);
	if (es != Acad::eOk) return FALSE;
	pLine = AcDbLine::cast(pEnt);
	if (!pLine) {
		pEnt->close();
		return FALSE;
	}
	spt = pLine->startPoint();
	ept = pLine->endPoint();
	pEnt->close();
	return TRUE;
}

void setPointToLine(AcGePoint3d spt, AcGePoint3d ept, AcDbObjectId objId)
{
	AcDbEntity *pEnt=NULL;
	AcDbLine *pLine=NULL;
	Acad::ErrorStatus es = acdbOpenObject(pEnt, objId, AcDb::kForWrite);
	if (es != Acad::eOk) return;
	pLine = AcDbLine::cast(pEnt);
	if (!pLine) {
		pEnt->close();
		return;
	}
	pLine->setStartPoint(spt);
	pLine->setEndPoint(ept);
	pEnt->close();
	return;
}

void AcadCmdView(BOOL status)
{
	struct resbuf rb;

	rb.restype = RTSHORT;
	rb.resval.rint = (status ? 1 : 0); //명령어 메세지가 보이게 하거나 안보이게한다.
	ads_setvar(_T("cmdecho"), &rb);	
}

//라인의 관계를 리턴한다.
//return value :
//			0 : 조건 불충분(선이아니다?)
//			1 : 한 점에서 만난다.
//			2 : 평행하다.
//			3 : 일치한다.
//			4 : 수직이다.
int lineRelation(double x1, double y1, double x2, double y2, 
					double x3, double y3, double x4, double y4)
{
	double a1, a2;
	double c1, c2;
	int status, value;

	status = 0;
	if ((x1 - x2) == 0) status += 1;	//1
	if ((y1 - y2) == 0) status += 2;	//2
	if ((x3 - x4) == 0) status += 4;	//4
	if ((y3 - y4) == 0) status += 8;	//8
	if (!(status & 0x0001)) {
		a1 = (y1 - y2)/(x1 - x2);
		c1 = y1 - a1*x1;
	}
	if (!(status & 0x0004)) {
		a2 = (y3-y4)/(x3 - x4);
		c2 = y3 - a2*x3;
	}
	if (!(status & 0x0001) && !(status & 0x0004)) { //기울기가 0이 아닐때..
		double mm = a1 * a2;
		if (mm == -1) return 4;
		if (a1 == a2) {
			if (c1 == c2) return 3;
			else return 2;
		}
		return 1;
	}
	value = 0;
	switch (status) {
	case 1 : case 6 : case 9 :
	case 4 : value = 1;
		break;
	case 5 : if (y1 == y3 && y2 == y4) value = 3;
		else if (y1 == y4 && y2 == y3) value = 3;
		else value = 2;
		break;
	}
	return value;
}

BOOL isCoLinear(AcDbObjectId lnId1, AcDbObjectId lnId2)
{
	AcGePoint3d spt1, ept1, spt2, ept2;

	if (!getPointOfLine(spt1, ept1, lnId1)) return FALSE;
	if (!getPointOfLine(spt2, ept2, lnId2)) return FALSE;
	if (lineRelation(spt1.x, spt1.y, ept1.x, ept1.y, spt2.x, spt2.y, ept2.x, ept2.y)
		== 3) return TRUE;
	return FALSE;
}

AcDbObjectId printText(ads_point pt, CString text, int color)
{
	AcDbObjectId objId=0;
	double viewSize;
	VarGetReal(_T("VIEWSIZE"), viewSize);	
	double height = viewSize/80;
	AcDbText *pText = new AcDbText(asPnt3d(pt), text.GetBuffer(0));
	pText->setColorIndex(color);
	pText->setHeight(height);
	pText->setHorizontalMode(AcDb::kTextCenter);
	pText->setVerticalMode(AcDb::kTextVertMid);
	pText->setAlignmentPoint(asPnt3d(pt));
	pText->setLayer(_T("0"));	
	postToDb(pText, objId);
	return objId;
}