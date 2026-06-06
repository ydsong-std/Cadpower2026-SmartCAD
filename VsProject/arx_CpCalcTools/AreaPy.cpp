#include "stdafx.h"
#include "AreaPyDlg.h"
#include "textStyle.h"


//#include "postToDb.h"	//-- by iknow... 2006.5.4 --//

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "swLock.h"
//#include "isActiveCmd.h"

#include <AcExtensionModule.h>
//#include "resourcehelper.h"


//////////////AreaPy Variable//////////////////
//
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

CAreaPyDlg AreaPyDlg(CWnd::FromHandle(adsw_acadMainWnd()));
/*int M2 = 2, PY = 2;
//명령어 상태에서 모두 수행하는 루인임.
void CallAreaPy()
{
	char key[3];
	int status;
	while (1) {
		ads_initget(0, _T("1 2 3"));
		ads_printf("\nCurrent Precision M2=%d, PY=%d", M2, PY);
		int status = ads_getkword("\n<Select Point(1)>/Select Pline(2)/Precision(3): ", key);
		if (status == RTNONE) {
			strcpy(key, "1");
			status = RTNORM;
		}
		if (status != RTNORM) return;
		if (key[0] == '3') { //정밀도 설정
			ads_printf("\nM2 <%d> = ", M2);
			int tmp;
			status = ads_getint(NULL, &tmp);
			if (status == RTCAN) continue;
			if (status == RTNORM) M2 = tmp;
			ads_printf("\nPY <%d> = ", PY);
			status = ads_getint(NULL, &tmp);
			if (status == RTNORM) PY = tmp;
			continue;
		}
		break;
	} 
	ads_point pt;
	double AREA;
	if (key[0] == '1') { //Select Point
		AcDbPolyline *pLine = new AcDbPolyline;
		status = ads_getpoint(NULL, "\n위치: ", pt);
		if (status != RTNORM) {
			delete pLine;
			return;
		}
		pLine->addVertexAt(pLine->numVerts(), asPnt2d(pt));
		while (1) {
			status = ads_getpoint(NULL, "\n다음 위치: ", pt);
			if (status == RTCAN) {
				delete pLine;
				return;
			}
			if (status != RTNORM) { //Auto Closing
				pLine->setClosed(TRUE);
				break;
			} else pLine->addVertexAt(pLine->numVerts(), asPnt2d(pt));
		}
		status = pLine->getArea(AREA);		
		delete pLine;
		if (status != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> fail to AcDbPolyline::getArea()..<Point>"));	
			return;
		}
	} else if (key[0] == _T('2')) { //select polyline	
		ads_name ename;
		AcDbEntity *pEnt;
		AcDbObjectId objId;
		while (1) {
			status = ads_entsel(_T("\nSelect Polyline : "), ename, pt);	
			if (status == RTCAN) return;
			if (status != RTNORM) continue;
			acdbGetObjectId(objId, ename);
			status = acdbOpenObject(pEnt, objId, AcDb::kForRead);
			if (status != Acad::eOk) return;
			if (pEnt->isKindOf(AcDbPolyline::desc())) break;
			ads_printf(_T("\nInvalid Entity..."));	
			pEnt->close();
		}
		AcDbPolyline *pPoly;
		pPoly = AcDbPolyline::cast(pEnt);
		status = pPoly->getArea(AREA);		
		pPoly->close();
		if (status != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> fail to AcDbPolyline::getArea()..<Polyline>"));	
			return;
		}
	}
	ads_printf(_T("\nAREA = %lf"), AREA);	
	CString Format;
	Format.Format(_T("%%.%df"), M2);	
	CString Data;
	Data.Format(Format, AREA / 1000000);
	ads_printf(_T("\n면적(M2) : %s"), Data);	
	//평 = 면적 * 스케일 / 1.0e+06 / 3.3058
	double vPy = AREA / 1000000 / 3.3058;
	Format.Format(_T("%%.%df"), PY);	
	Data.Format(Format, vPy);
	ads_printf(_T("\n면적(Py) : %s"), Data);	
}*/

