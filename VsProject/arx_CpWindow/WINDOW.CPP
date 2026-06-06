/////////////////////////////////////////////////////////////////////
// New CADPower 9.0
/////////////////////////////////////////////////////////////////////
#include "stdafx.h"
//-- by iknow... 2004.12.13 --//	refactoring...
//#include "rxLib.h"
//#include <AcExtensionModule.h>
//#include "adsdlg.h"
//#include "common.h"
//#include "CVar.h"


#include "WindowCFG.h"
#include "WindowPlanDlg.h"
#include "wmod.h"
/*----- Header file define -----*/
//#include "header.h"
#include "window.h"
//#include "CpOsMode.h"


extern CWindowCFG* m_pWindowCFG;

void WindowSettingDlgValue();
double wid_WallThk;

ads_point bkin_pt;
ads_real bkin_ang;

//process for finish line of user define wall
void WID_FIN_PROCESS_USERWALL(AcGePoint3dArray ptArr, AcDbObjectId objId)
{
	ads_point _FPT;
	
	double wid_ang = ads_angle(asDblArray(ptArr[0]), asDblArray(ptArr[2]));
	double wid_dang = ads_angle(asDblArray(ptArr[0]), asDblArray(ptArr[1]));

	if (m_pWindowCFG->getDetailSimple() == CWindowCFG::Simple) return;		
	double windowsize, framesize, gapsize, finishsize;
	windowsize = m_pWindowCFG->getOpenSize();
	gapsize = m_pWindowCFG->getGapSize();
	finishsize = m_pWindowCFG->getFinishWidth();
	switch (wid_Sld1) {
	case 1 : case 4 : case 7 : case 8 : case 9 : case 10 : //Steel
		if (m_pWindowCFG->getSteelCheck()) return;
		framesize = m_pWindowCFG->getSteelSize();
		break;
	case 2 : case 5 : //Wood
		if (m_pWindowCFG->getWoodCheck()) return;
		framesize = m_pWindowCFG->getWoodSize();
		break;
	case 3 : case 6 : //Steel & Wood
		framesize = m_pWindowCFG->getWoodSize() + m_pWindowCFG->getSteelSize();
		break;
	}
	
	if (m_pWindowCFG->getMarginSelect() == 0)	{	//벽 중간에 설치.
		double size = ptArr[0].distanceTo(ptArr[1]);
		ads_polar(asDblArray(ptArr[0]), wid_dang, (size-framesize)/2, _FPT);
	} else { //벽면에서 문틀까지의 거리가 define이 되어 있으면
		ads_polar(asDblArray(ptArr[1]), wid_dang+PI, 
			m_pWindowCFG->getMargin()+framesize, _FPT);
	}

	ads_point pt1, pt2, pt3, pt4;

	//    pt1                pt3
	//       <- WindowSize ->   
	//    pt2                pt4
	ads_polar(_FPT, wid_ang, gapsize+finishsize, pt1);
	ads_polar(pt1, wid_dang, framesize, pt2);
	ads_polar(_FPT, wid_ang, windowsize, pt3);
	ads_polar(pt3, wid_ang+PI, finishsize, pt3);
	ads_polar(pt3, wid_dang, framesize, pt4);

	AcGePoint3d spt, ept;
	if (!getPointOfLine(spt, ept, objId)) return;
	
	double dist1, dist2;
	ads_point ppt1, ppt2, wpt1, wpt2, ppt;

	//좌측인지 우측인지 결정
	ads_point_set(pt1, ppt1);
	perpendicular(asDblArray(spt), asDblArray(ept), ppt1);
	dist1 = spt.distanceTo(asPnt3d(ppt1));
	ads_point_set(pt3, ppt2);
	perpendicular(asDblArray(spt), asDblArray(ept), ppt2);
	dist2 = spt.distanceTo(asPnt3d(ppt2));
	if (dist1 < dist2) {
		ads_point_set(pt1, wpt1);
		ads_point_set(pt2, wpt2);
		ads_point_set(ppt1, ppt);
	} else {
		ads_point_set(pt3, wpt1);
		ads_point_set(pt4, wpt2);
		ads_point_set(ppt2, ppt);
	}
	
	//Finish Line 교정
	dist1 = spt.distanceTo(asPnt3d(ppt));
	dist2 = ept.distanceTo(asPnt3d(ppt));
	if (dist1 == 0.0 || dist2 == 0.0) return;
	if (dist1 < dist2) setPointToLine(asPnt3d(ppt), ept, objId);
	else setPointToLine(spt, asPnt3d(ppt), objId);

	//Finish Line 생성
	dist1 = distancePL(asPnt3d(wpt1), objId);
	dist2 = distancePL(asPnt3d(wpt2), objId);
	AcDbLine *pLine=NULL, *pFinLine=NULL;
	if (acdbOpenObject(pFinLine, objId, AcDb::kForRead) != Acad::eOk) return;
	pLine = new AcDbLine;
	pLine->copyFrom(pFinLine);
	pFinLine->close();
	pLine->setStartPoint(asPnt3d(ppt));
	if (dist1 < dist2) pLine->setEndPoint(asPnt3d(wpt1));
	else pLine->setEndPoint(asPnt3d(wpt2));
	postToDb(pLine);
}

// From below, Window Draw routine..
//
int WidMainDraw()
{
	/////////////////////////////////////////////////////////////////////
	// New CADPower 9.0 
	/////////////////////////////////////////////////////////////////////
	WindowSettingDlgValue();

	/////////////////////////////////////////////////////////////////////

	short loop = 1;
	int ret;
	TCHAR tbuf[100], option[5]; 
	ads_point bpt, dpt;

	// Initilize variable
	wid_BasePoint_D = 0.0;

	// WID_WOT_Flag ==> WID : 1, WOT : 0, LM : 2
	while(loop)
	{
		ads_initget(RSG_OTHER, _T("D U")); 
		switch(m_pWindowCFG->getMethod())
		{
		case CWindowCFG::AutoPick:
//-- by iknow... 2004.04.23 --//
			CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp|CpOsMode::kNear);
//-- by iknow... 2004.11.22 --//
			ret=GetPoint(NULL,_T("\n대화상자(D)/취소(U)/<내벽 기준점>: "),bpt); 
//			ret=ads_getpoint(NULL,"\n대화상자(D)/취소(U)/<내벽 기준점>: ",bpt);
			switch(ret) {
			case RTCAN:
			case RTNONE:
				return 0;
			case RTKWORD:
				if (ads_getinput(option) == RTNORM)
				{
					if (_tcscmp(_tcsupr(option), _T("D")) == 0) 
					{
						CAcModuleResourceOverride thisResource;
						CWindowPlanDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
						dlg.DoModal();
						WindowSettingDlgValue();
					}
					else if (_tcscmp(_tcsupr(option), _T("U")) == 0) 
					{
						ads_command(RTSTR, _T("u"), RTNONE);  
					}
				}
				break;
			case RTNORM:
				ads_command(RTSTR, _T("undo"), RTSTR, _T("group"), 0); 
				ads_point_set(bpt, wid_hpt);

				CpOsMode::GetPtr()->addMask(CpOsMode::kMODEOFF);	//-- by iknow... 2004.04.23 --//
				WinSubDraw(bpt);
				CpOsMode::GetPtr()->subMask(CpOsMode::kMODEOFF);
				ads_command(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE); 
				break;
			}
			break;
		case CWindowCFG::BasePoint:
//-- by iknow... 2004.04.23 --//
			CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp|CpOsMode::kNear);
//-- by iknow... 2004.11.22 --//
			ret = GetPoint(NULL,_T("\n대화상자(D)/취소(U)/<내벽 기준점>: "), bpt); 
//			ret = ads_getpoint(NULL,"\n대화상자(D)/취소(U)/<내벽 기준점>: ", bpt);
			switch (ret)
			{
			case RTCAN :
			case RTNONE :
				return 0;
			case RTKWORD:
				if (ads_getinput(option) == RTNORM)
				{
					if (_tcscmp(_tcsupr(option), _T("D")) == 0) 
					{
						CAcModuleResourceOverride thisResource;
						CWindowPlanDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
						dlg.DoModal();
						WindowSettingDlgValue();
					}
					else if(_tcscmp(_tcsupr(option), _T("U")) == 0) 
					{
						ads_command(RTSTR, _T("u"), RTNONE); 
					}
				}
				break;
			case RTNORM:
				ads_command(RTSTR, _T("undo"), RTSTR, _T("group"), 0); 
				ads_point_set(bpt, wid_bpt); // 첨 찍은 점	
//-- by iknow... 2004.11.22 --//
				if (GetPoint(bpt, _T("\nWindow Open 방향: "), dpt) != RTNORM) 
//				if (ads_getpoint(bpt, "\nWindow Open 방향: ", dpt) != RTNORM)
				{
					loop=0;					
					break;
				}
				ads_point_set(dpt, wid_hpt);	// 두번째 찍은 점
				wid_ang = ads_angle(wid_bpt, wid_hpt);
				
				_stprintf(tbuf, _T("\n조정 거리 <%.2f>: "), WOT_basedist);	 			
				ret = ads_getreal(tbuf, &WOT_basedist);
				if (ret==RTNONE)
				{
					wid_BasePoint_D = tmpBasedist;
					if (wid_BasePoint_D != WOT_basedist)
					{
						return RTERROR;					
					}
				}
				else if (ret==RTNORM)
				{
					wid_BasePoint_D = tmpBasedist = WOT_basedist;
					if (wid_BasePoint_D != WOT_basedist) {
						return RTERROR;
					}
				}
				else
				{
					loop=0;
					break;
				}
				CpOsMode::GetPtr()->addMask(CpOsMode::kMODEOFF);	//-- by iknow... 2004.04.23 --//
				WinSubDraw(bpt);
				CpOsMode::GetPtr()->subMask(CpOsMode::kMODEOFF);

				ads_command(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE); 
				break;
			}
			break;
		////////////////////////////////////////////////////////////////////////
		//자유 벽체 정의에 의한 작업 진행 추가 ... 2000/04
		////////////////////////////////////////////////////////////////////////
		case CWindowCFG::MLine: 
			{
//-- by iknow... 2004.04.23 --//
			CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
//-- by iknow... 2004.11.22 --//
			ret = GetPoint(NULL,_T("\n대화상자(D)/취소(U)/<첫번째 점>: "), bpt); 
//			ret = ads_getpoint(NULL,"\n대화상자(D)/취소(U)/<첫번째 점>: ", bpt);
			switch(ret) {
			case RTCAN:	case RTNONE:
				return 0;
			case RTKWORD:
				if (ads_getinput(option) == RTNORM)
				{
					if (_tcscmp(_tcsupr(option), _T("D")) == 0) 
					{
						CAcModuleResourceOverride thisResource;
						CWindowPlanDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
						dlg.DoModal();
						WindowSettingDlgValue();
					}
					else if (_tcscmp(_tcsupr(option), _T("U")) == 0) 
					{
						ads_command(RTSTR, _T("u"), RTNONE); 
					}
				}
				break;
			}
			if (ret == RTKWORD) break;
			/////////////////////////////////////////////////////////////////////
			///////////////////개구부 작업///////////////////////////////////////
			/////////////////////////////////////////////////////////////////////
			BOOL bTHRESHOLD, bWALL;
			double DIST, WIDTH, RAD;

			//대화상자의 설정값 셋팅
			WIDTH = wid_WinSize;//이미 GapSize가 포함되어 있음.
			DIST = wid_AutoPick_D;
			bWALL = wid_AutoPick;
			bTHRESHOLD = wid_Sill;
			//////////////////////////

			ads_point pt1, pt2;
			//char kwd[3];
			ads_name ssname, ename;
			LINELIST LIST;
			LIST.removeAll();
			ads_point_set(bpt, pt1);
//-- by iknow... 2004.11.22 --//
			ret = GetPoint(pt1, _T("\n다음점: "), pt2); 
//			ret = ads_getpoint(pt1, "\n다음점: ", pt2);
			if (ret != RTNORM) break;
			///////////////explode polyline//////////////////////////////////
			explodePolylineForWall(pt1, pt2);
			/////////////작업할 선들을 모은다.///////////////////////////////////
			BOOL isOK = getWallEntities(pt1, pt2, _T("C\0"), ssname); 
			if (!isOK) {
				//ads_printf("\n<*WARNING*> 영역 지정을 다시 하시기 바랍니다.");
				ads_point_set(pt1, CurWI.StartPt);
				ads_point_set(pt2, CurWI.TangentPt);
//-- by iknow... 2004.11.22 --//
				ret = GetPoint(pt1, _T("\n열리는 방향: "), pt2); 
//				ret = ads_getpoint(pt1, "\n열리는 방향: ", pt2);
				if (ret != RTNORM) break;
				ads_command(RTSTR, _T("_undo"), RTSTR, _T("begin"), RTNONE); 
				CurWI.WindowAng = ads_angle(pt1, pt2);
				CurWI.AngleOfTwoPt = ads_angle(CurWI.TangentPt, CurWI.StartPt);
				wid_ang = CurWI.WallAng = CurWI.WindowAng;
				wid_dang = CurWI.AngleOfTwoPt;
				CurWI.Width = WIDTH;
				CurWI.APickDist = 0;
				ads_point_set(CurWI.StartPt, wid_hpt);				
				ads_point_set(CurWI.TangentPt, wid_dpt);
				wid_WallThk = ads_distance(CurWI.StartPt, CurWI.TangentPt);				

				CpOsMode::GetPtr()->addMask(CpOsMode::kMODEOFF);	//-- by iknow... 2004.04.23 --//
				wid_plan_draw();
				CpOsMode::GetPtr()->subMask(CpOsMode::kMODEOFF);

				ads_command(RTSTR, _T("_undo"), RTSTR, _T("end"), RTNONE);	 
				break;
			}
			long count = 0;
			if (ads_sslength(ssname, (Adesk::Int32*)&count) != RTNORM || !count) {
				ads_printf(_T("\n<*WARNING*> 필요한 개체가 검출되지 않습니다.")); 
				break;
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
				break;
			}
			AcGePoint3dArray ptArr;
			ptArr = previewWOT(LIST, pt1, bWALL, DIST, WIDTH, RAD, direction);
			if (ptArr.length() == 0) break;
				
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
			//{
			//	char tmp[50];
			//	sprintf(tmp, "%s", setlayer("C12"));
			//	LIST.removeLayer(tmp);
			//}
			LINELIST FINLIST;
			LIST.extractLayer(&FINLIST, _T("FIN")); 
			//LIST.removeLayer("FIN");
				
			//벽체가 분리가 된 상황 이므로 정확한 정리를 위해서 분리된 두 벽체로 나누어
			//정리를 한다.(선이 홀수개일 경우 정리상에 문제가 생기므로 분리시켜야한다.)
			LINELIST nLIST;
			_WallSection(LIST, nLIST, pt1);
			nLIST.sort(pt1);

			//기본 정리 수행
			_WallBaseCap(&LIST, pt1, pt2); 
			_WallBaseCap(&nLIST, pt1, pt2);
			
			//FINISH Line을 문의 Frame에 연결되도록 작업
			POS = FINLIST.GetHeadPosition();
			while (POS) WID_FIN_PROCESS_USERWALL(ptArr, FINLIST.GetNext(POS));

			if (bTHRESHOLD) { //문턱 그리기가 설정되어 있다면.
				AcDbObjectId layerId;
				if (getLayerIdFromPartialString(_T("WID"), layerId) != Acad::eOk) 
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
			/////////end 개구부 생성///////////////////////////////////////////
			/////////end 개구부 생성///////////////////////////////////////////

			ads_point_set(asDblArray(ptArr[1]), CurWI.StartPt);
			ads_point_set(asDblArray(ptArr[0]), CurWI.TangentPt);
			CurWI.WindowAng = ads_angle(asDblArray(ptArr[0]), asDblArray(ptArr[2]));
			CurWI.AngleOfTwoPt = ads_angle(CurWI.TangentPt, CurWI.StartPt);
			wid_ang = CurWI.WallAng = CurWI.WindowAng;
			wid_dang = CurWI.AngleOfTwoPt;
			CurWI.Width = WIDTH;
			CurWI.APickDist = DIST;
			ads_point_set(CurWI.StartPt, wid_hpt);				
			ads_point_set(CurWI.TangentPt, wid_dpt);
			wid_WallThk = ads_distance(CurWI.StartPt, CurWI.TangentPt);

			CpOsMode::GetPtr()->addMask(CpOsMode::kMODEOFF);	//-- by iknow... 2004.04.23 --//
			wid_plan_draw();
			CpOsMode::GetPtr()->subMask(CpOsMode::kMODEOFF);

			ads_command(RTSTR, _T("_undo"), RTSTR, _T("end"), RTNONE); 
			}
			break;
		} // end case loop
	} // end while loop
	return RTNORM;
}

void WindowSettingDlgValue()
{
	// 창문 유형 선택
	wid_Sld1 = wid_Sld2 = m_pWindowCFG->getWindowType();

	// Side Type
	switch(m_pWindowCFG->getSideType()) {
	case CWindowCFG::LeftSide:
		wid_Side = 0;
		break;
	case CWindowCFG::RightSide:
		wid_Side = 1;
		break;
	}

	// Wall Trim Type
	switch(m_pWindowCFG->getTrimType()) {
	case CWindowCFG::TrimType1:
		wid_Trim = 1;
		//WOTCFG.trimtype = WOT_TRIMTYPE1;
		break;
	case CWindowCFG::TrimType2:
		wid_Trim = 2;
		//WOTCFG.trimtype = WOT_TRIMTYPE2;
		break;
	case CWindowCFG::TrimType3:
		wid_Trim = 3;
		//WOTCFG.trimtype = WOT_TRIMTYPE3;
		break;
	case CWindowCFG::TrimType4:
		wid_Trim = 4;
		//WOTCFG.trimtype = WOT_TRIMTYPE4;
		break;
	}

	// Finish Width
	wid_Finish_W = m_pWindowCFG->getFinishWidth()+m_pWindowCFG->getGapSize();

	// Finish Full Check
	wid_Finish_F = (int)m_pWindowCFG->getFinishCheck();

	// Wood Frame Full Check
	wid_WoodFrame_F = (int)m_pWindowCFG->getWoodCheck();

	// Steel Frame Full Check
	wid_SteelFrame_F = (int)m_pWindowCFG->getSteelCheck();
	
	// Wood Frame Size
	wid_WoodFrameSize = (ads_real)m_pWindowCFG->getWoodSize();

	// Steel Frame Size
	wid_SteelFrameSize = (ads_real)m_pWindowCFG->getSteelSize();

	// Margin Size
	wid_Margin = (ads_real)m_pWindowCFG->getMargin();

	// Gap Size
	wid_Gap_Size = m_pWindowCFG->getGapSize();

	// Sill Type
	switch(m_pWindowCFG->getSillType()) {
	case CWindowCFG::Sill:
		wid_Sill = 1;
		wid_None = 0;
		break;
	case CWindowCFG::None:
		wid_Sill = 0;
		wid_None = 1;
		break;
	}

	// Opening Size
	CurWI.Width = m_pWindowCFG->getOpenSize();
	if (wid_Gap_Size > 0.0) CurWI.Width = CurWI.Width + (wid_Gap_Size * 2.0);
	wid_WinSize = CurWI.Width;

	// Auto Pick/Base Point
	switch(m_pWindowCFG->getMethod()) {
	case CWindowCFG::AutoPick:
		wid_AutoPick = 1;
		wid_BasePoint = 0;
		break;
	case CWindowCFG::BasePoint:
		wid_AutoPick = 0;
		wid_BasePoint = 1;
		break;
	case CWindowCFG::MLine:
		wid_AutoPick = m_pWindowCFG->getCheckPoint();
		wid_BasePoint = !wid_AutoPick;
		break;
	}

	// Auto Pick Distance
	wid_AutoPick_D = (ads_real)m_pWindowCFG->getWallDist();
	//WOTCFG.autowid = wid_AutoPick_D;
	CurWI.APickDist = wid_AutoPick_D;

	// Window Layer
	_stprintf(wid_Layer, _T("%s"), (LPCTSTR)m_pWindowCFG->getWindowLayer()); 

	// Window Color
	wid_WinColor = (int)m_pWindowCFG->getWindowColor();

	// Frame Color
	wid_FrameColor = (int)m_pWindowCFG->getFrameColor();
	
	// Sill Color
	wid_SillColor = (int)m_pWindowCFG->getSillColor();

		// Datum Point
	switch(m_pWindowCFG->getDatumPointType()) {
	case CWindowCFG::LeftBase:
		wid_DatumPoint = 0;
		break;
	case CWindowCFG::CenterBase:
		wid_DatumPoint = 1;
		break;
	case CWindowCFG::RightBase:
		wid_DatumPoint = 2;
		break;
	}
}

