#include "stdafx.h"
#include "stdarx.h"
#include "BlockFunc.h"
#include "WallOpenData.h"
#include "LibFunc.h"
//#include "DragEntity.h"
//#include "textStyle.h"
//#include <afxtempl.h>
#include <math.h>
//#include "xData.h"
//#include "block.h"
#include "ImportFunc.h"
#include "CallDlgFunc.h"
#include "BlockJig.h"
#include "DIBFunc.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpCoVariable.h"

//-- by iknow... 2006.4.17 --//
//#include "postToDb.h"


/*------------------------------------------------------------------------------*/
//심볼 삽입하기
double MARGIN=100, HMARGIN=100, VMARGIN=100;  //여백
double GAP=100, HGAP=100, VGAP=100;		//심볼 사이의 간격
int NUMBER=1, HNUMBER=1, VNUMBER=1;  //심볼 갯수
int ALIGN = 1; //중앙 정렬

//주어진 레이어와 칼라를 설정한다.
void LastEntityUpdate(TCHAR LN[256], int LC)
{
	ads_name ename;
	ads_entlast(ename);
	AcDbObjectId objId;
	if (acdbGetObjectId(objId, ename) != Acad::eOk) return;
	AcDbEntity *pEnt=NULL;
	if (acdbOpenObject(pEnt, objId, AcDb::kForWrite) != Acad::eOk) return;
	pEnt->setLayer(LN);
	pEnt->setColorIndex(LC);
	pEnt->close();
}

// 상대 좌표점 정보로 변환시킨다. - by lado
void TransformPoint(const TCHAR* RelPoint, ads_point pt)
{
	if (RelPoint == NULL || _tcslen(RelPoint) < 1) return;

	TCHAR *temp;
	if (RelPoint[0] == _T('@')) temp = _tcsdup(RelPoint+1);
	else {
		temp = _tcsdup(RelPoint);
		pt[0] = 0.0; pt[1] = 0.0; pt[2] = 0.0;
	}

	if (_tcschr(temp, _T('<'))) {
		double dDist, dAngle, dZ;
		TCHAR *pos = _tcstok(temp, _T("<"));
		dDist = _tstof(pos);

		pos = _tcstok(NULL, _T(","));
		if (pos) ads_angtof(pos, 0, &dAngle);

		pos = _tcstok(NULL, _T(","));
		if (pos) dZ = _tstof(pos);
		else dZ = 0.0;

		ads_polar(pt, dAngle, dDist, pt);
		pt[2] += dZ;
	}
	else if (_tcschr(temp, _T(','))) {
		double dX, dY, dZ;
		TCHAR *pos = _tcstok(temp, _T(","));
		dX = _tstof(pos);

		pos = _tcstok(NULL, _T(","));
		if (pos) dY = _tstof(pos);

		pos = _tcstok(NULL, _T(","));
		if (pos) dZ = _tstof(pos);
		else dZ = 0.0;

		pt[0] += dX; pt[1] += dY; pt[2] += dZ;
	}

	free(temp);
}

//
////----------------------------------------------------------------
//// ObjectId에 해당하는 객체를 Open하여 AcDbObject로 리턴한다.
////----------------------------------------------------------------
//AcDbObject* rg_OpenObject(AcDbObjectId entID, BOOL bWritable, BOOL openErased)
//{
//	AcDbObject*	pObj;
//	AcDb::OpenMode openMode = (bWritable ? AcDb::kForWrite : AcDb::kForRead);
//
//	if (acdbOpenObject(pObj, entID, openMode) != Acad::eOk)
//		return NULL;
//	return pObj;
//}
//
//bool GetBlockExtents(AcDbObjectId objId, double & dWidth, double & dHeight)
//{
//	AcDbObject* pObj = rg_OpenObject(objId, false, false);
//	if (pObj == NULL) return false;
//
//	if (pObj->isKindOf(AcDbBlockTableRecord::desc()))
//	{
//		AcDbBlockTableRecordIterator* pIter;
//		AcDbBlockTableRecord* pBlkTR = AcDbBlockTableRecord::cast(pObj);
//
//		::OutputDebugString(L"사이즈 추출해보자");
//
//		AcDbExtents bds;
//		if (Acad::eOk == pBlkTR->getGeomExtents(bds))
//		{
//			::OutputDebugString(L"사이즈 확인");
//			dHeight = fabs(bds.maxPoint().y - bds.minPoint().x);
//			dWidth = fabs(bds.maxPoint().x - bds.minPoint().x);
//			pObj->close();
//		}
//	}
//
//	return true;
//}
//
//HBITMAP GetBlockBitmap(AcDbObjectId objId)
//{
//	HBITMAP hBitmap = NULL;
//	AcDbObject* pObj = rg_OpenObject(objId, false, false);
//	if (pObj == NULL) return NULL;
//
//	if (pObj->isKindOf(AcDbBlockTableRecord::desc()))
//	{
//		AcDbBlockTableRecordIterator* pIter;
//		AcDbBlockTableRecord* pBlkTR = AcDbBlockTableRecord::cast(pObj);
//		if (pBlkTR->hasPreviewIcon())
//		{
//			::OutputDebugString(L"아이콘 있네");
//			AcDbBlockTableRecord::PreviewIcon previewIcon;
//			pBlkTR->getPreviewIcon(previewIcon);
//			HANDLE hDib = readDibFromMemory((LPVOID)previewIcon.asArrayPtr());
//			
//			hBitmap = BitmapFromDib(hDib, NULL);
//
//			if (hDib) ::GlobalFree(hDib);
//		}
//		else
//		{
//			::OutputDebugString(L"아이콘 없네");
//		}
//	}
//
//	return hBitmap;
//}

