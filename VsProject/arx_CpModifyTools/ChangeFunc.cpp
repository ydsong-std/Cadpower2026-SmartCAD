// made by lado

#include "StdAfx.h"
#include "aced.h"
#include "adslib.h"
#include "ChangeFunc.h"
//#include "swLock.h"
#include "ImportFunc.h"

BOOL haha();
void CheckCmdEcho(BOOL bOn);

void ChangeColor()
{
	ads_printf(_T("\n>> 색상 변경 (Change Color)..."));	

	if (!haha()) return;

	ads_name ssname, ename;
	AcDbObjectId eId;
	ads_point pt;
	int nColor;
	AcDbEntity *pEnt;

	ads_printf(_T("\n색상을 변경할 객체 선택.."));	
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	if (rc != RTNORM) return;

	ads_initget(0, _T(" "));	
	rc = EntSel(_T("\n기준 객체 선택 <대화상자>: "), ename, pt);	

	switch (rc) {
	case RTCAN:
	case RTERROR:
		return;
	case RTKWORD:
		if (acedSetColorDialog(nColor, Adesk::kTrue, 256) != Adesk::kTrue) {
			ads_ssfree(ssname);
			return;
		}
		break;
	case RTNORM:
		acdbGetObjectId(eId, ename);
		acdbOpenAcDbEntity(pEnt, eId, AcDb::kForRead);
		nColor = pEnt->colorIndex();
		if (nColor == 256) {
			AcDbLayerTableRecord* pRecord;
			if (acdbOpenObject(pRecord, pEnt->layerId(), AcDb::kForRead) == Acad::eOk) {
				nColor = pRecord->color().colorIndex();
				pRecord->close();
			}
		}
		pEnt->close();
	}

	long length;
	ads_sslength(ssname, (Adesk::Int32*)&length);
	for (int i=0; i<length; i++) {
		ads_ssname(ssname, i, ename);
		Acad::ErrorStatus es = acdbGetObjectId(eId, ename);
		es = acdbOpenAcDbEntity(pEnt, eId, AcDb::kForWrite);
		if (es != Acad::eOk) continue;
		pEnt->setColorIndex(nColor);
		pEnt->close();
	}
	ads_ssfree(ssname);
}

void ChangeElev()
{
	ads_printf(_T("\n>> 고도 변경 (Change Elevation)..."));	
	if (!haha()) return;

	//CheckCmdEcho(FALSE);
	CheckCmdEcho(TRUE);

	ads_name ssname;
	ads_printf(_T("\n고도를 변경할 객체 선택.."));  
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	if (rc != RTNORM) return;

	ads_command(RTSTR, _T("change"), RTPICKS, ssname, RTSTR, _T(""), RTSTR, _T("p"), RTSTR, _T("e"),	
				RTSTR, PAUSE, RTSTR, _T(""), RTNONE);	

	ads_ssfree(ssname);
}