int WinSubDraw(ads_point FirstPt)
{
	// 그려질 window의 angle과 시작점을 구하는 함수
	int ret;
	ret = wid_check_line();
	switch(ret) {
	case -1:
		ads_printf(_T("\n<*ERROR*> 벽체선은 LINE으로만 구성되어야 합니다.")); 
		return RTERROR;
	case 0:
		ads_printf(_T("\n<*ERROR*> 벽체선이 존재하지 않습니다.")); 
		return RTERROR;
	}

	// set window's base infomation
	CurWI.WallAng = WOT_GetWallAngle(FirstPt);
	CurWI.WindowAng = wid_ang;

	// 그려질 window의 반대편 시작점과 그 angle을 구하는 함수
	if (!wid_check_direction())	return RTERROR;
	ads_point_set(wid_hpt, CurWI.StartPt);	    //set window's base infomation
	ads_point_set(wid_dpt, CurWI.TangentPt);	//set window's base infomation
	CurWI.AngleOfTwoPt = wid_dang;
	wid_WallThk = ads_distance(CurWI.StartPt, CurWI.TangentPt);

	///////////////////////////////////////////////////////////////////
	// 소스가 지저분해서 정리를한다는 개념보다 창문 그리는 로직을 가져와서
	// 새로이 정립하는게 나으나 현재로선 시간이 없다. --;
	//                                 1999.08.18  안창근
	// Wood & Aluminum의 창이 하단부에 들어갈때와 상단부에 들어갈때 형태가 틀리다.
	// 좌측의 창은 위로 우측의 창은 아래로 들어가야 하는데...
	// 상단부를 기준점으로 삽입될 때, 이 규칙이 깨진다.
	// 현재 wid_hpt가 상단부나 하단부나 좌측으로 잡히는데...
	// 이를 각도를 계산해서 하단부는 좌측, 상단부는 우측에 잡히도록 설정하고..
	// 창문의 각도(WidnowAng)를 오픈각도(AngleOfTwoPt)보다 270도 적게 잡는다.
	////////////////////////////////////////////////////////////////////////
	/*
		wid_hpt : 계산된 창문의 시작좌표 - 이전 상하단부 모두 좌측으로 찍힌다.
		WindowAng : 창문의 각도
		AngleOfTwoPt : 창문이 열리는 각도 - 사용자 찍은점과 반대편 벽의 점과의 각.
		                 단 각도는 반대편벽점에서 사용자점으로의 각도이다.
	*/
	ads_real zAng = CurWI.AngleOfTwoPt - CurWI.WindowAng;
	if (zAng < 0) zAng += 2*PI; //360도를 더해준다.
	if (zAng < PI) { //각도차가 270도가 안된다면..
		//wid_hpt값을 다시 잡는다.
		ads_polar(wid_hpt, CurWI.WindowAng, CurWI.Width, wid_hpt);
		ads_polar(wid_dpt, CurWI.WindowAng, CurWI.Width, wid_dpt);
		ads_point_set(wid_hpt, CurWI.StartPt);
		ads_point_set(wid_dpt, CurWI.TangentPt);
	}
	CurWI.WindowAng = CurWI.AngleOfTwoPt - PI*3/2; //각도가 항상 규칙을 가지게 설정

	/*ads_command(RTSTR, "POINT", RTPOINT, wid_hpt, 0);*/
	////////////////////////////////////////////////////////////////////////
	
	// window가 들어갈 개구부를 만들어 주는 함수
	//WOT_WallOpenTrim(CurWI.TangentPt, CurWI.WindowAng);

	if (wid_plan_draw() == RTERROR) return RTERROR;

	return RTNORM;
}

int wid_check_line()
{
	ads_point tpt;//, mpt;
	ads_real pdist;
	ads_name ss, ename;
	long i=0, len = 0L;
	struct resbuf *rent = NULL, *rh0 = NULL, *rh8 = NULL, *rh10 = NULL, *rh11 = NULL;
	TCHAR tmp_fin[256]=_T("\0"), tmp_col[256]=_T("\0"), tmp_wal[256]=_T("\0"); 
	CString LAYER;
	if (ads_ssget(_T("C"), wid_hpt, wid_hpt, NULL, ss) != RTNORM) return 0; 
	ads_sslength(ss, (Adesk::Int32*)&len);

	/*
	//strcpy(tmp_fin, setlayer("C12"));
	setlayer(_T("C12"), tmp_fin); // modified by lado    
	//strcpy(tmp_col, setlayer("C02"));
	setlayer(_T("C02"), tmp_col); // modified by lado    
	//strcpy(tmp_wal, setlayer("C05"));
	setlayer(_T("C05"), tmp_wal); // modified by lado    
	*/
	//-- ryu modify start...2007/10/30
	Check_Layer(_T("C12"), tmp_fin);	LAYER= tmp_fin;
	setLayer(LAYER);
	Check_Layer(_T("C02"), tmp_col);	LAYER= tmp_col;
	setLayer(LAYER);
	Check_Layer(_T("C05"), tmp_wal);	LAYER= tmp_wal;
	setLayer(LAYER);
	//-- ryu modify start...2007/10/30
	
	//CString VAL;
	//VAL.Format("%d", wid_AutoPick);
	//AfxMessageBox(VAL);

	for (i = 0L; i < len; i++)
	{    
		ads_ssname(ss, i, ename);
		rent = ads_entget(ename);
		rh8 = assoc(rent, 8);
		rh0 = assoc(rent, 0);
		if (_tcscmp(rh0->resval.rstring,_T("LINE"))==0 &&  
			(_tcscmp(rh8->resval.rstring,tmp_fin)==0 ||   
			_tcscmp(rh8->resval.rstring,tmp_col)==0 ||   
			_tcscmp(rh8->resval.rstring,tmp_wal)==0))  
		{
			rh10 = assoc(rent, 10);
			rh11 = assoc(rent, 11);
			ads_point_set(rh10->resval.rpoint, wid_PO[i].spt);
			ads_point_set(rh11->resval.rpoint, wid_PO[i].ept);

			// window width direction
			switch (wid_AutoPick)
			{
			case 0: //BasePoint 이쪽으로는 들어가지 않으며, 들어간다 해도 창삽입이 안된다.
				pdist = wid_AutoPick_D;            		
				//wid_ang = ads_angle(wid_PO[i].spt, wid_PO[i].ept);	//선택된 벽선의 방향
				//ang = ads_angle(wid_PO[i].spt, wid_PO[i].ept);
				//if(ang < 0.0) return kFalse;
            
				ads_polar(wid_bpt, wid_ang+DTR(90), 1000, tpt);	
				ads_inters(wid_PO[i].spt, wid_PO[i].ept, wid_bpt, tpt, 0, wid_bpt);

				//wid_ang = ads_angle(wid_bpt, wid_hpt);//**********************!!!				
				//if(ang < 0.0)	return kFalse;
				ads_polar(wid_bpt, wid_ang, wid_BasePoint_D, wid_hpt);	//wid_hpt : 윈도우 시작점..
				ads_polar(wid_hpt, wid_ang+DTR(90), 1000, tpt);       //***********

				ads_inters(wid_PO[i].spt, wid_PO[i].ept, wid_hpt, tpt, 0, wid_hpt);
				//wid_ang = ads_angle(wid_bpt, wid_hpt);//*************
				//if(wid_ang < 0.0)	return kFalse;
				if (ads_distance(wid_bpt, wid_PO[i].spt)
                            < ads_distance(wid_bpt, wid_PO[i].ept))
				{
					wid_AutoPick_D = ads_distance(wid_PO[i].spt, wid_hpt);
					//ads_polar(wid_PO[i].spt, wid_ang, wid_AutoPick_D, wid_hpt);
				}
				else
				{
					wid_AutoPick_D = ads_distance(wid_PO[i].ept, wid_hpt);
					//ads_polar(wid_PO[i].ept, wid_ang, wid_AutoPick_D, wid_hpt);
				}
				CurWI.APickDist = wid_AutoPick_D;
				wid_AutoPick_D = pdist;		// 왜 쓸데없이 대입을 하지?
				break;
			
			case 1: //AutoPick
				if (m_pWindowCFG->getCheckPoint()) 
				{
					if (ads_distance(wid_hpt, wid_PO[i].spt)
						   < ads_distance(wid_hpt, wid_PO[i].ept))
					{
						/*ads_polar(wid_PO[i].spt,
								  ads_angle(wid_PO[i].spt, wid_PO[i].ept),
								  ads_distance(wid_PO[i].spt, wid_PO[i].ept)/2,
								  mpt);
						if (ads_distance(wid_hpt, wid_PO[i].spt)
							 < ads_distance(wid_hpt, mpt))
						{ //--- Not midpoint...
							ads_polar(wid_PO[i].spt,
									  ads_angle(wid_PO[i].spt, wid_PO[i].ept),
									  wid_AutoPick_D,
									  wid_hpt);
						}
						else
						{ //--- Midpoint... ---
							ads_polar(mpt,
									  ads_angle(wid_PO[i].ept, wid_PO[i].spt),
									  CurWI.Width/2,
									  wid_hpt);
						}*/
						wid_ang = ads_angle(wid_hpt, wid_PO[i].ept);
						ads_polar(wid_PO[i].spt, wid_ang, 
							wid_AutoPick_D, wid_hpt);
					}
					else
					{
						/*ads_polar(wid_PO[i].spt,
								  ads_angle(wid_PO[i].spt, wid_PO[i].ept),
								  ads_distance(wid_PO[i].spt, wid_PO[i].ept)/2,
								  mpt);
						if (ads_distance(wid_hpt, wid_PO[i].ept)
							 < ads_distance(wid_hpt, mpt))
						{ //Not midpoint
							ads_polar(wid_PO[i].ept,
									  ads_angle(wid_PO[i].ept, wid_PO[i].spt),
									  wid_AutoPick_D,
									  wid_hpt);
						}
						else
						{ //Midpoint
							ads_polar(mpt,
									  ads_angle(wid_PO[i].spt, wid_PO[i].ept),
									  CurWI.Width/2,
									  wid_hpt);
						}*/
						wid_ang = ads_angle(wid_hpt, wid_PO[i].spt);
						ads_polar(wid_PO[i].ept, wid_ang, 
							wid_AutoPick_D, wid_hpt);
					}
				}
				else
				{
					//윈도우의 찍은점을 창 생성 중심이 될 수 있도록
					//수정함으로써 벽체의 중심에 넣을 수 있는 방법을 모색.
					//어느쪽으로 창을 생성시킬것인지를 결정하는 루틴
					if (ads_distance(wid_hpt, wid_PO[i].spt)
						   < ads_distance(wid_hpt, wid_PO[i].ept))
						 wid_ang = ads_angle(wid_hpt, wid_PO[i].ept);
					else wid_ang = ads_angle(wid_hpt, wid_PO[i].spt);
					//ads_command(RTSTR, "POINT", RTPOINT, wid_hpt, RTNONE);
					
					//ryu code : 기준점의 위치를 설정
						if(wid_DatumPoint == 1) //중앙
							ads_polar(wid_hpt, wid_ang+PI, wid_WinSize/2., wid_hpt);
					else if(wid_DatumPoint == 2) //오른쪽
							ads_polar(wid_hpt, wid_ang+PI, wid_WinSize, wid_hpt);

					//ads_command(RTSTR, "POINT", RTPOINT, wid_hpt, RTNONE);
				}
				break;
			}
		}
		ads_relrb(rent);
	}
	ads_ssfree(ss);
	return 1;
}

int wid_check_direction()
{
	ads_name ss, ename;
	int i, j, chk = 0;
	long len=0;
	//double ag;
	ads_point pt1, pt2;
	struct resbuf *rent=NULL, *rh0=NULL, *rh8=NULL, *rh10=NULL, *rh11=NULL;
	TCHAR tmp_fin[256]=_T("\0"), tmp_col[256]=_T("\0"), tmp_wal[256]=_T("\0");   
	CString LAYER;
	/*
	//strcpy(tmp_fin, setlayer("C12"));
	setlayer(_T("C12"), tmp_fin); // modified by lado    
	//strcpy(tmp_col, setlayer("C02"));
	setlayer(_T("C02"), tmp_col); // modified by lado    
	//strcpy(tmp_wal, setlayer("C05"));
	setlayer(_T("C05"), tmp_wal); // modified by lado    
	*/
	//-- ryu modify start...2007/10/30
	Check_Layer(_T("C12"), tmp_fin);	LAYER= tmp_fin;
	setLayer(LAYER);
	Check_Layer(_T("C02"), tmp_col);	LAYER= tmp_col;
	setLayer(LAYER);
	Check_Layer(_T("C05"), tmp_wal);	LAYER= tmp_wal;
	setLayer(LAYER);
	//-- ryu modify start...2007/10/30
	
	ads_polar(wid_hpt, wid_ang+DTR(90), 500, pt1);
	ads_polar(wid_hpt, wid_ang+DTR(270), 500, pt2);

	if (ads_ssget(_T("C"), pt1, pt2, NULL, ss) != RTNORM) return 0;   
	ads_sslength(ss, (Adesk::Int32*)&len);

	for(i = 0; i < len; i++)
	{
		ads_ssname(ss, i, ename);
		rent = ads_entget(ename);
		rh8 = assoc(rent, 8);
		rh0 = assoc(rent, 0);

		if (_tcscmp(rh0->resval.rstring,_T("LINE"))==0 &&   
			(_tcscmp(rh8->resval.rstring,tmp_fin)==0 ||    
			_tcscmp(rh8->resval.rstring,tmp_col)==0 ||    
			_tcscmp(rh8->resval.rstring,tmp_wal)==0))     
		{ 
			rh10 = assoc(rent, 10);
			rh11 = assoc(rent, 11);
			ads_point_set(rh10->resval.rpoint, wid_PO[chk].spt);
			ads_point_set(rh11->resval.rpoint, wid_PO[chk].ept);
			
		/// 2001/07/30 lado가 막음	-> CpDoor와 같은 구현으로 통일하기 위해
		//	ag = ads_angle(rh10->resval.rpoint, rh11->resval.rpoint);
		//	ads_polar(wid_hpt, ag+DTR(90), 500, pt1);
		//	ads_polar(wid_hpt, ag+DTR(270), 500, pt2);
        ///////////////////////////////////////////////////////////////////

			if (ads_inters(pt1, pt2,
					wid_PO[chk].spt, wid_PO[chk].ept, 0,
					wid_PO[chk].ipt) == RTNORM)
			{
				wid_PO[chk].dt = ads_distance(pt1, wid_PO[chk].ipt);
				ads_name_set(ename, wid_PO[chk].sd);
				chk = chk + 1;
			}
		}
		ads_relrb(rent);
	}

	if (chk <  2)
	{
		ads_printf(_T("\n<*ERROR*> 벽체를 정확하게 선택하세요."));  
		ads_ssfree(ss);
		return 0;
	}

	wid_Len = chk;
	for(i = 0; i < chk-1; i++)
	{
		for(j = i+1; j < chk; j++)
		{
			if (wid_PO[i].dt < wid_PO[j].dt)
			{
				wid_TP[0] = wid_PO[i];
				wid_PO[i] = wid_PO[j];
				wid_PO[j] = wid_TP[0];
			}
		}
	}
	
	if (ads_distance(wid_hpt, wid_PO[0].ipt) >
		ads_distance(wid_hpt, wid_PO[chk-1].ipt))
	{
		for(i=0; i<chk-1; i++)
		{
			for(j=i+1; j<chk; j++)
			{
				if (wid_PO[i].dt > wid_PO[j].dt)
				{
					wid_TP[0] = wid_PO[i];
					wid_PO[i] = wid_PO[j];
					wid_PO[j] = wid_TP[0];
				}
			}
		}
	}
	ads_point_set(wid_PO[0].ipt, wid_hpt);
	ads_point_set(wid_PO[chk-1].ipt, wid_dpt);

	// (skc)wid_angle값을 보정한다.
	if (wid_AutoPick == 1)
	{
		double slen = ads_distance(wid_hpt, wid_PO[0].spt);
		double elen = ads_distance(wid_hpt, wid_PO[0].ept);
		if (slen < elen) wid_ang = ads_angle(wid_hpt, wid_PO[0].ept);
		else wid_ang = ads_angle(wid_hpt, wid_PO[0].spt);
	}
	else
	{
		ads_polar(wid_hpt, wid_ang, wid_WinSize, pt1);
		ads_polar(pt1, wid_ang + DTR(90), 1000, pt2);
		ads_point pc;
		ads_inters(wid_PO[0].spt, wid_PO[0].ept, pt1, pt2, 0, pc);
		wid_ang = ads_angle(wid_hpt, pc);
	}

	CurWI.WindowAng = wid_ang;
	ads_point_set(wid_hpt, CurWI.StartPt);

	// window opening direction angle
	wid_dang = ads_angle(wid_dpt, wid_hpt);

	ads_ssfree(ss);
	return 1;
}

