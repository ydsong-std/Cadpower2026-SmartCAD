#include "stdafx.h"
#include "wmod.h"
//#include "wmodDlg.h"
#include "CallDlgFunc.h" // modified by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "layer.h"
//#include "isActiveCmd.h"
//#include "swLock.h"

////////////////////////////WMOD1///////////////////////////////////////////////////////
void WMod1();

//void CallWMod1()
extern "C" void WallModify1()
{
	ads_printf(_T("\n>> Wall Modify (1)...")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}

	AcadCmdView(FALSE);
	WMod1();
	AcadCmdView(TRUE);
}

void WMod1()
{
	ads_name ssname, ename;
	int status;
	long count;

	while (1) {
		AcadCmdView(FALSE);
		ads_point spt, ept;
		g_WallList.removeAll();
		ads_initget(0, _T("W G U")); 
		TCHAR kwd[3]; 
		ads_printf(_T("\n재질(W)/이격거리(G)-\"%.0lf\"/<"), g_CapDist); 
		if (g_WallDifferent)  
			ads_printf(_T("이질벽체 - ")); 
		else ads_printf(_T("동질벽체 - ")); 
		ads_printf(_T("영역 시작점>: ")); 
		status = GetPoint(NULL, NULL, spt);
		if (status == RTCAN || status == RTNONE) return;
		if (status == RTKWORD && ads_getinput(kwd) == RTNORM) {
			switch (kwd[0]) {
			case _T('w') : case _T('W') : //재질 변경 
				g_WallDifferent = !g_WallDifferent;
				break;
			case _T('g') : case _T('G') : //이격 거리 재 설정 
				{
					ads_printf(_T("\n현재 이격 거리 <%.lf>: "), g_CapDist); 
					double dist;
					int res = ads_getreal(NULL, &dist);
					if (res == RTNORM) 
						g_CapDist = dist;
				}
				break;
			case _T('u') : case _T('U') : 
				ads_command(RTSTR, _T("_undo"), RTSTR, _T(""), RTNONE); 
				break;
			}
		}
		if (status != RTNORM) continue;
		do {
			status = GetCorner(spt, _T("\n영역 다음점: "), ept); 
			if (status == RTCAN || status == RTNONE) return;
		} while (status != RTNORM);
		ads_command(RTSTR, _T("_undo"), RTSTR, _T("begin"), RTNONE); 
		///////////////explode polyline//////////////////////////////////
		explodePolylineForWall(spt, ept);
		///////////////영역에 완전하게 포함되는 관련 레이어 삭제//////////////
		WallLayerClear(spt, ept);
		/////////////작업할 선들을 모은다.///////////////////////////////////
		BOOL isOK = getWallEntities(spt, ept, _T("C\0"), ssname); 
		if (!isOK) {
			ads_printf(_T("\n<*WARNING*> 영역 지정을 다시 하시기 바랍니다.")); 
			continue;
		}
		status = ads_sslength(ssname, (Adesk::Int32*)&count);
		if (status != RTNORM || count == 0) {
			ads_printf(_T("\n<*WARNING*> 해당 개체가 하나도 없습니다.")); 
			continue;
		}

		//모은 선들을 각도별로 모은다.
		for (int i=0; i<count; i++) {
			ads_ssname(ssname, i, ename);
			g_WallList.append(ename);			
		}
		ads_ssfree(ssname);
		//................//
		int type = g_WallList.modifyType(spt, ept);
		switch (g_WallList.count()) {
		case 1 : //벽체 마감 
			//고려가 되어야 할 사항 
			//Fin(마감선)이 정리가 될 경우 반대쪽에 있는지 여부와
			//있다면 정리가 될때 그 두께에 따라서 밀고 들어갈 영역 검토
			if (type == 11) {
				WallEndCap(spt, ept);
			}
			break;
		case 2 : //두 벽체 정리
			if (type == 20 || type == 21 || type == 22) {
				if (g_WallDifferent)
					DifferentWallConnect(spt, ept);
				else SameWallConnect(spt, ept);
			} else {
				ads_printf(_T("\n<*WARNING*> 선택이 잘못 되었습니다.")); 
			}
			break;
		default : 
			ads_printf(_T("\n<*WARNING*> 3개 이상의 벽체가 검출되었습니다.")); 
			break;
		}
		ads_command(RTSTR, _T("_undo"), RTSTR, _T("end"), RTNONE); 
	}
}
////////////////////////////End WMOD1////////////////////////////////////////////////////

////////////////////////////WMOD2///////////////////////////////////////////////////////
void WMod2();

//void CallWMod2()
extern "C" void WallModify2()
{
	ads_printf(_T("\nWall Modify (2)...")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}

	AcadCmdView(FALSE);
	WMod2();
	AcadCmdView(TRUE);
}

