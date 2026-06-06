// made by lado

#include "StdAfx.h"
#include "StdArx.h"
#include "Resource.h"
#include "RubbleSymbolDlg.h"
#include <math.h>


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadColor.h"
//#include "postToDb.h"
//
//#ifndef	_LADO_DEBUG_
//#include "CpCoVariable.h"
//#endif

bool DrawRubble(AcGePoint3dArray arrPnt,
				double dThickness,
				TCHAR cType,	
				double dAngle,
				double dGap,
				AcDbObjectIdArray &arrRetId
				);
bool DrawOblique(AcGePoint3d ptBase,
				 AcGeVector3d vecDir,
				 double dHeight,
				 double dAngle,
				 bool bMirror,
				 AcDbObjectIdArray &arrRetId
				 );

void RubbleSymbolDrawFunc()
{
	TCHAR cType;	
	double dAngle, dGap;
	TCHAR szLayer[64];	
	int nColor;

	{// 설정값 초기화... - 추후에 이 값들을 미리 저장된 값으로 setting해주자.
		struct resbuf rbLayer;
		ads_getvar(_T("CLAYER"), &rbLayer);	

		cType = _T('A');	
		dAngle = PI/3;
		dGap = 100;
		_tcscpy(szLayer, rbLayer.resval.rstring);	
		nColor = 256;

		free(rbLayer.resval.rstring);

#ifndef	_LADO_DEBUG_
		CpCoVariable varType(_T("RubbleSymgbolDraw\\Type"), false);	
		if (varType.Type() != CpCoVariable::VTNONE) cType = (int)varType;
		CpCoVariable varAngle(_T("RubbleSymgbolDraw\\Angle"), false);	
		if (varAngle.Type() != CpCoVariable::VTNONE) dAngle = (double)varAngle;
		CpCoVariable varGap(_T("RubbleSymgbolDraw\\Gap"), false);	
		if (varGap.Type() != CpCoVariable::VTNONE) dGap = (double)varGap;
		CpCoVariable varLayer(_T("RubbleSymgbolDraw\\Layer"), false);	
		if (varLayer.Type() != CpCoVariable::VTNONE) _tcscpy(szLayer, varLayer);	
		CpCoVariable varColor(_T("RubbleSymgbolDraw\\Color"), false);	
		if (varColor.Type() != CpCoVariable::VTNONE) nColor = (int)varColor;
#endif
	}

	{
		TCHAR szAngle[16], szGap[16];	
		ads_angtos(dAngle, -1, -1, szAngle);
		ads_rtos(dGap, -1, -1, szGap);
		ads_printf(_T("\n>> 현재 설정: 잡석 유형 = %c, 잡석 각도 = %s, 간격 = %s, 도면층 = %s, 색상 = %s"),	
					cType, szAngle, szGap, szLayer, AcadColorText(nColor, TRUE));
	}

	ads_point pt_first;
	int rc;

	while (1) {
		ads_initget(1, _T("Dialog"));	
		rc = GetPoint(NULL, _T("\n>> 시작점 지정 또는 [대화상자(D)]: "), pt_first);	
		if (rc == RTKWORD) {
			//CTemporaryResourceOverride useThisDllResource; // for R14...
			CAcModuleResourceOverride useThisDllResource; // for R15...

			CRubbleSymbolDlg dlg;
			dlg.m_nType = (cType==_T('A')?0:1);	
			//dlg.m_nAngle = (dAngle==PI/3?0:1);
			dlg.m_nAngle = (dAngle>1.0?0:1);
			dlg.m_dGap = dGap;
			dlg.m_strLayer = szLayer;
			dlg.m_nColor = nColor;

			if (dlg.DoModal() != IDOK) continue;

			cType = (dlg.m_nType==0?_T('A'):_T('B'));	
			dAngle = PI/(dlg.m_nAngle==0?3.0:4.0);
			dGap = dlg.m_dGap;
			_tcscpy(szLayer, dlg.m_strLayer);	
			nColor = dlg.m_nColor;

#ifndef	_LADO_DEBUG_
			CpCoVariable varType(_T("RubbleSymgbolDraw\\Type"), false);	
			varType = (int)cType;
			CpCoVariable varAngle(_T("RubbleSymgbolDraw\\Angle"), false);	
			varAngle = dAngle;
			CpCoVariable varGap(_T("RubbleSymgbolDraw\\Gap"), false);	
			varGap = dGap;
			CpCoVariable varLayer(_T("RubbleSymgbolDraw\\Layer"), false);	
			if (szLayer[0]) varLayer = szLayer;
			CpCoVariable varColor(_T("RubbleSymgbolDraw\\Color"), false);	
			varColor = nColor;
#endif
		}
		else if (rc != RTNORM) return;
		else break;
	}

	TCHAR prompt[256];	
	double dThickness;

	{// 설정값 초기화...
#ifdef	_LADO_DEBUG_
		static double sdThickness = 100.0;
#else
		double sdThickness = 100.0;
		
		CpCoVariable varThickness(_T("RubbleSymgbolDraw\\Thickness"), false);	
		if (varThickness.Type() != CpCoVariable::VTNONE) sdThickness = (double)varThickness;
#endif
		
		TCHAR buf[16];	
		ads_rtos(sdThickness, -1, -1, buf);
		_stprintf(prompt, _T("\n>> 두께 <%s>: "), buf);	

		ads_initget(0, NULL);
		rc = GetDist(pt_first, prompt, &dThickness);
		if (rc == RTNONE) 
			dThickness = sdThickness;
		else 
			if (rc != RTNORM) return;

//-- by iknow... 2007.5.2 --// dThickness 값 보정..
		//if (dThickness > 500)
		//{
		//	acutPrintf(_T("\n>> 두께 값이 커 100으로 보정됩니다. : (%d)"), dThickness);
		//	dThickness = 100;
		//}

		sdThickness = dThickness;

#ifndef	_LADO_DEBUG_
		varThickness = sdThickness;
#endif
	}

	AcGePoint3dArray arrPnt;
	arrPnt.append(asPnt3d(pt_first));

	ads_point pt_next;
	while (1) {
		rc = GetPoint(pt_first, _T(">> 다음점 지정: "), pt_next);	
		if (rc == RTCAN) { ads_redraw(NULL, 1); return; }
		else if (rc != RTNORM) break;

		arrPnt.append(asPnt3d(pt_next));
		ads_grdraw(pt_first, pt_next, -1, 0);

		ads_point_set(pt_next, pt_first);
	}

	// 그리기...
	AcDbObjectIdArray arrRetId;
	if (!DrawRubble(arrPnt, dThickness, cType, dAngle, dGap, arrRetId)) {
		ads_printf(_T(">> [ERROR] 잡석다짐 그리기에 실패하였습니다!!"));	
		ads_redraw(NULL, 1);
		return;
	}

	// 도면층, 색상 설정...
	for (int i=0; i<arrRetId.length(); i++) {
		AcDbEntity *pEnt;
		if (acdbOpenObject(pEnt, arrRetId[i], AcDb::kForWrite) != Acad::eOk) continue;
		pEnt->setLayer(szLayer);
		pEnt->setColorIndex(nColor);
		pEnt->close();
	}

	ads_redraw(NULL, 1);
}