void ChangeLinetype()
{
	ads_printf(_T("\n>> 선종류 변경 (Change Linetype)..."));	
	if (!haha()) return;

	ads_name ssname;
	ads_printf(_T("\n선종류를 변경할 객체 선택.."));	
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	if (rc != RTNORM) return;

	ads_point pt;
	ads_name ename;
	AcDbObjectId eId;
	AcDbEntity* pEnt;
	TCHAR szLType[64] = _T("CONTINUOUS");	
	AcDbObjectId idLType;

	ads_initget(0, _T(" "));	
	rc = EntSel(_T("\n기준 객체 선택 <대화상자>: "), ename, pt);	
	switch (rc) {
	case RTCAN:
	case RTERROR:
		return;
	case RTKWORD:
		if (!CallSelLTypeDlg(acdbCurDwg(), szLType, szLType)) {
			ads_ssfree(ssname);
			return;
		}
		break;
	case RTNORM:
		if (acdbGetObjectId(eId, ename) == Acad::eOk &&
			acdbOpenObject(pEnt, eId, AcDb::kForRead) == Acad::eOk) {
			TCHAR* buf = pEnt->linetype();	
			_tcscpy(szLType, buf);	
			free(buf);
			if (_tcsicmp(szLType, _T("ByLayer")) == 0) {	
				AcDbLayerTableRecord* pRecord;
				if (acdbOpenObject(pRecord, pEnt->layerId(), AcDb::kForRead) == Acad::eOk) {
					idLType = pRecord->linetypeObjectId();
					pRecord->close();
				}
			}
			pEnt->close();
		}
	}

	long lCount;
	ads_sslength(ssname, (Adesk::Int32*)&lCount);
	for (long i=0; i<lCount; i++) {
		if (ads_ssname(ssname, i, ename) != RTNORM) continue;
		if (acdbGetObjectId(eId, ename) != Acad::eOk) continue;

		if (acdbOpenObject(pEnt, eId, AcDb::kForWrite) != Acad::eOk) continue;
		if (_tcsicmp(szLType, _T("ByLayer")) == 0 && idLType != AcDbObjectId::kNull)	
			pEnt->setLinetype(idLType);
		else pEnt->setLinetype(szLType);
		pEnt->close();
	}

	ads_ssfree(ssname);
}

void ChangePoint()
{
	ads_printf(_T("\n>> 꼭지점 변경(Change Point).."));	
	if (!haha()) return;

	//CheckCmdEcho(FALSE);
	CheckCmdEcho(TRUE);

	ads_name ssname;
	ads_printf(_T("\n점을 변경할 객체 선택.."));	
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	if (rc != RTNORM) return;

	ads_command(RTSTR, _T("change"), RTPICKS, ssname, RTSTR, _T(""),	
				RTSTR, PAUSE, RTNONE);

	ads_ssfree(ssname);
}

void ChangeThick()
{
	ads_printf(_T("\n>> 두께 변경(Change Thickness).."));	
	if (!haha()) return;

	//CheckCmdEcho(FALSE);
	CheckCmdEcho(TRUE);

	ads_name ssname;
	ads_printf(_T("\n두께를 변경할 객체 선택.."));	
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	if (rc != RTNORM) return;

	ads_command(RTSTR, _T("change"), RTPICKS, ssname, RTSTR, _T(""), RTSTR, _T("p"), RTSTR, _T("t"),	
				RTSTR, PAUSE, RTSTR, _T(""), RTNONE);	

	ads_ssfree(ssname);
}

