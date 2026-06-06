// made by lado

#include "StdAfx.h"
#include "StdArx.h"
#include <math.h>
#include "Resource.h"
#include "TileDrawDlg.h"
//#include "postToDb.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#ifndef	_LADO_DEBUG_
//#include "CpCoVariable.h"
//#endif

bool DrawTile(AcGePoint3d ptFirst,
			  AcGePoint3d ptNext,
			  double dHorzGap,
			  double dVertGap,
			  bool bBoundary,
			  bool bCenAlign,
			  AcDbObjectIdArray &arrRetId
			  );

bool CropFunc(AcDbObjectIdArray arrPrevId);

void TileDrawFunc()
{
	double dHorzGap, dVertGap;
	bool bBoundary, bCenAlign;
	TCHAR szLayerT[64], szLayerB[64];	
	int nColorT, nColorB;

	{// 설정값 초기화... - 추후에 이 값들을 미리 저장된 값으로 setting해주자.
		dHorzGap = 150.0;
		dVertGap = 150.0;
		bBoundary = true;
		bCenAlign = true;

		//szLayerT[0] = '\0';
		_tcscpy(szLayerT, _T("hat"));	
		nColorT = 256;
		//szLayerB[0] = '\0';
		_tcscpy(szLayerT, _T("hat"));	
		nColorB = 256;

#ifndef	_LADO_DEBUG_
		CpCoVariable varHorzGap(_T("TileDraw\\HorzGap"));	
		if (varHorzGap.Type() != CpCoVariable::VTNONE) dHorzGap = (double)varHorzGap;
		CpCoVariable varVertGap(_T("TileDraw\\VertGap"));	
		if (varVertGap.Type() != CpCoVariable::VTNONE) dVertGap = (double)varVertGap;
		CpCoVariable varBoundary(_T("TileDraw\\Boundary"));	
		if (varBoundary.Type() != CpCoVariable::VTNONE) bBoundary = (int)varBoundary;
		CpCoVariable varCenAlign(_T("TileDraw\\CenAlign"));	
		if (varCenAlign.Type() != CpCoVariable::VTNONE) bCenAlign = (int)varCenAlign;

		CpCoVariable varLayerT(_T("TileDraw\\LayerT"));	
		if (varLayerT.Type() != CpCoVariable::VTNONE) _tcscpy(szLayerT, varLayerT);	
		CpCoVariable varColorT(_T("TileDraw\\ColorT"));	
		if (varColorT.Type() != CpCoVariable::VTNONE) nColorT = (int)varColorT;
		CpCoVariable varLayerB(_T("TileDraw\\LayerB"));	
		if (varLayerB.Type() != CpCoVariable::VTNONE) _tcscpy(szLayerB, varLayerB);	
		CpCoVariable varColorB(_T("TileDraw\\ColorB"));	
		if (varColorB.Type() != CpCoVariable::VTNONE) nColorB = (int)varColorB;
#endif
	}

	{
		TCHAR szHorz[16], szVert[16];	
		ads_rtos(dHorzGap, -1, -1, szHorz);
		ads_rtos(dVertGap, -1, -1, szVert);
		ads_printf(_T("\n>> 현재 설정: 가로 간격 = %s, 세로 간격 = %s, 테두리선 = %s, 양쪽 간격 맞추기 = %s"),	
					szHorz, szVert, (bBoundary?_T("0n"):_T("Off")), (bCenAlign?_T("0n"):_T("Off")));	
	}

	ads_point pt_first;
	int rc;

	while (1) {
		ads_initget(1, _T("Dialog"));	
		rc = GetPoint(NULL, _T("\n>> 기준점 지정 또는 [대화상자(D)]: "), pt_first);	
		if (rc == RTKWORD) {
			//CTemporaryResourceOverride useThisDllResource; // for R14...
			CAcModuleResourceOverride useThisDllResource; // for R15...

			CTileDrawDlg dlg;
			dlg.m_dHorzGap = dHorzGap;
			dlg.m_dVertGap = dVertGap;
			dlg.m_bBoundary = bBoundary;
			dlg.m_bCenAlign = bCenAlign;
			dlg.m_strLayerT = szLayerT;
			dlg.m_strLayerB = szLayerB;
			dlg.m_nColorT = nColorT;
			dlg.m_nColorB = nColorB;

			if (dlg.DoModal() != IDOK) continue;

			dHorzGap = dlg.m_dHorzGap;
			dVertGap = dlg.m_dVertGap;
			bBoundary = dlg.m_bBoundary;
			bCenAlign = dlg.m_bCenAlign;
			_tcscpy(szLayerT, dlg.m_strLayerT);	
			_tcscpy(szLayerB, dlg.m_strLayerB);	
			nColorT = dlg.m_nColorT;
			nColorB = dlg.m_nColorB;

#ifndef	_LADO_DEBUG_
			CpCoVariable varHorzGap(_T("TileDraw\\HorzGap"));	
			varHorzGap = dHorzGap;
			CpCoVariable varVertGap(_T("TileDraw\\VertGap"));	
			varVertGap = dVertGap;
			CpCoVariable varBoundary(_T("TileDraw\\Boundary"));	
			varBoundary = (int)bBoundary;
			CpCoVariable varCenAlign(_T("TileDraw\\CenAlign"));	
			varCenAlign = (int)bCenAlign;

			CpCoVariable varLayerT(_T("TileDraw\\LayerT"));	
			varLayerT = szLayerT;
			CpCoVariable varColorT(_T("TileDraw\\ColorT"));	
			varColorT = nColorT;
			CpCoVariable varLayerB(_T("TileDraw\\LayerB"));	
			varLayerB = szLayerB;
			CpCoVariable varColorB(_T("TileDraw\\ColorB"));	
			varColorB = nColorB;
#endif
		}
		else if (rc != RTNORM) return;
		else break;
	}

	ads_point pt_next;
	rc = GetCorner(pt_first, _T("\n>> 다음 코너점 지정: "), pt_next);	
	if (rc != RTNORM) return;

	// 그리기...
	AcDbObjectIdArray arrRetId;
	if (!DrawTile(asPnt3d(pt_first), asPnt3d(pt_next), dHorzGap, dVertGap, bBoundary, bCenAlign, arrRetId)) {
		ads_printf(_T(">> [ERROR] 타일 그리기 실패!!"));	
		return;
	}

	// 도면층, 색상 설정...
	for (int i=0; i<arrRetId.length(); i++) {
		AcDbEntity *pEnt;
		if (acdbOpenObject(pEnt, arrRetId[i], AcDb::kForWrite) != Acad::eOk) continue;
		if (bBoundary && i<4) {
			pEnt->setLayer(szLayerB);
			pEnt->setColorIndex(nColorB);
		}
		else {
			pEnt->setLayer(szLayerT);
			pEnt->setColorIndex(nColorT);
		}
		pEnt->close();
	}

	// 잘라내기...
	bool bCrop;
	{
#ifdef	_LADO_DEBUG_
		static bool sbCrop = true;
#else
		bool sbCrop = true;
		
		CpCoVariable varCrop(_T("TileDraw\\Crop"), false);	
		if (varCrop.Type() != CpCoVariable::VTNONE) sbCrop = (int)varCrop;
#endif

		TCHAR prompt[64];	
		TCHAR kword[132];	
		if (sbCrop) _tcscpy(prompt, _T("\n>> 잘라낼 영역을 선택하시겠습니까? [예(Y)/아니오(N)] <예>: "));	
		else _tcscpy(prompt, _T("\n>> 잘라낼 영역을 선택하시겠습니까? [예(Y)/아니오(N)] <아니오>: "));	

		ads_initget(0, _T("Yes No"));	
		rc = ads_getkword(prompt, kword);
		if (rc == RTNONE) _tcscpy(kword, sbCrop ? _T("Yes") : _T("No"));	
		else if (rc != RTNORM) return;

		if (_tcsicmp(kword, _T("Yes"))==0) bCrop = true;	
		else bCrop = false;

		sbCrop = bCrop;

#ifndef	_LADO_DEBUG_
		varCrop = (int)sbCrop;
#endif
	}

	if (bCrop)
		if (!CropFunc(arrRetId))
			ads_alert(_T("Crop Error!!"));	
}