bool DrawRubble(AcGePoint3dArray arrPnt,
				double dThickness,
				TCHAR cType,	
				double dAngle,
				double dGap,
				AcDbObjectIdArray &arrRetId
				)
{
	int nCnt = arrPnt.length();
	if (nCnt<2) return false;

	int i;
	AcDbObjectId idTemp;
	AcGeVector3d vecDir;
	AcGeVector3dArray arrVec;

	// draw outline...
	AcDbPolyline *pPline = new AcDbPolyline(nCnt);
	AcGePlane plan;
	for (i=0; i<nCnt-1; i++) {
		vecDir = (arrPnt[i+1] - arrPnt[i]).normal();
		arrVec.append(vecDir);

		pPline->addVertexAt(i, arrPnt[i].convert2d(plan));
	}
	pPline->addVertexAt(nCnt-1, arrPnt[nCnt-1].convert2d(plan));
	pPline->setElevation(arrPnt[0].z);

	AcDbVoidPtrArray arrCurve;
	pPline->getOffsetCurves(dThickness, arrCurve);

	if (postToDb(pPline, idTemp) != Acad::eOk) { delete pPline; return false; }
	else arrRetId.append(idTemp);

	for (i=0; i<arrCurve.length(); i++) {
		if (postToDb((AcDbCurve*)(arrCurve[i]), idTemp) != Acad::eOk)
		{ delete arrCurve[i]; break; }
		else arrRetId.append(idTemp);
	}

	AcGePoint3d ptTemp;
	ptTemp = arrPnt.first() - arrVec.first().perpVector()*dThickness;
	AcDbLine *pLine1 = new AcDbLine(arrPnt.first(), ptTemp);
	if (postToDb(pLine1, idTemp) != Acad::eOk) { delete pLine1; return false; }
	else arrRetId.append(idTemp);

	ptTemp = arrPnt.last() - arrVec.last().perpVector()*dThickness;
	AcDbLine *pLine2 = new AcDbLine(arrPnt.last(), ptTemp);
	if (postToDb(pLine2, idTemp) != Acad::eOk) { delete pLine2; return false; }
	else arrRetId.append(idTemp);

	// draw oblique things...
	AcGeVector3d vecNormal(0.0, 0.0, 1.0);
	for (i=0; i<nCnt-1; i++) {
		double dDist = arrPnt[i+1].distanceTo(arrPnt[i]);
		if (dDist<dGap) continue;

		bool bSkipFirst = false, bSkipLast = false;
		double dAngTemp;
		if (i>0) {
			dAngTemp = arrVec[i-1].angleTo(arrVec[i], -vecNormal);
			if (dAngTemp < PI) bSkipFirst = true;
		}
		if (i<nCnt-2) {
			dAngTemp = arrVec[i].angleTo(arrVec[i+1], -vecNormal);
			if (dAngTemp < PI) bSkipLast = true;
		}

		int nCntObli = (int)floor(dDist/dGap);
		for (int j=1; j<=nCntObli; j++) {
			bool bMirror = false;
			if ((cType == _T('B')) && (j%2 == 0)) bMirror = true;	

			// 꺽어지는 각이 180도보다 작은 경우 앞뒤로 하나씩 안그려준다.
			if (bSkipFirst && j==1) continue;
			if (bSkipLast && j==nCntObli) continue;

			DrawOblique(arrPnt[i] + arrVec[i]*(dGap*j), arrVec[i], dThickness, dAngle, bMirror, arrRetId);
		}
	}

	return true;
}