// ------------------------------------------------------------------------------//
// 변수를 바꿔줘야 할 부분..
//
int wid_plan_draw()
{
	wid_Gap_Size = m_pWindowCFG->getGapSize();
	CurWI.Width = m_pWindowCFG->getOpenSize();
	if (wid_Gap_Size > 0.0) CurWI.Width = CurWI.Width + (wid_Gap_Size * 2.0);
	wid_WinSize = CurWI.Width;

	wid_set_gap_point();
	wid_set_margin_point();
	//wid_check_angle();

	if (m_pWindowCFG->getMethod() != CWindowCFG::MLine)
		wid_wall_break();

	switch (m_pWindowCFG->getDetailSimple()) {
	case CWindowCFG::Detail :
		switch(wid_Sld1)
		{
		case 1: wid_d1_plan_draw(); break;
		case 2: wid_d2_plan_draw(); break;
		case 3: wid_d3_plan_draw(); break;
		case 4: wid_d4_plan_draw(); break;
		case 5: wid_d5_plan_draw(); break;
		case 6: wid_d6_plan_draw(); break;
		case 7: 
			wid_SlideSize = m_pWindowCFG->getSlideSize1();
			wid_d7_plan_draw(); 
			break;
		case 8: wid_d8_plan_draw(); break;
		case 9: wid_d9_plan_draw(); break;
		case 10: 
			wid_CaseNum = (int)(m_pWindowCFG->getOpenSize() / m_pWindowCFG->getSlideSize1());
			wid_d10_plan_draw(); 
			break;
		}
		break;
	case CWindowCFG::Simple :
		if (m_pWindowCFG->getMethod() != CWindowCFG::MLine)
			wid_ang = ads_angle(wid_dpt, wid_hpt) + PI/2;
		switch (wid_Sld1) {
		case 1: wid_s1_plan_draw(); break;
		case 2: wid_s2_plan_draw(); break;
		case 3: wid_s3_plan_draw(); break;
		case 4: wid_s4_plan_draw(); break;
		case 5: wid_s5_plan_draw(); break;
		case 6: wid_s6_plan_draw(); break;
		case 7: wid_s7_plan_draw(); break;
		case 8: wid_s8_plan_draw(); break;
		case 9: wid_s9_plan_draw(); break;
		case 10: wid_s10_plan_draw(); break;
		} 
		break;
	}
	
	wid_FrameFlag = 0;

	return RTNORM;
}

//******************************************************************************
void wid_set_gap_point()
{
	ads_polar(CurWI.TangentPt, CurWI.WindowAng, wid_Gap_Size, CurWI.TangentPt);
	ads_polar(CurWI.StartPt, CurWI.WindowAng, wid_Gap_Size, CurWI.StartPt);
	CurWI.Width = CurWI.Width - wid_Gap_Size*2;
}

void wid_set_margin_point()
{
  ads_polar(CurWI.TangentPt, CurWI.AngleOfTwoPt+DTR(180), wid_Margin, CurWI.TangentPt);
  //ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), wid_Margin, CurWI.StartPt);
}

void wid_check_angle()
{
	if ((int)(CurWI.WindowAng + DTR(90)) == (int)CurWI.AngleOfTwoPt)
	{
		ads_polar(CurWI.TangentPt, CurWI.WindowAng, CurWI.Width, CurWI.TangentPt);
		ads_polar(CurWI.StartPt, CurWI.WindowAng, CurWI.Width, CurWI.StartPt);
		CurWI.WindowAng = CurWI.WindowAng + DTR(180);
		if ((CurWI.WindowAng >= DTR(270) && CurWI.WindowAng < DTR(360)) &&
			(CurWI.AngleOfTwoPt >= DTR(0) && CurWI.AngleOfTwoPt < DTR(90)))
		{
			ads_polar(CurWI.TangentPt, CurWI.WindowAng, CurWI.Width, CurWI.TangentPt);
			ads_polar(CurWI.StartPt, CurWI.WindowAng, CurWI.Width, CurWI.StartPt);
			CurWI.WindowAng = CurWI.WindowAng + DTR(180);
		}
	}
}

void wid_vline_draw1()
{
	double wf;
	ads_point mpt1, p1, p2;

	set_color((short)wid_WinColor);

	switch(wid_SteelFrame_F)
	{
	case 0: // defined frame widths
		if (m_pWindowCFG->getMarginSelect() == 0) { // center of wall depth
			if (wid_WoodFrame_F == 0) wf = wid_SteelFrameSize;
			else wf = wid_SteelFrameSize + wid_WoodFrameSize;
			ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
				(wid_WallThk-wf)/2 + wf/2,
				mpt1);
		}
		else { // defined offset margin
			if (wid_WoodFrame_F == 0) wf = wid_SteelFrameSize;
			else wf = wid_SteelFrameSize + wid_WoodFrameSize; 
			ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
				wid_Margin + wf/2,
				mpt1);
		}
        break;
    case 1: // undefined frame widths -> wall thickness
		wf = wid_WallThk; 
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
			wid_WallThk/2,
			mpt1);
        break;
	} 

//	double sp = wf/2 + 100;
	double sp = wid_WallThk/2 + 100; // 2001.05.07 lado가 고침.
	ads_polar(mpt1, CurWI.WindowAng, CurWI.Width/2, mpt1);
	ads_polar(mpt1, CurWI.AngleOfTwoPt, sp, p1);
	ads_polar(mpt1, CurWI.AngleOfTwoPt+DTR(180), sp, p2);

	ads_command(RTSTR, _T("line"), RTPOINT, p1, RTPOINT, p2, RTSTR, _T(""), 0);   

}

void wid_d1_plan_draw()
{
	ads_point pt1;

	Make_Clayer(wid_Layer);

	//draw both side frame
	wid_steelframe_draw1();
	wid_steelframe_draw2();

	//right side window leaf draw	
	if (m_pWindowCFG->getMarginSelect() == 0) {
		//draw at the center wall
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
			wid_WallThk/2 + 3, pt1);
	}
	else {
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
			(wid_Margin + wid_SteelFrameSize/2) + 3, pt1);
	}
	ads_polar(pt1, CurWI.WindowAng, 30, pt1);
	wid_steelwin_draw1(pt1);

	//left side window leaf draw
	if (m_pWindowCFG->getMarginSelect() == 0) {
		//draw at the center wall
		ads_polar(CurWI.StartPt,
			CurWI.AngleOfTwoPt+DTR(180),
			wid_WallThk/2-33,
			pt1);
	}
	else {
		ads_polar(CurWI.StartPt,
			CurWI.AngleOfTwoPt+DTR(180),
			(wid_Margin + wid_SteelFrameSize/2) - 33,
			pt1);
	}
	ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2-20, pt1);
	wid_steelwin_draw1(pt1);
	
	wid_vline_draw1();	//수직 중심선
}
/////////////////////////////////////////////////////////////////////////////
void wid_steelframe_draw1()
{
	double wf;
	ads_point pt1, pt2, pt3, pt4, pt5, pt6, pt7, pt8;
	ads_point tpt4, tpt7, tpt8;

	switch(wid_SteelFrame_F)
	{
	case 0:
		// defined frame widths
		if (m_pWindowCFG->getMarginSelect() == 0)
		{
			// center of wall depth
			if (wid_WoodFrame_F == 0) { // widthout wood frame
				wf = wid_SteelFrameSize;
				ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
					(wid_WallThk-wf)/2 + wid_SteelFrameSize - 25,
					pt1);
			}
			else
			{ 
				// width wood frame
				wf = wid_SteelFrameSize + wid_WoodFrameSize;
				ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
					(wid_WallThk-wf)/2 + wid_WoodFrameSize + wid_SteelFrameSize - 25,
					pt1);
			}
		}
		else 
		{ 
			// defined offset margin
			if (wid_WoodFrame_F == 0)
			{
				// widthout wood frame
				wf = wid_SteelFrameSize;
				ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
					wid_Margin + wid_SteelFrameSize - 25,
					pt1);
			}
			else
			{
				// width wood frame
				wf = wid_SteelFrameSize + wid_WoodFrameSize;
				ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
					wid_Margin + wid_WoodFrameSize + wid_SteelFrameSize - 25,
					pt1);
			}
		}

		if (wid_Sld1 == 7) {
			ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180), 25, pt2);
			ads_polar(pt2, CurWI.WindowAng, 40, pt3);
			ads_polar(pt3, CurWI.AngleOfTwoPt, wid_SteelFrameSize/2, pt4);
			ads_polar(pt4, CurWI.WindowAng+DTR(180), 20, pt5);
			ads_polar(pt5, CurWI.AngleOfTwoPt, wid_SteelFrameSize/2, pt6);
			ads_polar(pt6, CurWI.WindowAng+DTR(180), 20, pt7);
			ads_polar(pt7, CurWI.AngleOfTwoPt+DTR(180), 25, pt8);
		}
		else 
		{
			ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180), 25, pt2);
			ads_polar(pt2, CurWI.WindowAng, 20, pt3);
			ads_polar(pt3, CurWI.AngleOfTwoPt, wid_SteelFrameSize/2, pt4);
			ads_polar(pt4, CurWI.WindowAng, 20, pt5);
			ads_polar(pt5, CurWI.AngleOfTwoPt, wid_SteelFrameSize/2, pt6);
			ads_polar(pt6, CurWI.WindowAng+DTR(180), 40, pt7);
			ads_polar(pt7, CurWI.AngleOfTwoPt+DTR(180), 25, pt8);
		}
        break;
    case 1:
		// undefined frame widths -> wall thickness
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), wid_WallThk-25, pt1);
        ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180), 25, pt2);
		ads_polar(pt2, CurWI.WindowAng, 20, pt3);
        ads_polar(pt3, CurWI.AngleOfTwoPt, wid_WallThk/2, pt4);
        ads_polar(pt4, CurWI.WindowAng, 20, pt5);
        ads_polar(pt5, CurWI.AngleOfTwoPt, wid_WallThk/2, pt6);
		ads_polar(pt6, CurWI.WindowAng+DTR(180), 40, pt7);
        ads_polar(pt7, CurWI.AngleOfTwoPt+DTR(180), 25, pt8);
        break;
	} 

	//순수 창문 size
	double ww = m_pWindowCFG->getOpenSize();

	set_color((short)wid_SillColor);
	switch(wid_Sld1)
	{
	case  1:
	case  3:
		ads_polar(pt3, CurWI.WindowAng, ww - 60, tpt4);
		ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,tpt4,RTSTR,_T(""),0);   
		break;
    case  4:
    case  6:
    case  7:
    case  8:
        if (wid_FrameFlag == 0) {
			ads_polar(pt6, CurWI.WindowAng, ww-60, tpt7);
			ads_command(RTSTR,_T("line"),RTPOINT,pt6,RTPOINT,tpt7,RTSTR,_T(""),0);   

			if (wid_Sld1 == 4 || wid_Sld1 == 8)
			{
				ads_polar(pt3, CurWI.WindowAng, ww-40, tpt4);
				ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,tpt4,RTSTR,_T(""),0);   
				wid_FrameFlag = 1;
			}
			else if (wid_Sld1 == 7)
			{
				ads_polar(pt3, CurWI.WindowAng, ww-80, tpt8);
				ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,tpt8,RTSTR,_T(""),0);   
				wid_FrameFlag = 1;
			}
			else
			{
				ads_polar(pt3, CurWI.WindowAng, ww-40, tpt8);
				ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,tpt8,RTSTR,_T(""),0);   
				wid_FrameFlag = 1;
			}
		}
        break;
	}

	set_color((short)wid_FrameColor);
	ads_command(RTSTR,_T("pline"), RTPOINT, pt1,   
							   RTPOINT, pt2,
							   RTPOINT, pt3,
							   RTPOINT, pt4,
							   RTPOINT, pt5,
							   RTPOINT, pt6,
							   RTPOINT, pt7,
							   RTPOINT, pt8,
							   RTSTR, _T(""),   
							   0);

}

void wid_steelwin_draw1(ads_point pt1)
{
	ads_point pt2, pt3, pt4;
	ads_point pt5, pt6, pt7, pt8;
	ads_point wpt1, wpt2, wpt3, wpt4;

	set_color((short)wid_WinColor);
	ads_polar(pt1, CurWI.WindowAng, 40, pt2);
	ads_polar(pt2, CurWI.AngleOfTwoPt+DTR(180), 30, pt3);
	ads_polar(pt3, CurWI.WindowAng+DTR(180), 40, pt4);

	ads_polar(pt2, CurWI.WindowAng, CurWI.Width/2-90, pt5);
	ads_polar(pt5, CurWI.WindowAng, 40, pt6);
	ads_polar(pt6, CurWI.AngleOfTwoPt+DTR(180), 30, pt7);
	ads_polar(pt7, CurWI.WindowAng+DTR(180), 40, pt8);

	ads_polar(pt3, CurWI.AngleOfTwoPt, 11, wpt3);
	ads_polar(wpt3, CurWI.AngleOfTwoPt, 8, wpt1);
	ads_polar(pt8, CurWI.AngleOfTwoPt, 11, wpt4);
	ads_polar(wpt4, CurWI.AngleOfTwoPt, 8, wpt2);

	ads_command(RTSTR,_T("pline"),RTPOINT,pt1, RTPOINT,pt2,   
		RTPOINT,pt3, RTPOINT,pt4, RTSTR,_T("c"), 0);   

	ads_command(RTSTR,_T("line"),RTPOINT,pt2,RTPOINT,pt5,RTSTR,_T(""),0);  
	ads_command(RTSTR,_T("line"),RTPOINT,wpt1,RTPOINT,wpt2,RTSTR,_T(""),0);  
	ads_command(RTSTR,_T("line"),RTPOINT,wpt3,RTPOINT,wpt4,RTSTR,_T(""),0);  
	ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,pt7,RTSTR,_T(""),0);  

	ads_command(RTSTR,_T("pline"),RTPOINT,pt5, RTPOINT,pt6, RTPOINT,pt7,  
				RTPOINT,pt8, RTSTR,_T("c"), 0);  
}

void wid_steelframe_draw2()
{
	double wf;
	ads_point pt1, pt2, pt3, pt4, pt5, pt6, pt7, pt8, tpt7;
	
	ads_polar(CurWI.StartPt, CurWI.WindowAng, CurWI.Width, pt1);	
	
	switch(wid_SteelFrame_F)
	{
	case 0:
		// defined frame widths
		if (m_pWindowCFG->getMarginSelect() == 0)
		{ // center of wall depth
			if (wid_WoodFrame_F == 0)
			{ // widthout wood frame
				wf = wid_SteelFrameSize;
				ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180),
					(wid_WallThk-wf)/2 + wid_SteelFrameSize - 25,
					pt1);
			}
			else
			{ // width wood frame
				wf = wid_SteelFrameSize + wid_WoodFrameSize;
				ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180),
					(wid_WallThk-wf)/2 + wid_WoodFrameSize + wid_SteelFrameSize - 25,
					pt1);
			}
		}
		else
		{
			// defined offset margin
			if (wid_WoodFrame_F == 0)
			{ // widthout wood frame
				wf = wid_SteelFrameSize;
				ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180),
					wid_Margin + wid_SteelFrameSize - 25,
					pt1);
			}
			else
			{ // width wood frame
				wf = wid_SteelFrameSize + wid_WoodFrameSize;
				ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180),
					wid_Margin + wid_WoodFrameSize + wid_SteelFrameSize - 25,
					pt1);
			}
		}
        ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180), 25, pt2);
        ads_polar(pt2, CurWI.WindowAng+DTR(180), 40, pt3);
        ads_polar(pt3, CurWI.AngleOfTwoPt, wid_SteelFrameSize/2, pt4);
        ads_polar(pt4, CurWI.WindowAng, 20, pt5);
        ads_polar(pt5, CurWI.AngleOfTwoPt, wid_SteelFrameSize/2, pt6);
        ads_polar(pt6, CurWI.WindowAng, 20, pt7);
        ads_polar(pt7, CurWI.AngleOfTwoPt+DTR(180), 25, pt8);
        break;
    case 1: // undefined frame widths -> wall thickness
		ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180), wid_WallThk-25, pt1);
        ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180), 25, pt2);
        ads_polar(pt2, CurWI.WindowAng+DTR(180), 40, pt3);
        ads_polar(pt3, CurWI.AngleOfTwoPt, wid_WallThk/2, pt4);
        ads_polar(pt4, CurWI.WindowAng, 20, pt5);
        ads_polar(pt5, CurWI.AngleOfTwoPt, wid_WallThk/2, pt6);
        ads_polar(pt6, CurWI.WindowAng, 20, pt7);
        ads_polar(pt7, CurWI.AngleOfTwoPt+DTR(180), 25, pt8);
        break;
	} 

	set_color((short)wid_SillColor);
	if (wid_Sld1 == 1)
	{
		ads_polar(pt6, CurWI.WindowAng+DTR(180), CurWI.Width-60, tpt7);
		ads_command(RTSTR,_T("line"),RTPOINT,pt6,RTPOINT,tpt7,RTSTR,_T(""),0);  
	}

	if (wid_Sld1 == 8)
	{
		ads_polar(pt3, CurWI.WindowAng+DTR(180), CurWI.Width-80, tpt7);
		ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,tpt7,RTSTR,_T(""),0);  
		ads_polar(pt6, CurWI.WindowAng+DTR(180), CurWI.Width-40, tpt7);
		ads_command(RTSTR,_T("line"),RTPOINT,pt6,RTPOINT,tpt7,RTSTR,_T(""),0);  
	}
  
	set_color((short)wid_FrameColor);
	ads_command(RTSTR,_T("pline"), RTPOINT, pt1,  
							   RTPOINT, pt2,
							   RTPOINT, pt3,
							   RTPOINT, pt4,
							   RTPOINT, pt5,
							   RTPOINT, pt6,
							   RTPOINT, pt7,
							   RTPOINT, pt8,
							   RTSTR, _T(""),  
							   0);

}

void wid_d2_plan_draw()
{
	ads_point pt1;

	Make_Clayer(wid_Layer);

	wid_woodframe_draw1();
	wid_woodframe_draw2();

	//////////////////////////////
	//right side window leaf draw	
	if (m_pWindowCFG->getMarginSelect() == 0)
	{ 
		//draw at the center wall
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
			wid_WallThk/2 + 3, pt1);
	}
	else
	{
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
			(wid_Margin + wid_WoodFrameSize/2) + 3, pt1);
	}
	ads_polar(pt1, CurWI.WindowAng, 35, pt1);
	wid_woodwin_draw1(pt1);

	///////////////////////////////
	//left side window leaf draw
	if (m_pWindowCFG->getMarginSelect() == 0)
	{
		//draw at the center wall
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
			wid_WallThk/2 - 38,
			pt1);
	}
	else
	{
		ads_polar(CurWI.StartPt,
			CurWI.AngleOfTwoPt+DTR(180),
			wid_Margin + wid_WoodFrameSize/2 - 38,
			pt1);
	}
	ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2-40, pt1);
	wid_woodwin_draw1(pt1);

	wid_vline_draw1();

}