//-- by iknow... 2003.09.01 --//
//	한번만 넣기.
void SingleInsert(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int LC,
				  BOOL bDirect, double scalex, double scaley, double angle, const TCHAR* RelPoint, ads_point pt, BOOL bScreenScale, BOOL bSingleScale)
{
	AcDbObjectId idBlkDef;
	if (BN[0] != _T('\0')) {
		if (!ImportBlockInDwg(FN, BN, ToName, idBlkDef)) return;
	} else {
		if (!ImportDwgAsBlock(FN, ToName, idBlkDef)) return;
	}

	if (!bDirect) angle = 0;

	TransformPoint(RelPoint, pt);

	//// bitmap 
	//HBITMAP hBitmap = NULL;
	//double dWidth = 0.0;
	//double dHeight = 0.0;
	//{
	//	AcDbObject* pObj = rg_OpenObject(idBlkDef, false, false);
	//	if (pObj == NULL) return;

	//	if (pObj->isKindOf(AcDbBlockTableRecord::desc()))
	//	{
	//		AcDbBlockTableRecord* pBlkTR = AcDbBlockTableRecord::cast(pObj);
	//		if (pBlkTR->hasPreviewIcon())
	//		{
	//			::OutputDebugString(L"아이콘 있네");
	//			AcDbBlockTableRecord::PreviewIcon previewIcon;
	//			pBlkTR->getPreviewIcon(previewIcon);
	//			HANDLE hDib = readDibFromMemory((LPVOID)previewIcon.asArrayPtr());
	//			hBitmap = BitmapFromDib(hDib, NULL);
	//			
	//			if (hDib) ::GlobalFree(hDib);
	//		}
	//		else
	//		{
	//			::OutputDebugString(L"아이콘 없네");
	//		}

	//	}
	//}

	//GetBlockExtents(idBlkDef, dWidth, dHeight);

	//CString strFormat;
	//strFormat.Format(L"이미지랑 사이즈 정보 %d, %f, %f", hBitmap, dWidth, dHeight);
	//::OutputDebugString(strFormat);
	//
	//struct resbuf osmode;
	//ads_getvar(_T("OSMODE"), &osmode);
	//ads_command(RTSTR, _T("OSMODE"), RTSHORT, 0, 1);

	//::OutputDebugString(L"각도 넣기전");

	/*AcGePoint3d ptBase = asPnt3d(pt);
	DragProcess(idBlkDef, ptBase);*/


	//if (hBitmap) {
	//	// 이미지 확보

	//	::DeleteObject(hBitmap);
	//}


	//ads_printf(_T("\n축척 <1>: "));
	//ads_command(RTSTR, _T("scale"), RTSTR, _T("l"), RTSTR, _T(""), RTPOINT, pt, RTSTR, PAUSE, RTNONE);
	
	//if (!bDirect) {
	//	ads_printf(_T("\n각도: "));
	//	ads_command(RTSTR, _T("_insert"), RTSTR, ToName, RTPOINT, pt, 
	//		RTREAL, scalex, RTREAL, scaley, RTSTR, PAUSE, 0);캐드 INSERT 창캐드 INSERT 창
	//} else {
	//	ads_command(RTSTR, _T("_insert"), RTSTR, ToName, RTPOINT, pt, 
	//		RTREAL, scalex, RTREAL, scaley, RTREAL, angle, 0);	
	//}


	//if (!bDirect) {
	//	ads_printf(_T("\n각도: "));

	//	::OutputDebugString(L"각도 처리");

	//	ads_command(RTSTR, _T("_insert"), RTSTR, ToName, RTPOINT, pt,
	//		RTREAL, 1.0, RTREAL, 1.0, RTSTR, PAUSE, 0);
	//}
	//else {
	//	::OutputDebugString(L"직접적용");
	//	ads_command(RTSTR, _T("_insert"), RTSTR, ToName, RTPOINT, pt,
	//		RTREAL, scalex, RTREAL, scaley, RTREAL, angle, 0);
	//}

	::OutputDebugString(ToName);
	 
	if (bDirect) {
		::OutputDebugString(L"직접적용");
		ads_command(RTSTR, _T("_insert"), RTSTR, ToName, RTPOINT, pt,
			RTREAL, scalex, RTREAL, scaley, RTREAL, angle, 0);
	}
	else {
		if (bScreenScale)
		{
			AcBlockJig *pJig = new AcBlockJig(asPnt3d(pt), ToName, false);
			pJig->doIt();
			delete pJig;
		}
		else if (bSingleScale)
		{
			AcBlockJig *pJig = new AcBlockJig(asPnt3d(pt), ToName, true);
			pJig->doIt();
			delete pJig;
		}
		else
		{
			::OutputDebugString(L"각도");
			ads_printf(_T("\n각도: "));
			ads_command(RTSTR, _T("insert"), RTSTR, ToName, RTPOINT, pt,
				RTREAL, scalex, RTREAL, scaley, RTSTR, PAUSE, 0);
		}
	}


	
	LastEntityUpdate(LN, LC);
	
//	ads_setvar(_T("OSMODE"), &osmode); // added by lado
}


