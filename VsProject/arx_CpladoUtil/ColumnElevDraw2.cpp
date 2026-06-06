// made by lado
// 이런 쓰레기같은 기능을 내 손으로 만들다니, 정말 수치스럽다.

#include "StdAfx.h"
#include "StdArx.h"
#include "Resource.h"
#include "ColumnElev2Dlg.h"



//-- by iknow... 2004.12.13 --//	refactoring...
//#include "postToDb.h"
//#ifndef	_LADO_DEBUG_
//#include "CpCoVariable.h"
//#endif

void ColumnElevDraw2Func()
{
	int nType;
	double dInitValue, dIncValue;
	bool bBorder;

	{// 설정값 초기화...
		nType = 1;
		dInitValue = 0.02;
		dIncValue = 0.5;
		bBorder = true;

#ifndef	_LADO_DEBUG_
		CpCoVariable varType(_T("ColumnElevDraw\\Type"), false);	
		if (varType.Type() != CpCoVariable::VTNONE) nType = (int)varType;
		CpCoVariable varInitValue(_T("ColumnElevDraw\\InitValue"), false);	
		if (varInitValue.Type() != CpCoVariable::VTNONE) dInitValue = (double)varInitValue;
		CpCoVariable varIncValue(_T("ColumnElevDraw\\IncValue"), false);	
		if (varIncValue.Type() != CpCoVariable::VTNONE) dIncValue = (double)varIncValue;
		CpCoVariable varBorder(_T("ColumnElevDraw\\Border"), false);	
		if (varBorder.Type() != CpCoVariable::VTNONE) bBorder = (int)varBorder;
#endif
	}

//-- by iknow... 2004.07.29 --//
	if (dInitValue==0||dInitValue>=1.0)		dInitValue = 0.02;
	if (dIncValue==0)						dIncValue = 0.5;

	{
		TCHAR cType, szInit[16], szInc[16];	
		switch (nType) {
		case 1: cType = _T('A'); break;	
		case 2: cType = _T('B'); break;	
		case 3: cType = _T('C'); break;	
		}
//-- by iknow... 2005.12.20 --// luprec 가 0 인경우 사용안돼는 버그 수정.. 십진 소수3자리로 고정
		ads_rtos(dInitValue, 2, 3, szInit);
		ads_rtos(dIncValue, 2, 3, szInc);
		//ads_rtos(dInitValue, -1, -1, szInit);
		//ads_rtos(dIncValue, -1, -1, szInc);
//
		ads_printf(_T("\n>> 현재 설정: 유형 = %c, 초기값 = %s, 증감값 = %s, 양 끝선 = %s"),	
					cType, szInit, szInc, (bBorder?_T("On"):_T("Off")));	
	}

	ads_point pt_base;
	int rc;

	while (1) {
//-- by iknow... 2005.12.20 --//  스페이스 입력으로 엔터... 
		ads_initget(0, _T("Dialog"));	
		rc = GetPoint(NULL, _T("\n>> 기준점 지정 또는 [대화상자(D)]: "), pt_base);	
		if (rc == RTKWORD || rc == RTNONE) {
		//ads_initget(1, "Dialog");
		//rc = ads_getpoint(NULL, "\n>> 기준점 지정 또는 [대화상자(D)]: ", pt_base);
		//if (rc == RTKWORD) {
//
			//CTemporaryResourceOverride useThisDllResource; // for R14...
			CAcModuleResourceOverride useThisDllResource; // for R15...

			CColumnElev2Dlg dlg;
			dlg.m_nType = nType-1;
			dlg.m_dInitValue = dInitValue;
			dlg.m_dIncValue = dIncValue;
			dlg.m_bBorder = bBorder;

			if (dlg.DoModal() != IDOK) continue;

			nType = dlg.m_nType+1;
			dInitValue = dlg.m_dInitValue;
			dIncValue = dlg.m_dIncValue;
			bBorder = dlg.m_bBorder;

#ifndef	_LADO_DEBUG_
			CpCoVariable varType(_T("ColumnElevDraw\\Type"), false);	
			varType = nType;
			CpCoVariable varInitValue(_T("ColumnElevDraw\\InitValue"), false);	
			varInitValue = dInitValue;
			CpCoVariable varIncValue(_T("ColumnElevDraw\\IncValue"), false);	
			varIncValue = dIncValue;
			CpCoVariable varBorder(_T("ColumnElevDraw\\Border"), false);	
			varBorder = (int)bBorder;
#endif
		}
		else if (rc != RTNORM) return;
		else break;
	}

	ads_point pt_next;
	rc = GetPoint(pt_base, _T("\n>> 너비점 지정: "), pt_next);
	if (rc != RTNORM) return;

	ads_point pt_height;
	//double dHeight;
	rc = GetPoint(pt_base, _T("\n>> 높이점 지정: "), pt_height);	
	//rc = ads_getdist(pt_base, "\n>> 높이점 지정: ", &dHeight);
	if (rc != RTNORM) return;

	if (dInitValue>=1.0) return;

	// 그리기...
	AcGePoint3d ptBase = asPnt3d(pt_base), ptNext = asPnt3d(pt_next), ptHeight = asPnt3d(pt_height);
	double dWidth = ptBase.distanceTo(ptNext);
	AcGeVector3d vecDir = ptHeight - ptBase, vecWidth = (ptNext - ptBase).normal();
	double dDist = dWidth*dInitValue, dTotalDist = 0.0;
	AcGePoint3d ptStart = ptBase, ptEnd = ptHeight;

	AcDbLine *pLine;

	if (bBorder) {
		pLine = new AcDbLine(ptBase, ptHeight);
		if (postToDb(pLine) != Acad::eOk) delete pLine;

		pLine = new AcDbLine(ptNext, ptNext + vecDir);
		if (postToDb(pLine) != Acad::eOk) delete pLine;
	}

	if (nType == 1) {
	//	pLine = new AcDbLine(ptStart, ptEnd);
	//	if (postToDb(pLine) != Acad::eOk) delete pLine;

		while ((dTotalDist += dDist) < dWidth/2) {
			ptStart += vecWidth*dDist;
			ptEnd = ptStart + vecDir;

			pLine = new AcDbLine(ptStart, ptEnd);
			if (postToDb(pLine) != Acad::eOk) delete pLine;

			dDist *= (1+dIncValue);
		}

		if (dWidth/2 - dTotalDist + dDist > dDist / (1+dIncValue)) {
			pLine = new AcDbLine(ptBase + vecWidth*dWidth*0.5, ptHeight + vecWidth*dWidth*0.5);
			if (postToDb(pLine) != Acad::eOk) delete pLine;
		}

		dTotalDist = 0;
		dDist = dWidth*dInitValue;
		ptStart = ptNext;
		ptEnd = ptStart + vecDir;

	//	pLine = new AcDbLine(ptStart, ptEnd);
	//	if (postToDb(pLine) != Acad::eOk) delete pLine;

		while ((dTotalDist += dDist) < dWidth/2) {
			ptStart -= vecWidth*dDist;
			ptEnd = ptStart + vecDir;

			pLine = new AcDbLine(ptStart, ptEnd);
			if (postToDb(pLine) != Acad::eOk) delete pLine;

			dDist *= (1+dIncValue);
		}
	}
	else if (nType == 2) {
	//	pLine = new AcDbLine(ptStart, ptEnd);
	//	if (postToDb(pLine) != Acad::eOk) delete pLine;

		while ((dTotalDist += dDist) < dWidth) {
			ptStart += vecWidth*dDist;
			ptEnd = ptStart + vecDir;

			pLine = new AcDbLine(ptStart, ptEnd);
			if (postToDb(pLine) != Acad::eOk) delete pLine;

			dDist *= (1+dIncValue);
		}
	}
	else if (nType == 3) {
		ptStart = ptNext;
		ptEnd = ptStart + vecDir;

	//	pLine = new AcDbLine(ptStart, ptEnd);
	//	if (postToDb(pLine) != Acad::eOk) delete pLine;

		while ((dTotalDist += dDist) < dWidth) {
			ptStart -= vecWidth*dDist;
			ptEnd = ptStart + vecDir;

			pLine = new AcDbLine(ptStart, ptEnd);
			if (postToDb(pLine) != Acad::eOk) delete pLine;

			dDist *= (1+dIncValue);
		}
	}
}