void wid_woodwin_draw1(ads_point pt1)
{
	ads_point	pt2, pt3, pt4, pt5, pt6,
				pt7, pt8, mpt1, mpt2;

	set_color((short)wid_WinColor);
	ads_polar(pt1, CurWI.WindowAng, 80, pt2);
	ads_polar(pt2, CurWI.AngleOfTwoPt+DTR(180), 35, pt3);
	ads_polar(pt3, CurWI.WindowAng+DTR(180), 80, pt4);

	ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2 - 75, pt5);
	ads_polar(pt5, CurWI.WindowAng, 80, pt6);
	ads_polar(pt6, CurWI.AngleOfTwoPt+DTR(180), 35, pt7);
	ads_polar(pt7, CurWI.WindowAng+DTR(180), 80, pt8);

	ads_polar(pt3, CurWI.AngleOfTwoPt, 35/2, mpt1);
	ads_polar(pt8, CurWI.AngleOfTwoPt, 35/2, mpt2);

	ads_command(RTSTR,_T("pline"),RTPOINT,pt1,  
                            RTPOINT,pt2,
                            RTPOINT,pt3,
                            RTPOINT,pt4,
                            RTSTR,_T("c"),  
                            0);
	ads_command(RTSTR,_T("pline"),RTPOINT,pt5,  
                            RTPOINT,pt6,
                            RTPOINT,pt7,
                            RTPOINT,pt8,
                            RTSTR,_T("c"),  
                            0);
	ads_command(RTSTR,_T("line"),RTPOINT,pt2,RTPOINT,pt5,RTSTR,_T(""),0);  
	ads_command(RTSTR,_T("line"),RTPOINT,mpt1,RTPOINT,mpt2,RTSTR,_T(""),0);  
	ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,pt8,RTSTR,_T(""),0);  
}

void wid_woodframe_draw1()
{
	double wf;
	ads_point	pt1, pt2, pt3, pt4,
		        pt5, pt6, pt7, pt8,
			    tpt3, tpt8;


	switch(wid_WoodFrame_F)
	{
    case 0: 
		// defined frame widths
		if (m_pWindowCFG->getMarginSelect() == 0)
		{
			// center at the wall
			if (wid_SteelFrame_F == 0) wf = wid_WoodFrameSize;
			else wf = wid_WoodFrameSize + wid_SteelFrameSize; 
			ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
				(wid_WallThk-wf)/2 + wid_WoodFrameSize, pt1);
		}
		else
		{ 
			// edge offset
			ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
				wid_Margin + wid_WoodFrameSize, pt1);
		}

        if (wid_Sld1 == 2 || wid_Sld1 == 3 || wid_Sld1 == 5 || wid_Sld1 == 6)
        {
			ads_polar(pt1, CurWI.WindowAng, 45, pt2);
			ads_polar(pt2, CurWI.AngleOfTwoPt, wid_WoodFrameSize/2 - 41, pt3);
			ads_polar(pt3, CurWI.WindowAng+DTR(180), 20, pt4);
			ads_polar(pt4, CurWI.AngleOfTwoPt, 41, pt5);
			ads_polar(pt5, CurWI.WindowAng, 20, pt6);
			ads_polar(pt6, CurWI.AngleOfTwoPt, wid_WoodFrameSize/2, pt7);
			ads_polar(pt7, CurWI.WindowAng+DTR(180), 45, pt8);
        }
        else
        {
			ads_polar(pt1, CurWI.WindowAng, 45, pt2);
			ads_polar(pt2, CurWI.AngleOfTwoPt, wid_WoodFrameSize/2, pt3);
			ads_polar(pt3, CurWI.WindowAng+DTR(180), 20, pt4);
			ads_polar(pt4, CurWI.AngleOfTwoPt, 41, pt5);
			ads_polar(pt5, CurWI.WindowAng, 20, pt6);
			ads_polar(pt6, CurWI.AngleOfTwoPt, wid_WoodFrameSize/2 - 41, pt7);
			ads_polar(pt7, CurWI.WindowAng+DTR(180), 45, pt8);
        }
        break;
    case 1:
		// wood frame의 폭이 벽두께와 동일
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), wid_WallThk, pt1);
        if (wid_Sld1 == 2 || wid_Sld1 == 3 || wid_Sld1 == 5 || wid_Sld1 == 6)
        {
			ads_polar(pt1, CurWI.WindowAng, 45, pt2);
			ads_polar(pt2, CurWI.AngleOfTwoPt, wid_WallThk/2 - 41, pt3);
			ads_polar(pt3, CurWI.WindowAng+DTR(180), 20, pt4);
			ads_polar(pt4, CurWI.AngleOfTwoPt, 41, pt5);
			ads_polar(pt5, CurWI.WindowAng, 20, pt6);
			ads_polar(pt6, CurWI.AngleOfTwoPt, wid_WallThk/2, pt7);
			ads_polar(pt7, CurWI.WindowAng+DTR(180), 45, pt8);
        }
        else
        {
			ads_polar(pt1, CurWI.WindowAng, 45, pt2);
			ads_polar(pt2, CurWI.AngleOfTwoPt, wid_WallThk/2, pt3);
			ads_polar(pt3, CurWI.WindowAng+DTR(180), 20, pt4);
			ads_polar(pt4, CurWI.AngleOfTwoPt, 41, pt5);
			ads_polar(pt5, CurWI.WindowAng, 20, pt6);
			ads_polar(pt6, CurWI.AngleOfTwoPt, wid_WallThk/2 - 41, pt7);
			ads_polar(pt7, CurWI.WindowAng+DTR(180), 45, pt8);
        }
        break;
	}
	set_color((short)wid_SillColor);

	if (wid_Sld1 == 2 || wid_Sld1 == 3)
	{
		ads_polar(pt2, CurWI.WindowAng, CurWI.Width-90, tpt3);
		ads_command(RTSTR,_T("line"),RTPOINT,pt2,RTPOINT,tpt3,RTSTR,_T(""),0);  
	}
	if (wid_Sld1 == 5 || wid_Sld1 == 6)
	{
		if (wid_FrameFlag == 1) return;
		if (wid_Sld1 == 6 && (wid_WoodFrame_F == 1 && wid_SteelFrame_F == 0))
		{
			ads_polar(pt2, CurWI.WindowAng, CurWI.Width*2-150, tpt3);
			ads_polar(pt7, CurWI.WindowAng, CurWI.Width*2-150, tpt8);
		}
		//else if (wid_Sld1 == 6 && (wid_WoodFrame_F == 0 && wid_SteelFrame_F == 1))
		//{
		//	ads_polar(pt2, CurWI.WindowAng, CurWI.Width-90, tpt3);
		//	ads_polar(pt7, CurWI.WindowAng, CurWI.Width-90, tpt8);
		//}
		else
		{
			ads_polar(pt2, CurWI.WindowAng, CurWI.Width-90, tpt3);
			ads_polar(pt7, CurWI.WindowAng, CurWI.Width-90, tpt8);
		}
		ads_command(RTSTR,_T("line"),RTPOINT,pt2,RTPOINT,tpt3,RTSTR,_T(""),0);  
		ads_command(RTSTR,_T("line"),RTPOINT,pt7,RTPOINT,tpt8,RTSTR,_T(""),0);  
		wid_FrameFlag = 1;
	}
	set_color((short)wid_FrameColor);

	ads_command(RTSTR,_T("pline"), RTPOINT, pt1, RTPOINT, pt2, RTPOINT, pt3,  
		RTPOINT, pt4, RTPOINT, pt5, RTPOINT, pt6, RTPOINT, pt7, RTPOINT, pt8,
		RTSTR,_T("c"), 0);  
  
}

void wid_woodframe_draw2()
{
	double wf;
	ads_point	pt1, pt2, pt3, pt4,
				pt5, pt6, pt7, pt8, tpt8;
	
	ads_polar(CurWI.StartPt, CurWI.WindowAng, CurWI.Width, pt1);

	switch(wid_WoodFrame_F)
	{
    case 0:
		// defined frame width
		if (m_pWindowCFG->getMarginSelect() == 0)
		{
			// center at the wall
			if (wid_SteelFrame_F == 0) wf = wid_WoodFrameSize;
			else wf = wid_WoodFrameSize + wid_SteelFrameSize; 
			ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180),
				(wid_WallThk-wf)/2 + wid_WoodFrameSize, pt1);
		}
		else
		{
			// edge offset
			ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180),
				wid_Margin + wid_WoodFrameSize, pt1);
		}
        ads_polar(pt1, CurWI.WindowAng+DTR(180), 45, pt2);
        ads_polar(pt2, CurWI.AngleOfTwoPt, wid_WoodFrameSize/2, pt3);
        ads_polar(pt3, CurWI.WindowAng, 20, pt4);
        ads_polar(pt4, CurWI.AngleOfTwoPt, 41, pt5);
        ads_polar(pt5, CurWI.WindowAng+DTR(180), 20, pt6);
        ads_polar(pt6, CurWI.AngleOfTwoPt, wid_WoodFrameSize/2 - 41, pt7);
        ads_polar(pt7, CurWI.WindowAng, 45, pt8);
        break;
    case 1: // undefined frame widths -> wall thikness
		ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180), wid_WallThk, pt1);
        ads_polar(pt1, CurWI.WindowAng+DTR(180), 45, pt2);
        ads_polar(pt2, CurWI.AngleOfTwoPt, wid_WallThk/2, pt3);
        ads_polar(pt3, CurWI.WindowAng, 20, pt4);
        ads_polar(pt4, CurWI.AngleOfTwoPt, 41, pt5);
        ads_polar(pt5, CurWI.WindowAng+DTR(180), 20, pt6);
        ads_polar(pt6, CurWI.AngleOfTwoPt, wid_WallThk/2 - 41, pt7);
        ads_polar(pt7, CurWI.WindowAng, 45, pt8);
        break;
	}

	if (wid_Sld1 == 2 || wid_Sld1 == 3)
	{
		ads_polar(pt7, CurWI.WindowAng+DTR(180), CurWI.Width-90, tpt8);
		set_color((short)wid_SillColor);
		ads_command(RTSTR,_T("line"),RTPOINT,pt7,RTPOINT,tpt8,RTSTR,_T(""),0);  
	}
	set_color((short)wid_FrameColor);

	ads_command(RTSTR,_T("pline"), RTPOINT, pt1, RTPOINT, pt2, RTPOINT, pt3,  
				RTPOINT, pt4, RTPOINT, pt5, RTPOINT, pt6, RTPOINT, pt7,
				RTPOINT, pt8, RTSTR,_T("c"), 0);  

}

void wid_d3_plan_draw()
{
	ads_point pt1;
	ads_real  dist;

	Make_Clayer(wid_Layer);

	dist = wid_WoodFrameSize + wid_SteelFrameSize;

	/////////////////////////////////////
	// draw wood window
	wid_SteelFrame_F = 1;
	wid_WoodFrame_F = 0;

	wid_woodframe_draw1();
	wid_woodframe_draw2();

	//right side window leaf draw	
	if (m_pWindowCFG->getMarginSelect() == 0)
	{
		//draw at the center wall
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
			(wid_WallThk-dist)/2 + wid_WoodFrameSize/2 + 3, 
			pt1);
	}
	else
	{
		// defined offset margin
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
			wid_Margin + wid_WoodFrameSize/2 + 3,
			pt1);
	}
	ads_polar(pt1, CurWI.WindowAng, 35, pt1);
	wid_woodwin_draw1(pt1);
	

	//left side window leaf draw
	if (m_pWindowCFG->getMarginSelect() == 0)
	{
		//draw at the center wall
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
			(wid_WallThk-dist)/2 + wid_WoodFrameSize/2 - 38,
			pt1);
	}
	else
	{
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
			wid_Margin + wid_WoodFrameSize/2 - 38,
			pt1);
	}
	ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2-40, pt1);
	wid_woodwin_draw1(pt1);

	/////////////////////////////////////
	// draw aluminum window 
	wid_SteelFrame_F = 0;
	wid_WoodFrame_F = 1;
	wid_steelframe_draw1();
	wid_steelframe_draw2();

	//right side window leaf draw	
	if (m_pWindowCFG->getMarginSelect() == 0) { //draw at the center wall
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
			(wid_WallThk-dist)/2 + wid_WoodFrameSize + wid_SteelFrameSize/2 + 3, 
			pt1);
	}
	else { // defined offset margin
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
			wid_Margin + wid_WoodFrameSize + wid_SteelFrameSize/2 + 3,
			pt1);
	}
	ads_polar(pt1, CurWI.WindowAng, 30, pt1);
	wid_steelwin_draw1(pt1);

	//left side window leaf draw
	if (m_pWindowCFG->getMarginSelect() == 0) {
		//draw at the center wall
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
			(wid_WallThk-dist)/2 + wid_WoodFrameSize + wid_SteelFrameSize/2 - 33,
			pt1);
	}
	else {
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180),
			wid_Margin + wid_WoodFrameSize + wid_SteelFrameSize/2 - 33,
			pt1);
	}
	ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2 - 20, pt1);
	wid_steelwin_draw1(pt1);

	wid_SteelFrame_F = 0;
	wid_WoodFrame_F = 1;
	wid_vline_draw1();
	wid_SteelFrame_F = 0;
	wid_WoodFrame_F = 0;
}

void wid_swap_pt_dang()
{
  ads_point tpt;

  CurWI.AngleOfTwoPt = CurWI.AngleOfTwoPt+DTR(180); //Change angle...
  ads_point_set(CurWI.TangentPt, tpt); //Swap point...
  ads_point_set(CurWI.StartPt, CurWI.TangentPt);
  ads_point_set(tpt, CurWI.StartPt);
}
void wid_mirr_frame1()
{
  ads_point pt1, pt2;

  ads_polar(CurWI.StartPt, CurWI.WindowAng, CurWI.Width/2, pt1);
  ads_polar(pt1, CurWI.AngleOfTwoPt, 1000, pt2);
  ads_command(RTSTR,_T("mirror"),RTSTR,_T("l"),  
                             RTSTR,_T(""),  
                             RTPOINT,pt1,
                             RTPOINT,pt2,
                             RTSTR,_T(""),  
                             0);
}
void wid_mirr_vline()
{
  ads_point pt1, pt2;

  ads_polar(CurWI.StartPt, CurWI.WindowAng, CurWI.Width/2, pt1);
  ads_polar(pt1, CurWI.AngleOfTwoPt, 1000, pt2);
  ads_command(RTSTR,_T("mirror"),RTSTR,_T("l"),  
                             RTSTR,_T(""),  
                             RTPOINT,pt1,
                             RTPOINT,pt2,
                             RTSTR,_T(""),  
                             0);
}
void wid_d4_plan_draw()
{
	ads_point pt1, tpt, tpt1;
	ads_real Tmpsize;

	Make_Clayer(wid_Layer);
	Tmpsize = CurWI.Width;

	ads_point_set(CurWI.TangentPt, tpt);
	ads_point_set(CurWI.StartPt, tpt1);

	wid_steelframe_draw1();
	wid_mirr_frame1();

	CurWI.Width = CurWI.Width/2+30;
	double sp;
	if (m_pWindowCFG->getMarginSelect() == 0)
		 sp = wid_WallThk/2 + 3;
	else sp = (wid_Margin + wid_SteelFrameSize/2) + 3;
	ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), sp, pt1);
	
	ads_polar(pt1, CurWI.WindowAng, 30, pt1);
	wid_steelwin_draw1(pt1);

	ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2 - 50, pt1);
	ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180), -36, pt1);
	wid_steelwin_draw1(pt1);

	ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2 - 10, pt1);
	wid_steelwin_draw1(pt1);

	ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2 - 50, pt1);
	ads_polar(pt1, CurWI.AngleOfTwoPt, -36, pt1);
	wid_steelwin_draw1(pt1);

	wid_vline_draw1();
	CurWI.Width = (CurWI.Width - 30)*2;
	wid_vline_draw1();
	CurWI.Width = Tmpsize;
	CurWI.Width = (CurWI.Width - 20)/2*3;
	wid_vline_draw1();
	CurWI.Width = Tmpsize;
}

void wid_d5_plan_draw()
{
	ads_point pt1;
	ads_real Tmpsize;

	Make_Clayer(wid_Layer);
	Tmpsize = CurWI.Width;

	wid_woodframe_draw1();
	wid_mirr_frame1();

	CurWI.Width = CurWI.Width/2+35;

	double sp;
	if (m_pWindowCFG->getMarginSelect() == 0)
		 sp = wid_WallThk/2 + 3;
	else sp = (wid_Margin + wid_WoodFrameSize/2) + 3;
	ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), sp, pt1);

	ads_polar(pt1, CurWI.WindowAng, 35, pt1);
	wid_woodwin_draw1(pt1);

	ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2 - 75, pt1);
	ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180), -41, pt1);
	wid_woodwin_draw1(pt1);

	ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2 + 5, pt1);
	wid_woodwin_draw1(pt1);

	ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2 - 75, pt1);
	ads_polar(pt1, CurWI.AngleOfTwoPt, -41, pt1);
	wid_woodwin_draw1(pt1);

	wid_vline_draw1();
	CurWI.Width = (CurWI.Width - 35)*2;
	wid_mirr_vline();
	wid_vline_draw1();
	CurWI.Width = Tmpsize;
}

void wid_d6_plan_draw()
{
	ads_point pt1;
	ads_real  Tmpsize, dist;

	Make_Clayer(wid_Layer);
	Tmpsize = CurWI.Width;

	/////////////////////////////////////
	// draw wood window

	wid_SteelFrame_F = 1;
	wid_WoodFrame_F = 0;
	wid_woodframe_draw1();
    wid_mirr_frame1();
	
	dist = wid_WoodFrameSize + wid_SteelFrameSize;
	CurWI.Width = CurWI.Width/2+35;
	
	double sp;
	if (m_pWindowCFG->getMarginSelect() == 0)
		 sp = (wid_WallThk-dist)/2 + wid_WoodFrameSize/2 + 3;
	else sp = (wid_Margin + wid_WoodFrameSize/2) + 3;

	ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), sp, pt1);
    ads_polar(pt1, CurWI.WindowAng, 35, pt1);
    wid_woodwin_draw1(pt1);

    ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2 - 75, pt1);
    ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180), -41, pt1);
    wid_woodwin_draw1(pt1);

    ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2 + 5, pt1);
    wid_woodwin_draw1(pt1);

    ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2 - 75, pt1);
    ads_polar(pt1, CurWI.AngleOfTwoPt, -41, pt1);
    wid_woodwin_draw1(pt1);

	////////////////////////////////
	// steel
	CurWI.Width = Tmpsize;
	wid_SteelFrame_F = 0;
    wid_WoodFrame_F = 1;
	wid_FrameFlag = 0;

    wid_steelframe_draw1();
    wid_mirr_frame1();

    CurWI.Width = CurWI.Width/2+30;

	if (m_pWindowCFG->getMarginSelect() == 0)
		 sp = (wid_WallThk-dist)/2 + wid_WoodFrameSize + wid_SteelFrameSize/2 + 3;
	else sp = (wid_Margin + wid_WoodFrameSize + wid_SteelFrameSize/2) + 3;

	ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), sp, pt1);
    ads_polar(pt1, CurWI.WindowAng, 30, pt1);
    wid_steelwin_draw1(pt1);

    ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2 - 50, pt1);
    ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180), -36, pt1);
    wid_steelwin_draw1(pt1);

    ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2 - 10, pt1);
    wid_steelwin_draw1(pt1);

    ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2 - 50, pt1);
    ads_polar(pt1, CurWI.AngleOfTwoPt, -36, pt1);
    wid_steelwin_draw1(pt1);

	wid_vline_draw1();
	CurWI.Width = Tmpsize;
	wid_mirr_vline();
	wid_vline_draw1();

	wid_SteelFrame_F = 0;
	wid_WoodFrame_F = 0;

}