//한점 지정을 통한 심볼 삽입
void OnePointInsert(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int LC,
					 BOOL bDirect, double scalex, double scaley, double angle, const TCHAR* RelPoint)
{
	AcDbObjectId idBlkDef;
	if (BN[0] != _T('\0')) {
		if (!ImportBlockInDwg(FN, BN, ToName, idBlkDef)) return;
	} else {
		if (!ImportDwgAsBlock(FN, ToName, idBlkDef)) return;
	}

	ads_point pt;//, rpt;
	int status;
	if (!bDirect) angle = 0;
	while (1) {
		//status = ads_getpoint(NULL, "\n삽입점: ", pt);
		//if (status != RTNORM) break;
		// begin-lado
		if (RelPoint[0] == _T('\0') || RelPoint[0] == _T('@')) {
			status = GetPoint(NULL, _T("\n삽입점: "), pt);
			if (status != RTNORM) break;
		}
		TransformPoint(RelPoint, pt);
		// end-lado

		// begin-lado
		struct resbuf osmode;
		ads_getvar(_T("OSMODE"), &osmode);
		ads_command(RTSTR, _T("OSMODE"), RTSHORT, 0, 0);
		// end-lado

	/*	if (BN[0] != '\0') {
			AcDbObjectId idBlkDef, idBlkRef;
			AcGeScale3d scale(scalex, scaley, 1.0);

			ImportBlockInDwg(FN, BN, ToName, idBlkDef);
			CreateBlockRef(idBlkDef, asPnt3d(pt), idBlkRef, LN, LC, scale);
		} else {
			//InsertBlock(FN, asPnt3d(pt), LN, LC);
			ads_command(RTSTR, "_insert", RTSTR, FN, RTPOINT, pt, 
				RTREAL, scalex, RTREAL, scaley, RTREAL, angle, 0);
			LastEntityUpdate(LN, LC);
		}*/

		//InsertBlock(FN, asPnt3d(pt), LN, LC);
		if (!bDirect) {
			ads_printf(_T("\n각도: "));
			ads_command(RTSTR, _T("_insert"), RTSTR, ToName, RTPOINT, pt, 
				RTREAL, scalex, RTREAL, scaley, RTSTR, PAUSE, 0);
		} else {
			ads_command(RTSTR, _T("_insert"), RTSTR, ToName, RTPOINT, pt, 
				RTREAL, scalex, RTREAL, scaley, RTREAL, angle, 0);	
		}

		LastEntityUpdate(LN, LC);

		ads_setvar(_T("OSMODE"), &osmode); // added by lado

	/*	if (!bDirect) {
			status = ads_getpoint(pt, "\n각도: ", rpt); //LastEntityRotate(pt, rpt);
			if (status == RTNORM) {
				ads_command(RTSTR, "_rotate", RTSTR, "last", RTSTR, "", 
				RTPOINT, pt, 
				RTPOINT, rpt, 0);
			}
		}*/

		if (RelPoint[0] != _T('\0') && RelPoint[0] != _T('@')) break; // added by lado
	}
}