bool DrawOblique(AcGePoint3d ptBase,
				 AcGeVector3d vecDir,
				 double dHeight,
				 double dAngle,
				 bool bMirror,
				 AcDbObjectIdArray &arrRetId
				 )
{
	vecDir.normalize();

	AcDbObjectId idTemp;
	AcDbObjectIdArray arrIds;
	AcGeVector3d vecPerp = vecDir.perpVector();
	AcGeVector3d vecNormal(0.0, 0.0, 1.0);

	// draw main oblique line...
	//AcGeVector3d vec1 = vecDir.rotateBy(dAngle-PI, vecNormal).normal(); // rotateBy() 함수가 vector자신을 바꾸는 것 같다.
	double dLength1;
	AcGeVector3d vec1 = vecDir;
	vec1.rotateBy(dAngle-PI, vecNormal).normalize();
	
	if(dAngle == 0) dLength1 = 0;
	else dLength1 = dHeight / sin(dAngle);
	AcGePoint3d ptEnd = ptBase + vec1*dLength1;

	AcDbLine *pLine1 = new AcDbLine(ptBase, ptEnd);
	if (postToDb(pLine1, idTemp) != Acad::eOk) { delete pLine1; return false; }
	else arrIds.append(idTemp);

	// draw aid lines...
	double dOffset = dHeight*0.25; // 이 값이 aid line의 크기를 결정한다.
	AcDbLine *pLine2 = new AcDbLine(ptBase - vecDir*dOffset, ptBase + vec1*dOffset);
	if (postToDb(pLine2, idTemp) != Acad::eOk) { delete pLine2; return false; }
	else arrIds.append(idTemp);

	AcDbLine *pLine3 = new AcDbLine(ptEnd + vecDir*dOffset, ptEnd - vec1*dOffset);
	if (postToDb(pLine3, idTemp) != Acad::eOk) { delete pLine3; return false; }
	else arrIds.append(idTemp);

	if (bMirror) {
		AcGeMatrix3d matMirror;
		AcGeLine3d lineAxis((ptEnd + ptBase.asVector())*0.5, vecPerp);
		matMirror.setToMirroring(lineAxis);

		for (int i=0; i<arrIds.length(); i++) {
			AcDbEntity *pEnt;
			if (acdbOpenObject(pEnt, arrIds[i], AcDb::kForWrite) != Acad::eOk) continue;
			pEnt->transformBy(matMirror);
			pEnt->close();
		}
	}

	arrRetId.append(arrIds);
	return true;
}