void wid_d7_plan_draw()
{
	ads_point pt1;
	ads_real Tmpsize;
	double sp;

	Make_Clayer(wid_Layer);
	wid_SteelFrame_F = 0;

	switch(wid_Side)
	{
    case 0: // left hand side slide
        wid_steelframe_draw1();
    
		if (m_pWindowCFG->getMarginSelect() == 0)
			 sp = (wid_WallThk-wid_SteelFrameSize)/2 + wid_SteelFrameSize/2 - 33;
		else sp = (wid_Margin + wid_SteelFrameSize/2) - 33;
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), sp, pt1);
        ads_polar(pt1, CurWI.WindowAng, 30, pt1);
        wid_steelwin_draw2(pt1);
        
		if (m_pWindowCFG->getMarginSelect() == 0)
			 sp = (wid_WallThk-wid_SteelFrameSize)/2 + wid_SteelFrameSize/2 + 3;
		else sp = (wid_Margin + wid_SteelFrameSize/2) + 3;
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), sp, pt1);
        ads_polar(pt1, CurWI.WindowAng, wid_SlideSize-20, pt1);
        wid_steelwin_draw3(pt1);
        
        wid_steelframe_draw7();
        break;
    
	case 1: // right hand side sliding
		wid_steelframe_draw2();

		if (m_pWindowCFG->getMarginSelect() == 0)
			 sp = (wid_WallThk-wid_SteelFrameSize)/2 + wid_SteelFrameSize/2 + 3;
		else sp = (wid_Margin + wid_SteelFrameSize/2) + 3;
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), sp, pt1);
		ads_polar(pt1, CurWI.WindowAng, 40, pt1);
		wid_steelwin_draw3(pt1);
        
		if (m_pWindowCFG->getMarginSelect() == 0)
			 sp = (wid_WallThk-wid_SteelFrameSize)/2 + wid_SteelFrameSize/2 - 33;
		else sp = (wid_Margin + wid_SteelFrameSize/2) - 33;
		ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), sp, pt1);
		ads_polar(pt1, CurWI.WindowAng, CurWI.Width - wid_SlideSize - 20, pt1);
		wid_steelwin_draw2(pt1);
		
		wid_steelframe_draw7();
        break;
	}

	Tmpsize = CurWI.Width;
	switch(wid_Side)
	{
	case 0: CurWI.Width = wid_SlideSize*2; break;
	case 1: CurWI.Width = (CurWI.Width - wid_SlideSize)*2; break;
	}
	wid_vline_draw1();
	CurWI.Width = Tmpsize;
}

void wid_steelframe_draw7()
{
	ads_point pt1, pt2, pt3, pt4, pt5, pt6, tpt;

	Make_Clayer(wid_Layer);
	set_color((short)wid_FrameColor);

	double sp;
	if (m_pWindowCFG->getMarginSelect() == 0)
		 sp = (wid_WallThk-wid_SteelFrameSize)/2 + wid_SteelFrameSize/2;
	else sp = wid_Margin + wid_SteelFrameSize/2;
	ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), sp, pt1);

	switch(wid_Side)
	{
    case 0: // left hand side sliding
		ads_polar(pt1, CurWI.WindowAng, CurWI.Width, pt1);
        ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180), wid_SteelFrameSize/2-25, pt1);
        ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180), 25, pt2);
        ads_polar(pt2, CurWI.WindowAng+DTR(180), 40, pt3);
        ads_polar(pt3, CurWI.AngleOfTwoPt, wid_SteelFrameSize, pt4);
        ads_polar(pt4, CurWI.WindowAng, 40, pt5);
        ads_polar(pt5, CurWI.AngleOfTwoPt+DTR(180), 25, pt6);
        break;
    case 1: // right hand side sliding
        ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180), wid_SteelFrameSize/2-25, pt1);
        ads_polar(pt1, CurWI.AngleOfTwoPt+DTR(180), 25, pt2);
        ads_polar(pt2, CurWI.WindowAng, 40, pt3);
        ads_polar(pt3, CurWI.AngleOfTwoPt, wid_SteelFrameSize, pt4);
        ads_polar(pt4, CurWI.WindowAng+DTR(180), 40, pt5);
        ads_polar(pt5, CurWI.AngleOfTwoPt+DTR(180), 25, pt6);
        break;
	}
	ads_command(RTSTR,_T("pline"),RTPOINT,pt1,  
                            RTPOINT,pt2,
                            RTPOINT,pt3,
                            RTPOINT,pt4,
                            RTPOINT,pt5,
                            RTPOINT,pt6,
                            RTSTR,_T(""),  
                            0);
	
	if (wid_Side == 1) {
		ads_polar(pt3, CurWI.WindowAng, wid_WinSize-60, tpt);
		ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,tpt,RTSTR,_T(""),0);  
		ads_polar(pt4, CurWI.WindowAng, wid_WinSize-60, tpt);
		ads_command(RTSTR,_T("line"),RTPOINT,pt4,RTPOINT,tpt,RTSTR,_T(""),0);  
	}

}

void wid_steelwin_draw2(ads_point pt1)
{
  ads_point pt2, pt3, pt4,
            pt5, pt6, pt7, pt8,
            wpt1, wpt2, wpt3, wpt4;

  Make_Clayer(wid_Layer);
  set_color((short)wid_WinColor);
  ads_polar(pt1, CurWI.WindowAng, 40, pt2);
  ads_polar(pt2, CurWI.AngleOfTwoPt+DTR(180), 30, pt3);
  ads_polar(pt3, CurWI.WindowAng+DTR(180), 40, pt4);

  ads_polar(pt1, CurWI.WindowAng, wid_SlideSize - 50, pt5);
  ads_polar(pt5, CurWI.WindowAng, 40, pt6);
  ads_polar(pt6, CurWI.AngleOfTwoPt+DTR(180), 30, pt7);
  ads_polar(pt7, CurWI.WindowAng+DTR(180), 40, pt8);

  ads_polar(pt3, CurWI.AngleOfTwoPt, 11, wpt3);
  ads_polar(wpt3, CurWI.AngleOfTwoPt, 8, wpt1);
  ads_polar(pt8, CurWI.AngleOfTwoPt, 11, wpt4);
  ads_polar(wpt4, CurWI.AngleOfTwoPt, 8, wpt2);

  ads_command(RTSTR,_T("pline"),RTPOINT,pt1,  
                            RTPOINT,pt2,
                            RTPOINT,pt3,
                            RTPOINT,pt4,
                            RTSTR,_T("c"),  
                            0);

  ads_command(RTSTR,_T("line"),RTPOINT,pt2,RTPOINT,pt5,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,wpt1,RTPOINT,wpt2,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,wpt3,RTPOINT,wpt4,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,pt7,RTSTR,_T(""),0);  

  ads_command(RTSTR,_T("pline"),RTPOINT,pt5,  
                            RTPOINT,pt6,
                            RTPOINT,pt7,
                            RTPOINT,pt8,
                            RTSTR,_T("c"),  
                            0);
}
void wid_steelwin_draw3(ads_point pt1)
{
	int type;
	ads_point	pt2, pt3, pt4, pt5, pt6, pt7, pt8;
    ads_point	mpt1, mpt2, mpt3, mpt4;

	Make_Clayer(wid_Layer);
	set_color((short)wid_WinColor);
    type = wid_Sld1;

	ads_polar(pt1, CurWI.WindowAng, 40, pt2);
	ads_polar(pt2, CurWI.AngleOfTwoPt+DTR(180), wid_SteelFrameSize/2-3, pt3);
	ads_polar(pt3, CurWI.WindowAng+DTR(180), 40, pt4);
	
	switch(type)
	{
    case  7: ads_polar(pt1, CurWI.WindowAng, CurWI.Width - wid_SlideSize - 60, pt5);
             break;
    case  8: ads_polar(pt1, CurWI.WindowAng, CurWI.Width/2 - 30, pt5);
             break;
    default: return;
	}
	
	ads_polar(pt5, CurWI.WindowAng, 40, pt6);
	ads_polar(pt6, CurWI.AngleOfTwoPt+DTR(180), wid_SteelFrameSize/2-3, pt7);
	ads_polar(pt7, CurWI.WindowAng+DTR(180), 40, pt8);
	ads_polar(pt3, CurWI.AngleOfTwoPt, (wid_SteelFrameSize/2-11)/2, mpt3);
	ads_polar(pt8, CurWI.AngleOfTwoPt, (wid_SteelFrameSize/2-11)/2, mpt4);
	ads_polar(mpt3, CurWI.AngleOfTwoPt, 11, mpt1);
	ads_polar(mpt4, CurWI.AngleOfTwoPt, 11, mpt2);

	ads_command(RTSTR,_T("pline"),RTPOINT,pt1,  
                            RTPOINT,pt2,
                            RTPOINT,pt3,
                            RTPOINT,pt4,
                            RTSTR,_T("c"),  
                            0);
	ads_command(RTSTR,_T("pline"),RTPOINT,pt5,  
                            RTPOINT,pt6,
                            RTPOINT,pt7,
                            RTPOINT,pt8,
                            RTSTR,_T("c"),  
                            0);

	ads_command(RTSTR,_T("line"),RTPOINT,pt2,RTPOINT,pt5,RTSTR,_T(""),0);  
	ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,pt8,RTSTR,_T(""),0);  
	ads_command(RTSTR,_T("line"),RTPOINT,mpt1,RTPOINT,mpt2,RTSTR,_T(""),0);  
	ads_command(RTSTR,_T("line"),RTPOINT,mpt3,RTPOINT,mpt4,RTSTR,_T(""),0);  
}

void wid_d8_plan_draw()
{
	ads_point pt1;
	ads_real Tmpsize;
	double sp;

	Make_Clayer(wid_Layer);
	wid_SteelFrame_F = 0;
	wid_WoodFrame_F = 0;
	Tmpsize = CurWI.Width;

	wid_steelframe_draw2();
	wid_mirr_frame1();

	if (m_pWindowCFG->getMarginSelect() == 0)
		 sp = (wid_WallThk-wid_SteelFrameSize)/2 + wid_SteelFrameSize/2 - 33;
	else sp = (wid_Margin + wid_SteelFrameSize/2) - 33;
	ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), sp, pt1);
	ads_polar(pt1, CurWI.WindowAng, 30, pt1);
	CurWI.Width = wid_SlideSize1*2;
	wid_steelwin_draw1(pt1);
	
	wid_vline_draw1();
	CurWI.Width = Tmpsize;

	if (m_pWindowCFG->getMarginSelect() == 0)
		 sp = (wid_WallThk-wid_SteelFrameSize)/2 + wid_SteelFrameSize/2 + 3;
	else sp = (wid_Margin + wid_SteelFrameSize/2) + 3;
	ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), sp, pt1);
	ads_polar(pt1, CurWI.WindowAng, wid_SlideSize1-20, pt1);
	CurWI.Width = (CurWI.Width - wid_SlideSize1 - wid_SlideSize2 + 30)*2;
	wid_steelwin_draw3(pt1);
	
	CurWI.Width = Tmpsize;
	if (m_pWindowCFG->getMarginSelect() == 0)
		 sp = (wid_WallThk-wid_SteelFrameSize)/2 + wid_SteelFrameSize/2 - 33;
	else sp = (wid_Margin + wid_SteelFrameSize/2) - 33;
	ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), sp, pt1);
	ads_polar(pt1, CurWI.WindowAng, CurWI.Width-wid_SlideSize2-20, pt1);
	CurWI.Width = wid_SlideSize2*2;
	wid_steelwin_draw1(pt1);
	
	CurWI.Width = Tmpsize;
	CurWI.Width = (CurWI.Width - wid_SlideSize2)*2;
	wid_vline_draw1();
	CurWI.Width = Tmpsize;

}

void wid_d9_plan_draw()
{
	ads_point pt1, pt2, pt3, pt4;
	ads_point pt5, pt6, pt7, pt8;

	Make_Clayer(wid_Layer);
	wid_steelframe_draw7();
	wid_mirr_frame1();
	
	double sp;
	if (m_pWindowCFG->getMarginSelect() == 0)
		 sp = (wid_WallThk-wid_SteelFrameSize)/2 + wid_SteelFrameSize/2 + 6;
	else sp = (wid_Margin + wid_SteelFrameSize/2) + 6;
	ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), sp, pt2);

	ads_polar(pt2, CurWI.WindowAng, 40, pt2);
	ads_polar(pt2, CurWI.AngleOfTwoPt+DTR(180), wid_SteelFrameSize/2-6, pt1);
	ads_polar(pt2, CurWI.AngleOfTwoPt, 12, pt3);
	ads_polar(pt3, CurWI.AngleOfTwoPt, wid_SteelFrameSize/2-6, pt4);
	ads_polar(pt1, CurWI.WindowAng, CurWI.Width - 80, pt5);
	ads_polar(pt2, CurWI.WindowAng, CurWI.Width - 80, pt6);
	ads_polar(pt3, CurWI.WindowAng, CurWI.Width - 80, pt7);
	ads_polar(pt4, CurWI.WindowAng, CurWI.Width - 80, pt8);

	set_color((short)wid_WinColor);
	ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt5,RTSTR,_T(""),0);  
	ads_command(RTSTR,_T("line"),RTPOINT,pt2,RTPOINT,pt6,RTSTR,_T(""),0);  
	ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,pt7,RTSTR,_T(""),0);  
	ads_command(RTSTR,_T("line"),RTPOINT,pt4,RTPOINT,pt8,RTSTR,_T(""),0);  
}

void wid_d10_plan_draw()
{
	int i;
	ads_point pt1, pt2, pt3, pt4, pt5, pt6, pt7, pt8;
	ads_point mpt1, mpt2, mpt3, mpt4;
	ads_real dist;

	Make_Clayer(wid_Layer);
	wid_steelframe_draw7();
	wid_mirr_frame1();
	
	double sp;
	if (m_pWindowCFG->getMarginSelect() == 0)
		 sp = (wid_WallThk-wid_SteelFrameSize)/2 + wid_SteelFrameSize/2 + 6;
	else sp = (wid_Margin + wid_SteelFrameSize/2) + 6;
	ads_polar(CurWI.StartPt, CurWI.AngleOfTwoPt+DTR(180), sp, pt2);

	ads_polar(pt2, CurWI.WindowAng, 40, pt2);
	ads_polar(pt2, CurWI.AngleOfTwoPt+DTR(180), wid_SteelFrameSize/2-6, pt1);
	ads_polar(pt2, CurWI.AngleOfTwoPt, 12, pt3);
	ads_polar(pt3, CurWI.AngleOfTwoPt, wid_SteelFrameSize/2-6, pt4);
	ads_polar(pt1, CurWI.WindowAng, CurWI.Width - 80, pt5);
	ads_polar(pt4, CurWI.WindowAng, CurWI.Width - 80, pt8);

	set_color((short)wid_WinColor);
	dist = (CurWI.Width-40)/wid_CaseNum;
	for (i = 0; i < wid_CaseNum; i++)
	{
		ads_polar(pt2, CurWI.WindowAng, dist-40, pt6);
		ads_polar(pt3, CurWI.WindowAng, dist-40, pt7);
		ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt5,RTSTR,_T(""),0);  
		ads_command(RTSTR,_T("line"),RTPOINT,pt4,RTPOINT,pt8,RTSTR,_T(""),0);  
		ads_command(RTSTR,_T("line"),RTPOINT,pt2,RTPOINT,pt6,RTSTR,_T(""),0);  
		ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,pt7,RTSTR,_T(""),0);  

		if (i == wid_CaseNum - 1) break;
		ads_polar(pt7, CurWI.AngleOfTwoPt, wid_SteelFrameSize/2-6, mpt1);
		ads_polar(mpt1, CurWI.WindowAng, 40, mpt2);
		ads_polar(mpt2, CurWI.AngleOfTwoPt+DTR(180), wid_SteelFrameSize, mpt3);
		ads_polar(mpt3, CurWI.WindowAng+DTR(180), 40, mpt4);
		ads_command(RTSTR,_T("pline"),RTPOINT,mpt1,  
                              RTPOINT,mpt2,
                              RTPOINT,mpt3,
                              RTPOINT,mpt4,
                              RTSTR,_T("c"),  
                              0);
		ads_polar(pt2, CurWI.WindowAng, dist, pt2);
		ads_polar(pt3, CurWI.WindowAng, dist, pt3);
	}
}

// AutoCAD 기본 tolerance 값 바꾸기...
// made by lado - 2002/02/25
void SetTolerance(double tol)
{
	static double oldpoint, oldvector;
	if (tol > 0.0) {
		oldpoint = AcGeContext::gTol.equalPoint();
		oldvector = AcGeContext::gTol.equalVector();
		AcGeContext::gTol.setEqualPoint(tol);
		AcGeContext::gTol.setEqualVector(tol);
	}
	else {
		AcGeContext::gTol.setEqualPoint(oldpoint);
		AcGeContext::gTol.setEqualVector(oldvector);
	}
}