//두점 지정을 통한 심볼 삽입
// 1 단계 : 두 점을 입력 받는다.
// 2 단계 : 심볼간의 간격이나 개수를 입력 받는다.
// 3 단계 : 중앙 배치후 종료
void TwoPointInsert(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int LC,
					 BOOL bDirect, double scalex, double scaley, double angle, const TCHAR* RelPoint)
{
	AcDbObjectId idBlkDef;
	if (BN[0] != _T('\0')) {
		if (!ImportBlockInDwg(FN, BN, ToName, idBlkDef)) return;
	} else {
		if (!ImportDwgAsBlock(FN, ToName, idBlkDef)) return;
	}

	ads_point pt1, pt2;
	int status;
	while (1) {
		TCHAR kwd[10];
		////////////////두점 입력 받기///////////////////////////
		ads_initget(0, _T("A"));
		ads_printf(_T("\n<첫번째 점>/정렬(A)-"));
		switch (ALIGN) {
		case 0 : ads_printf(_T("정렬없음")); break;
		case 1 : ads_printf(_T("중앙정렬")); break;
		case 2 : ads_printf(_T("여백(%.2lf)"), MARGIN); break;
		}
		ads_printf(_T(": "));
		status = GetPoint(NULL, NULL, pt1);
		if (status == RTKWORD && ads_getinput(kwd) == RTNORM) {
			ads_initget(0, _T("C N O"));
			status = ads_getkword(_T("중앙 정렬(C)/정렬 없음(N)/거리 지정(O): "), kwd);
			if (status != RTNORM) continue;
			switch (kwd[0]) {
			case _T('c') : case _T('C') : ALIGN = 1; break;
			case _T('n') : case _T('N') : ALIGN = 0; break;
			case _T('o') : case _T('O') : 
				ALIGN = 2;
				while (1) {
					double margin;
					ads_printf(_T("\n여백<%.2lf>: "), MARGIN);
					status = ads_getreal(NULL, &margin);
					if (status == RTCAN) break;
					if (status == RTNONE) break;
					if (status == RTNORM) {
						MARGIN = margin;
						break;
					}
				} 
			}
			continue;
		}
		if (status != RTNORM) break;
		status = GetPoint(pt1, _T("\n두번째 점: "), pt2);
		if (status != RTCAN && status != RTNORM) continue;

		double dist = ads_distance(pt1, pt2);
		ads_printf(_T("\n----->> 선택 거리:%.4lf"), dist);

		//////////// 간격/갯수 선택하기///////////////////////
		ads_initget(0, _T("D N"));
		status = ads_getkword(_T("\n<간격(D)>/갯수(N): "), kwd);
		switch (status) {
		case RTCAN : continue;
		case RTNORM : break;
		default : _tcscpy(kwd, _T("D")); break;
		}
		double gap;
		int number;
		switch (kwd[0]) {
		case _T('d') : case _T('D') : //간격인 경우
			while (1) {
				ads_printf(_T("\n간격<%.lf>: "), GAP);
				status = ads_getreal(NULL, &gap);
				if (status == RTCAN) break;
				if (status == RTNORM) {
					if (gap <= 0) {
						ads_printf(_T("\n<*WARNING*> Invalid input data."));
						continue;
					}
					GAP = gap;
					break;
				}
				if (status == RTNONE) break;
			} 
			if (status == RTCAN) continue;
			
			NUMBER = (int)(((dist/100) * 100) / GAP);
			if (ALIGN == 1) MARGIN = (dist - GAP*NUMBER)/2;
			NUMBER++;
			break;
		case _T('n') : case _T('N') : //갯수인 경우
			while (1) {
				ads_printf(_T("\n갯수<%d>: "), NUMBER);
				status = ads_getint(NULL, &number);
				if (status == RTCAN) break;
				if (status == RTNORM) {
					if (number <= 0) {
						ads_printf(_T("\n<*WARNING*> Invalid input data."));
						continue;
					}
					NUMBER = number;
					break;
				}
				if (status == RTNONE) break;
			}
			if (status == RTCAN) continue;
			GAP = ((dist/100) * 100)/(NUMBER+1);
			if (ALIGN == 1) MARGIN = (dist - GAP*(NUMBER+1))/2 + GAP;
			break;
		}

		////////삽입하기//////////////////////////////////////
		ads_point ipt;
		if (ALIGN) ads_polar(pt1, ads_angle(pt1, pt2), MARGIN, ipt);
		else ads_point_set(pt1, ipt);
		if (!bDirect) angle = 0;
		for (int i=0; i<NUMBER; i++) {
		/*	if (BN[0] != '\0') {
				AcDbObjectId idBlkDef, idBlkRef;
				AcGeScale3d scale(scalex, scaley, 1.0);

				ImportBlockInDwg(FN, BN, idBlkDef);
				CreateBlockRef(idBlkDef, asPnt3d(ipt), idBlkRef, LN, LC, scale);
			} else {
				//InsertBlock(FN, asPnt3d(ipt), LN, LC);
				ads_command(RTSTR, "_insert", RTSTR, FN, RTPOINT, ipt, 
					RTREAL, scalex, RTREAL, scaley, RTREAL, angle, 0);
				LastEntityUpdate(LN, LC);
			}*/
			
			//InsertBlock(FN, asPnt3d(pt), LN, LC);
			ads_command(RTSTR, _T("_insert"), RTSTR, ToName, RTPOINT, ipt, 
				RTREAL, scalex, RTREAL, scaley, RTREAL, angle, 0);
			LastEntityUpdate(LN, LC);

			if (!bDirect) {
				if (i == 0) { //개체 회전
					ads_point rpt;
					status = GetPoint(ipt, _T("\n각도: "), rpt); //LastEntityRotate(pt, rpt);
					ads_command(RTSTR, _T("_rotate"), RTSTR, _T("last"), RTSTR, _T(""), RTPOINT, ipt, 0);
					if (status == RTNORM) {
						ads_command(RTPOINT, rpt, 0);
						angle = RTD(ads_angle(ipt, rpt));
					} else {
						ads_command(RTREAL, 0.0, 0);
						angle = 0.0;
					}
				} else {
					ads_command(RTSTR, _T("_rotate"), RTSTR, _T("last"), 
							RTSTR, _T(""), RTPOINT, ipt, RTREAL, angle, 0);
				}
			}
			ads_polar(ipt, ads_angle(pt1, pt2), GAP, ipt);
		}
	}
}