void WMod2()
{
	int type, status;
	type = callModDlg();
	if (type < 0) return;
	ads_name ename1, ename2, ename3;
	ads_point pt1, pt2, pt3;
	while (1) {
		AcadCmdView(FALSE);
		ads_initget(0, _T("W P E D G U")); 
		TCHAR kwd[3], MSG[80]; 
		if (type == 0)
			_stprintf(MSG, _T("\nZoom (W)indow,(E)xtents,(P)revious/대화상자(D)/<첫번째 선>: "));
		else 
			_stprintf(MSG, _T("\nZoom (W)indow,(E)xtents,(P)revious/대화상자(D)/이격거리(G)-\"%.0lf\"/<첫번째 선>: "), g_CapDist); 
		status = EntSel(MSG, ename1, pt1);
		if (status == RTCAN || status == RTNONE) return;
		if (status == RTKWORD && ads_getinput(kwd) == RTNORM) {
			switch (kwd[0]) {
			case _T('d') : case _T('D') : 
				{
					int newType = callModDlg();
					if (newType >=0)
						type = newType;
				}
				break;
			case _T('g') : case _T('G') : //이격 거리 재 설정 
				{
					ads_printf(_T("\n현재 이격 거리 <%.lf>: "), g_CapDist); 
					double dist;
					int res = ads_getreal(NULL, &dist);
					if (res == RTNORM) 
						g_CapDist = dist;
				}
				break;
			case _T('w') : case _T('W') : 
				{
					ads_point pt1, pt2;
					int res = GetPoint(NULL, _T("\n영역 시작점: "), pt1); 
					if (res == RTNORM) {
						res = GetCorner(pt1, _T("\n영역 다음점: "), pt2); 
						if (res == RTNORM) {
							ads_command(RTSTR, _T("_zoom"), RTSTR, _T("W"),  
								RTPOINT, pt1, RTPOINT, pt2, RTNONE);
						}
					}
				}
				break;
			case _T('p') : case _T('P') : 
				ads_command(RTSTR, _T("_zoom"), RTSTR, _T("P"), RTNONE); 
				break;
			case _T('e') : case _T('E') : 
				ads_command(RTSTR, _T("_zoom"), RTSTR, _T("E"), RTNONE); 
				break;
			case _T('u') : case _T('U') : 
				ads_command(RTSTR, _T("_undo"), RTSTR, _T(""), RTNONE); 
				break;
			}
		}
		if (status != RTNORM) continue;
		if (!isLine(ename1)) {
			ads_printf(_T("\n<*WARNING*> 선택하신 개체는 선이 아닙니다.")); 
			continue;
		}
		
		do {
			status = EntSel(_T("\n두번째 개체: "), ename2, pt2); 
			if (status == RTCAN || status == RTNONE) break;
			if (!isLine(ename2)) {
				ads_printf(_T("\n<*WARNING*> 선택하신 개체는 선이 아닙니다.")); 
				status = RTNONE;
			} else if (ads_name_equal(ename1, ename2)) {
				ads_printf(_T("\n<*WARNING*> 첫번째 개체와 동일합니다.")); 
				status = RTNONE;
			}
		} while (status != RTNORM);		
		if (status != RTNORM) continue;
		//기준 개체 획득하기
		do {
			status = EntSel(_T("\n기준 개체: "), ename3, pt3); 
			if (status == RTCAN || status == RTNONE) break;
			if (!isLine(ename3)) {
				ads_printf(_T("\n<*WARNING*> 선택하신 개체는 선이 아닙니다.")); 
				status = RTNONE;
			} else if (ads_name_equal(ename1, ename3) 
				|| ads_name_equal(ename2, ename3)) {
				ads_printf(_T("\n<*WARNING*> 선택된 개체를 기준 개체로 사용할 수 없습니다.")); 
				status = RTNONE;
			}
		} while (status != RTNORM);		
		if (status != RTNORM) continue;
		ads_command(RTSTR, _T("_undo"), RTSTR, _T("begin"), RTNONE); 
		_ConnectLine2(ename1, pt1, ename2, pt2, ename3, pt3, type);
		ads_command(RTSTR, _T("_undo"), RTSTR, _T("end"), RTNONE); 
	}
}
////////////////////////////End WMOD2////////////////////////////////////////////////////

////////////////////////////  WOT  ///////////////////////////////////////////////////////
void WOT();

//void CallWOT()
extern "C" void WallOpenTrim2()
{
	ads_printf(_T("\n개구부 만들기..")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}

	AcadCmdView(FALSE);
	WOT();
	AcadCmdView(TRUE);
}