/////////////////////////////////////////////////////////////////////////
// Wall break
void wid_wall_break()
{
	TCHAR wid_fin[256]=_T("\0"), tmp[256]=_T("\0"), entlayer[256];  
	CString LAYER;
	/*
	//strcpy(wid_fin,setlayer("C12"));
	setlayer(_T("C12"), wid_fin); // modified by lado  
	*/
	//-- ryu modify start...2007/10/30
	Check_Layer(_T("C12"), wid_fin);	LAYER= wid_fin;
	setLayer(LAYER);
	//-- ryu modify start...2007/10/30
	
	if(_tcsicmp(wid_Layer,_T("\0")) == 0){   
		/*
		//strcpy(wid_Layer, setlayer("C07"));
		setlayer(_T("C07"), wid_Layer); // modified by lado  
		*/
		//-- ryu modify start...2007/10/30
		Check_Layer(_T("C07"), wid_Layer);	LAYER= wid_Layer;
		setLayer(LAYER);
		//-- ryu modify start...2007/10/30
	}
	else Make_Clayer(wid_Layer);

	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	acdbGetObjectId(objId, wid_PO[0].sd);
	acdbOpenObject(pEnt, objId, AcDb::kForRead);
	_stprintf(entlayer, _T("%s"), pEnt->layer());  
	pEnt->close();

	// 좌표값이 큰 공간에서 window를 그려 넣을 때 생기던 문제 해결...
	SetTolerance(0.0001); // added by lado - 2002/02/25

	switch(wid_Len)
	{
	case 2:
		/*
		//strcpy(tmp, setlayer("C02"));
		setlayer(_T("C02"), tmp); // modified by lado  
		*/
		//-- ryu modify start...2007/10/30
		Check_Layer(_T("C02"), tmp);	LAYER= tmp;
		setLayer(LAYER);
		//-- ryu modify start...2007/10/30
		wid_wall_edit1(wid_PO[0].ipt, wid_PO[1].ipt, 0, 1);
		//if (wid_Sill == 1) wid_simple_sill();
		break;
	case 3:
		/*
		//strcpy(tmp, setlayer("C02"));
		setlayer(_T("C02"), tmp); // modified by lado  
		*/
		//-- ryu modify start...2007/10/30
		Check_Layer(_T("C02"), tmp);	LAYER= tmp;
		setLayer(LAYER);
		//-- ryu modify start...2007/10/30
		if (_tcsicmp(entlayer, wid_fin) == 0)  
		{
			wid_fin_edit2(0);
			wid_wall_edit1(wid_PO[1].ipt, wid_PO[2].ipt, 1, 2);
		}
		else
		{
			wid_fin_edit2(1);
			wid_wall_edit1(wid_PO[0].ipt, wid_PO[1].ipt, 0, 1);
		}
		break;
	case 4:
		if (_tcsicmp(entlayer, wid_fin) == 0)   
		{
			/*
			//strcpy(tmp, setlayer("C02"));
			setlayer(_T("C02"), tmp); // modified by lado     
			*/
			//-- ryu modify start...2007/10/30
			Check_Layer(_T("C02"), tmp);	LAYER= tmp;
			setLayer(LAYER);
			//-- ryu modify start...2007/10/30
			wid_fin_edit2(0);
			wid_wall_edit1(wid_PO[1].ipt, wid_PO[2].ipt, 1, 2);
		}
		else
		{
			/*
			//strcpy(tmp, setlayer("C02"));
			setlayer(_T("C02"), tmp); // modified by lado    
			*/
			//-- ryu modify start...2007/10/30
			Check_Layer(_T("C02"), tmp);	LAYER= tmp;
			setLayer(LAYER);
			//-- ryu modify start...2007/10/30
			wid_wall_edit1(wid_PO[0].ipt, wid_PO[3].ipt, 0, 3);
			/*
			//strcpy(tmp, setlayer("C05"));
			setlayer(_T("C05"), tmp); // modified by lado    
			*/
			//-- ryu modify start...2007/10/30
			Check_Layer(_T("C05"), tmp);	LAYER= tmp;
			setLayer(LAYER);
			//-- ryu modify start...2007/10/30
			wid_wall_edit2(wid_PO[1].ipt, wid_PO[2].ipt, 1, 2);
			//if (wid_Sill == 1) wid_simple_sill();
		}
		break;
	case 5:
		if (_tcsicmp(entlayer, wid_fin) == 0)    
		{
			wid_fin_edit2(0);
			/*
			//strcpy(tmp, setlayer("C02"));
			setlayer(_T("C02"), tmp); // modified by lado    
			*/
			//-- ryu modify start...2007/10/30
			Check_Layer(_T("C02"), tmp);	LAYER= tmp;
			setLayer(LAYER);
			//-- ryu modify start...2007/10/30
			wid_wall_edit1(wid_PO[1].ipt, wid_PO[4].ipt, 1, 4);
			/*
			//strcpy(tmp, setlayer("C05"));
			setlayer(_T("C05"), tmp); // modified by lado    
			*/
			//-- ryu modify start...2007/10/30
			Check_Layer(_T("C05"), tmp);	LAYER= tmp;
			setLayer(LAYER);
			//-- ryu modify start...2007/10/30
			wid_wall_edit2(wid_PO[2].ipt, wid_PO[3].ipt, 2, 3);
		}
		else
		{
			wid_fin_edit2(1);
			/*
			//strcpy(tmp, setlayer("C02"));
			setlayer(_T("C02"), tmp); // modified by lado    
			*/
			//-- ryu modify start...2007/10/30
			Check_Layer(_T("C02"), tmp);	LAYER= tmp;
			setLayer(LAYER);
			//-- ryu modify start...2007/10/30
			wid_wall_edit1(wid_PO[0].ipt, wid_PO[3].ipt, 0, 3);
			/*
			//strcpy(tmp, setlayer("C05"));
			setlayer(_T("C05"), tmp); // modified by lado    
			*/
			//-- ryu modify start...2007/10/30
			Check_Layer(_T("C05"), tmp);	LAYER= tmp;
			setLayer(LAYER);
			//-- ryu modify start...2007/10/30
			wid_wall_edit2(wid_PO[1].ipt, wid_PO[2].ipt, 1, 2);
		}
		break;
	case 6:
		wid_fin_edit2(0);
		/*
		//strcpy(tmp, setlayer("C02"));
		setlayer(_T("C02"), tmp); // modified by lado    
		*/
		//-- ryu modify start...2007/10/30
		Check_Layer(_T("C02"), tmp);	LAYER= tmp;
		setLayer(LAYER);
		//-- ryu modify start...2007/10/30
		wid_wall_edit1(wid_PO[1].ipt, wid_PO[4].ipt, 1, 4);
		/*
		//strcpy(tmp, setlayer("C05"));
		setlayer(_T("C05"), tmp); // modified by lado    
		*/
		//-- ryu modify start...2007/10/30
		Check_Layer(_T("C05"), tmp);	LAYER= tmp;
		setLayer(LAYER);
		//-- ryu modify start...2007/10/30
		wid_wall_edit2(wid_PO[2].ipt, wid_PO[3].ipt, 2, 3);
		break;
	}
	if (wid_Sill == 1) wid_simple_sill();
	//strcpy(tmp, setlayer("C07"));

	// tolerance를 초기값으로 되돌려줌...
	SetTolerance(-1); // added by lado - 2002/02/25
}

void wid_fin_edit1(int i)
{
	ads_point ipt1, ipt2;
	ads_point wFpt2, Wpt, Wpt1, Wpt2;
	AcDbObjectId objId, newId1, newId2;
	TCHAR Layer[256];    
	CString LAYER;
	switch(wid_Len)
	{
    case 3:
		if (i == 0)
		{
			ads_polar(wid_PO[0].ipt, wid_ang, wid_WinSize, ipt1);
			acdbGetObjectId(objId, wid_PO[0].sd);
			rxEntity::breakLine(objId, asPnt3d(wid_PO[0].ipt), asPnt3d(ipt1), newId1, newId2);
			acdbGetAdsName(wid_PO[0].sd, newId1);
			//ads_command(RTSTR, "break", RTENAME, wid_PO[0].sd,
			//		RTPOINT, wid_PO[0].ipt,
			//		RTPOINT, ipt1,
            //        0);
		}
		else
		{
			ads_polar(wid_PO[2].ipt, wid_ang, wid_WinSize, ipt1);
			acdbGetObjectId(objId, wid_PO[2].sd);
			rxEntity::breakLine(objId, asPnt3d(wid_PO[2].ipt), asPnt3d(ipt1), newId1, newId2);
			acdbGetAdsName(wid_PO[2].sd, newId1);
			//ads_command(RTSTR, "break", RTENAME, wid_PO[2].sd,
			//			RTPOINT, wid_PO[2].ipt,
			//			RTPOINT, ipt1,
			//			0);
		}
		break;
    case 4:
		ads_polar(wid_PO[0].ipt, wid_ang, wid_WinSize, ipt1);
		ads_polar(wid_PO[3].ipt, wid_ang, wid_WinSize, ipt2);
		acdbGetObjectId(objId, wid_PO[0].sd);
		rxEntity::breakLine(objId, asPnt3d(wid_PO[0].ipt), asPnt3d(ipt1), newId1, newId2);
		acdbGetAdsName(wid_PO[0].sd, newId1);

		acdbGetObjectId(objId, wid_PO[3].sd);
		rxEntity::breakLine(objId, asPnt3d(wid_PO[3].ipt), asPnt3d(ipt2), newId1, newId2);
		acdbGetAdsName(wid_PO[3].sd, newId1);
		//ads_command(RTSTR, "break", RTENAME, wid_PO[0].sd,
		//			RTPOINT, wid_PO[0].ipt,
		//			RTPOINT, ipt1,
		//			0);
		//ads_command(RTSTR, "break", RTENAME, wid_PO[3].sd,
		//			RTPOINT, wid_PO[3].ipt,
		//			RTPOINT, ipt2,
		//			0);

		ads_polar(wid_PO[i].ipt, wid_ang, wid_WinSize, Wpt);
		ads_polar(wid_PO[wid_Len-1].ipt, wid_ang, wid_WinSize, wFpt2);

		ads_polar(wid_PO[i+1].ipt, wid_ang, wid_WinSize, Wpt1);
		ads_polar(wid_PO[wid_Len-2].ipt, wid_ang, wid_WinSize, Wpt2);
		
		/*
		//sprintf(Layer, "%s", setlayer("C12"));
		setlayer(_T("C12"), Layer); // modified by lado   
		*/
		//-- ryu modify start...2007/10/30
		Check_Layer(_T("C12"), Layer);	LAYER= Layer;
		setLayer(LAYER);
		//-- ryu modify start...2007/10/30
		rxEntity::createLine(asPnt3d(wid_PO[i].ipt), asPnt3d(wid_PO[i+1].ipt), Layer);
		rxEntity::createLine(asPnt3d(Wpt), asPnt3d(Wpt1), Layer);
		rxEntity::createLine(asPnt3d(wid_PO[wid_Len-1].ipt), 
			asPnt3d(wid_PO[wid_Len-2].ipt), Layer);
		rxEntity::createLine(asPnt3d(wFpt2), asPnt3d(Wpt2), Layer);
		//ads_command(RTSTR,"line",RTPOINT,wid_PO[i].ipt,RTPOINT,wid_PO[i+1].ipt,RTSTR,"",0);
		//ads_command(RTSTR,"line",RTPOINT,Wpt,RTPOINT,Wpt1,RTSTR,"",0);
		//ads_command(RTSTR,"line",RTPOINT,wid_PO[wid_Len-1].ipt,RTPOINT,wid_PO[wid_Len-2].ipt,RTSTR,"",0);
		//ads_command(RTSTR,"line",RTPOINT,wFpt2,RTPOINT,Wpt2,RTSTR,"",0);

		break;
    case 5:
		if (i == 0)
		{
			ads_polar(wid_PO[0].ipt, wid_ang, wid_WinSize, ipt1);
			acdbGetObjectId(objId, wid_PO[0].sd);
			rxEntity::breakLine(objId, asPnt3d(wid_PO[0].ipt), asPnt3d(ipt1), newId1, newId2);
			acdbGetAdsName(wid_PO[0].sd, newId1);
			//ads_command(RTSTR, "break", RTENAME, wid_PO[0].sd,
			//			RTPOINT, wid_PO[0].ipt,
			//			RTPOINT, ipt1,
			//			0);
		}
		else
		{
			ads_polar(wid_PO[4].ipt, wid_ang, wid_WinSize, ipt1);
			acdbGetObjectId(objId, wid_PO[4].sd);
			rxEntity::breakLine(objId, asPnt3d(wid_PO[4].ipt), asPnt3d(ipt1), newId1, newId2);
			acdbGetAdsName(wid_PO[4].sd, newId1);
			//ads_command(RTSTR, "break", RTENAME, wid_PO[4].sd,
			//			RTPOINT, wid_PO[4].ipt,
			//			RTPOINT, ipt1,
			//			0);
		}
		break;
    case 6:
		ads_polar(wid_PO[0].ipt, wid_ang, wid_WinSize, ipt1);
		ads_polar(wid_PO[5].ipt, wid_ang, wid_WinSize, ipt2);
		acdbGetObjectId(objId, wid_PO[0].sd);
		rxEntity::breakLine(objId, asPnt3d(wid_PO[0].ipt), asPnt3d(ipt1), newId1, newId2);
		acdbGetAdsName(wid_PO[0].sd, newId1);

		acdbGetObjectId(objId, wid_PO[5].sd);
		rxEntity::breakLine(objId, asPnt3d(wid_PO[5].ipt), asPnt3d(ipt2), newId1, newId2);
		acdbGetAdsName(wid_PO[5].sd, newId1);
		/*ads_command(RTSTR, "break", RTENAME, wid_PO[0].sd,
					RTPOINT, wid_PO[0].ipt,
					RTPOINT, ipt1,
					0);
		ads_command(RTSTR, "break", RTENAME, wid_PO[5].sd,
					RTPOINT, wid_PO[5].ipt,
					RTPOINT, ipt2,
					0);*/

		ads_polar(wid_PO[i].ipt, wid_ang, wid_WinSize, Wpt);
		ads_polar(wid_PO[wid_Len-1].ipt, wid_ang, wid_WinSize, wFpt2);

		ads_polar(wid_PO[i+1].ipt, wid_ang, wid_WinSize, Wpt1);
		ads_polar(wid_PO[wid_Len-2].ipt, wid_ang, wid_WinSize, Wpt2);

		/*
		//sprintf(Layer, "%s", setlayer("C12"));
		setlayer(_T("C12"), Layer); // modified by lado   
		*/
		//-- ryu modify start...2007/10/30
		Check_Layer(_T("C12"), Layer);	LAYER= Layer;
		setLayer(LAYER);
		//-- ryu modify start...2007/10/30
		rxEntity::createLine(asPnt3d(wid_PO[i].ipt), asPnt3d(wid_PO[i+1].ipt), Layer);
		rxEntity::createLine(asPnt3d(Wpt), asPnt3d(Wpt1), Layer);
		rxEntity::createLine(asPnt3d(wid_PO[wid_Len-1].ipt), 
			asPnt3d(wid_PO[wid_Len-2].ipt), Layer);
		rxEntity::createLine(asPnt3d(wFpt2), asPnt3d(Wpt2), Layer);
		//ads_command(RTSTR,"line",RTPOINT,wid_PO[i].ipt,
		//		RTPOINT,wid_PO[i+1].ipt,RTSTR,"",0);
		//ads_command(RTSTR,"line",RTPOINT,Wpt,RTPOINT,Wpt1,RTSTR,"",0);
		//ads_command(RTSTR,"line",RTPOINT,wid_PO[wid_Len-1].ipt,
		//		RTPOINT,wid_PO[wid_Len-2].ipt,RTSTR,"",0);
		//ads_command(RTSTR,"line",RTPOINT,wFpt2,RTPOINT,Wpt2,RTSTR,"",0);
		break;
	}
}