//영역 지정을 통한 심볼 삽입
// 1 단계 : 영역을 입력 받는다.
// 2 단계 : 간격이나 개수를 입력 받는다.
// 3 단계 : 중앙 배치후 종료
void WindowInsert(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int LC,
					 BOOL bDirect, double scalex, double scaley, double angle, const TCHAR* RelPoint)
{
	AcDbObjectId idBlkDef;
	if (BN[0] != _T('\0')) {
		if (!ImportBlockInDwg(FN, BN, ToName, idBlkDef)) return;
	} else {
		if (!ImportDwgAsBlock(FN, ToName, idBlkDef)) return;
	}

	ads_point pt1, pt2;
	int status;
	while (1) {
		////////////////두점 입력 받기///////////////////////////
		TCHAR kwd[10];
		ads_initget(0, _T("A"));
		ads_printf(_T("\n<첫번째 코너>/정렬(A)-"));
		switch (ALIGN) {
		case 0 : ads_printf(_T("정렬없음")); break;
		case 1 : ads_printf(_T("중앙정렬")); break;
		case 2 : ads_printf(_T("가로 여백(%.2lf)/세로 여백(%.2lf)"), HMARGIN, VMARGIN); break;
		}
		ads_printf(_T(": "));
		status = GetPoint(NULL, NULL, pt1);
		if (status == RTKWORD && ads_getinput(kwd) == RTNORM) {
			ads_initget(0, _T("C N O"));
			status = ads_getkword(_T("중앙 정렬(C)/정렬 없음(N)/거리 지정(O): "), kwd);
			if (status != RTNORM) continue;
			switch (kwd[0]) {
			case _T('c') : case _T('C') : ALIGN = 1; break;
			case _T('n') : case _T('N') : ALIGN = 0; break;
			case _T('o') : case _T('O') : 
				ALIGN = 2;
				while (1) {
					double margin;
					ads_printf(_T("\n가로 여백<%.2lf>: "), HMARGIN);
					status = ads_getreal(NULL, &margin);
					if (status == RTCAN) break;
					if (status == RTNONE) break;
					if (status == RTNORM) {
						HMARGIN = margin;
						break;
					}
				} 
				if (status == RTCAN) continue; //취소의 경우 새로 시작하도록 한다.
				while (1) {
					double margin;
					ads_printf(_T("\n세로 여백<%.2lf>: "), VMARGIN);
					status = ads_getreal(NULL, &margin);
					if (status == RTCAN) break;
					if (status == RTNONE) break;
					if (status == RTNORM) {
						VMARGIN = margin;
						break;
					}
				} 
				break;
			}
			continue;
		}
		if (status != RTNORM) break;
		status = GetCorner(pt1, _T("\n두번째 코너: "), pt2);
		if (status != RTCAN && status != RTNORM) continue;

		double hDist = fabs(pt1[0] - pt2[0]);
		double vDist = fabs(pt1[1] - pt2[1]);
		ads_printf(_T("\n----->> 선택 영역 가로:%.4lf  세로:%.4lf"), hDist, vDist);

		//////////// 간격/갯수 선택하기///////////////////////
		ads_initget(0, _T("D N"));
		status = ads_getkword(_T("\n<간격(D)>/갯수(N): "), kwd);
		switch (status) {
		case RTCAN : continue;
		case RTNORM : break;
		default : _tcscpy(kwd, _T("D")); break;
		}
		double gap;
		int number;
		switch (kwd[0]) {
		case _T('d') : case _T('D') : //간격인 경우
			//가로 간격을 입력 받는다.
			while (1) {
				ads_printf(_T("\n가로 간격<%.lf>: "), HGAP);
				status = ads_getreal(NULL, &gap);
				if (status == RTCAN) break;
				if (status == RTNONE) break;
				if (status == RTNORM) {
					HGAP = gap;
					break;
				}
			} 
			if (status == RTCAN) continue; //취소의 경우 새로 시작하도록 한다.
			//세로 간격을 입력 받는다.
			while (1) {
				ads_printf(_T("\n세로 간격<%.lf>: "), VGAP);
				status = ads_getreal(NULL, &gap);
				if (status == RTCAN) break;
				if (status == RTNONE) break;
				if (status == RTNORM) {
					VGAP = gap;
					break;
				}
			} 
			if (status == RTCAN) continue;
			HNUMBER = (int)(((hDist/100) * 100) / HGAP);
			if (ALIGN==1) HMARGIN = (hDist - HGAP*HNUMBER)/2;
			HNUMBER++;
			VNUMBER = (int)(((vDist/100) * 100) / VGAP);
			if (ALIGN==1) VMARGIN = (vDist - VGAP*VNUMBER)/2;
			VNUMBER++;
			break;
		case _T('n') : case _T('N') : //갯수인 경우
			while (1) {
				ads_printf(_T("\n행(---) <%d>: "), HNUMBER);
				status = ads_getint(NULL, &number);
				if (status == RTCAN) break;
				if (status == RTNORM) {
					HNUMBER = number;
					break;
				}
				if (status == RTNONE) break;
			}
			if (status == RTCAN) continue;
			while (1) {
				ads_printf(_T("\n열(|||) <%d>: "), VNUMBER);
				status = ads_getint(NULL, &number);
				if (status == RTCAN) break;
				if (status == RTNORM) {
					VNUMBER = number;
					break;
				}
				if (status == RTNONE) break;
			}
			if (status == RTCAN) continue;
			HGAP = ((hDist/100) * 100)/(HNUMBER+1);
			if (ALIGN == 1) HMARGIN = (hDist - HGAP*(HNUMBER+1))/2 + HGAP;
			VGAP = ((vDist/100) * 100)/(VNUMBER+1);
			if (ALIGN == 1) VMARGIN = (vDist - VGAP*(VNUMBER+1))/2 + VGAP;
			break;
		}

		////////삽입하기//////////////////////////////////////
		ads_point hipt, vipt;
		ads_point x1; //pt1을 기준으로 X 축 방향의 값
		ads_point y1; //pt1을 기준으로 Y 축 방향의 값
		x1[0] = pt2[0]; x1[1] = pt1[1]; x1[2] = pt1[2];
		y1[0] = pt1[0]; y1[1] = pt2[1]; y1[2] = pt1[2];
		if (ALIGN) ads_polar(pt1, ads_angle(pt1, y1), VMARGIN, vipt);
		else ads_point_set(pt1, vipt);
		if (!bDirect) angle = 0;
		for (int j=0; j<VNUMBER; j++) {
			if (ALIGN) ads_polar(vipt, ads_angle(pt1, x1), HMARGIN, hipt);
			else ads_point_set(vipt, hipt);
			for (int i=0; i<HNUMBER; i++) {
			/*	if (BN[0] != '\0') {
					AcDbObjectId idBlkDef, idBlkRef;
					AcGeScale3d scale(scalex, scaley, 1.0);

					ImportBlockInDwg(FN, BN, idBlkDef);
					CreateBlockRef(idBlkDef, asPnt3d(hipt), idBlkRef, LN, LC, scale);
				} else {
					//InsertBlock(FN, asPnt3d(hipt), LN, LC);
					ads_command(RTSTR, "_insert", RTSTR, FN, RTPOINT, hipt, 
						RTREAL, scalex, RTREAL, scaley, RTREAL, angle, 0);
					LastEntityUpdate(LN, LC);
				}*/
				
				//InsertBlock(FN, asPnt3d(pt), LN, LC);
				ads_command(RTSTR, _T("_insert"), RTSTR, ToName, RTPOINT, hipt, 
					RTREAL, scalex, RTREAL, scaley, RTREAL, angle, 0);
				LastEntityUpdate(LN, LC);

				if (!bDirect) { //개체 회전
					if (j==0 && i==0) { 
						ads_point rpt;
						status = GetPoint(hipt, _T("\n각도: "), rpt); //LastEntityRotate(pt, rpt);
						ads_command(RTSTR, _T("_rotate"), RTSTR, _T("last"), RTSTR, _T(""), RTPOINT, hipt, 0);
						if (status == RTNORM) {
							ads_command(RTPOINT, rpt, 0);
							angle = RTD(ads_angle(hipt, rpt));
						} else {
							ads_command(RTREAL, 0.0, 0);
							angle = 0.0;
						}
					} else {
						ads_command(RTSTR, _T("_rotate"), RTSTR, _T("last"), 
							RTSTR, _T(""), RTPOINT, hipt, RTREAL, angle, 0);
					}
				}
				ads_polar(hipt, ads_angle(pt1, x1), HGAP, hipt);
			}
			ads_polar(vipt, ads_angle(pt1, y1), VGAP, vipt);
		}
	}
}