void WOT()
{
	BOOL bTHRESHOLD, bWALL;
	double DIST, WIDTH, RAD;

	if (callWotDlg(bTHRESHOLD, bWALL, DIST, WIDTH) != IDOK) return;

	ads_point pt1, pt2;
	int res;
	TCHAR kwd[3]; 
	ads_name ssname, ename;
	LINELIST LIST;
	while (1) {
		LIST.removeAll();
		AcadCmdView(FALSE);
		ads_initget(0, _T("D U")); 
		res = GetPoint(NULL, _T("\n대화상자(D)/<시작점>: "), pt1); 
		if (res == RTCAN || res == RTNONE) return;
		if (res == RTKWORD && ads_getinput(kwd) == RTNORM) {
			switch (kwd[0]) {
			case _T('d') : case _T('D') : //대화상자 
				{
					BOOL bT, bW;
					double D, W;
					if (callWotDlg(bT, bW, D, W) == IDOK) {
						bTHRESHOLD = bT;
						bWALL = bW;
						DIST = D;
						WIDTH = W;
					}
				}
				break;
			case _T('u') : case _T('U') : //작업중 Undo 기능 
				ads_command(RTSTR, _T("_undo"), RTSTR, _T(""), RTNONE); 
				break;
			}
		}
		if (res != RTNORM) continue;
		res = GetPoint(pt1, _T("\n다음점: "), pt2); 
		if (res != RTNORM) continue;
		///////////////explode polyline//////////////////////////////////
		explodePolylineForWall(pt1, pt2);
		/////////////작업할 선들을 모은다.///////////////////////////////////
		BOOL isOK = getWallEntities(pt1, pt2, _T("C\0"), ssname); 
		if (!isOK) {
			ads_printf(_T("\n<*WARNING*> 영역 지정을 다시 하시기 바랍니다.")); 
			continue;
		}
		long count = 0;
		if (ads_sslength(ssname, (Adesk::Int32*)&count) != RTNORM || !count) {
			ads_printf(_T("\n<*WARNING*> 필요한 개체가 검출되지 않습니다.")); 
			continue;
		}
		for (int i=0; i<count; i++) {
			ads_ssname(ssname, i, ename);
			LIST.append(ename);
		}
		ads_ssfree(ssname);
		LIST.sort(pt1);	//벽체 선들 정렬
		int direction = checkWOT(LIST, pt1, bWALL, DIST, WIDTH, RAD);
		if (!direction) {
			ads_printf(_T("\n<*WARNING*> 개구부를 뚫기엔 부적합 합니다.")); 
			continue;
		}
		AcGePoint3dArray ptArr;
		ptArr = previewWOT(LIST, pt1, bWALL, DIST, WIDTH, RAD, direction);
		if (ptArr.length() == 0) continue;
		
		/////////begin 개구부 생성///////////////////////////////////////////
		ads_command(RTSTR, _T("_undo"), RTSTR, _T("begin"), RTNONE); 
		AcDbObjectId objId, lineId1, lineId2, newId;
		//함수에 이용할 기준선 생성
		AcDbLine *pLine1 = new AcDbLine(ptArr[0], ptArr[1]);
		postToDb(pLine1, lineId1);
		AcDbLine *pLine2 = new AcDbLine(ptArr[2], ptArr[3]);
		postToDb(pLine2, lineId2);
		POSITION POS = LIST.GetHeadPosition();
		//영역 설정(개구부 영역중 대각선 위치의 점)
		ads_point_set(asDblArray(ptArr[0]), pt1);
		ads_point_set(asDblArray(ptArr[3]), pt2);
		while (POS) {
			objId = LIST.GetNext(POS);
			newId = 0;
			UnitDifferentWallProcess(objId, lineId1, lineId2, pt1, pt2, FALSE, newId);
			if (newId) LIST.AddHead(newId);
		}
		
		//Fin은 정리 대상에서 제외한다.
		LIST.removeLayer(_T("FIN")); 
		
		//벽체가 분리가 된 상황 이므로 정확한 정리를 위해서 분리된 두 벽체로 나누어
		//정리를 한다.(선이 홀수개일 경우 정리상에 문제가 생기므로 분리시켜야한다.)
		LINELIST nLIST;
		_WallSection(LIST, nLIST, pt1);
		nLIST.sort(pt1);

		//기본 정리 수행
		_WallBaseCap(&LIST, pt1, pt2); 
		_WallBaseCap(&nLIST, pt1, pt2);

		if (bTHRESHOLD) { //문턱 그리기가 설정되어 있다면.
			AcDbObjectId layerId;
			if (getLayerIdFromPartialString(_T("FIN"), layerId) != Acad::eOk) 
				getLayerIdFromString(_T("0"), layerId); 
			pLine1 = new AcDbLine(ptArr[0], ptArr[2]);
			pLine1->setLayer(layerId);
			postToDb(pLine1);
			pLine1 = new AcDbLine(ptArr[1], ptArr[3]);
			pLine1->setLayer(layerId);
			postToDb(pLine1);
		}
		//함수에 사용했던 기준선 삭제
		acdbGetAdsName(ename, lineId1);
		ads_entdel(ename);
		acdbGetAdsName(ename, lineId2);
		ads_entdel(ename);
		ads_command(RTSTR, _T("_undo"), RTSTR, _T("end"), RTNONE); 
		/////////end 개구부 생성///////////////////////////////////////////
	}	
}
//////////////////////////////  End WOT /////////////////////////////////////////////////