void wid_fin_edit2(int i)
{
  	ads_real fin = 0.0;
	ads_point wFpt1, wFpt2, Wpt, Wpt1;
	AcDbObjectId objId, newId1, newId2;
	TCHAR Layer[256];   
  	CString LAYER;

	// if command is WOT
	if(WID_WOT_Flag == 0 || WID_WOT_Flag == 2)
	{
		ads_real bkin_al, bkin_dt;

		if(WID_WOT_Flag == 2)
		{
			ads_point_set(wid_hpt, wid_PO[i].ipt);
		}

		ads_polar(wid_PO[i].ipt, wid_ang, 25,Wpt1);
		ads_polar(wid_PO[wid_Len-1].ipt, wid_ang, 25,wFpt1);

		ads_polar(wid_PO[i].ipt, wid_ang, wot_o_wid, Wpt);
		ads_polar(Wpt, wid_ang+DTR(180), 25, Wpt);
		ads_polar(wid_PO[wid_Len-1].ipt, wid_ang, wot_o_wid, wFpt2);
		ads_polar(wFpt2, wid_ang+DTR(180), 25, wFpt2);

		acdbGetObjectId(objId, wid_PO[i].sd);
		rxEntity::breakLine(objId, asPnt3d(Wpt1), asPnt3d(Wpt), newId1, newId2);
		acdbGetAdsName(wid_PO[i].sd, newId1);
		acdbGetObjectId(objId, wid_PO[wid_Len-1].sd);
		rxEntity::breakLine(objId, asPnt3d(wFpt1), asPnt3d(wFpt2), newId1, newId2);
		acdbGetAdsName(wid_PO[wid_Len-1].sd, newId1);
		//ads_command(RTSTR,"break",RTENAME,wid_PO[i].sd,RTPOINT,Wpt1,RTPOINT,Wpt,0);
        //ads_command(RTSTR,"break",RTENAME,wid_PO[wid_Len-1].sd,RTPOINT,wFpt1,RTPOINT,wFpt2,0);
		if(WID_WOT_Flag == 0)  // sill line
		{
			/*
			//sprintf(Layer, "%s", setlayer("C08"));
			setlayer(_T("C08"), Layer); // modified by lado   
			*/
			//-- ryu modify start...2007/10/30
			Check_Layer(_T("C08"), Layer);	LAYER= Layer;
			setLayer(LAYER);
			//-- ryu modify start...2007/10/30
			rxEntity::createLine(asPnt3d(Wpt1), asPnt3d(Wpt), Layer);
			rxEntity::createLine(asPnt3d(wFpt1), asPnt3d(wFpt2), Layer);
			//ads_command(RTSTR,"line",RTPOINT,Wpt1,RTPOINT,Wpt,RTSTR,"",0);
			//ads_command(RTSTR,"line",RTPOINT,wFpt1,RTPOINT,wFpt2,RTSTR,"",0);
		}		
		/*
		//sprintf(Layer, "%s", setlayer("C12"));
		setlayer(_T("C12"), Layer); // modified by lado   
		*/
		//-- ryu modify start...2007/10/30
		Check_Layer(_T("C12"), Layer);	LAYER= Layer;
		setLayer(LAYER);
		//-- ryu modify start...2007/10/30
		rxEntity::createLine(asPnt3d(Wpt1), asPnt3d(wFpt1), Layer);
		rxEntity::createLine(asPnt3d(Wpt), asPnt3d(wFpt2), Layer);
		//ads_command(RTSTR,"line",RTPOINT,Wpt1,RTPOINT,wFpt1,RTSTR,"",0);
		//ads_command(RTSTR,"line",RTPOINT,Wpt,RTPOINT,wFpt2,RTSTR,"",0);

		//-----------------------------------------------------------

		bkin_al = ads_angle(wid_PO[i].ipt, wid_PO[wid_Len-1].ipt);
		bkin_dt = ads_distance(wid_PO[i].ipt, wid_PO[wid_Len-1].ipt);
		ads_polar(wid_PO[i].ipt, bkin_al, bkin_dt/2, bkin_pt);	   //

		//if(RTD(bkin_al) == 0	
		bkin_ang = RTD(wid_ang);//RTD(bkin_al + DTR(90));
		
		// point를 center로 바꾸면 wid_ang값이 유용해진다. 
		// 대신 libr.의 insert point를 바꾸면 된다.....
		//bkin_al = ads_angle(wid_PO[i].ipt, Wpt);
		//bkin_dt = ads_distance(wid_PO[i].ipt, Wpt);
		//ads_polar(bkin_pt, bkin_al, (bkin_dt+25)/2, bkin_pt);
		//

		//-----------------------------------------------------------
		return;
	}  //			

	// Eun code -------- end 97,6,5
	switch(wid_Len)
	{
    case 3: 
		if (i == 0) wid_fin_edit3(0);
		else wid_fin_edit3(2);
		break;
    case 4: 
		wid_fin_edit3(0);
		wid_fin_edit3(3);
		break;
    case 5:
		if (i == 0) wid_fin_edit3(0);
		else wid_fin_edit3(4);
		break;
    case 6:
		wid_fin_edit3(0);
		wid_fin_edit3(5);
		break;
	}
  
  
}
void wid_fin_edit3(int i)
{
	ads_real fin, fdist, ADD;
	ads_point wFpt1, wFpt2, Wpt;
	TCHAR tmp[256]=_T("\0"), TMP[256]=_T("\0");    
	AcDbObjectId objId, newId1, newId2;
	TCHAR Layer[256];    
	CString LAYER;

	ADD = DTR(180);
	ads_polar(wid_PO[i].ipt, wid_ang, wid_WinSize, Wpt);

	Make_Clayer(wid_Layer);

	switch(wid_Sld1)
	{
    case  1:
    case  4:
    case  7:
    case  8:
    case  9:
    case 10:
		if (wid_SteelFrame_F == 1)
		{
			fin = wid_Finish_W;
			/*switch(wid_Finish_F)
			{
			case 0: 
				fin = wid_Finish_W;
				break;
			case 1:
				if (wid_Margin == 0) fin = 0;
				else fin = 25;
				break;
			}
			*/
			if ((i == 0 && wid_Margin > 0) || (i != 0 && wid_Margin < 0))
			{
				ads_polar(wid_PO[i].ipt, wid_ang, fin, wid_PO[i].ipt);
				ads_polar(Wpt, wid_ang+ADD, fin, Wpt);
			}
			else
			{
				ads_polar(wid_PO[i].ipt, wid_ang, wid_Gap_Size, wid_PO[i].ipt);
				ads_polar(Wpt, wid_ang+ADD, wid_Gap_Size, Wpt);
			}
			/* finish line break... */
			acdbGetObjectId(objId, wid_PO[i].sd);
			rxEntity::breakLine(objId, asPnt3d(wid_PO[i].ipt), asPnt3d(Wpt), newId1, newId2);
			acdbGetAdsName(wid_PO[i].sd, newId1);
			//ads_command(RTSTR,"break",RTENAME,wid_PO[i].sd,
			//			RTPOINT,wid_PO[i].ipt,
			//			RTPOINT,Wpt,0);
			if ((i == 0 && wid_Margin > 0) || (i != 0 && wid_Margin < 0))
			{
				ads_polar(wid_PO[i].ipt, wid_dang+ADD, wid_Margin, wFpt1);
				ads_polar(Wpt, wid_dang+ADD, wid_Margin, wFpt2);
            
				/*
				//sprintf(Layer, "%s", setlayer("C12"));
				setlayer(_T("C12"), Layer); // modified by lado    
				*/
				//-- ryu modify start...2007/10/30
				Check_Layer(_T("C12"), Layer);	LAYER= Layer;
				setLayer(LAYER);
				//-- ryu modify start...2007/10/30
				set_color(256); 
				rxEntity::createLine(asPnt3d(wid_PO[i].ipt), asPnt3d(wFpt1), Layer);
				rxEntity::createLine(asPnt3d(Wpt), asPnt3d(wFpt2), Layer);
				//ads_command(RTSTR,"line",RTPOINT,wid_PO[i].ipt,RTPOINT,wFpt1,RTSTR,"",0);
				//ads_command(RTSTR,"line",RTPOINT,Wpt,RTPOINT,wFpt2,RTSTR,"",0);

				if (wid_Sill == 1) /* sill line draw... */
				{
					//setlayer("C07");
    				Make_Clayer(wid_Layer);
					set_color((short)wid_SillColor);
					rxEntity::createLine(asPnt3d(wid_PO[i].ipt), asPnt3d(Wpt), wid_Layer);
					//ads_command(RTSTR,"line",RTPOINT,wid_PO[i].ipt,RTPOINT,Wpt,RTSTR,"",0);
				}
			}
        }
        else
        {
			switch(i)
			{
            case 0:
				if (m_pWindowCFG->getMarginSelect() == 0) {
					fdist = ads_distance(wid_dpt, wid_hpt)/2 
						- wid_SteelFrameSize/2 + wid_Margin;
				}
				else {
					fdist = wid_Margin;
				}
				break;
            default:
				if (m_pWindowCFG->getMarginSelect() == 0) {
					fdist = ads_distance(wid_dpt, wid_hpt)/2 
						- wid_SteelFrameSize/2 - wid_Margin;
				}
				else {
					fdist = ads_distance(wid_dpt, wid_hpt) 
						- (wid_SteelFrameSize + wid_Margin);
				}
				break;
			}
			fin = wid_Finish_W;
			/*switch(wid_Finish_F)
			{
			case 0: fin = wid_Finish_W; break;
			case 1: fin = 25; break;
			}*/
			if (fdist > 0)
			{
				ads_polar(wid_PO[i].ipt, wid_ang, fin, wid_PO[i].ipt);
				ads_polar(Wpt, wid_ang+ADD, fin, Wpt);
			}
			else
			{
				ads_polar(wid_PO[i].ipt, wid_ang, wid_Gap_Size, wid_PO[i].ipt);
				ads_polar(Wpt, wid_ang+ADD, wid_Gap_Size, Wpt);
			}
			if (fdist > 0)
			{
				switch(i)
				{
				case  0:
					ads_polar(wid_PO[i].ipt, wid_dang+ADD, fdist, wFpt1);
					ads_polar(Wpt, wid_dang+ADD, fdist, wFpt2);
					break;
				default:
					ads_polar(wid_PO[i].ipt, wid_dang, fdist, wFpt1);
					ads_polar(Wpt, wid_dang, fdist, wFpt2);
					break;
				}
				/*
				//sprintf(Layer, "%s", setlayer("C12"));
				setlayer(_T("C12"), Layer); // modified by lado   
				*/
				//-- ryu modify start...2007/10/30
				Check_Layer(_T("C12"), Layer);	LAYER= Layer;
				setLayer(LAYER);
				//-- ryu modify start...2007/10/30
				set_color(256);
				rxEntity::createLine(asPnt3d(wid_PO[i].ipt), asPnt3d(wFpt1), Layer);
				rxEntity::createLine(asPnt3d(Wpt), asPnt3d(wFpt2), Layer);
				//ads_command(RTSTR,"line",RTPOINT,wid_PO[i].ipt,RTPOINT,wFpt1,RTSTR,"",0);
				//ads_command(RTSTR,"line",RTPOINT,Wpt,RTPOINT,wFpt2,RTSTR,"",0);
			}
			/* finish line break... */
			acdbGetObjectId(objId, wid_PO[i].sd);
			rxEntity::breakLine(objId, asPnt3d(wid_PO[i].ipt), asPnt3d(Wpt), newId1, newId2);
			acdbGetAdsName(wid_PO[i].sd, newId1);
			//ads_command(RTSTR,"break",RTENAME,wid_PO[i].sd,
			//			RTPOINT,wid_PO[i].ipt,
			//			RTPOINT,Wpt,0);
			if (fdist > 0 && wid_Sill == 1) /* sill line draw... */
			{
				//strcpy(tmp, setlayer("C07"));
				//sprintf(tmp, "%s", setlayer("C07"));
				Make_Clayer(wid_Layer);
				//set_color((short)wid_SillColor);
				rxEntity::createLine(asPnt3d(wid_PO[i].ipt), asPnt3d(Wpt), wid_Layer);
				//ads_command(RTSTR,"line",RTPOINT,wid_PO[i].ipt,RTPOINT,Wpt,RTSTR,"",0);
			}
		}
        break;
    case  2:
    case  5:
		if (wid_WoodFrame_F == 1)
		{
			fin = wid_Finish_W;
			/*switch(wid_Finish_F)
			{
            case 0: fin = wid_Finish_W; break;
            case 1: if (wid_Margin == 0) fin = 0;
                    else fin = 25;
                    break;
			}*/
			if ((i == 0 && wid_Margin > 0) || (i != 0 && wid_Margin < 0))
			{
				ads_polar(wid_PO[i].ipt, wid_ang, fin, wid_PO[i].ipt);
				ads_polar(Wpt, wid_ang+ADD, fin, Wpt);
			}
			else
			{
				ads_polar(wid_PO[i].ipt, wid_ang, wid_Gap_Size, wid_PO[i].ipt);
				ads_polar(Wpt, wid_ang+ADD, wid_Gap_Size, Wpt);
			}
			/* finish line break... */
			acdbGetObjectId(objId, wid_PO[i].sd);
			rxEntity::breakLine(objId, asPnt3d(wid_PO[i].ipt), asPnt3d(Wpt), newId1, newId2);
			acdbGetAdsName(wid_PO[i].sd, newId1);
			//ads_command(RTSTR,"break",RTENAME,wid_PO[i].sd,
			//			RTPOINT,wid_PO[i].ipt,
			//			RTPOINT,Wpt,0);
			if ((i == 0 && wid_Margin > 0) || (i != 0 && wid_Margin < 0))
			{
				ads_polar(wid_PO[i].ipt, wid_dang+ADD, wid_Margin, wFpt1);
				ads_polar(Wpt, wid_dang+ADD, wid_Margin, wFpt2);
				/*
				//sprintf(Layer, "%s", setlayer("C12"));
				setlayer(_T("C12"), Layer); // modified by lado   
				*/
				//-- ryu modify start...2007/10/30
				Check_Layer(_T("C12"), Layer);	LAYER= Layer;
				setLayer(LAYER);
				//-- ryu modify start...2007/10/30
				set_color(256);
				rxEntity::createLine(asPnt3d(wid_PO[i].ipt), asPnt3d(wFpt1), Layer);
				rxEntity::createLine(asPnt3d(Wpt), asPnt3d(wFpt2), Layer);
				//ads_command(RTSTR,"line",RTPOINT,wid_PO[i].ipt,RTPOINT,wFpt1,RTSTR,"",0);
				//ads_command(RTSTR,"line",RTPOINT,Wpt,RTPOINT,wFpt2,RTSTR,"",0);

				if (wid_Sill == 1) /* sill line draw... */
				{
					//strcpy(tmp, setlayer("C07"));
					Make_Clayer(wid_Layer);
					//set_color((short)wid_SillColor);
					rxEntity::createLine(asPnt3d(wid_PO[i].ipt), asPnt3d(Wpt), wid_Layer);
					//ads_command(RTSTR,"line",RTPOINT,wid_PO[i].ipt,RTPOINT,Wpt,RTSTR,"",0);
				}
			}
		}
		else
		{
			switch(i)
			{
            case  0: 
				if (m_pWindowCFG->getMarginSelect() == 0) {
					fdist = ads_distance(wid_dpt, wid_hpt)/2 - wid_WoodFrameSize/2;
				}
				else {
					fdist = wid_Margin;
				}
				break;
            default:
				if (m_pWindowCFG->getMarginSelect() == 0) {
					fdist = ads_distance(wid_dpt, wid_hpt)/2 - wid_WoodFrameSize/2;
				}
				else {
					fdist = ads_distance(wid_dpt, wid_hpt) 
						- (wid_SteelFrameSize + wid_Margin);
				}
				break;
			}
			fin = wid_Finish_W;
			/*switch(wid_Finish_F)
			{
			case 0: fin = wid_Finish_W; break;
			case 1: fin = 25; break;
			}*/

			if (fdist > 0)
			{
				ads_polar(wid_PO[i].ipt, wid_ang, fin, wid_PO[i].ipt);
				ads_polar(Wpt, wid_ang+ADD, fin, Wpt);
			}
			else
			{
				ads_polar(wid_PO[i].ipt, wid_ang, wid_Gap_Size, wid_PO[i].ipt);
				ads_polar(Wpt, wid_ang+ADD, wid_Gap_Size, Wpt);
			}
			if (fdist > 0)
			{
				switch(i)
				{
				case  0:
					ads_polar(wid_PO[i].ipt, wid_dang+ADD, fdist, wFpt1);
					ads_polar(Wpt, wid_dang+ADD, fdist, wFpt2);
					break;
				default:
					ads_polar(wid_PO[i].ipt, wid_dang, fdist, wFpt1);
					ads_polar(Wpt, wid_dang, fdist, wFpt2);
					break;
				}
				/*
				//sprintf(Layer, "%s", setlayer("C12"));
				setlayer(_T("C12"), Layer); // modified by lado   
				*/
				//-- ryu modify start...2007/10/30
				Check_Layer(_T("C12"), Layer);	LAYER= Layer;
				setLayer(LAYER);
				//-- ryu modify start...2007/10/30
				set_color(256);
				rxEntity::createLine(asPnt3d(wid_PO[i].ipt), asPnt3d(wFpt1), Layer);
				rxEntity::createLine(asPnt3d(Wpt), asPnt3d(wFpt2), Layer);
				//ads_command(RTSTR,"line",RTPOINT,wid_PO[i].ipt,RTPOINT,wFpt1,RTSTR,"",0);
				//ads_command(RTSTR,"line",RTPOINT,Wpt,RTPOINT,wFpt2,RTSTR,"",0);
			}
			/* finish line break... */
			acdbGetObjectId(objId, wid_PO[i].sd);
			rxEntity::breakLine(objId, asPnt3d(wid_PO[i].ipt), asPnt3d(Wpt), newId1, newId2);
			acdbGetAdsName(wid_PO[i].sd, newId1);
			//ads_command(RTSTR,"break",RTENAME,wid_PO[i].sd,
			//			RTPOINT,wid_PO[i].ipt,
			//			RTPOINT,Wpt,0);
			if (fdist > 0 && wid_Sill == 1) /* sill line draw... */
			{
				//strcpy(tmp, setlayer("C07"));
				Make_Clayer(wid_Layer);
				//set_color((short)wid_SillColor);
				rxEntity::createLine(asPnt3d(wid_PO[i].ipt), asPnt3d(Wpt), wid_Layer);
				//ads_command(RTSTR,"line",RTPOINT,wid_PO[i].ipt,RTPOINT,Wpt,RTSTR,"",0);
			}
		}
		break;
    
	case  3:
    case  6:
		// 이중창 / 내부=목재창 / 외부=알미늄창
		switch(i)
		{
		case  0:
			if (m_pWindowCFG->getMarginSelect() == 0)
				fdist = (wid_WallThk - (wid_WoodFrameSize+wid_SteelFrameSize))/2;
			else fdist = wid_Margin;
			break;
        default:
			if (m_pWindowCFG->getMarginSelect() == 0)
				 fdist = (wid_WallThk - (wid_WoodFrameSize+wid_SteelFrameSize))/2;
			else fdist = wid_WallThk - (wid_WoodFrameSize+wid_SteelFrameSize+wid_Margin);
			break;
		}

		fin = wid_Finish_W;
		/*switch(wid_Finish_F)
		{
        case 0: fin = wid_Finish_W; break;
        case 1: fin = 25; break;
		}*/

		if (fdist > 0)
		{
			ads_polar(wid_PO[i].ipt, wid_ang, fin, wid_PO[i].ipt);
			ads_polar(Wpt, wid_ang+ADD, fin, Wpt);
		}
		else
		{
			ads_polar(wid_PO[i].ipt, wid_ang, wid_Gap_Size, wid_PO[i].ipt);
			ads_polar(Wpt, wid_ang+ADD, wid_Gap_Size, Wpt);
		}

		if (fdist > 0)
		{
			switch(i)
			{
			case  0:
				ads_polar(wid_PO[i].ipt, wid_dang+ADD, fdist, wFpt1);
				ads_polar(Wpt, wid_dang+ADD, fdist, wFpt2);
				break;
			default:
				ads_polar(wid_PO[i].ipt, wid_dang, fdist, wFpt1);
				ads_polar(Wpt, wid_dang, fdist, wFpt2);
				break;
			}
			/*
			//sprintf(Layer, "%s", setlayer("C12"));
			setlayer(_T("C12"), Layer); // modified by lado   
			*/
			//-- ryu modify start...2007/10/30
			Check_Layer(_T("C12"), Layer);	LAYER= Layer;
			setLayer(LAYER);
			//-- ryu modify start...2007/10/30
			set_color(256);
			rxEntity::createLine(asPnt3d(wid_PO[i].ipt), asPnt3d(wFpt1), Layer);
			rxEntity::createLine(asPnt3d(Wpt), asPnt3d(wFpt2), Layer);
			//ads_command(RTSTR,"line",RTPOINT,wid_PO[i].ipt,RTPOINT,wFpt1,RTSTR,"",0);
			//ads_command(RTSTR,"line",RTPOINT,Wpt,RTPOINT,wFpt2,RTSTR,"",0);
		}

		// finish line break...
		acdbGetObjectId(objId, wid_PO[i].sd);
		rxEntity::breakLine(objId, asPnt3d(wid_PO[i].ipt), asPnt3d(Wpt), newId1, newId2);
		acdbGetAdsName(wid_PO[i].sd, newId1);
		//ads_command(RTSTR,"break",RTENAME,wid_PO[i].sd,
		//			RTPOINT,wid_PO[i].ipt,
		//			RTPOINT,Wpt,0);
		
		if (fdist > 0 && wid_Sill == 1) // sill line draw...
		{
			Make_Clayer(wid_Layer);
			rxEntity::createLine(asPnt3d(wid_PO[i].ipt), asPnt3d(Wpt), wid_Layer);
			//ads_command(RTSTR,"line",RTPOINT,wid_PO[i].ipt,RTPOINT,Wpt,RTSTR,"",0);
		}

		break;
	}

}

void wid_wall_edit1(ads_point pt1,ads_point pt2, int i, int j)
{
  ads_point ipt1, ipt2;
  TCHAR tmp[256]=_T("\0");    
  ads_name ent, ent1;
  AcDbObjectId objId;
  AcDbEntity *pEnt=NULL;
  CString LAYER;

  ads_ssget(_T("C"), pt1, pt1, NULL, ent);   
  ads_ssname(ent, 0, ent1);
  acdbGetObjectId(objId, ent1);
  acdbOpenObject(pEnt, objId, AcDb::kForRead);
  Make_Clayer(pEnt->layer());
  pEnt->close();
  
  ads_ssfree(ent);

	if(WID_WOT_Flag == 0 || WID_WOT_Flag == 2)
	{
		wid_WinSize = wot_o_wid;
	}

  // Eun code ---------- end  97,6,5
  /*
  //strcpy(tmp,setlayer("C03"));
	setlayer(_T("C03"), tmp); // modified by lado   
  */
  //-- ryu modify start...2007/10/30
  Check_Layer(_T("C03"), tmp);	LAYER= tmp;
  setLayer(LAYER);
  //-- ryu modify start...2007/10/30
  set_color(256);
  ads_polar(pt1, wid_ang, wid_WinSize, ipt1);
  ads_polar(pt2, wid_ang, wid_WinSize, ipt2);
  AcDbObjectId newId1, newId2;
  
  acdbGetObjectId(objId, wid_PO[i].sd);
  rxEntity::breakLine(objId, asPnt3d(pt1), asPnt3d(ipt1), newId1, newId2);
  acdbGetAdsName(wid_PO[i].sd, newId1);

  acdbGetObjectId(objId, wid_PO[j].sd);
  rxEntity::breakLine(objId, asPnt3d(pt2), asPnt3d(ipt2), newId1, newId2);
  acdbGetAdsName(wid_PO[j].sd, newId1);
  // 벽에 개구부가 생길 때 벽을 닫는 선분의 레이어를 자른 벽에 맞추어준다.
  // begin-lado
  AcDbEntity *pEnt2=NULL;
  acdbOpenObject(pEnt2, newId1, AcDb::kForRead);
  _tcscpy(tmp, pEnt2->layer());   
  pEnt2->close();
  // end-lado

  rxEntity::createLine(asPnt3d(pt1), asPnt3d(pt2), tmp);
  rxEntity::createLine(asPnt3d(ipt1), asPnt3d(ipt2), tmp);
  /*ads_command(RTSTR, "break", RTENAME, wid_PO[i].sd,
                              RTPOINT, pt1,
                              RTPOINT, ipt1,
                              0);
  ads_command(RTSTR, "break", RTENAME, wid_PO[j].sd,
                              RTPOINT, pt2,
                              RTPOINT, ipt2,
                              0);
  ads_command(RTSTR,"line",RTPOINT,pt1,RTPOINT,pt2,RTSTR,"",0);
  ads_command(RTSTR,"line",RTPOINT,ipt1,RTPOINT,ipt2,RTSTR,"",0);*/

}