// Lisp의 구현에는 Layer선택과 Color선택이 있으나, 여기에서는 그러한 선택방식을 제외하였다.
// ads_ssget에서 keyword를 받아내서 처리하면 되긴 될텐데...
void ChangeWidth()
{
	ads_printf(_T("\n>> 폭 변경(Change Width).."));	
	if (!haha()) return;

	CheckCmdEcho(FALSE);

	ads_name ssname;
	ads_printf(_T("\n두께를 변경할 객체 선택.."));	
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	if (rc != RTNORM) return;

	ads_real dWidth;
	rc = ads_getreal(_T("\n변경할 두께 입력 : "), &dWidth);	
	if (rc != RTNORM) return;

//-- by iknow... 2005.12.8 --//	원 객체 지원 요청....  추후 스플라인 추가도 할것..
	long lCount;
	ads_sslength(ssname, (Adesk::Int32*)&lCount);
	for (long i=0l; i<lCount; i++) 
	{
		ads_name ename;
		if (ads_ssname(ssname, i, ename) != RTNORM) continue;

		AcDbObjectId objId;
		acdbGetObjectId(objId, ename);

		AcDbEntity* pEnt = NULL;
		if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)!=Acad::eOk)	continue;

		AcDbPolyline* pPoly = NULL;
		AcDb2dPolyline* p2dPoly = NULL;
		if (pEnt->isA()==AcDbPolyline::desc())	
		{
			pPoly = AcDbPolyline::cast(pEnt);
			pPoly->setConstantWidth(dWidth);
		}
		else if (pEnt->isA()==AcDb2dPolyline::desc())	
		{
			p2dPoly = AcDb2dPolyline::cast(pEnt);
			p2dPoly->setDefaultStartWidth(dWidth);
			p2dPoly->setDefaultEndWidth(dWidth);
		}
		else if(pEnt->isA()==AcDbLine::desc())
		{			
			pPoly = new AcDbPolyline;
			AcGePoint3d ptStart= ((AcDbLine*)pEnt)->startPoint();
			AcGePoint3d ptEnd= ((AcDbLine*)pEnt)->endPoint();
			pPoly->addVertexAt(0, asPnt2d(asDblArray(ptStart)));
			pPoly->addVertexAt(1, asPnt2d(asDblArray(ptEnd)));
			pPoly->setConstantWidth(dWidth);
			pPoly->setClosed(Adesk::kFalse);
			postToDb(pPoly);
			pEnt->erase();
		}
		else if(pEnt->isA()==AcDbArc::desc())
		{			
			pPoly = new AcDbPolyline;
			AcDbArc* pArc = AcDbArc::cast(pEnt);
			AcGePoint3d ptStart, ptEnd, ptCen;
			pArc->getStartPoint(ptStart);
			pArc->getEndPoint(ptEnd);
			ptCen = pArc->center();

			double dBulge = 0.0;
			double dAng = 0.25 * (pArc->endAngle() - pArc->startAngle()); 
			dBulge = tan(dAng);

			double dVal = (ptStart.y - ptEnd.y)*(ptCen.x - ptStart.x) + (ptEnd.x - ptStart.x)*(ptCen.y - ptStart.y);
			if( dVal < 0 )
				dBulge = -dBulge;

			pPoly->addVertexAt(0, asPnt2d(asDblArray(ptStart)), dBulge);
			pPoly->addVertexAt(1, asPnt2d(asDblArray(ptEnd)), dBulge);
			pPoly->setConstantWidth(dWidth);
			pPoly->setClosed(Adesk::kFalse);
			postToDb(pPoly);
			pEnt->erase();
		}
		else if(pEnt->isA()==AcDbCircle::desc())
		{
			pPoly = new AcDbPolyline;
			AcGePoint3d ptCen= ((AcDbCircle*)pEnt)->center();
			double dRad = ((AcDbCircle*)pEnt)->radius();
			pPoly->addVertexAt(0, AcGePoint2d(ptCen.x - dRad, ptCen.y), 1);
			pPoly->addVertexAt(1, AcGePoint2d(ptCen.x + dRad, ptCen.y), 1);
			pPoly->setConstantWidth(dWidth);
			pPoly->setClosed(Adesk::kTrue);
			postToDb(pPoly);
			pEnt->erase();
		}
		pEnt->close();
	}
	ads_ssfree(ssname);

	//ads_name ename;
	//long lCount;
	//ads_sslength(ssname, (Adesk::Int32*)&lCount);
	//for (long i=0l; i<lCount; i++) {
	//	if (ads_ssname(ssname, i, ename) != RTNORM) continue;
	//	bool bPolyline = false;
	//	struct resbuf* pRbEnt = ads_entget(ename);
	//	struct resbuf* pRbTemp = pRbEnt;
	//	for (; pRbTemp->rbnext != NULL; pRbTemp = pRbTemp->rbnext) {
	//		if (pRbTemp->restype == 0) {
	//			if (stricmp(pRbTemp->resval.rstring, "LWPOLYLINE") == 0 ||
	//				stricmp(pRbTemp->resval.rstring, "POLYLINE") == 0)
	//				ads_command(RTSTR, "pedit", RTENAME, ename,
	//							RTSTR, "w", RTREAL, dWidth, RTSTR, "", RTNONE);
	//			else ads_command(RTSTR, "pedit", RTENAME, ename, RTSTR, "y",
	//							RTSTR, "w", RTREAL, dWidth, RTSTR, "", RTNONE);
	//		}
	//	}		
	//	ads_relrb(pRbEnt);
	//}
	//ads_ssfree(ssname);
//

}




