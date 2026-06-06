// made by lado

#include "StdAfx.h"
#include "StdArx.h"
#include "Resource.h"
#include "Offset2SideDlg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "postToDb.h"
//#include "AcadColor.h"                            
//
//#ifndef	_LADO_DEBUG_
//#include "CpCoVariable.h"
//#endif

bool Offset2SideSub(AcDbObjectIdArray arrObjId, double dDist, AcDbObjectIdArray& arrRetId);

void Offset2SideFunc()
{
	int rt;

	bool bSetMode;
	TCHAR szLayer[64];	
	TCHAR szLType[64];	
	int nColor;
	{ // 설정값 초기화...
		bSetMode = false;
		szLayer[0] = _T('\0'); // 이렇게 하면 dlg에서 알아서 현재 도면층을 찾는다.	
		szLType[0] = _T('\0'); // 이렇게 하면 dlg에서 알아서 현재 선유형을 찾는다.	
		nColor = 256; // by layer

#ifndef	_LADO_DEBUG_
		CpCoVariable varSetMode(_T("Offset2Side\\SetMode"), false);	
		if (varSetMode.Type() != CpCoVariable::VTNONE) bSetMode = (int)varSetMode;
		if (bSetMode) {
			CpCoVariable varLayer(_T("Offset2Side\\Layer"), false);	
			if (varLayer.Type() != CpCoVariable::VTNONE) _tcscpy(szLayer, varLayer);	
			CpCoVariable varLType(_T("Offset2Side\\LType"), false);	
			if (varLType.Type() != CpCoVariable::VTNONE) _tcscpy(szLType, varLType);	
			CpCoVariable varColor(_T("Offset2Side\\Color"), false);	
			if (varColor.Type() != CpCoVariable::VTNONE) nColor = (int)varColor;
		}
#endif
	}

	if (!bSetMode) ads_printf(_T("\n>> 현재 설정: 도면 환경 설정을 따름"));	
	else ads_printf(_T("\n>> 현재 설정: 도면층 = %s, 선종류 = %s, 색상 = %s"),	
					szLayer, szLType, AcadColorText(nColor, TRUE));

	ads_name ssname;
	struct resbuf *pRbF = ads_buildlist(
							-4, _T("<OR"),	
							RTDXF0, _T("LINE"),	
							RTDXF0, _T("ARC"),	
							RTDXF0, _T("CIRCLE"),	
							RTDXF0, _T("ELLIPSE"),	
							RTDXF0, _T("POLYLINE"),	
							RTDXF0, _T("LWPOLYLINE"),	
							-4, _T("OR>"),	
							RTNONE);
	rt = ads_ssget(NULL, NULL, NULL, pRbF, ssname);
	ads_relrb(pRbF);
	if (rt != RTNORM) { ads_ssfree(ssname); return; }

	Adesk::Int32 lCount = 0l;
	ads_sslength(ssname, (Adesk::Int32*)&lCount);

	ads_name ename;
	AcDbObjectId idObj;
	AcDbObjectIdArray arrObjId;
	for (long i=0l; i<lCount; i++) {
		if (ads_ssname(ssname, i, ename) != RTNORM) continue;

		if (acdbGetObjectId(idObj, ename) != Acad::eOk) continue;

		arrObjId.append(idObj);
	}

	ads_ssfree(ssname);

	TCHAR prompt[64];	
	TCHAR buf[32];	
	struct resbuf rb;

	ads_getvar(_T("OFFSETDIST"), &rb);	
	if (rb.resval.rreal < 0.0)
		rb.resval.rreal = 1.0;

	double dDist = rb.resval.rreal, dTotalDist = 0.0;
	while (1) {
		ads_rtos(rb.resval.rreal, -1, -1, buf);
		_stprintf(prompt, _T("\n>> offset 거리 입력 또는 [대화상자(D)] <%s>: "), buf);	

		ads_initget(0, _T("Dialog"));	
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
			_tcscpy(szLayer, dlg.m_strLayer);	
			_tcscpy(szLType, dlg.m_strLType);	
			nColor = dlg.m_nColor;

#ifndef	_LADO_DEBUG_
			CpCoVariable varSetMode(_T("Offset2Side\\SetMode"), false);	
			varSetMode = (int)bSetMode;
			if (bSetMode) {
				CpCoVariable varLayer(_T("Offset2Side\\Layer"), false);	
				if (szLayer[0]) varLayer = szLayer;
				CpCoVariable varLType(_T("Offset2Side\\LType"), false);	
				if (szLType[0]) varLType = szLType;
				CpCoVariable varColor(_T("Offset2Side\\Color"), false);	
				varColor = nColor;
			}
#endif
			continue;
		}
		//else if (rt == RTNONE) { dDist = rb.resval.rreal; break; }
		else if (rt == RTNONE) dDist = rb.resval.rreal;
		//else if (rt != RTNORM) return;
		else if (rt != RTNORM) break;
	//	else break;

		AcDbObjectIdArray arrRetId;
		dTotalDist += dDist;
		//Offset2SideSub(arrObjId, dDist, arrRetId);
		Offset2SideSub(arrObjId, dTotalDist, arrRetId);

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
	}

	ads_setvar(_T("OFFSETDIST"), &rb);	
}

bool Offset2SideSub(AcDbObjectIdArray arrObjId, double dDist, AcDbObjectIdArray& arrRetId)
{
	int nCount = arrObjId.length();
	if (nCount < 1) return false;

	AcDbObjectId idTemp;
	AcDbCurve *pCurve;
	for (int i=0; i<nCount; i++) {
		if (acdbOpenObject(pCurve, arrObjId[i], AcDb::kForRead) != Acad::eOk) continue;

		AcDbVoidPtrArray arrCurvePos, arrCurveNeg;
		pCurve->getOffsetCurves(dDist, arrCurvePos);
		pCurve->getOffsetCurves(-dDist, arrCurveNeg);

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

	return true;
}