//배열 기능을 이용한 심볼 삽입
// 1 단계 : 기준점을 입력 받는다.
// 2 단계 : 가로/세로 개수를 입력 받는다.
// 3 단계 : 가로/세로 간격을 입력 받는다.
// 4 단계 : 배치후 종료
void ArrayInsert(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int LC,
					 BOOL bDirect, double scalex, double scaley, double angle, const TCHAR* RelPoint)
{
	AcDbObjectId idBlkDef;
	if (BN[0] != _T('\0')) {
		if (!ImportBlockInDwg(FN, BN, ToName, idBlkDef)) return;
	} else {
		if (!ImportDwgAsBlock(FN, ToName, idBlkDef)) return;
	}

	ads_point pt1;
	int status = RTNORM;
	while (1) {
		////////////////기준점 입력 받기///////////////////////////
		TCHAR kwd[10];
		ads_initget(0, _T("A"));
		//ads_printf("\n<기준점>/정렬(A)-");
		//switch (ALIGN) {
		//case 0 : case 1 : ads_printf("정렬없음"); break;
		//case 2 : ads_printf("가로 여백(%.2lf)/세로 여백(%.2lf)", HMARGIN, VMARGIN); break;
		//}
		//ads_printf(": ");
		//status = ads_getpoint(NULL, NULL, pt1);
		// begin-lado
		if (RelPoint[0] == _T('\0')) ads_printf(_T("\n<기준점>/정렬(A)-"));
		else if (RelPoint[0] == _T('@')) ads_printf(_T("\n기준점"));

		if (RelPoint[0] == _T('\0')) {
			switch (ALIGN) {
			case 0 : ads_printf(_T("정렬없음")); break;
			case 1 : 
			case 2 : ads_printf(_T("가로 여백(%.2lf)/세로 여백(%.2lf)"), HMARGIN, VMARGIN); break;
			}	
		}
		ads_printf(_T(": "));

		if (RelPoint[0] == _T('\0') || RelPoint[0] == _T('@')) {
			status = GetPoint(NULL, NULL, pt1);
		}
		TransformPoint(RelPoint, pt1);
		// end-lado

		if (status == RTKWORD && ads_getinput(kwd) == RTNORM) {
			ads_initget(0, _T("N O"));
			status = ads_getkword(_T("정렬 없음(N)/거리 지정(O): "), kwd);
			if (status != RTNORM) continue;
			switch (kwd[0]) {
			case _T('n') : case _T('N') : ALIGN = 0; break;
			case _T('o') : case _T('O') : 
				ALIGN = 2;
				while (1) {
					double margin;
					ads_printf(_T("\n가로 여백<%.2lf>: "), HMARGIN);
					status = ads_getreal(NULL, &margin);
					if (status == RTCAN) break;
					if (status == RTNONE) break;
					if (status == RTNORM) {
						HMARGIN = margin;
						break;
					}
				} 
				if (status == RTCAN) continue; //취소의 경우 새로 시작하도록 한다.
				while (1) {
					double margin;
					ads_printf(_T("\n세로 여백<%.2lf>: "), VMARGIN);
					status = ads_getreal(NULL, &margin);
					if (status == RTCAN) break;
					if (status == RTNONE) break;
					if (status == RTNORM) {
						VMARGIN = margin;
						break;
					}
				} 
				break;
			}
			continue;
		}
		if (status != RTNORM) break;

		//////////// 간격/갯수 선택하기///////////////////////
		double gap;
		int number;
		while (1) {
			ads_printf(_T("\n행(---) <%d>: "), HNUMBER);
			status = ads_getint(NULL, &number);
			if (status == RTCAN) break;
			if (status == RTNORM) {
				HNUMBER = number;
				break;
			}
			if (status == RTNONE) break;
		}
		if (status == RTCAN) continue;
		while (1) {
			ads_printf(_T("\n열(|||) <%d>: "), VNUMBER);
			status = ads_getint(NULL, &number);
			if (status == RTCAN) break;
			if (status == RTNORM) {
				VNUMBER = number;
				break;
			}
			if (status == RTNONE) break;
		}
		if (status == RTCAN) continue;
		//가로 간격을 입력 받는다.
		while (1) {
			ads_printf(_T("\n가로 간격<%.lf>: "), HGAP);
			status = ads_getreal(NULL, &gap);
			if (status == RTCAN) break;
			if (status == RTNONE) break;
			if (status == RTNORM) {
				HGAP = gap;
				break;
			}
		} 
		if (status == RTCAN) continue; //취소의 경우 새로 시작하도록 한다.
		//세로 간격을 입력 받는다.
		while (1) {
			ads_printf(_T("\n세로 간격<%.lf>: "), VGAP);
			status = ads_getreal(NULL, &gap);
			if (status == RTCAN) break;
			if (status == RTNONE) break;
			if (status == RTNORM) {
				VGAP = gap;
				break;
			}
		} 
		if (status == RTCAN) continue;

		// begin-lado
		struct resbuf osmode;
		ads_getvar(_T("OSMODE"), &osmode);
		ads_command(RTSTR, _T("OSMODE"), RTSHORT, 0, 0);
		// end-lado

		////////삽입하기//////////////////////////////////////
		ads_point hipt, vipt;
		if (ALIGN) ads_polar(pt1, PI/2, VMARGIN, vipt);
		else ads_point_set(pt1, vipt);
		if (!bDirect) angle = 0;
		for (int j=0; j<VNUMBER; j++) {
			if (ALIGN) ads_polar(vipt, 0, HMARGIN, hipt);
			else ads_point_set(vipt, hipt);
			for (int i=0; i<HNUMBER; i++) {
			/*	if (BN[0] != '\0') {
					AcDbObjectId idBlkDef, idBlkRef;
					AcGeScale3d scale(scalex, scaley, 1.0);

					ImportBlockInDwg(FN, BN, idBlkDef);
					CreateBlockRef(idBlkDef, asPnt3d(hipt), idBlkRef, LN, LC, scale);
				} else {
					//InsertBlock(FN, asPnt3d(hipt), LN, LC);
					ads_command(RTSTR, "_insert", RTSTR, FN, RTPOINT, hipt, 
						RTREAL, scalex, RTREAL, scaley, RTREAL, angle, 0);
					LastEntityUpdate(LN, LC);
				}*/
				
				//InsertBlock(FN, asPnt3d(pt), LN, LC);
				ads_command(RTSTR, _T("_insert"), RTSTR, ToName, RTPOINT, hipt, 
					RTREAL, scalex, RTREAL, scaley, RTREAL, angle, 0);
				LastEntityUpdate(LN, LC);

				if (!bDirect) { //개체 회전
					if (j==0 && i==0) { 
						ads_setvar(_T("OSMODE"), &osmode); // added by lado

						ads_point rpt;
						status = GetPoint(hipt, _T("\n각도: "), rpt); //LastEntityRotate(pt, rpt);

						ads_command(RTSTR, _T("OSMODE"), RTSHORT, 0, 0); // added by lado

						ads_command(RTSTR, _T("_rotate"), RTSTR, _T("last"), RTSTR, _T(""), RTPOINT, hipt, 0);
						if (status == RTNORM) {
							ads_command(RTPOINT, rpt, 0);
							angle = RTD(ads_angle(hipt, rpt));
						} else {
							ads_command(RTREAL, 0.0, 0);
							angle = 0.0;
						}
					} else {
						ads_command(RTSTR, _T("_rotate"), RTSTR, _T("last"), 
							RTSTR, _T(""), RTPOINT, hipt, RTREAL, angle, 0);
					}
				}
				ads_polar(hipt, 0, HGAP, hipt);
			}
			ads_polar(vipt, PI/2, VGAP, vipt);
		}

		ads_setvar(_T("OSMODE"), &osmode); // added by lado

		if (RelPoint[0] != _T('\0') && RelPoint[0] != _T('@')) break; // added by lado
	}
}
/*------------------------------------------------------------------------------*/