//bpt : 좌상단점
AcDbObjectId MakeText(ads_point bpt, CString text, CString style, 
					  double height, TCHAR LN[256], int LC)	
{
	AcDbText *pText=NULL;
	AcDbObjectId objId;
	objId = getTextStyleId(style);
	pText = new AcDbText(asPnt3d(bpt),
					text,
					objId,
					height);
	pText->setHorizontalMode(AcDb::kTextLeft); 
	pText->setVerticalMode(AcDb::kTextTop); 
	pText->setAlignmentPoint(asPnt3d(bpt));
	pText->setLayer(LN);
	pText->setColorIndex(LC);
	
	postToDb(pText, objId);

	return objId;
}

void CallAreaPy()
{
	UINT Precision = acdbCurDwg()->luprec();
	AreaPyDlg.SetPrecision(Precision);
	
	CAcModuleResourceOverride thisResource;
	//		CTemporaryResourceOverride thisResource;
 	if (AreaPyDlg.DoModal() != IDOK) return;

//-- by iknow... 2003.04.21 --//
	AcGePoint3d pnt;
	int status = GetPoint(NULL, _T("\n위치 : "), asDblArray(pnt));	
	if (status != RTNORM) return;

	CString strM2, strPY, strM1;
	strM2 = AreaPyDlg.m_Title_M2 + AreaPyDlg.m_M2_Value;
	strPY = AreaPyDlg.m_Title_Py + AreaPyDlg.m_Py_Value;
	strM1 = AreaPyDlg.m_Title_M1 + AreaPyDlg.m_M1_Value;

	CString string;
	AcGeVector3d vec(0,-(AreaPyDlg.m_dTextHeight*3),0);
	if (AreaPyDlg.m_M2Check)
	{
		string = AreaPyDlg.m_Title_M2 + AreaPyDlg.m_M2_Value;
		MakeText(asDblArray(pnt), string, AreaPyDlg.m_strTextStyle, AreaPyDlg.m_dTextHeight,
		AreaPyDlg.m_strTextLayer.GetBuffer(0), AreaPyDlg.m_TextColorIndex);
		pnt += vec;
	}
	if (AreaPyDlg.m_PYCheck)
	{
		string = AreaPyDlg.m_Title_Py + AreaPyDlg.m_Py_Value;
		MakeText(asDblArray(pnt), string, AreaPyDlg.m_strTextStyle, AreaPyDlg.m_dTextHeight,
		AreaPyDlg.m_strTextLayer.GetBuffer(0), AreaPyDlg.m_TextColorIndex);
		pnt += vec;
	}
	if (AreaPyDlg.m_M1Check)
	{
		string = AreaPyDlg.m_Title_M1 + AreaPyDlg.m_M1_Value;
		MakeText(asDblArray(pnt), string, AreaPyDlg.m_strTextStyle, AreaPyDlg.m_dTextHeight,
		AreaPyDlg.m_strTextLayer.GetBuffer(0), AreaPyDlg.m_TextColorIndex);
	}
//	ads_point pt;
//	int status = ads_getpoint(NULL, "\n위치 : ", pt);
//	if (status != RTNORM) return;
//	CString strM2, strPY;
//	strM2 = AreaPyDlg.m_Title_M2 + AreaPyDlg.m_M2_Value;
//	strPY = AreaPyDlg.m_Title_Py + AreaPyDlg.m_Py_Value;
//	MakeText(pt, strM2, AreaPyDlg.m_strTextStyle, AreaPyDlg.m_dTextHeight,
//		AreaPyDlg.m_strTextLayer.GetBuffer(0), AreaPyDlg.m_TextColorIndex);
//	ads_polar(pt, 3.141592 * 270.0 / 180.0, AreaPyDlg.m_dTextHeight * 3, pt);
//	MakeText(pt, strPY, AreaPyDlg.m_strTextStyle, AreaPyDlg.m_dTextHeight,
//		AreaPyDlg.m_strTextLayer.GetBuffer(0), AreaPyDlg.m_TextColorIndex);

}