bool DrawTile(AcGePoint3d ptFirst,
			  AcGePoint3d ptNext,
			  double dHorzGap,
			  double dVertGap,
			  bool bBoundary,
			  bool bCenAlign,
			  AcDbObjectIdArray &arrRetId
			  )
{
	double dTemp;
	if (ptFirst.x > ptNext.x) { dTemp = ptFirst.x; ptFirst.x = ptNext.x; ptNext.x = dTemp; }
	if (ptFirst.y > ptNext.y) { dTemp = ptFirst.y; ptFirst.y = ptNext.y; ptNext.y = dTemp; }
	if (ptFirst.z > ptNext.z) { dTemp = ptFirst.z; ptFirst.z = ptNext.z; ptNext.z = dTemp; }

	AcDbObjectId idTemp;

	AcGePoint3dArray arrBasePt;
	arrBasePt.append(ptFirst);
	arrBasePt.append(AcGePoint3d(ptNext.x, ptFirst.y, ptFirst.z));
	arrBasePt.append(ptNext);
	arrBasePt.append(AcGePoint3d(ptFirst.x, ptNext.y, ptFirst.z));

	double dOffsetH = 0.0, dOffsetV = 0.0;
	if (bCenAlign) {
		dOffsetH = fmod(fabs(ptNext.x - ptFirst.x), dHorzGap) * 0.5;
		dOffsetV = fmod(fabs(ptNext.y - ptFirst.y), dVertGap) * 0.5;
	}

	// 1. 그려질 영역의 테두리 객체를 생성한다.
	// 주어진 point array는 닫힌 polyline의 vertex로 간주한다.
	int nCntPt = arrBasePt.length();
	AcDbVoidPtrArray arrBoundary;
	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; i<nCntPt; i++) {
		if (i==nCntPt-1)
			arrBoundary.append((void*)new AcGeLineSeg3d(arrBasePt[i], arrBasePt[0]));
		else arrBoundary.append((void*)new AcGeLineSeg3d(arrBasePt[i], arrBasePt[i+1]));
	}

	int nCntLine = arrBoundary.length();
	if (nCntLine<3) {
		for (i=0; i<nCntLine; i++) delete arrBoundary[i];
		return false;
	}

	if (bBoundary) { // 테두리 그리기...
		for (i=0; i<arrBoundary.length(); i++) {
			AcGeLineSeg3d *pTemp = (AcGeLineSeg3d *)arrBoundary[i];
			AcDbLine *pLine = new AcDbLine(pTemp->startPoint(), pTemp->endPoint());
			if (postToDb(pLine, idTemp) != Acad::eOk) delete pLine;
			else arrRetId.append(idTemp);
		}
	}

	AcGeVector3d vecHorz(dHorzGap, 0, 0);
	AcGeVector3d vecVert(0, dVertGap, 0);
	AcGePoint3d ptBL;

	// 가로줄 그리기...
	ptBL = ptFirst + AcGeVector3d(dOffsetH, dOffsetV, 0);
	while (1) {
		AcGeLine3d lineTemp(ptBL, vecHorz);
		AcGePoint3dArray arrInterPt;
		AcGePoint3d ptInter;
		for (i=0; i<nCntLine; i++) {
			if (lineTemp.intersectWith(*(AcGeLineSeg3d*)arrBoundary[i], ptInter))
				arrInterPt.append(ptInter);
		}

		//if (arrInterPt.length()<1) { ptBL += vecVert; continue; }
		if (arrInterPt.length()<1) break;

		for (i=0; i<arrInterPt.length(); i+=2) {
			AcDbLine *pLine = new AcDbLine(arrInterPt[i], arrInterPt[i+1]);
			if (postToDb(pLine, idTemp) != Acad::eOk) delete pLine;
			else arrRetId.append(idTemp);
		}

		ptBL += vecVert;
	}

	// 세로줄 그리기...
	ptBL = ptFirst + AcGeVector3d(dOffsetH, dOffsetV, 0);
	while (1) {
		AcGeLine3d lineTemp(ptBL, vecVert);
		AcGePoint3dArray arrInterPt;
		AcGePoint3d ptInter;
		for (i=0; i<nCntLine; i++) {
			if (lineTemp.intersectWith(*(AcGeLineSeg3d*)arrBoundary[i], ptInter))
				arrInterPt.append(ptInter);
		}

		//if (arrInterPt.length()<1) { ptBL += vecHorz; continue; }
		if (arrInterPt.length()<1) break;

		for (i=0; i<arrInterPt.length(); i+=2) {
			AcDbLine *pLine = new AcDbLine(arrInterPt[i], arrInterPt[i+1]);
			if (postToDb(pLine, idTemp) != Acad::eOk) delete pLine;
			else arrRetId.append(idTemp);
		}

		ptBL += vecHorz;
	}

	// delete boundary lines...
	for (i=0; i<nCntLine; i++) delete arrBoundary[i];

	return true;
}