void InsertIntoWall(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int LC,
					 BOOL bDirect, double scalex, double scaley, double angle, WALLOPENDATA data)
{
	AcDbObjectId idBlkDef;
	if (BN[0] != _T('\0')) {
		if (!ImportBlockInDwg(FN, BN, ToName, idBlkDef)) return;
	} else {
		if (!ImportDwgAsBlock(FN, ToName, idBlkDef)) return;
	}

	double width, thick;
	if (data.eType == WALLOPENDATA::OTNONE) return;
	else if (data.eType == WALLOPENDATA::OTELEVATOR)
		width = data.dOpening;
	else
		width = data.dWidth;

//	while (1) {
		int nAngleCheck, nDrawSill;
		double dInsertAngle;
		ads_point ptInsert, ptLmBase;

		width *= scalex; // fit for scale...
		int ret = CallWOT(true, &nAngleCheck, &width, &thick, &nDrawSill, &dInsertAngle, 
							(double*)ptInsert, (double*)ptLmBase);
 		if (ret == 0) return;
		if (width <= 0.0) return;
		if (ret == -1) {
		//	AfxMessageBox("R14에서는 지원되지 않습니다."); // for R14..
			InsertIntoAoWall(idBlkDef, asPnt3d(ptInsert), scalex, scaley, 
							width, (bool)nDrawSill, LN, LC); // for R15..
			return;
		}

		// 회전문 일때 insert point값을 조절한다.
		if (_tcsstr(_tcsupr(data.szClass), _T("회전문")) != NULL) {
			ads_real tmp_ang;
			tmp_ang = (int)RTD(dInsertAngle) % 360;
			ads_polar(ptInsert, DTR(tmp_ang), width/2, ptInsert);//open_ang
			nAngleCheck = 0;
		}
		// wall의 double window 일 때 insert point값을 조절한다.
	/*	if (data.eType == WALLOPENDATA::OTWINDOW) {
			if(strstr(strupr(data.szClass), "DOUBLE") != NULL) {
				//Cpoint(ptInsert, ptLmBase);
				ads_point_set(ptLmBase, ptInsert);
				nAngleCheck = 0;
			}
		}*/
		// elevator일 때 insert point값을 조절한다.
		if (data.eType == WALLOPENDATA::OTELEVATOR) {
			ads_real tmp_ang;
			tmp_ang = (int)(RTD(dInsertAngle) + (nAngleCheck ? 180.0 : 0.0)) % 360;
			ads_polar(ptInsert, DTR(tmp_ang), width/2, ptInsert);
			ads_real perp_ang = DTR(tmp_ang) + DTR(90.0);
			ads_polar(ptInsert, perp_ang, thick/2 + 15, ptInsert); // '15'는 바뀔 수 있다.
		}

		struct resbuf *pCmdList = NULL;

		if (nAngleCheck == 0) {
			pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, ToName, RTPOINT, ptInsert,
									RTREAL, scalex, RTREAL, scaley, RTREAL, RTD(dInsertAngle), RTNONE);
		} else {
			ads_polar(ptInsert, dInsertAngle, width, ptInsert);
			pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, ToName, RTPOINT, ptInsert,
									RTREAL, scalex, RTREAL, scaley, RTREAL, RTD(dInsertAngle)-180, RTNONE);
		}

		ads_cmd(pCmdList);
		ads_relrb(pCmdList);

		LastEntityUpdate(LN, LC);
