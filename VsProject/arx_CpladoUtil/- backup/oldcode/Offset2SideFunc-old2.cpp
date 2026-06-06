// made by lado

#include "StdAfx.h"
#include "StdArx.h"
#include "Resource.h"
#include "Offset2SideDlg.h"
#include "postToDb.h"
#include "AcadColor.h"

#ifndef	_LADO_DEBUG_
#include "CpCoVariable.h"
#endif

void Offset2SideFunc()
{
	ads_printf("\n>> 양방향 Offset (Offset Both Side)...");

	int rt;

	bool bSetMode;
	char szLayer[64];
	char szLType[64];
	int nColor;
	{ // 설정값 초기화...
		bSetMode = false;
		szLayer[0] = '\0'; // 이렇게 하면 dlg에서 알아서 현재 도면층을 찾는다.
		szLType[0] = '\0'; // 이렇게 하면 dlg에서 알아서 현재 선유형을 찾는다.
		nColor = 256; // by layer

#ifndef	_LADO_DEBUG_
		CpCoVariable varSetMode("Offset2Side\\SetMode", false);
		if (varSetMode.Type() != CpCoVariable::VTNONE) bSetMode = (int)varSetMode;
		if (bSetMode) {
			CpCoVariable varLayer("Offset2Side\\Layer", false);
			if (varLayer.Type() != CpCoVariable::VTNONE) strcpy(szLayer, varLayer);
			CpCoVariable varLType("Offset2Side\\LType", false);
			if (varLType.Type() != CpCoVariable::VTNONE) strcpy(szLType, varLType);
			CpCoVariable varColor("Offset2Side\\Color", false);
			if (varColor.Type() != CpCoVariable::VTNONE) nColor = (int)varColor;
		}
#endif
	}

	if (!bSetMode) ads_printf("\n>> 현재 설정: 도면 환경 설정을 따름");
	else ads_printf("\n>> 현재 설정: 도면층 = %s, 선종류 = %s, 색상 = %s",
					szLayer, szLType, AcadColorText(nColor, TRUE));

	char prompt[64];
	char buf[32];
	struct resbuf rb;

	ads_getvar("OFFSETDIST", &rb);
	if (rb.resval.rreal < 0.0)
		rb.resval.rreal = 1.0;
	ads_rtos(rb.resval.rreal, -1, -1, buf);
	sprintf(prompt, "\n>> offset 거리 입력 또는 [대화상자(D)] <%s>: ", buf);

	double dDist = rb.resval.rreal;
	while (1) {
		ads_initget(0, "Dialog");
		rt = ads_getreal(prompt, &dDist);
		if (rt == RTKWORD) {
			//CTemporaryResourceOverride useThisDllResource; // for R14...
			CAcModuleResourceOverride useThisDllResource; // for R15...

			COffset2SideDlg dlg;
			dlg.m_bSetMode = bSetMode;
			dlg.m_strLayer = szLayer;
			dlg.m_strLType = szLType;
			dlg.m_nColor = nColor;

			if (dlg.DoModal() != IDOK) continue;

			bSetMode = (bool)dlg.m_bSetMode;
			strcpy(szLayer, dlg.m_strLayer);
			strcpy(szLType, dlg.m_strLType);
			nColor = dlg.m_nColor;

#ifndef	_LADO_DEBUG_
			CpCoVariable varSetMode("Offset2Side\\SetMode", false);
			varSetMode = (int)bSetMode;
			if (bSetMode) {
				CpCoVariable varLayer("Offset2Side\\Layer", false);
				if (szLayer[0]) varLayer = szLayer;
				CpCoVariable varLType("Offset2Side\\LType", false);
				if (szLType[0]) varLType = szLType;
				CpCoVariable varColor("Offset2Side\\Color", false);
				varColor = nColor;
			}
#endif
		}
		else if (rt == RTNONE) { dDist = rb.resval.rreal; break; }
		else if (rt != RTNORM) return;
		else break;
	}

	ads_name ssname;
	struct resbuf *pRbF = ads_buildlist(
							-4, "<OR",
							RTDXF0, "LINE",
							RTDXF0, "ARC",
							RTDXF0, "CIRCLE",
							RTDXF0, "ELLIPSE",
							RTDXF0, "POLYLINE",
							RTDXF0, "LWPOLYLINE",
							-4, "OR>", 
							RTNONE);
	rt = ads_ssget(NULL, NULL, NULL, pRbF, ssname);
	ads_relrb(pRbF);
	if (rt != RTNORM) { ads_ssfree(ssname); return; }

	long lCount = 0l;
	ads_sslength(ssname, &lCount);

	ads_name ename;
	AcDbObjectId idObj;
	AcDbCurve *pCurve;
	AcDbObjectId idTemp;
	AcDbObjectIdArray arrRetId;
	for (long i=0l; i<lCount; i++) {
		if (ads_ssname(ssname, i, ename) != RTNORM) continue;

		if (acdbGetObjectId(idObj, ename) != Acad::eOk) continue;

		if (acdbOpenObject(pCurve, idObj, AcDb::kForRead) != Acad::eOk) continue;

		AcDbVoidPtrArray arrCurvePos, arrCurveNeg;
		pCurve->getOffsetCurves(dTemp, arrCurvePos);
		pCurve->getOffsetCurves(-dTemp, arrCurveNeg);
		pCurve->close();

		int j;
		for (j=0; j<arrCurvePos.length(); j++)
			if (postToDb((AcDbCurve*)(arrCurvePos[j]), idTemp) != Acad::eOk)
				delete arrCurvePos[j];
			else arrRetId.append(idTemp);

		for (j=0; j<arrCurveNeg.length(); j++)
			if (postToDb((AcDbCurve*)(arrCurveNeg[j]), idTemp) != Acad::eOk)
				delete arrCurveNeg[j];
			else arrRetId.append(idTemp);
	}

	ads_ssfree(ssname);

	if (bSetMode) { // 도면층, 색상 설정...
		for (int i=0; i<arrRetId.length(); i++) {
			AcDbEntity *pEnt;
			if (acdbOpenObject(pEnt, arrRetId[i], AcDb::kForWrite) != Acad::eOk)
				continue;

			pEnt->setLayer(szLayer);
			pEnt->setLinetype(szLType);
			pEnt->setColorIndex(nColor);

			pEnt->close();
		}
	}

	rb.resval.rreal = dDist;
	ads_setvar("OFFSETDIST", &rb);
}
