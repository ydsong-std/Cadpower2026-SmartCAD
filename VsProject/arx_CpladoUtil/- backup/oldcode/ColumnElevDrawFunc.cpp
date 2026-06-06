// made by lado

#include "StdAfx.h"
#include "StdArx.h"
#include "Resource.h"
#include <math.h>
#include "postToDb.h"
#include "ColumnElevDlg.h"

#ifndef	_LADO_DEBUG_
#include "CpCoVariable.h"
#endif

void ColumnElevDrawFunc()
{
	ads_printf("\n>> 입면 원기둥 그리기 (Column Elevation Draw)...");

	double dRadius, dAngleI, dAngleA, dAngleB;
	bool bBorder;

	{// 설정값 초기화... - 추후에 이 값들을 미리 저장된 값으로 setting해주자.
		dRadius = 100.0;
		dAngleI = PI/18.0;
		dAngleA = 0;
		dAngleB = PI;
		bBorder = true;

#ifndef	_LADO_DEBUG_
		CpCoVariable varRadius("ColumnElevDraw\\Radius", false);
		if (varRadius.Type() != CpCoVariable::VTNONE) dRadius = (double)varRadius;
		CpCoVariable varAngleI("ColumnElevDraw\\AngleI", false);
		if (varAngleI.Type() != CpCoVariable::VTNONE) dAngleI = (double)varAngleI;
		CpCoVariable varAngleA("ColumnElevDraw\\AngleA", false);
		if (varAngleA.Type() != CpCoVariable::VTNONE) dAngleA = (double)varAngleA;
		CpCoVariable varAngleB("ColumnElevDraw\\AngleB", false);
		if (varAngleB.Type() != CpCoVariable::VTNONE) dAngleB = (double)varAngleB;
		CpCoVariable varBorder("ColumnElevDraw\\Border", false);
		if (varBorder.Type() != CpCoVariable::VTNONE) bBorder = (int)varBorder;
#endif
	}

	{
		char szR[16], szI[16], szA[16], szB[16];
		ads_rtos(dRadius, -1, -1, szR);
		ads_angtos(dAngleI, -1, -1, szI);
		ads_angtos(dAngleA, -1, -1, szA);
		ads_angtos(dAngleB, -1, -1, szB);
		ads_printf("\n>> 현재 설정: 반지름(r) = %s, 사이각(I) = %s, 시작각(A) = %s, 종료각(B) = %s, 양 끝선 그리기 = %s",
					szR, szI, szA, szB, (bBorder?"On":"Off"));
	}

	ads_point pt_base;
	int rc;

	while (1) {
		ads_initget(1, "Dialog");
		rc = ads_getpoint(NULL, "\n>> 기준점 지정 또는 [대화상자(D)]: ", pt_base);
		if (rc == RTKWORD) {
			//CTemporaryResourceOverride useThisDllResource; // for R14...
			CAcModuleResourceOverride useThisDllResource; // for R15...

			CColumnElevDlg dlg;
			dlg.m_dRadius = dRadius;
			dlg.m_dAngleI = dAngleI;
			dlg.m_dAngleA = dAngleA;
			dlg.m_dAngleB = dAngleB;
			dlg.m_bBorder = bBorder;

			if (dlg.DoModal() != IDOK) continue;

			dRadius = dlg.m_dRadius;
			dAngleI = dlg.m_dAngleI;
			dAngleA = dlg.m_dAngleA;
			dAngleB = dlg.m_dAngleB;
			bBorder = dlg.m_bBorder;

#ifndef	_LADO_DEBUG_
			CpCoVariable varRadius("ColumnElevDraw\\Radius", false);
			varRadius = dRadius;
			CpCoVariable varAngleI("ColumnElevDraw\\AngleI", false);
			varAngleI = dAngleI;
			CpCoVariable varAngleA("ColumnElevDraw\\AngleA", false);
			varAngleA = dAngleA;
			CpCoVariable varAngleB("ColumnElevDraw\\AngleB", false);
			varAngleB = dAngleB;
			CpCoVariable varBorder("ColumnElevDraw\\Border", false);
			varBorder = (int)bBorder;
#endif
		}
		else if (rc != RTNORM) return;
		else break;
	}

	char prompt[256], buf[64];
	double dHeight;//, dThickness;

	{
#ifdef	_LADO_DEBUG_
		static double sdHeight = 3500.0;
#else
		double sdHeight = 3500.0;

		CpCoVariable varHeight("ColumnElevDraw\\Height", false);
		if (varHeight.Type() != CpCoVariable::VTNONE) sdHeight = (double)varHeight;
#endif

		ads_rtos(sdHeight, -1, -1, buf);
		sprintf(prompt, ">> 높이 <%s>: ", buf);

		ads_initget(0, NULL);
		rc = ads_getdist(pt_base, prompt, &dHeight);
		if (rc == RTNONE) dHeight = sdHeight;
		else if (rc != RTNORM) return;

		sdHeight = dHeight;

#ifndef	_LADO_DEBUG_
		varHeight = sdHeight;
#endif
	}
	/*{
		static sdThickness = 600.0;
		ads_rtos(sdThickness, -1, -1, buf);
		sprintf(prompt, ">> 두께 <%s>: ", buf);

		ads_initget(0, NULL);
		rc = ads_getdist(pt_base, prompt, &dHeight);
		if (rc == RTNONE) dHeight = sdHeight;
		else if (rc != RTNORM) return;
	}*/

	// 그리기...
	AcGePoint3d ptStart = asPnt3d(pt_base);
	AcGePoint3d ptEnd = ptStart + AcGeVector3d(0, dHeight, 0);

	if (bBorder) { // Border 그리기...
		AcDbLine *pLine1 = new AcDbLine(ptStart, ptEnd);
		if (postToDb(pLine1) != Acad::eOk) delete pLine1;

		double dDist = dRadius * cos(dAngleA) - dRadius * cos(dAngleB); // 어렵다고? 잘 생각해봐..
		AcDbLine *pLine2 = new AcDbLine(ptStart + AcGeVector3d(dDist, 0, 0),
										ptEnd + AcGeVector3d(dDist, 0, 0));
		if (postToDb(pLine2) != Acad::eOk) delete pLine2;
	}

	// 내부 선 그리기...
	int nStart = (int)ceil(dAngleA / dAngleI);
	int nEnd = (int)floor(dAngleB / dAngleI);
	double dOffset = 0.0;

	for (int i=nStart; i<=nEnd; i++) {
		dOffset = dRadius - dRadius * cos(i*dAngleI);
		AcDbLine *pLine = new AcDbLine(ptStart + AcGeVector3d(dOffset, 0, 0),
										ptEnd + AcGeVector3d(dOffset, 0, 0));
		if (postToDb(pLine) != Acad::eOk) delete pLine;
	}
}