void wid_wall_edit2(ads_point pt1,ads_point pt2, int i, int j)
{
  ads_point tpt1, tpt2, ipt1, ipt2;
  TCHAR TMP[256]=_T("\0");   
  CString LAYER;

  /*
  //sprintf(TMP, "%s", setlayer("C05"));
  setlayer(_T("C05"), TMP); // modified by lado 
  */
  //-- ryu modify start...2007/10/30
  Check_Layer(_T("C05"), TMP);	LAYER= TMP;
  setLayer(LAYER);
  //-- ryu modify start...2007/10/30
  set_color(256);
  ads_polar(pt1, wid_ang, wid_WinSize, ipt1);
  ads_polar(pt2, wid_ang, wid_WinSize, ipt2);
  switch(wid_Trim)
  {
    case 1: ads_polar(pt1, wid_ang+DTR(180), 100, pt1);
            ads_polar(pt2, wid_ang+DTR(180), 100, pt2);
            ads_polar(ipt1, wid_ang, 100, ipt1);
            ads_polar(ipt2, wid_ang, 100, ipt2);
            break;
    case 2: ads_polar(pt1, wid_ang+DTR(180), 100, tpt1);
            ads_polar(pt2, wid_ang+DTR(180), 100, pt2);
            ads_polar(ipt1, wid_ang, 100, tpt2);
            ads_polar(ipt2, wid_ang, 100, ipt2);
            break;
    case 3: ads_polar(pt1, wid_ang+DTR(180), 100, pt1);
            ads_polar(pt2, wid_ang+DTR(180), 100, tpt1);
            ads_polar(ipt1, wid_ang, 100, ipt1);
            ads_polar(ipt2, wid_ang, 100, tpt2);
            break;
    case 4: break;
  }

  AcDbObjectId objId, newId1, newId2;

  acdbGetObjectId(objId, wid_PO[i].sd);
  rxEntity::breakLine(objId, asPnt3d(pt1), asPnt3d(ipt1), newId1, newId2);
  acdbGetAdsName(wid_PO[i].sd, newId1);

  acdbGetObjectId(objId, wid_PO[j].sd);
  rxEntity::breakLine(objId, asPnt3d(pt2), asPnt3d(ipt2), newId1, newId2);
  acdbGetAdsName(wid_PO[j].sd, newId1);
  /*ads_command(RTSTR, "break", RTENAME, wid_PO[i].sd,
                              RTPOINT, pt1,
                              RTPOINT, ipt1,
                              0);
  ads_command(RTSTR, "break", RTENAME, wid_PO[j].sd,
                              RTPOINT, pt2,
                              RTPOINT, ipt2,
                              0);*/

  // 벽에 개구부가 생길 때 벽을 닫는 선분의 레이어를 자른 벽에 맞추어준다.
  // begin-lado
  AcDbEntity *pEnt2=NULL;
  acdbOpenObject(pEnt2, newId1, AcDb::kForRead);
  _tcscpy(TMP, pEnt2->layer());   
  pEnt2->close();
  // end-lado

  switch(wid_Trim)
  {
    case 1:
    case 4: //ads_command(RTSTR,"line",RTPOINT,pt1,RTPOINT,pt2,RTSTR,"",0);
            //ads_command(RTSTR,"line",RTPOINT,ipt1,RTPOINT,ipt2,RTSTR,"",0);
			rxEntity::createLine(asPnt3d(pt1), asPnt3d(pt2), TMP);
			rxEntity::createLine(asPnt3d(ipt1), asPnt3d(ipt2), TMP);
            break;
    case 2: //ads_command(RTSTR,"line",RTPOINT,pt2,RTPOINT,tpt1,RTSTR,"",0);
            //ads_command(RTSTR,"line",RTPOINT,ipt2,RTPOINT,tpt2,RTSTR,"",0);
			rxEntity::createLine(asPnt3d(pt2), asPnt3d(tpt1), TMP);
			rxEntity::createLine(asPnt3d(ipt2), asPnt3d(tpt2), TMP);
            break;
    case 3: //ads_command(RTSTR,"line",RTPOINT,pt1,RTPOINT,tpt1,RTSTR,"",0);
            //ads_command(RTSTR,"line",RTPOINT,ipt1,RTPOINT,tpt2,RTSTR,"",0);
			rxEntity::createLine(asPnt3d(pt1), asPnt3d(tpt1), TMP);
			rxEntity::createLine(asPnt3d(ipt1), asPnt3d(tpt2), TMP);
            break;
  }
	
}

void wid_simple_sill()
{
	TCHAR wid_fin[256]=_T("\0"), entlayer[256];   
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	CString LAYER;

	/*
	//strcpy(wid_fin,setlayer("C12"));
	setlayer(_T("C12"), wid_fin); // modified by lado   
	*/
	//-- ryu modify start...2007/10/30
	Check_Layer(_T("C12"), wid_fin);	LAYER= wid_fin;
	setLayer(LAYER);
	//-- ryu modify start...2007/10/30
	Make_Clayer(wid_Layer);

	acdbGetObjectId(objId, wid_PO[0].sd);
	acdbOpenObject(pEnt, objId, AcDb::kForRead);
	_stprintf(entlayer, _T("%s"), pEnt->layer());   
	pEnt->close();
	if (_tcsicmp(entlayer, wid_fin) != 0) wid_simple_sill_draw(0);   

	Acad::ErrorStatus es = acdbGetObjectId(objId, wid_PO[wid_Len-1].sd);
	Acad::ErrorStatus es2 =	acdbOpenObject(pEnt, objId, AcDb::kForRead);

	TCHAR idBuf[30] = { 0,};
	objId.handle().getIntoAsciiBuffer(idBuf);

	acutPrintf(_T("\n\n--------------%s"),idBuf);

	if(es == Acad::eOk && es2 == Acad::eOk)
	{
		_stprintf(entlayer, _T("%s"), pEnt->layer());   
		pEnt->close();
		if (_tcsicmp(entlayer, wid_fin) != 0) wid_simple_sill_draw(wid_Len-1);
	}
	else
	{
		AcDbHandle handle = objId.handle();
	}
}

void wid_simple_sill_draw(int i)
{
  ads_point ipt1;

  Make_Clayer(wid_Layer);
  set_color((short)wid_SillColor);
  
  ads_polar(wid_PO[i].ipt, wid_ang, wid_WinSize, ipt1);
  //ads_polar(wid_PO[j].ipt, wid_ang, wid_WinSize, ipt2);
  
  rxEntity::createLine(asPnt3d(wid_PO[i].ipt), asPnt3d(ipt1), wid_Layer);
  //ads_command(RTSTR,"line",RTPOINT,wid_PO[i].ipt,RTPOINT,ipt1,RTSTR,"",0);
  //ads_command(RTSTR,"line",RTPOINT,wid_PO[j].ipt,RTPOINT,ipt2,RTSTR,"",0);

}

void wid_s1_plan_draw()
{
	ads_point pt1, pt2, pt3, pt4;

	Make_Clayer(wid_Layer);
	set_color((short)wid_WinColor);
	ads_polar(wid_dpt, wid_dang,
			  ads_distance(wid_hpt, wid_dpt)/2 - 30,
				pt1);
	ads_polar(pt1, wid_ang, wid_WinSize/2 + 50, pt2);
	ads_polar(wid_dpt, wid_dang,
				ads_distance(wid_hpt, wid_dpt)/2 + 30,
				pt3);
	ads_polar(pt3, wid_ang, wid_WinSize/2 - 50, pt3);
	ads_polar(pt3, wid_ang, wid_WinSize/2 + 50, pt4);

	ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt2,RTSTR,_T(""),0);   
	ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,pt4,RTSTR,_T(""),0);   

	wid_vline_draw1();

	set_color(256);
}

void wid_s2_plan_draw()
{
  wid_s1_plan_draw();
}
void wid_s3_plan_draw()
{
  ads_point pt1, pt2, pt3, pt4,
            pt5, pt6, pt7, pt8,
            mpt1, mpt2;

  Make_Clayer(wid_Layer);
  set_color((short)wid_WinColor);
  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2 + 65, pt1);
  ads_polar(pt1, wid_ang, wid_WinSize/2 - 50, pt1);
  ads_polar(pt1, wid_ang, wid_WinSize/2 + 50, pt2);
  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2 + 25, pt3);
  ads_polar(pt3, wid_ang, wid_WinSize/2 + 50, pt4);

  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2 - 25, pt5);
  ads_polar(pt5, wid_ang, wid_WinSize/2 - 50, pt5);
  ads_polar(pt5, wid_ang, wid_WinSize/2 + 50, pt6);
  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2 - 65, pt7);
  ads_polar(pt7, wid_ang, wid_WinSize/2 + 50, pt8);

  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2, mpt1);
  ads_polar(mpt1, wid_ang, wid_WinSize/2, mpt1);
  ads_polar(mpt1, wid_dang, 400, mpt1);
  ads_polar(mpt1, wid_dang+DTR(180), 800, mpt2);

  ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt2,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,pt4,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,pt5,RTPOINT,pt6,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,pt7,RTPOINT,pt8,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,mpt1,RTPOINT,mpt2,RTSTR,_T(""),0);  
}
void wid_s4_plan_draw()
{
  ads_point pt1, pt2, pt3, pt4, pt5, pt6,
            mpt1, mpt2, mpt3, mpt4, mpt5, mpt6;

    Make_Clayer(wid_Layer);
set_color((short)wid_WinColor);
  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2 - 20, pt1);
  ads_polar(pt1, wid_ang, wid_WinSize/4 + 50, pt2);
  ads_polar(pt2, wid_ang, wid_WinSize/2 - 100, pt3);
  ads_polar(pt3, wid_ang, wid_WinSize/4 + 50, pt4);
  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2 + 20, pt5);
  ads_polar(pt5, wid_ang, wid_WinSize/4 - 50, pt5);
  ads_polar(pt5, wid_ang, wid_WinSize/2 + 100, pt6);

  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2, mpt3);
  ads_polar(mpt3, wid_ang, wid_WinSize/2, mpt3);
  ads_polar(mpt3, wid_dang, 400, mpt3);
  ads_polar(mpt3, wid_dang+DTR(180), 800, mpt4);

  ads_polar(mpt3, wid_ang+DTR(180), wid_WinSize/4, mpt1);
  ads_polar(mpt4, wid_ang+DTR(180), wid_WinSize/4, mpt2);
  ads_polar(mpt3, wid_ang, wid_WinSize/4, mpt5);
  ads_polar(mpt4, wid_ang, wid_WinSize/4, mpt6);

  ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt2,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,pt4,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,pt5,RTPOINT,pt6,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,mpt1,RTPOINT,mpt2,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,mpt3,RTPOINT,mpt4,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,mpt5,RTPOINT,mpt6,RTSTR,_T(""),0);  
}
void wid_s5_plan_draw()
{
  wid_s4_plan_draw();
}
void wid_s6_plan_draw()
{
  ads_point pt1, pt2, pt3, pt4, pt5, pt6,
            pt7, pt8, pt9, pt10, pt11, pt12,
            mpt1, mpt2, mpt3, mpt4, mpt5, mpt6;

   Make_Clayer(wid_Layer);
 set_color((short)wid_WinColor);
  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2 + 25, pt1);
  ads_polar(pt1, wid_ang, wid_WinSize/4 + 50, pt2);
  ads_polar(pt2, wid_ang, wid_WinSize/2 - 100, pt3);
  ads_polar(pt3, wid_ang, wid_WinSize/4 + 50, pt4);
  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2 + 65, pt5);
  ads_polar(pt5, wid_ang, wid_WinSize/4 - 50, pt5);
  ads_polar(pt5, wid_ang, wid_WinSize/2 + 100, pt6);

  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2 - 65, pt7);
  ads_polar(pt7, wid_ang, wid_WinSize/4 + 50, pt8);
  ads_polar(pt8, wid_ang, wid_WinSize/2 - 100, pt9);
  ads_polar(pt9, wid_ang, wid_WinSize/4 + 50, pt10);
  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2 -25, pt11);
  ads_polar(pt11, wid_ang, wid_WinSize/4 - 50, pt11);
  ads_polar(pt11, wid_ang, wid_WinSize/2 + 100, pt12);

  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2, mpt3);
  ads_polar(mpt3, wid_ang, wid_WinSize/2, mpt3);
  ads_polar(mpt3, wid_dang, 400, mpt3);
  ads_polar(mpt3, wid_dang+DTR(180), 800, mpt4);

  ads_polar(mpt3, wid_ang+DTR(180), wid_WinSize/4, mpt1);
  ads_polar(mpt4, wid_ang+DTR(180), wid_WinSize/4, mpt2);

  ads_polar(mpt3, wid_ang, wid_WinSize/4, mpt5);
  ads_polar(mpt4, wid_ang, wid_WinSize/4, mpt6);

  ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt2,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,pt4,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,pt5,RTPOINT,pt6,RTSTR,_T(""),0);  

  ads_command(RTSTR,_T("line"),RTPOINT,pt7,RTPOINT,pt8,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,pt9,RTPOINT,pt10,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,pt11,RTPOINT,pt12,RTSTR,_T(""),0);  

  ads_command(RTSTR,_T("line"),RTPOINT,mpt1,RTPOINT,mpt2,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,mpt3,RTPOINT,mpt4,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,mpt5,RTPOINT,mpt6,RTSTR,_T(""),0);  
}
void wid_s7_plan_draw()
{
  ads_point pt1, pt2, pt3, pt4,
            mpt1, mpt2;

  Make_Clayer(wid_Layer);
  set_color((short)wid_WinColor);
  switch(wid_Side)
  {
    case 0: ads_polar(wid_dpt, wid_dang,
                               ads_distance(wid_hpt, wid_dpt)/2 + 30,
                               pt1);
            ads_polar(pt1, wid_ang, wid_SlideSize + 50, pt2);
            ads_polar(wid_dpt, wid_dang,
                               ads_distance(wid_hpt, wid_dpt)/2 - 30,
                               pt3);
            ads_polar(pt3, wid_ang, wid_SlideSize - 50, pt3);
            ads_polar(pt3, wid_ang, wid_WinSize - wid_SlideSize + 50, pt4);

            ads_polar(wid_dpt, wid_dang,
                               ads_distance(wid_dpt, wid_hpt)/2,
                               mpt1);
            ads_polar(mpt1, wid_ang, wid_SlideSize, mpt1);
            ads_polar(mpt1, wid_dang, 400, mpt1);
            ads_polar(mpt1, wid_dang+DTR(180), 800, mpt2);
            break;
    case 1: ads_polar(wid_dpt, wid_dang,
                               ads_distance(wid_hpt, wid_dpt)/2 + 30,
                               pt1);
            ads_polar(pt1, wid_ang, wid_WinSize - wid_SlideSize - 50, pt1);
            ads_polar(pt1, wid_ang, wid_SlideSize + 50, pt2);
            ads_polar(wid_dpt, wid_dang,
                               ads_distance(wid_hpt, wid_dpt)/2 - 30,
                               pt3);
            ads_polar(pt3, wid_ang, wid_WinSize - wid_SlideSize + 50, pt4);

            ads_polar(wid_dpt, wid_dang,
                               ads_distance(wid_dpt, wid_hpt)/2,
                               mpt1);
            ads_polar(mpt1, wid_ang, wid_WinSize - wid_SlideSize, mpt1);
            ads_polar(mpt1, wid_dang, 400, mpt1);
            ads_polar(mpt1, wid_dang+DTR(180), 800, mpt2);
            break;
  }
  ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt2,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,pt4,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,mpt1,RTPOINT,mpt2,RTSTR,_T(""),0);  
}
void wid_s8_plan_draw()
{
  ads_point pt1, pt2, pt3, pt4, pt5, pt6,
            mpt1, mpt2, mpt3, mpt4;

  Make_Clayer(wid_Layer);
  set_color((short)wid_WinColor);
  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2 + 20, pt1);
  ads_polar(pt1, wid_ang, wid_SlideSize1 + 50, pt2);

  ads_polar(pt2, wid_ang,
                 wid_WinSize - wid_SlideSize1 - wid_SlideSize2 - 100,
                 pt3);
  ads_polar(pt3, wid_ang, wid_SlideSize2 + 50, pt4);

  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2 - 20, pt5);
  ads_polar(pt5, wid_ang, wid_SlideSize1 - 50, pt5);
  ads_polar(pt5, wid_ang,
                 wid_WinSize - wid_SlideSize1 - wid_SlideSize2 + 100,
                 pt6);

  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2, mpt1);
  ads_polar(mpt1, wid_ang, wid_SlideSize1, mpt1);
  ads_polar(mpt1, wid_dang, 400, mpt1);
  ads_polar(mpt1, wid_dang+DTR(180), 800, mpt2);

  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2, mpt3);
  ads_polar(mpt3, wid_ang, wid_WinSize - wid_SlideSize2, mpt3);
  ads_polar(mpt3, wid_dang, 400, mpt3);
  ads_polar(mpt3, wid_dang+DTR(180), 800, mpt4);

  ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt2,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,pt4,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,pt5,RTPOINT,pt6,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,mpt1,RTPOINT,mpt2,RTSTR,_T(""),0);  
  ads_command(RTSTR,_T("line"),RTPOINT,mpt3,RTPOINT,mpt4,RTSTR,_T(""),0);  
}
void wid_s9_plan_draw()
{
  ads_point pt1, pt2;

  Make_Clayer(wid_Layer);
  set_color((short)wid_WinColor);
  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2, pt1);
  ads_polar(pt1, wid_ang, wid_WinSize, pt2);

  ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt2,RTSTR,_T(""),0);  
}
void wid_s10_plan_draw()
{
  int i;
  ads_point pt1, pt2, mpt1, mpt2;

  Make_Clayer(wid_Layer);
  set_color((short)wid_WinColor);
  ads_polar(wid_dpt, wid_dang, ads_distance(wid_dpt, wid_hpt)/2, pt1);
  ads_polar(pt1, wid_ang, wid_WinSize, pt2);

  for(i=1; i<wid_CaseNum; i++)
  {
    ads_polar(pt1, wid_ang, (wid_WinSize/wid_CaseNum)*i, mpt1);
    ads_polar(mpt1, wid_dang, 100, mpt1);
    ads_polar(mpt1, wid_dang+DTR(180), 200, mpt2);
    ads_command(RTSTR,_T("line"),RTPOINT,mpt1,RTPOINT,mpt2,RTSTR,_T(""),0);  
  }
  ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt2,RTSTR,_T(""),0);  
}