//	}
}

void InsertForm(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int LC,
				BOOL bDirect, double scalex, double scaley, double angle, const TCHAR* RelPoint)
{
	AcDbObjectId idBlkDef;
	if (BN[0] != _T('\0')) {
		if (!ImportBlockInDwg(FN, BN, ToName, idBlkDef)) return;
	} else {
		if (!ImportDwgAsBlock(FN, ToName, idBlkDef)) return;
	}

	SetFormBTRwDWGProps(idBlkDef.asOldId()); // DWGPROPS에서 상세정보를 가져온다.

	AcadCmdView(FALSE);
	ads_point pt = { 0, 0, 0 };
	TransformPoint(RelPoint, pt);

//	ads_command(RTSTR, "_insert", RTSTR, ToName, RTPOINT, pt, 
//		RTREAL, scalex, RTREAL, scaley, RTREAL, angle, RTNONE);
//	LastEntityUpdate(LN, LC);
	AcDbObjectId idBlkRef;
	CreateBlockRef(idBlkDef, idBlkRef, asPnt3d(pt),
		AcGeScale3d(scalex, scaley, 1), DTR(angle));
	CallAttrDlg(idBlkRef.asOldId());

	ads_command(RTSTR, _T("zoom"), RTSTR, _T("e"), RTNONE);

	//bool bRegister = false;
	//CpCoVariable varFormOption(_T("Block&Library\\FormOption"));
	//if ((int)varFormOption == 1) bRegister = true;
	//else if ((int)varFormOption == 2 &&
	//	AfxMessageBox(_T("이 도면폼을 현재 도면의 기본 폼으로 등록하시겠습니까?"), MB_YESNO|MB_ICONQUESTION) == IDYES)
	//	bRegister = true;

	//if (bRegister) {
	//	ads_name ename;
	//	ads_entlast(ename);

	//	if (!RegisterForm(ename[0])) // ename[0]은 objId.asOldId()와 동일하다.
	//		ads_alert(_T("\n등록할 수 없습니다."));
	//}
}
