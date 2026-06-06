// made by lado

#include "StdAfx.h"
#include "StdArx.h"
#include "Resource.h"
#include "GroundSymbolDlg.h"
#include <math.h>


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "acadcolor.h"
//#include "postToDb.h"
//
//#ifndef	_LADO_DEBUG_
//#include "CpCoVariable.h"
//#endif


bool DrawGround(AcGePoint3dArray arrPnt,
				double dThickness,
				TCHAR cType,	
				double dGap,
				AcDbObjectIdArray &arrRetId
				);

void GroundSymbolDrawFunc()
{
	TCHAR cType;	
	double dGap;
	TCHAR szLayer[64];	
	int nColor;

	{// 설정값 초기화... - 추후에 이 값들을 미리 저장된 값으로 setting해주자.
		struct resbuf rbLayer;
		ads_getvar(_T("CLAYER"), &rbLayer);	

		cType = _T('A');	
		dGap = 100;
		_tcscpy(szLayer, rbLayer.resval.rstring);	
		nColor = 256;

		free(rbLayer.resval.rstring);

#ifndef	_LADO_DEBUG_
		CpCoVariable varType(_T("GroundSymgbolDraw\\Type"), false);	
		if (varType.Type() != CpCoVariable::VTNONE) cType = (int)varType;
		CpCoVariable varGap(_T("GroundSymgbolDraw\\Gap"), false);	
		if (varGap.Type() != CpCoVariable::VTNONE) dGap = (double)varGap;
		CpCoVariable varLayer(_T("GroundSymgbolDraw\\Layer"), false);	
		if (varLayer.Type() != CpCoVariable::VTNONE) _tcscpy(szLayer, varLayer);	
		CpCoVariable varColor(_T("GroundSymgbolDraw\\Color"), false);	
		if (varColor.Type() != CpCoVariable::VTNONE) nColor = (int)varColor;
#endif
	}

	{
		TCHAR szGap[16];	
		ads_rtos(dGap, -1, -1, szGap);
		ads_printf(_T("\n>> 현재 설정: 지반 유형 = %c, 간격 = %s, 도면층 = %s, 색상 = %s"),	
					cType, szGap, szLayer, AcadColorText(nColor, TRUE));
	}

	ads_point pt_first;
	int rc;

	while (1) {
		ads_initget(1, _T("Dialog"));	
		rc = GetPoint(NULL, _T("\n>> 시작점 지정 또는 [대화상자(D)]: "), pt_first);	
		if (rc == RTKWORD) {
			//CTemporaryResourceOverride useThisDllResource; // for R14...
			CAcModuleResourceOverride useThisDllResource; // for R15...

			CGroundSymbolDlg dlg;
			dlg.m_nAngle = (cType==_T('A')?0:1);	
			dlg.m_dGap = dGap;
			dlg.m_strLayer = szLayer;
			dlg.m_nColor = nColor;

			if (dlg.DoModal() != IDOK) continue;

			cType = (dlg.m_nAngle==0?_T('A'):_T('B'));	
			dGap = dlg.m_dGap;
			_tcscpy(szLayer, dlg.m_strLayer);	
			nColor = dlg.m_nColor;

#ifndef	_LADO_DEBUG_
			CpCoVariable varType(_T("GroundSymgbolDraw\\Type"), false);	
			varType = (int)cType;
			CpCoVariable varGap(_T("GroundSymgbolDraw\\Gap"), false);	
			varGap = dGap;
			CpCoVariable varLayer(_T("GroundSymgbolDraw\\Layer"), false);	
			if (szLayer[0]) varLayer = szLayer;
			CpCoVariable varColor(_T("GroundSymgbolDraw\\Color"), false);	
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
		
		CpCoVariable varThickness(_T("GroundSymgbolDraw\\Thickness"), false);	
		if (varThickness.Type() != CpCoVariable::VTNONE) sdThickness = (double)varThickness;
#endif

		TCHAR buf[16];	
		ads_rtos(sdThickness, -1, -1, buf);
		_stprintf(prompt, _T(">> 두께 <%s>: "), buf);	

		ads_initget(0, NULL);
		rc = GetDist(pt_first, prompt, &dThickness);
		if (rc == RTNONE) 
			dThickness = sdThickness;
		else 
			if (rc != RTNORM) return;
        //-- by iknow... 2007.5.2 --// dThickness 값 보정..
        //[20121126]JGKang_사용자 요청으로 두께 제한값 해제... 제한이 500으로 걸려있는 이유를 확인하지 못함...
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
	if (!DrawGround(arrPnt, dThickness, cType, dGap, arrRetId)) {
		ads_printf(_T(">> [ERROR] 지반 그리기에 실패하였습니다!!"));	
		ads_redraw(NULL, 1);
		return;
	}

	//도면층, 색상 설정...
	for (int i=0; i<arrRetId.length(); i++) {
		AcDbEntity *pEnt;
		if (acdbOpenObject(pEnt, arrRetId[i], AcDb::kForWrite) != Acad::eOk) continue;
		pEnt->setLayer(szLayer);
		pEnt->setColorIndex(nColor);
		pEnt->close();
	}

	ads_redraw(NULL, 1);
}

bool DrawGroundA(AcGePoint3dArray arrPnt,
				double dThickness,
				double dGap,
				AcDbObjectIdArray &arrRetId
				);
bool DrawGroundB(AcGePoint3dArray arrPnt,
				double dThickness,
				double dGap,
				AcDbObjectIdArray &arrRetId
				);
bool DrawUnit(AcGePoint3d ptBase,
			  AcGeVector3d vecDir,
			  AcGeVector3d vecPerp,
			  double dHeight,
			  int nDivid,
			  AcDbObjectIdArray &arrRetId
			  );
bool CropEntity(AcDbObjectIdArray arrCurveId,
				AcGePoint3dArray arrCropPt,
				bool bCropIn,
				AcDbObjectIdArray &arrRetId
				);

bool DrawGround(AcGePoint3dArray arrPnt,
				double dThickness,
				TCHAR cType,	
				double dGap,
				AcDbObjectIdArray &arrRetId
				)
{
	bool bRet = false;
	switch (cType) {
	case _T('A'): bRet = DrawGroundA(arrPnt, dThickness, dGap, arrRetId); break;	
	case _T('B'): bRet = DrawGroundB(arrPnt, dThickness, dGap, arrRetId); break;	
	}

	return bRet;
}

// vec1, vec2는 단위 벡터라 가정..
AcGeVector3d genDivVector(AcGeVector3d vec1, AcGeVector3d vec2, AcGeVector3d vecNormal, double dLength)
{
	AcGeVector3d vecRet(0, 0, 0);

	if (vec1 == vec2) {
		vecRet = vec2;
		vecRet.rotateBy(PI*1.5, vecNormal);
		vecRet *= dLength;
	}
	else {
		vecRet = (vec1 - vec2).normal();
		double dAngle = vec2.angleTo(-vec1, vecNormal);
		if (dAngle>PI) vecRet.negate();
		vecRet *= dLength / sin(dAngle*0.5);
	}

	return vecRet;
}

bool DrawGroundA(AcGePoint3dArray arrPnt,
				double dThickness,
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
	AcGePlane plan;
	for (i=0; i<nCnt-1; i++) {
		vecDir = (arrPnt[i+1] - arrPnt[i]).normal();
		arrVec.append(vecDir);
		AcDbLine *pLine = new AcDbLine(arrPnt[i], arrPnt[i+1]);
		if (postToDb(pLine, idTemp) != Acad::eOk)
			delete pLine;
		else
			arrRetId.append(idTemp);
	}

	// draw ground...
	AcGeVector3d vecNormal(0.0, 0.0, 1.0);
	for (i=0; i<nCnt-1; i++) {
		double dDist = arrPnt[i+1].distanceTo(arrPnt[i]);
	//	if (dDist<dGap) continue;

		// 한 줄씩 그린다. (앞뒤로 넉넉하게..)
		AcDbObjectIdArray arrIds;
		AcGeVector3d vecPerp = arrVec[i];
		vecPerp.rotateBy(-PI/2, vecNormal).normalize();
		AcGeVector3d vec[2];
		vec[0] = arrVec[i].normal();
		vec[1] = arrVec[i].normal();
		vec[1].rotateBy(-PI/2, vecNormal).normalize();

		int nCntPerp = (int)ceil(dThickness/dGap);
		int nCntDir = (int)ceil(dDist/dGap);
		AcGePoint3d pt0 = arrPnt[i] - arrVec[i]*(dGap*nCntPerp);

		for (int j=0; j<nCntPerp; j++) {
			AcGePoint3d pt1 = pt0 + vecPerp*(dGap*j);
			for (int k=0; k<nCntDir+2*nCntPerp; k++) {
				AcGePoint3d pt2 = pt1 + arrVec[i]*(dGap*k);

				if ((j+k)%2) DrawUnit(pt2, vec[1], vec[0], dGap, 4, arrIds);
				else DrawUnit(pt2, vec[0], vec[1], dGap, 4, arrIds);
			}
		}

		// 한 줄의 outline을 잡아 그 outline으로 crop한다.
		AcGeVector3d vecNext = -arrVec[i].perpVector()*dThickness;
		AcGeVector3d vecPrev = -arrVec[i].perpVector()*dThickness;
		//if (i>0) vecPrev = arrVec[i-1]*dThickness - arrVec[i]*dThickness;
		if (i>0) vecPrev = genDivVector(arrVec[i-1], arrVec[i], vecNormal, dThickness);
		//if (i<nCnt-2) vecNext = arrVec[i]*dThickness - arrVec[i+1]*dThickness;
		if (i<nCnt-2) vecNext = genDivVector(arrVec[i], arrVec[i+1], vecNormal, dThickness);

		AcGePoint3dArray arrCropPt;
		arrCropPt.append(arrPnt[i]);
		arrCropPt.append(arrPnt[i+1]);
		arrCropPt.append(arrPnt[i+1] + vecNext);
		arrCropPt.append(arrPnt[i] + vecPrev);

		/*{ // for debug...
			AcGePlane plan;
			AcDbPolyline *pPlCrop = new AcDbPolyline(arrCropPt.length());
			for (int z=0; z<arrCropPt.length(); z++)
				pPlCrop->addVertexAt(z, arrCropPt[z].convert2d(plan));
			pPlCrop->setClosed(Adesk::kTrue);
			pPlCrop->setElevation(arrCropPt[0].z);
			if (postToDb(pPlCrop) != Acad::eOk) delete pPlCrop;
		}*/

		AcDbObjectIdArray arrIdTemp;
		CropEntity(arrIds, arrCropPt, true, arrIdTemp);
		arrRetId.append(arrIdTemp);
	}

	return true;
}

bool DrawGroundB(AcGePoint3dArray arrPnt,
				double dThickness,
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
	AcGePlane plan;
	for (i=0; i<nCnt-1; i++) {
		vecDir = (arrPnt[i+1] - arrPnt[i]).normal();
		arrVec.append(vecDir);

		AcDbLine *pLine = new AcDbLine(arrPnt[i], arrPnt[i+1]);
		if (postToDb(pLine, idTemp) != Acad::eOk) delete pLine;
		else arrRetId.append(idTemp);
	}

	// draw ground...
	ads_printf(_T("\n>> Under Construction..."));	
//	dGap *= pow(2, 0.5); // important...

	AcGeVector3d vecNormal(0.0, 0.0, 1.0);
	for (i=0; i<nCnt-1; i++) {
		double dDist = arrPnt[i+1].distanceTo(arrPnt[i]);
	//	if (dDist<dGap) continue;

		// 한 줄씩 그린다. (앞뒤로 넉넉하게..)
		AcDbObjectIdArray arrIds;
		AcGeVector3d vecPerp = arrVec[i];
		vecPerp.rotateBy(-PI/2, vecNormal).normalize();
		AcGeVector3d vec[2];
		vec[0] = arrVec[i].normal();
		vec[0].rotateBy(-PI/4, vecNormal).normalize();
		vec[1] = arrVec[i].normal();
		vec[1].rotateBy(PI/4, vecNormal).normalize();

		int nCntPerp = (int)ceil(dThickness/dGap/pow(2, 0.5) + 0.5);
		int nCntDir = (int)ceil(dDist/dGap/pow(2, 0.5));
		AcGePoint3d pt0 = arrPnt[i] - arrVec[i]*(dGap*pow(2, 0.5)*nCntPerp);

		for (int j=0; j<nCntPerp; j++) {
			AcGePoint3d pt1 = pt0 + vecPerp*(dGap*pow(2, 0.5)*j);
			for (int k=0; k<nCntDir+2*nCntPerp; k++) {
				AcGePoint3d pt2 = pt1 + arrVec[i]*(dGap*pow(2, 0.5)*k);

				DrawUnit(pt2, vec[0], vec[1], dGap, 4, arrIds);
				DrawUnit(pt2, -vec[1], vec[0], dGap, 4, arrIds);
			}
		}

		// 한 줄의 outline을 잡아 그 outline으로 crop한다.
		AcGeVector3d vecNext = -arrVec[i].perpVector()*dThickness;
		AcGeVector3d vecPrev = -arrVec[i].perpVector()*dThickness;
		//if (i>0) vecPrev = arrVec[i-1]*dThickness - arrVec[i]*dThickness;
		if (i>0) vecPrev = genDivVector(arrVec[i-1], arrVec[i], vecNormal, dThickness);
		//if (i<nCnt-2) vecNext = arrVec[i]*dThickness - arrVec[i+1]*dThickness;
		if (i<nCnt-2) vecNext = genDivVector(arrVec[i], arrVec[i+1], vecNormal, dThickness);

		AcGePoint3dArray arrCropPt;
		arrCropPt.append(arrPnt[i]);
		arrCropPt.append(arrPnt[i+1]);
		arrCropPt.append(arrPnt[i+1] + vecNext);
		arrCropPt.append(arrPnt[i] + vecPrev);

		/*{ // for debug...
			AcGePlane plan;
			AcDbPolyline *pPlCrop = new AcDbPolyline(arrCropPt.length());
			for (int z=0; z<arrCropPt.length(); z++)
				pPlCrop->addVertexAt(z, arrCropPt[z].convert2d(plan));
			pPlCrop->setClosed(Adesk::kTrue);
			pPlCrop->setElevation(arrCropPt[0].z);
			if (postToDb(pPlCrop) != Acad::eOk) delete pPlCrop;
		}*/

		AcDbObjectIdArray arrIdTemp;
		CropEntity(arrIds, arrCropPt, true, arrIdTemp);
		arrRetId.append(arrIdTemp);
	}

	return true;
}

bool DrawUnit(AcGePoint3d ptBase,
			  AcGeVector3d vecDir,
			  AcGeVector3d vecPerp,
			  double dHeight,
			  int nDivid,
			  AcDbObjectIdArray &arrRetId
			  )
{
	vecDir.normalize();

	AcDbObjectId idTemp;
	AcDbObjectIdArray arrIds;
//	AcGeVector3d vecPerp = vecDir.perpVector();
	AcGeVector3d vecNormal(0.0, 0.0, 1.0);

	double dOffset = dHeight/nDivid;
	AcGePoint3d ptStart, ptEnd;
	for (int i=0; i<=nDivid; i++) {
		ptStart = ptBase + vecPerp*dOffset*i;
		ptEnd = ptBase + vecDir*dHeight + vecPerp*dOffset*i;

		AcDbLine *pLine = new AcDbLine(ptStart, ptEnd);
		if (postToDb(pLine, idTemp) != Acad::eOk) delete pLine;
		else arrIds.append(idTemp);
	}

	arrRetId.append(arrIds);
	return true;
}
