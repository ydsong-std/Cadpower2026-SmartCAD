/////////////////////////////////////////////////////////////////////
// New CADPower 9.0
// OSMODE & ORTHO 풀리는 문제 해결책
//		ads_command(RTSTR, "UNDO", RTSTR, "GROUP", RTNONE); 이전에..
//      OSMODE & ORTHO를 복구해준후 들어가게 하면..
//      UNDO를 시행시 복구상태로 돌아가므로 해결이 된다.
/////////////////////////////////////////////////////////////////////
#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdAfx.h"
//#include "rxLib.h"
//#include "AcExtensionModule.h"
//#include "common.h"
//#include "cvar.h"
//#include "CpVersion.h" // added by lado


#include "DoorCFG.h"
#include "DoorPlanDlg.h"
#include "wmod.h"
#include "dod.h"
//#include "CpOsMode.h"	//-- by iknow... 2006.5.15 --//

extern CDoorCFG* m_pDoorCFG;

void DoorSettingDlgValue();
void _dod_draw();

//process for finish line of user define wall
void DOD_FIN_PROCESS_USERWALL(AcGePoint3dArray ptArr, AcDbObjectId objId)
{
	ads_point _FPT;
	
	double dod_ang = ads_angle(asDblArray(ptArr[0]), asDblArray(ptArr[2]));
	double dod_dang = ads_angle(asDblArray(ptArr[0]), asDblArray(ptArr[1]));

	if (m_pDoorCFG->getDetailSimple() == CDoorCFG::Simple) return;		
	if (m_pDoorCFG->getPosition() == 0)	{	//벽 중간에 설치.
		double size = ptArr[0].distanceTo(ptArr[1]);
		ads_polar(asDblArray(ptArr[0]), dod_dang, (size-dod_FrameSize)/2, _FPT);
	} else { //벽면에서 문틀까지의 거리가 define이 되어 있으면
		ads_polar(asDblArray(ptArr[0]), dod_dang, dod_Margin, _FPT);
	}

	ads_point pt1, pt2, pt3, pt4;

	//    pt1                  pt3
	//       <- dod_DoorSize ->   
	//    pt2                  pt4
	double finish_width, framesize, doorsize;
	finish_width = m_pDoorCFG->getFinishWidth();
	if (m_pDoorCFG->getGapSize() > 0)
		finish_width += m_pDoorCFG->getGapSize();
	framesize = m_pDoorCFG->getFrameWidth();
	doorsize = m_pDoorCFG->getDoorSize();
	ads_polar(_FPT, dod_ang, finish_width, pt1);
	ads_polar(pt1, dod_dang, framesize, pt2);
	ads_polar(_FPT, dod_ang, doorsize+m_pDoorCFG->getGapSize()*2, pt3);
	ads_polar(pt3, dod_ang+PI, finish_width, pt3);
	ads_polar(pt3, dod_dang, framesize, pt4);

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

/*--- Door plan draw main ----------------------------------------------------*/
/////////////////////////////////////////////////////////////////////
// New CADPower 9.0
/////////////////////////////////////////////////////////////////////
void dod_main_draw()
{
//	AcadCmdView(FALSE);
	_dod_draw();
//	AcadCmdView(TRUE);
}

void _dod_draw()
{
	/////////////////////////////////////////////////////////////////////
	// Setting dialog value.
	/////////////////////////////////////////////////////////////////////
	DoorSettingDlgValue();
	int ret;
	TCHAR option[5];	

	while(1) {
		struct resbuf temp;
		temp.restype = RTSHORT;
		temp.resval.rint = 512;

		ads_initget(RSG_OTHER, _T("D U"));	
		switch(m_pDoorCFG->getMethod()) {
		// Auto Pick
		case CDoorCFG::OnePoint:
//-- by iknow... 2004.04.23 --//
			CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp|CpOsMode::kNear);
//-- by iknow... 2004.11.22 --//
			ret = GetPoint(NULL, _T("\n대화상자(D)/취소(U)/<기준점>: "), dod_hpt);	
//			ret = ads_getpoint(NULL, "\n대화상자(D)/취소(U)/<기준점>: ", dod_hpt);
			switch(ret) {
			case RTNORM:
				//undo후 복구 루틴...
				ads_command(RTSTR, _T("undo"), RTSTR, _T("group"), 0);	
				CpOsMode::GetPtr()->addMask(CpOsMode::kMODEOFF);	//-- by iknow... 2004.04.23 --//
				dod_plan_draw();
				CpOsMode::GetPtr()->subMask(CpOsMode::kMODEOFF);
				ads_command(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE);	
				break;
			case RTNONE:
			case RTCAN:
				return;				
			case RTKWORD:
				if (ads_getinput(option) == RTNORM) {
					if (_tcscmp(_tcsupr(option), _T("D")) == 0) {	
						CAcModuleResourceOverride thisResource;
						CDoorPlanDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
						if (dlg.DoModal() == IDOK) 
							DoorSettingDlgValue();
					}
					else if (_tcscmp(_tcsupr(option), _T("U")) == 0) {	
						ads_command(RTSTR, _T("_u"), RTNONE);	
					}
					continue;
				}
				break;
			}
			break;
		// Base Point
		case CDoorCFG::ThreePoint:
//-- by iknow... 2004.11.22 --//
			ret = GetPoint(NULL,_T("\n대화상자(D)/취소(U)/<힌지 기준점>: "), dod_hpt);	
//			ret = ads_getpoint(NULL,"\n대화상자(D)/취소(U)/<힌지 기준점>: ", dod_hpt);
			switch(ret) {
			case RTNORM:
				//-- by iknow... 2004.11.22 --//
				ret = GetPoint(dod_hpt,_T("\nDOOR가 열리는 방향: "), dod_bpt);	
//				ret = ads_getpoint(dod_hpt,"\nDOOR가 열리는 방향: ", dod_bpt);
				if (ret != RTNORM) {
					//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
					return;
				}
//-- by iknow... 2003.12.03 --//
				CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp|CpOsMode::kNear);
				ads_printf(_T("\nDOOR 그리기 시작 거리 <%d>: "), (int)dod_BasePoint_D);	
//-- by iknow... 2004.11.22 --//				
				if (GetDist(dod_hpt, NULL, &dod_BasePoint_D) == RTCAN) {
//				if (ads_getdist(dod_hpt, NULL, &dod_BasePoint_D) == RTCAN) {
					//acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
					return;
				}
				//undo후 복구 루틴...
				ads_command(RTSTR, _T("undo"), RTSTR, _T("group"), RTNONE);	
				CpOsMode::GetPtr()->addMask(CpOsMode::kMODEOFF);	//-- by iknow... 2004.04.23 --//
				dod_plan_draw();
				CpOsMode::GetPtr()->subMask(CpOsMode::kMODEOFF);
				ads_command(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE);	
				break;
			case RTNONE:
			case RTCAN:
				return;
			case RTKWORD:
				if (ads_getinput(option) == RTNORM) {
					if (_tcscmp(_tcsupr(option), _T("D")) == 0) {	
						CAcModuleResourceOverride thisResource;
						CDoorPlanDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
						if (dlg.DoModal() == IDOK) 
							DoorSettingDlgValue();
					}
					else if (_tcscmp(_tcsupr(option), _T("U")) == 0) {	
						ads_command(RTSTR, _T("u"), RTNONE);	
					}
					continue;
				}
				break;
			}			
			break;
		////////////////////////////////////////////////////////////////////////
		//자유 벽체 정의에 의한 작업 진행 추가 ... 2000/04
		////////////////////////////////////////////////////////////////////////
		case CDoorCFG::MLine :
			{
//-- by iknow... 2004.04.23 --//
			CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
//-- by iknow... 2004.11.22 --//
			ret = GetPoint(NULL,_T("\n대화상자(D)/취소(U)/<첫번째 점>: "), dod_hpt);	
//			ret = ads_getpoint(NULL,"\n대화상자(D)/취소(U)/<첫번째 점>: ", dod_hpt);
			switch(ret) {
			case RTCAN:	case RTNONE:				
				return;
			case RTKWORD:
				if (ads_getinput(option) == RTNORM)
				{
					if (_tcscmp(_tcsupr(option), _T("D")) == 0)	
					{
						CAcModuleResourceOverride thisResource;
						CDoorPlanDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
						if (dlg.DoModal() == IDOK) 
							DoorSettingDlgValue();
					}
					else if (_tcscmp(_tcsupr(option), _T("U")) == 0)	
					{
						ads_command(RTSTR, _T("u"), RTNONE);	
					}
					continue;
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
			WIDTH = m_pDoorCFG->getDoorSize() + m_pDoorCFG->getGapSize()*2;
			DIST = m_pDoorCFG->getWallDist();
			bWALL = m_pDoorCFG->getCheckPoint();
			bTHRESHOLD = dod_Threshold;
			//////////////////////////

			ads_point pt1, pt2;
			//char kwd[3];
			ads_name ssname, ename;
			LINELIST LIST;
			LIST.removeAll();
			ads_point_set(dod_hpt, pt1);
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
				//벽체 선택 하지 않아도 문 그려지기 기능 허용
				ads_point_set(pt2, dod_dpt);
//-- by iknow... 2004.11.22 --//
				ret = GetPoint(pt1, _T("\n열리는 방향: "), pt2);	
//				ret = ads_getpoint(pt1, "\n열리는 방향: ", pt2);
				if (ret != RTNORM) break;
				ads_command(RTSTR, _T("_undo"), RTSTR, _T("begin"), RTNONE);	
				dod_ang = ads_angle(pt1, pt2);
				dod_dang = ads_angle(dod_dpt, dod_hpt);

				CpOsMode::GetPtr()->addMask(CpOsMode::kMODEOFF);	//-- by iknow... 2004.04.23 --//
				dod_plan_draw();
				CpOsMode::GetPtr()->subMask(CpOsMode::kMODEOFF);

				ads_command(RTSTR, _T("_undo"), RTSTR, _T("end"), RTNONE);	
				break;
			}
			Adesk::Int32 count = 0;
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
			//FINISH Line을 문의 Frame에 연결되도록 작업
			if (dod_Frame_F==0) { //벽 중간에 위치 
				POS = FINLIST.GetHeadPosition();
				while (POS) DOD_FIN_PROCESS_USERWALL(ptArr, FINLIST.GetNext(POS));
			}

			ads_point_set(asDblArray(ptArr[0]), dod_hpt);
			ads_point_set(asDblArray(ptArr[1]), dod_dpt);
			dod_ang = ads_angle(asDblArray(ptArr[0]), asDblArray(ptArr[2]));
			dod_dang = ads_angle(dod_dpt, dod_hpt);

			CpOsMode::GetPtr()->addMask(CpOsMode::kMODEOFF);	//-- by iknow... 2004.04.23 --//
			dod_plan_draw();
			CpOsMode::GetPtr()->subMask(CpOsMode::kMODEOFF);			

			ads_command(RTSTR, _T("_undo"), RTSTR, _T("end"), RTNONE);	
			}
			break;
		}
	}
}

void DoorSettingDlgValue()
{
	// Door 유형 이미지
	dod_Sld1 = dod_Sld2 = m_pDoorCFG->getDoorType() + 1;

	// Detail/Simple Type
	switch(m_pDoorCFG->getDetailSimple()) {
	case CDoorCFG::Detail:
		dod_Type = 1;
		break;
	case CDoorCFG::Simple:
		dod_Type = 2;
		break;
	}

	// Finish Width
	dod_Finish_W = m_pDoorCFG->getFinishWidth();
	if (m_pDoorCFG->getGapSize() > 0)
		dod_Finish_W += m_pDoorCFG->getGapSize();

	// Finish Full Check
	dod_Finish_F = (int)m_pDoorCFG->getFinishCheck();

	// Wall Trim Type
	switch(m_pDoorCFG->getTrimType()) {
	case CDoorCFG::TrimType1:
		dod_TrimType = 1;
		break;
	case CDoorCFG::TrimType2:
		dod_TrimType = 2;
		break;
	case CDoorCFG::TrimType3:
		dod_TrimType = 3;
		break;
	case CDoorCFG::TrimType4:
		dod_TrimType = 4;
		break;
	}

	// Wood/Steel Frame &  Frame Type
	switch(m_pDoorCFG->getWoodSteel()) {
	case CDoorCFG::Wood:
		dod_FrameType = 1;

		switch(m_pDoorCFG->getFrameType()) {
		case CDoorCFG::FrameType1:
			dod_WoodFrame = 1;
			break;
		case CDoorCFG::FrameType2:
			dod_WoodFrame = 2;
			break;
		case CDoorCFG::FrameType3:
			dod_WoodFrame = 3;
			break;
		case CDoorCFG::FrameType4:
			dod_WoodFrame = 4;
			break;
		}
		break;
	case CDoorCFG::Steel:
		dod_FrameType = 2;

		switch(m_pDoorCFG->getFrameType()) {
		case CDoorCFG::FrameType1:
			dod_SteelFrame = 1; 
			break;
		case CDoorCFG::FrameType2:
			dod_SteelFrame = 2; 
			break;
		case CDoorCFG::FrameType3:
			dod_SteelFrame = 3; 
			break;
		case CDoorCFG::FrameType4:
			dod_SteelFrame = 4; 
			break;
		}
		break;
	}

	// Gap Size
	dod_Gap_Size = m_pDoorCFG->getGapSize();

	// Margin
	dod_Margin = m_pDoorCFG->getPositionValue();

	// Frame Size
	dod_FrameSize = m_pDoorCFG->getFrameWidth();

	// Frame Full Check
	dod_Frame_F = (int)m_pDoorCFG->getFrameCheck();

	// Sill/Threshold/None
	switch(m_pDoorCFG->getSillType()) {
	case CDoorCFG::Sill:
		dod_Sill = 1;
		dod_Threshold = 0;
		dod_None = 0;
		break;
	case CDoorCFG::Threshold:
		dod_Sill = 0;
		dod_Threshold = 1;
		dod_None = 0;
		break;
	case CDoorCFG::None:
		dod_Sill = 0;
		dod_Threshold = 0;
		dod_None = 1;
		break;
	}

	// Door Size
	dod_DoorSize = m_pDoorCFG->getDoorSize();// + (dod_Gap_Size * 2.0);

	// Auto Pick/Base Point
	switch(m_pDoorCFG->getMethod()) {
	case CDoorCFG::OnePoint:
		dod_AutoPick = 1;
		dod_BasePoint = 0;
		break;
	case CDoorCFG::ThreePoint:
		dod_AutoPick = 0;
		dod_BasePoint = 1;
		break;
	case CDoorCFG::MLine:
		dod_AutoPick = m_pDoorCFG->getCheckPoint();
		dod_BasePoint = !dod_AutoPick;
	}

	// Auto Pick Distance
	dod_AutoPick_D = (ads_real)m_pDoorCFG->getWallDist();

	// Door Layer
	_stprintf(dod_Layer, _T("%s"), (LPCTSTR)m_pDoorCFG->getDoorLayer());	

	// Door Color
	dod_DoorColor = (unsigned short)m_pDoorCFG->getDoorColor();

	// Frame Color
	dod_FrameColor = (unsigned short)m_pDoorCFG->getFrameColor();
	
	// Sill Color
	dod_SillColor = (unsigned short)m_pDoorCFG->getSillColor();

	// Datum Point
	switch(m_pDoorCFG->getDatumPointType()) {
	case CDoorCFG::LeftBase:
		dod_DatumPoint = 0;
		break;
	case CDoorCFG::CenterBase:
		dod_DatumPoint = 1;
		break;
	case CDoorCFG::RightBase:
		dod_DatumPoint = 2;
		break;
	}
}

void dod_plan_draw()
{
	if (m_pDoorCFG->getMethod() != CDoorCFG::MLine) {
		int ret;
		
		ret = dod_check_line();
		switch(ret)
		{
		case -1:
			ads_printf(_T("\n<*ERROR*> 벽체선은 LINE으로만 구성되어야 합니다."));	
			return;
		case 0:
			ads_printf(_T("\n<*ERROR*> 벽체선이 존재하지 않습니다."));	
			return;
		}
  
		if (dod_check_direction() == 0)
		{
			ads_printf(_T("\n<*ERROR*> 벽체는 적어도 두개 이상의 선이 필요합니다."));	
			return;
		}
	}

	dod_set_gap_point();

	if (m_pDoorCFG->getMethod() != CDoorCFG::MLine) 
		dod_wall_break();

	dod_set_margin_point();
	dod_DoorSize = m_pDoorCFG->getDoorSize();
	Make_Clayer(dod_Layer);

	int old[3];
	switch (m_pDoorCFG->getDetailSimple()) {
	case CDoorCFG::Detail :
		switch(dod_Sld1)
		{
		case  1: dod_d1_plan_draw(); break;
		case  2: dod_d2_plan_draw(); break;
		case  3: dod_d3_plan_draw(); break;
		case  4: dod_d4_plan_draw(); break;
		case  5: 
			old[0] = dod_Sill;
			old[1] = dod_Threshold;
			old[2] = dod_None;
			dod_Sill = 0;
			dod_Threshold = 0;
			dod_None = 1;

			dod_d5_plan_draw(); 

			dod_Sill = old[0];
			dod_Threshold = old[1];
			dod_None = old[2];
			break;
		case  6: 
			old[0] = dod_Sill;
			old[1] = dod_Threshold;
			old[2] = dod_None;
			dod_Sill = 0;
			dod_Threshold = 0;
			dod_None = 1;

			dod_d6_plan_draw(); 

			dod_Sill = old[0];
			dod_Threshold = old[1];
			dod_None = old[2];
			break;
		case  7: dod_d7_plan_draw(); break;
		case  8: dod_d8_plan_draw(); break;
		case  9: dod_d9_plan_draw(); break;
		case 10: dod_d10_plan_draw(); break;
		case 11: dod_d11_plan_draw(); break;
		case 12: dod_d12_plan_draw(); break;
		}
		break;
	case CDoorCFG::Simple :
		switch(dod_Sld1) {
		case 1: dod_s1_plan_draw(); break;
		case 2: dod_s2_plan_draw(); break;
		case 3: dod_s3_plan_draw(); break;
		case 4: dod_s4_plan_draw(); break;
		case 5: dod_s5_plan_draw(); break;
		case 6: dod_s6_plan_draw(); break;
		case 7: dod_s7_plan_draw(); break;
		case 8: dod_s8_plan_draw(); break;
		case 9: dod_s9_plan_draw(); break;
		case 10: dod_s10_plan_draw(); break;
		case 11: dod_s11_plan_draw(); break;
		case 12: dod_s12_plan_draw(); break;
		}
	}
 
}

int dod_check_line()
{
	ads_point tpt;
	ads_name ss, ename;
	long i = 0; Adesk::Int32 len = 0L;
	struct resbuf *rent=NULL, *rh0=NULL, *rh8=NULL, *rh10=NULL, *rh11=NULL;
	TCHAR tmp_fin[100]=_T("\0"), tmp_col[100]=_T("\0"), tmp_wal[100]=_T("\0");	

//-- by iknow... 2004.04.23 --//
	CpOsMode::GetPtr()->addMask(CpOsMode::kMODEOFF);

	if (ads_ssget(_T("C"), dod_hpt, dod_hpt, NULL, ss) != RTNORM) return(0);	
	ads_sslength(ss, &len);
	if (len == 0L) return(0);

/*
//	strcpy(tmp_fin, setlayer("C12"));
	setlayer(_T("C12"), tmp_fin); // modified by lado - 2002/03/15	
//	strcpy(tmp_col, setlayer("C02"));
	setlayer(_T("C02"), tmp_col); // modified by lado - 2002/03/15	
//	strcpy(tmp_wal, setlayer("C05"));
	setlayer(_T("C05"), tmp_wal); // modified by lado - 2002/03/15	
*/

//-- ryu modify start...2007/10/30
	CString LAYER;
	
	Check_Layer(_T("C12"), tmp_fin);	LAYER= tmp_fin;
	setLayer(LAYER);
	Check_Layer(_T("C02"), tmp_col);	LAYER= tmp_col;
	setLayer(LAYER);
	Check_Layer(_T("C05"), tmp_wal);	LAYER= tmp_wal;
	setLayer(LAYER);
//-- ryu modify start...2007/10/30

	double slen, elen;
	int id;

	for(i = 0L; i < len; i++)
	{
		ads_ssname(ss, i, ename);
		rent = ads_entget(ename);
		rh0 = assoc(rent, 0);
		rh8 = assoc(rent,8);
		id = (int)i;

		if (_tcsicmp(rh0->resval.rstring, _T("LINE")) == 0)	
		{
			if (_tcscmp(rh8->resval.rstring, tmp_fin) == 0 ||	
				_tcscmp(rh8->resval.rstring, tmp_col) == 0 ||	
				_tcscmp(rh8->resval.rstring, tmp_wal) == 0)		
			{

				rh10 = assoc(rent, 10);
				rh11 = assoc(rent, 11);
				ads_point_set(rh10->resval.rpoint, dod_PO[id].spt);
				ads_point_set(rh11->resval.rpoint, dod_PO[id].ept);

				// door width direction...
				switch (dod_AutoPick)
				{
				case 0: // 3Point pick
					dod_ang = ads_angle(dod_PO[id].spt, dod_PO[id].ept);
					ads_polar(dod_hpt, dod_ang+DTR(90), 1000, tpt);
					ads_inters(dod_PO[id].spt, dod_PO[id].ept, dod_bpt, tpt, 0, dod_bpt);
					ads_polar(dod_bpt, dod_ang+DTR(90), 1000, tpt);
					ads_inters(dod_PO[id].spt, dod_PO[id].ept, dod_hpt, tpt, 0, dod_hpt);
					ads_polar(dod_cpt, dod_ang+DTR(90), 1000, tpt);
					ads_inters(dod_PO[id].spt, dod_PO[id].ept, dod_cpt, tpt, 0, dod_cpt);
					dod_ang = ads_angle(dod_hpt, dod_bpt);
					ads_polar(dod_hpt, dod_ang, dod_BasePoint_D, dod_hpt);

					break;
				
				case 1:
					//one point pick
					slen = ads_distance(dod_hpt, dod_PO[id].spt);
					elen = ads_distance(dod_hpt, dod_PO[id].ept);
					if (m_pDoorCFG->getCheckPoint()) // 벽 끝점에서의 거리 옵션 선택
					{
						if (slen < elen)
						{
							ads_polar(dod_PO[id].spt,
									ads_angle(dod_PO[id].spt, dod_PO[id].ept),
									dod_AutoPick_D,
									dod_hpt);
							dod_ang = ads_angle(dod_hpt, dod_PO[id].ept);
						}
						else
						{
							ads_polar(dod_PO[id].ept,
									ads_angle(dod_PO[id].ept, dod_PO[id].spt),
									dod_AutoPick_D,
									dod_hpt);
							dod_ang = ads_angle(dod_hpt, dod_PO[id].spt);
						}
					}
					else 
					{
						if (slen < elen)
							 dod_ang = ads_angle(dod_hpt, dod_PO[id].ept);
						else dod_ang = ads_angle(dod_hpt, dod_PO[id].spt);
						
						//--> ryu code //문을 입력좌표 위치 변경
						if(dod_DatumPoint == 1) //중앙
							ads_polar(dod_hpt, dod_ang+PI, dod_DoorSize/2., dod_hpt);
						else if(dod_DatumPoint == 2) //중앙
							ads_polar(dod_hpt, dod_ang+PI, dod_DoorSize, dod_hpt);
					}
					break;
				}	 
			}
		}
		ads_relrb(rent);
	}

	ads_ssfree(ss);
	
	return 1;

}

int dod_check_direction()
{
	ads_name ss, ename;
	int i, j, chk = 0;
	Adesk::Int32 len=0;
	ads_point pt1, pt2;
	struct resbuf *rent=NULL, *rh0=NULL, *rh8=NULL, *rh10=NULL, *rh11=NULL;
	TCHAR tmp_cen[100]=_T("\0"),tmp_fin[100]=_T("\0"),tmp_col[100]=_T("\0"),tmp_wal[100]=_T("\0");	

/*
//	strcpy(tmp_cen,setlayer("C01"));
	setlayer(_T("C01"), tmp_cen); // modified by lado - 2002/03/15	
	// KYS CAD Laboratory New Source
//	strcpy(tmp_fin,setlayer("C12"));
	setlayer(_T("C12"), tmp_fin); // modified by lado - 2002/03/15	
//	strcpy(tmp_col,setlayer("C02"));
	setlayer(_T("C02"), tmp_col); // modified by lado - 2002/03/15	
//	strcpy(tmp_wal,setlayer("C05"));
	setlayer(_T("C05"), tmp_wal); // modified by lado - 2002/03/15	
*/
	
//-- ryu modify start...2007/10/30
	CString LAYER;
	
	Check_Layer(_T("C01"), tmp_cen);	LAYER= tmp_cen;
	setLayer(LAYER);
	Check_Layer(_T("C12"), tmp_fin);	LAYER= tmp_fin;
	setLayer(LAYER);
	Check_Layer(_T("C02"), tmp_col);	LAYER= tmp_col;
	setLayer(LAYER);
	Check_Layer(_T("C05"), tmp_wal);	LAYER= tmp_wal;
	setLayer(LAYER);
//-- ryu modify start...2007/10/30

	ads_polar(dod_hpt, dod_ang+DTR(90), 500, pt1);
	ads_polar(dod_hpt, dod_ang+DTR(270), 500, pt2);

	ads_ssget(_T("C"), pt1, pt2, NULL, ss);	
	ads_sslength(ss, &len);
	
	for(i = 0; i < len; i++)
	{
		ads_ssname(ss, i, ename);
		rent = ads_entget(ename);
		rh8 = assoc(rent, 8);
		rh0 = assoc(rent, 0);

		// KYS CAD Laboratory New Source
		if (_tcscmp(rh0->resval.rstring,_T("LINE"))==0 &&	
			(_tcscmp(rh8->resval.rstring,tmp_fin)==0 ||		
			_tcscmp(rh8->resval.rstring,tmp_col)==0 ||	
			_tcscmp(rh8->resval.rstring,tmp_wal)==0))	 
		{
			rh10 = assoc(rent, 10);
			rh11 = assoc(rent, 11);
			ads_point_set(rh10->resval.rpoint, dod_PO[chk].spt);
			ads_point_set(rh11->resval.rpoint, dod_PO[chk].ept);

			if (ads_inters(pt1, pt2,
						dod_PO[chk].spt, dod_PO[chk].ept, 0,
						dod_PO[chk].ipt) == RTNORM)
			{
				//dod_PO[chk].dt = ads_distance(pt1, dod_PO[chk].ipt);
				// begin-lado
				ads_real tempdt = ads_distance(pt1, dod_PO[chk].ipt);
				tempdt = tempdt*10000/1;
				tempdt = ((long)tempdt) / 10000;
				dod_PO[chk].dt = tempdt;
				// end-lado
				ads_name_set(ename, dod_PO[chk].sd);
				chk = chk + 1;
			}
		}
	}

	if (chk <  2)
	{
		ads_printf(_T("\n<*ERROR*> 벽체를 정확하게 선택하세요."));	
		ads_relrb(rent);
		ads_ssfree(ss);
		return 0;
	}

	dod_Len = chk;
	for(i=0; i<chk-1; i++)
	{
		for(j=i+1; j<chk; j++)
		{
			if (dod_PO[i].dt < dod_PO[j].dt)
			{
				dod_TP[0] = dod_PO[i];
				dod_PO[i] = dod_PO[j];
				dod_PO[j] = dod_TP[0];
			}
		}
	}

	if (ads_distance(dod_hpt, dod_PO[0].ipt) > ads_distance(dod_hpt, dod_PO[chk-1].ipt))
	{
		for(i = 0; i < chk-1; i++)
		{
			for(j = i+1; j < chk; j++)
			{
				if (dod_PO[i].dt > dod_PO[j].dt)
				{
					dod_TP[0] = dod_PO[i];
					dod_PO[i] = dod_PO[j];
					dod_PO[j] = dod_TP[0];
				}
			}
		}
	}

	ads_point_set(dod_PO[0].ipt, dod_hpt);
	ads_point_set(dod_PO[chk-1].ipt, dod_dpt);

	// (skc)dod_angle값을 보정한다.
	if (dod_AutoPick == 1)
	{
		double slen = ads_distance(dod_hpt, dod_PO[0].spt);
		double elen = ads_distance(dod_hpt, dod_PO[0].ept);
		if (slen < elen) dod_ang = ads_angle(dod_hpt, dod_PO[0].ept);
		else dod_ang = ads_angle(dod_hpt, dod_PO[0].spt);
	}

	// door opening direction angle...
	dod_dang = ads_angle(dod_dpt, dod_hpt);

	ads_relrb(rent);
	ads_ssfree(ss);

	return 1;
}

void dod_set_gap_point()
{
	ads_polar(dod_dpt, dod_ang, dod_Gap_Size, dod_dpt);
	ads_polar(dod_hpt, dod_ang, dod_Gap_Size, dod_hpt);
	//dod_DoorSize = dod_DoorSize - dod_Gap_Size*2;
}

void dod_set_margin_point()
{
	if (m_pDoorCFG->getDetailSimple() == CDoorCFG::Simple && dod_Sld1 == 8) return;		
	if (m_pDoorCFG->getPosition() == 0)
	{
		//벽 중간에 설치.
		if (dod_Frame_F == 0)
		{
			//문틀 크기가 define되어 있으면
			double wid = ads_distance(dod_dpt, dod_hpt);
			ads_polar(dod_dpt, dod_dang+DTR(180), (wid-dod_FrameSize)/2, dod_dpt);
			ads_polar(dod_hpt, dod_dang+DTR(180), (wid-dod_FrameSize)/2, dod_hpt);
		}
	}
	else
	{
		//벽면에서 문틀까지의 거리가 define이 되어 있으면
		ads_polar(dod_dpt, dod_dang+DTR(180), dod_Margin, dod_dpt);
		ads_polar(dod_hpt, dod_dang+DTR(180), dod_Margin, dod_hpt);
	}
}

///////////////////////////////////////////////////////////////////////
// Simple door plan draw
void dod_s1_plan_draw()
{
  ads_point pt1, pt2, mpt, tpt1, tpt2;

  ads_polar(dod_hpt, dod_ang, dod_DoorSize, pt1);
  ads_polar(dod_hpt, dod_dang, dod_DoorSize, pt2);
  ads_polar(pt1, ads_angle(pt1,pt2),
                 ads_distance(pt1,pt2)/2,
                 mpt);
  ads_polar(dod_hpt, ads_angle(dod_hpt,mpt),
                     dod_DoorSize,
                     mpt);

  ads_command(RTSTR, _T("pline"), RTPOINT, dod_hpt,	
                              RTPOINT, pt2,
                              RTSTR, _T("a"),	
                              RTSTR, _T("s"),	
                              RTPOINT, mpt,
                              RTPOINT, pt1,
                              RTSTR,_T(""),	
                              0);
  if (dod_Type == 1)
  {
    ads_polar(dod_hpt, ads_angle(dod_hpt,pt1), 35, tpt1);
    ads_polar(pt2, ads_angle(dod_hpt,pt1), 35, tpt2);

    ads_command(RTSTR,_T("pline"),RTPOINT,dod_hpt,	
                              RTPOINT,tpt1,
                              RTPOINT,tpt2,
                              RTPOINT,pt2,
                              RTSTR,_T(""),	
                              0);
  }
}
void dod_s2_plan_draw()
{
  dod_DoorSize = dod_DoorSize/2;
  dod_s1_plan_draw();
  ads_polar(dod_hpt, dod_ang,
                     dod_DoorSize*2,
                     dod_hpt);
  dod_ang = dod_ang + DTR(180);
  dod_s1_plan_draw();
  dod_DoorSize = dod_DoorSize*2;
}
void dod_s3_plan_draw()
{
  ads_point pt1, pt2, mpt, mpt1,
                     tpt1, tpt2;

  ads_polar(dod_hpt, dod_ang, dod_DoorSize, pt1);
  ads_polar(dod_hpt, dod_dang, dod_DoorSize, pt2);
  ads_polar(pt1, ads_angle(pt1,pt2),
                 ads_distance(pt1,pt2)/2,
                 mpt);
  ads_polar(dod_hpt, ads_angle(dod_hpt,mpt),
                     dod_DoorSize,
                     mpt);

  ads_polar(pt1, ads_angle(pt1,mpt),
                     ads_distance(pt1,mpt)/2,
                     mpt1);
  ads_polar(dod_hpt, ads_angle(dod_hpt,mpt1),
                     dod_DoorSize,
                     mpt1);
  ads_command(RTSTR, _T("pline"), RTPOINT, dod_hpt,	
                              RTPOINT, mpt,
                              RTSTR, _T("a"),	
                              RTSTR, _T("s"),	
                              RTPOINT, mpt1,
                              RTPOINT, pt1,
                              RTSTR,_T(""),	
                              0);
  if (dod_Type == 1)
  {
    ads_polar(dod_hpt, ads_angle(mpt, pt1), 35, tpt1);
    ads_polar(tpt1, ads_angle(dod_hpt, mpt), dod_DoorSize, tpt2);
    ads_command(RTSTR,_T("pline"),RTPOINT,dod_hpt,	
                              RTPOINT,tpt1,
                              RTPOINT,tpt2,
                              RTPOINT,mpt,
                              RTSTR,_T(""),	
                              0);
  }
}

void dod_s4_plan_draw()
{
	dod_DoorSize = dod_DoorSize/2;
	dod_s3_plan_draw();
	ads_polar(dod_hpt, dod_ang, dod_DoorSize*2, dod_hpt);
	dod_ang = dod_ang + DTR(180);
	dod_s3_plan_draw();
	dod_DoorSize = dod_DoorSize*2;
}

void dod_s5_plan_draw()
{
	if (m_pDoorCFG->getPosition() == 0)
	{
		if (dod_Frame_F == 0)
			 ads_polar(dod_hpt, dod_dang+DTR(180), dod_FrameSize/2, dod_hpt);
		else ads_polar(dod_hpt, dod_dang+DTR(180), ads_distance(dod_dpt, dod_hpt)/2, dod_hpt);
	}
	else
	{
		//벽면에서 문틀까지의 거리가 define이 되어 있으면
		if (dod_Frame_F == 0)
			 ads_polar(dod_hpt, dod_dang+DTR(180), dod_Margin+dod_FrameSize/2, dod_hpt);
		else ads_polar(dod_hpt, dod_dang+DTR(180), ads_distance(dod_dpt, dod_hpt)/2, dod_hpt);
	}

	dod_s1_plan_draw();

	dod_dang = dod_dang+DTR(180);
//-- by iknow... 2005.11.30 --//  스윙문 한쪽이 HIDDEN 선으로 그려지는 버그 수정.
	ads_command(RTSTR,_T("linetype"),RTSTR,_T("s"),RTSTR,_T("bylayer"),RTSTR,_T(""),0);		
//	ads_command(RTSTR,"linetype",RTSTR,"s",RTSTR,"hidden",RTSTR,"",0);

	dod_s1_plan_draw();
	ads_command(RTSTR,_T("linetype"),RTSTR,_T("s"),RTSTR,_T("bylayer"),RTSTR,_T(""),0);	
}

void dod_s6_plan_draw()
{
	//ads_polar(dod_hpt, dod_dang+DTR(180),ads_distance(dod_hpt, dod_dpt)/2,dod_hpt);
	if (m_pDoorCFG->getPosition() == 0)
	{
		if (dod_Frame_F == 0)
			 ads_polar(dod_hpt, dod_dang+DTR(180), dod_FrameSize/2, dod_hpt);
		else ads_polar(dod_hpt, dod_dang+DTR(180), ads_distance(dod_dpt, dod_hpt)/2, dod_hpt);
	}
	else
	{
		//벽면에서 문틀까지의 거리가 define이 되어 있으면
		if (dod_Frame_F == 0)
			 ads_polar(dod_hpt, dod_dang+DTR(180), dod_Margin+dod_FrameSize/2, dod_hpt);
		else ads_polar(dod_hpt, dod_dang+DTR(180), ads_distance(dod_dpt, dod_hpt)/2, dod_hpt);
	}
	dod_s2_plan_draw();
	dod_dang = dod_dang + DTR(180);
//-- by iknow... 2005.11.30 --//  스윙문 한쪽이 HIDDEN 선으로 그려지는 버그 수정.
	ads_command(RTSTR,_T("linetype"),RTSTR,_T("s"),RTSTR,_T("bylayer"),RTSTR,_T(""),0);	
//	ads_command(RTSTR,"linetype",RTSTR,"s",RTSTR,"hidden",RTSTR,"",0);
//
	dod_s2_plan_draw();
	ads_command(RTSTR,_T("linetype"),RTSTR,_T("s"),RTSTR,_T("bylayer"),RTSTR,_T(""),0);	
}

void dod_s7_plan_draw()
{
  ads_point pt1;
  ads_real dist;
  int i;

  ads_printf(_T("\n접히는 갯수 <%d>: "), dod_Fold_N);	
  ads_getint(NULL, &dod_Fold_N);

  dist = dod_DoorSize  / dod_Fold_N;

  if (dod_dang > 180 )
  {
    ads_polar(dod_hpt, dod_ang+DTR(45), dist, pt1);
    ads_command(RTSTR,_T("pline"),RTPOINT,dod_hpt,RTPOINT,pt1,0);	
    for (i=1; i<dod_Fold_N; i++)
    {
      switch(i%2)
      {
        case 0: ads_polar(pt1, dod_ang+DTR(45), dist, pt1); break;
        case 1: ads_polar(pt1, dod_ang+DTR(315), dist, pt1); break;
      }
      ads_command(RTPOINT,pt1,0);
    }
  }
  else
  {
    ads_polar(dod_hpt, dod_ang+DTR(315), dist, pt1);
    ads_command(RTSTR,_T("pline"),RTPOINT,dod_hpt,RTPOINT,pt1,0);	
    for (i=1; i<dod_Fold_N; i++)
    {
      switch(i%2)
      {
        case 0: ads_polar(pt1, dod_ang+DTR(315), dist, pt1); break;
        case 1: ads_polar(pt1, dod_ang+DTR(45), dist, pt1); break;
      }
      ads_command(RTPOINT,pt1,0);
    }
  }
  ads_command(RTSTR,_T(""),0);	
}

void dod_s8_plan_draw()
{
  ads_point mpt1, mpt2, cpt;

	ads_polar(dod_hpt, dod_dang + DTR(180),
                     ads_distance(dod_hpt, dod_dpt)/2,
                     mpt1);
	ads_polar(mpt1, dod_ang,dod_DoorSize/2,cpt);

	ads_polar(cpt, dod_ang + DTR(45),dod_DoorSize/2-25,mpt1);
	ads_polar(mpt1, ads_angle(mpt1, cpt),dod_DoorSize - 50,mpt2);

  ads_command(RTSTR,_T("line"),RTPOINT,mpt1,RTPOINT,mpt2,RTSTR,_T(""),0);	
  ads_command(RTSTR,_T("array"),RTSTR,_T("l"),	
                            RTSTR,_T(""),	
                            RTSTR,_T("p"),	
                            RTPOINT,cpt,
                            RTSTR,_T("2"),	
                            RTSTR,_T("90"),	
                            RTSTR,_T(""),	
                            0);
							
  ads_command(RTSTR,_T("circle"),RTSTR,_T("2p"),	
                             RTPOINT,mpt1,
                             RTPOINT,mpt2,
                             0);
}
void dod_s9_plan_draw()
{
  ads_point pt1, pt2, pt3, mpt;


  ads_polar(dod_hpt, dod_ang, dod_DoorSize, pt1);
  ads_polar(dod_hpt, dod_ang + DTR(180), dod_DoorSize, pt2);
  ads_polar(dod_hpt, dod_dang, dod_DoorSize, mpt);

  ads_command(RTSTR, _T("pline"), RTPOINT, dod_hpt,	
                              RTPOINT, pt2,
                              RTSTR, _T("a"),	
                              RTSTR, _T("s"),	
                              RTPOINT, mpt,
                              RTPOINT, pt1,
                              RTSTR,_T(""),	
                              0);
  if (dod_Type == 1)
  {
    ads_polar(dod_hpt, dod_dang, 35, pt1);
    ads_polar(pt1, dod_ang+DTR(180), dod_DoorSize, pt2);
    ads_polar(pt2, dod_dang+DTR(180), 35, pt3);

    ads_command(RTSTR,_T("pline"),RTPOINT,dod_hpt,	
                              RTPOINT,pt1,
                              RTPOINT,pt2,
                              RTPOINT,pt3,
                              RTSTR,_T(""),	
                              0);
  }
}
void dod_s10_plan_draw()
{
  dod_DoorSize = dod_DoorSize/2;
  dod_s9_plan_draw();
  ads_polar(dod_hpt, dod_ang, dod_DoorSize*2, dod_hpt);
  dod_ang = dod_ang + DTR(180);
  dod_s9_plan_draw();
  dod_DoorSize = dod_DoorSize*2;
}
void dod_s11_plan_draw()
{
  ads_point pt1, pt2, mpt, tpt1, tpt2;
  ads_real  dt1, dt2;

  dt1 = dod_DoorSize/3;
  ads_printf(_T("\n첫번째 열리는 폭 <%d>: "), (int)dt1);	
  ads_getreal(NULL, &dt1);
  dt2 = dod_DoorSize-dt1;
  
  ads_printf(_T("\n두번째 열리는 폭 <%d>: "), (int)dt2);	
  ads_getreal(NULL, &dt2);
  ads_polar(dod_hpt, dod_dang, dt1, pt2);
  ads_polar(dod_hpt, dod_ang, dt1, pt1);
  ads_polar(pt1, ads_angle(pt1,pt2), ads_distance(pt1,pt2)/2, mpt);
  ads_polar(dod_hpt, ads_angle(dod_hpt,mpt), dt1, mpt);

  ads_command(RTSTR, _T("pline"), RTPOINT, dod_hpt,	
                              RTPOINT, pt2,
                              RTSTR, _T("a"),	
                              RTSTR, _T("s"),	
                              RTPOINT, mpt,
                              RTPOINT, pt1,
                              RTSTR,_T(""),	
                              0);
  if (dod_Type == 1)
  {
    ads_polar(dod_hpt, dod_ang, 35, tpt1);
    ads_polar(pt2, dod_ang, 35, tpt2);
    ads_command(RTSTR,_T("pline"),RTPOINT,dod_hpt,	
                              RTPOINT,tpt1,
                              RTPOINT,tpt2,
                              RTPOINT,pt2,
                              RTSTR,_T(""),	
                              0);
  }
  ads_polar(pt1, dod_ang, dt2, dod_hpt);
  ads_polar(dod_hpt, dod_dang, dt2, pt2);
  ads_polar(pt1, ads_angle(pt1,pt2),
                 ads_distance(pt1,pt2)/2,
                 mpt);
  ads_polar(dod_hpt, ads_angle(dod_hpt,mpt), dt2, mpt);

  ads_command(RTSTR, _T("pline"), RTPOINT, dod_hpt,	
                              RTPOINT, pt2,
                              RTSTR, _T("a"),	
                              RTSTR, _T("s"),	
                              RTPOINT, mpt,
                              RTPOINT, pt1,
                              RTSTR,_T(""),	
                              0);
  if (dod_Type == 1)
  {
    ads_polar(dod_hpt, dod_ang+DTR(180), 35, tpt1);
    ads_polar(pt2, dod_ang+DTR(180), 35, tpt2);
    ads_command(RTSTR,_T("pline"),RTPOINT,dod_hpt,	
                              RTPOINT,tpt1,
                              RTPOINT,tpt2,
                              RTPOINT,pt2,
                              RTSTR,_T(""),	
                              0);
  }
}
void dod_s12_plan_draw()
{
  ads_point pt1, pt2, mpt1, mpt2,
                 tpt1, tpt2, cpt;

  if (dod_Type == 1)
    ads_polar(dod_hpt, dod_dang, 20, dod_hpt);

  ads_polar(dod_hpt, dod_ang+DTR(180), dod_DoorSize/2, pt1);
  ads_polar(pt1, dod_ang, dod_DoorSize*2, pt2);
  ads_polar(pt1, dod_ang, dod_DoorSize, cpt);
  ads_polar(cpt, dod_dang, 200, mpt1);
  ads_polar(mpt1, dod_dang + DTR(180), 400, mpt2);

  ads_command(RTSTR,_T("line"),RTPOINT,pt1,	
                           RTPOINT,pt2,
                           RTSTR,_T(""),	
                           0);
  ads_command(RTSTR,_T("line"),RTPOINT,mpt1,	
                           RTPOINT,mpt2,
                           RTSTR,_T(""),	
                           0);

  if (dod_Type == 1)
  {
    ads_polar(dod_hpt, dod_dang, 35, tpt1);
    ads_polar(tpt1, dod_ang, dod_DoorSize, tpt2);
    ads_polar(tpt2, dod_dang+DTR(180), 35, pt1);
    ads_command(RTSTR,_T("pline"),RTPOINT,dod_hpt,	
                              RTPOINT, tpt1,
                              RTPOINT, tpt2,
                              RTPOINT, pt1,
                              RTSTR,_T(""),	
                              0);
  }
}

//////////////////////////////////////////////////////////////////////////////
// Detail door plan draw
void dod_d1_plan_draw()
{
	dod_frame_draw();
	dod_set_doorsize();
	dod_s1_plan_draw();
	dod_reset_doorsize();
}
void dod_d2_plan_draw()
{
	dod_frame_draw();
	dod_set_doorsize();
	dod_s2_plan_draw();
	dod_reset_doorsize();
}
void dod_d3_plan_draw()
{
	dod_frame_draw();
	dod_set_doorsize();
	dod_s3_plan_draw();
	dod_reset_doorsize();
}
void dod_d4_plan_draw()
{
	dod_frame_draw();
	dod_set_doorsize();
	dod_s4_plan_draw();
	dod_reset_doorsize();
}
void dod_d5_plan_draw()
{
	int ptype;

	switch(dod_FrameType)
	{
    case 1: 
		ptype = dod_WoodFrame;
        dod_WoodFrame = 4;
		break;
    case 2:
		ptype = dod_SteelFrame;
        dod_SteelFrame = 4;
		break;
	}

	dod_frame_draw();
	dod_set_doorsize();
	dod_s5_plan_draw();
	dod_reset_doorsize();

	switch(dod_FrameType)
	{
    case 1: 
		dod_WoodFrame = ptype;
		break;
    case 2: 
		dod_SteelFrame = ptype;
		break;
	}

}

void dod_d6_plan_draw()
{
  int ptype;

  switch(dod_FrameType)
  {
    case 1: ptype = dod_WoodFrame;
            dod_WoodFrame = 4; break;
    case 2: ptype = dod_SteelFrame;
            dod_SteelFrame = 4; break;
  }
  dod_frame_draw();
  dod_set_doorsize();
  dod_s6_plan_draw();
  dod_reset_doorsize();
  switch(dod_FrameType)
  {
    case 1: dod_WoodFrame = ptype; break;
    case 2: dod_SteelFrame = ptype; break;
  }
}
void dod_d7_plan_draw()
{
  ads_real  add;
  int i;

  dod_frame_draw();
  dod_set_doorsize();

  ads_printf(_T("\n접히는 갯수 <%d>: "), dod_Fold_N);	
  ads_getint(NULL, &dod_Fold_N);

  if ((dod_dang > 180 && dod_ang < 180))
  {
    add = DTR(315);
    dod_d7_plan_draw1(add);
    for (i=1; i<dod_Fold_N; i++)
    {
      switch(i%2)
      {
        case 0: dod_d7_plan_draw2(add); break;
        case 1: dod_d7_plan_draw3(add); break;
      }
    }
  }
  else if ((dod_dang < 180 && dod_ang < 180))
  {
    add = dod_ang+DTR(45);
    dod_d7_plan_draw1(add);
    for (i=1; i<dod_Fold_N; i++)
    {
      switch(i%2)
      {
        case 0: dod_d7_plan_draw2(add); break;
        case 1: dod_d7_plan_draw3(add); break;
      }
    }
  }
  else if ((dod_dang < 180 && dod_ang > 180))
  {
    add = dod_ang+DTR(135);
    dod_d7_plan_draw1(add);
    for (i=1; i<dod_Fold_N; i++)
    {
      switch(i%2)
      {
        case 0: dod_d7_plan_draw2(add); break;
        case 1: dod_d7_plan_draw3(add); break;
      }
    }
  }
  else if ((dod_dang > 180 && dod_ang > 180))
  {
    add = dod_ang+DTR(135);
    dod_d7_plan_draw1(add);
    for (i=1; i<dod_Fold_N; i++)
    {
      switch(i%2)
      {
        case 0: dod_d7_plan_draw2(add); break;
        case 1: dod_d7_plan_draw3(add); break;
      }
    }
  }
  dod_reset_doorsize();
}
void dod_d7_plan_draw1(ads_real add)
{
  ads_point pt1, pt2, pt3,
            mpt1, mpt2, mpt3, mpt4,
            cpt1, cpt2;
  ads_real dist;

  dist = dod_DoorSize  / dod_Fold_N;

  ads_polar(dod_hpt, add+DTR(270), dist, pt1);
  ads_polar(pt1, add+DTR(180), 35, pt2);
  ads_polar(pt2, add+DTR(90), dist, pt3);
  ads_polar(dod_hpt, add+DTR(270), dist/3, mpt1);
  ads_polar(mpt1, add+DTR(180), 35, mpt2);
  ads_polar(mpt1, add+DTR(270), dist/3, mpt3);
  ads_polar(mpt3, add+DTR(180), 35, mpt4);
  ads_polar(mpt1, add+DTR(180), 35/2, cpt1);
  ads_polar(mpt3, add+DTR(180), 35/2, cpt2);
  ads_command(RTSTR,_T("pline"),RTPOINT,dod_hpt,	
                            RTPOINT,pt1,
                            RTPOINT,pt2,
                            RTPOINT,pt3,
                            RTSTR,_T("c"),	
                            0);
  //autoscale_xdata("ASC_DOOR");
  ads_command(RTSTR,_T("line"),RTPOINT,mpt1,RTPOINT,mpt2,RTSTR,_T(""),0);	
  //autoscale_xdata("ASC_DOOR");
  ads_command(RTSTR,_T("line"),RTPOINT,mpt3,RTPOINT,mpt4,RTSTR,_T(""),0);	
  //autoscale_xdata("ASC_DOOR");
  ads_command(RTSTR,_T("line"),RTPOINT,cpt1,RTPOINT,cpt2,RTSTR,_T(""),0);	
  //autoscale_xdata("ASC_DOOR");
  ads_point_set(pt1, dod_hpt);
}

void dod_d7_plan_draw2(ads_real add)
{
  ads_point pt1, pt2, pt3,
            mpt1, mpt2, mpt3, mpt4,
            cpt1, cpt2;
  ads_real dist;

  dist = dod_DoorSize  / dod_Fold_N;

  ads_polar(dod_hpt, add+DTR(270), dist, pt1);
  ads_polar(pt1, add, 35, pt2);
  ads_polar(pt2, add+DTR(90), dist, pt3);
  ads_polar(dod_hpt, add+DTR(270), dist/3, mpt1);
  ads_polar(mpt1, add, 35, mpt2);
  ads_polar(mpt1, add+DTR(270), dist/3, mpt3);
  ads_polar(mpt3, add, 35, mpt4);
  ads_polar(mpt1, add, 35/2, cpt1);
  ads_polar(mpt3, add, 35/2, cpt2);
  ads_command(RTSTR,_T("pline"),RTPOINT,dod_hpt,	
                            RTPOINT,pt1,
                            RTPOINT,pt2,
                            RTPOINT,pt3,
                            RTSTR,_T("c"),	
                            0);
  //autoscale_xdata("ASC_DOOR");
  ads_command(RTSTR,_T("line"),RTPOINT,mpt1,RTPOINT,mpt2,RTSTR,_T(""),0);	
  //autoscale_xdata("ASC_DOOR");
  ads_command(RTSTR,_T("line"),RTPOINT,mpt3,RTPOINT,mpt4,RTSTR,_T(""),0);	
  //autoscale_xdata("ASC_DOOR");
  ads_command(RTSTR,_T("line"),RTPOINT,cpt1,RTPOINT,cpt2,RTSTR,_T(""),0);	
  //autoscale_xdata("ASC_DOOR");
  ads_point_set(pt2, dod_hpt);
}

void dod_d7_plan_draw3(ads_real add)
{
  ads_point pt1, pt2, pt3,
            mpt1, mpt2, mpt3, mpt4,
            cpt1, cpt2;
  ads_real dist;

  dist = dod_DoorSize  / dod_Fold_N;

  ads_polar(dod_hpt, add, dist, pt1);
  ads_polar(pt1, add+DTR(270), 35, pt2);
  ads_polar(pt2, add+DTR(180), dist, pt3);
  ads_polar(dod_hpt, add, dist/3, mpt1);
  ads_polar(mpt1, add+DTR(270), 35, mpt2);
  ads_polar(mpt1, add, dist/3, mpt3);
  ads_polar(mpt3, add+DTR(270), 35, mpt4);
  ads_polar(mpt1, add+DTR(270), 35/2, cpt1);
  ads_polar(mpt3, add+DTR(270), 35/2, cpt2);
  ads_command(RTSTR,_T("pline"),RTPOINT,dod_hpt,	
                            RTPOINT,pt1,
                            RTPOINT,pt2,
                            RTPOINT,pt3,
                            RTSTR,_T("c"),	
                            0);
  //autoscale_xdata("ASC_DOOR");
  ads_command(RTSTR,_T("line"),RTPOINT,mpt1,RTPOINT,mpt2,RTSTR,_T(""),0);	
  //autoscale_xdata("ASC_DOOR");
  ads_command(RTSTR,_T("line"),RTPOINT,mpt3,RTPOINT,mpt4,RTSTR,_T(""),0);	
  //autoscale_xdata("ASC_DOOR");
  ads_command(RTSTR,_T("line"),RTPOINT,cpt1,RTPOINT,cpt2,RTSTR,_T(""),0);	
  //autoscale_xdata("ASC_DOOR");
  ads_point_set(pt2, dod_hpt);
}

void dod_d8_plan_draw()
{
	ads_point cpt;
	TCHAR path[_MAX_PATH];	
/*
	char IniPath[1024];
	::GetWindowsDirectory(IniPath, sizeof(IniPath));
	strcat(IniPath, "\\CadPower.info");
	char *Section = "INSTALL";
	char *Key = "PATH";
	char CadpowerPath[1024];
	::GetPrivateProfileString(Section, Key, "", CadpowerPath, sizeof(CadpowerPath), IniPath);

	if (strlen(CadpowerPath) == 0) return;
	if (CadpowerPath[strlen(CadpowerPath) - 1] != '\\') strcat(CadpowerPath, "\\");

	strcpy(path, CadpowerPath);
	strcat(path, "libr\\symb\\p-cdoo1.dwg");
*/
	_stprintf(path, _T("%s\\symb\\p-cdoo1.dwg"), acpxDataLocation(8)); // modified by lado	

	ads_polar(dod_hpt, dod_ang, dod_DoorSize/2, cpt);

	if (m_pDoorCFG->getPosition() == 0)
	{
		if (dod_Frame_F == 0)
			 ads_polar(cpt, dod_dang+DTR(180), dod_FrameSize/2, cpt);
		else ads_polar(cpt, dod_dang+DTR(180), ads_distance(dod_dpt, dod_hpt)/2, cpt);
	}
	else
	{
		//벽면에서 문틀까지의 거리가 define이 되어 있으면
		if (dod_Frame_F == 0)
			 ads_polar(cpt, dod_dang+DTR(180), dod_Margin+dod_FrameSize/2, cpt);
		else ads_polar(cpt, dod_dang+DTR(180), ads_distance(dod_dpt, dod_hpt)/2, cpt);
	}
  
	double sc = dod_DoorSize - 45;
	
	ads_command(RTSTR,_T("insert"),		
		RTSTR, path,   
		RTPOINT, cpt,
        RTREAL, sc,     
		RTREAL, sc,  
		RTREAL, RTD(dod_ang),
		0);
	
}

void dod_d9_plan_draw()
{
  dod_frame_draw();
  dod_set_doorsize();
  dod_s9_plan_draw();
  dod_reset_doorsize();
}
void dod_d10_plan_draw()
{
  dod_frame_draw();
  dod_set_doorsize();
  dod_s10_plan_draw();
  dod_reset_doorsize();
}
void dod_d11_plan_draw()
{
  dod_frame_draw();
  dod_set_doorsize();
  dod_s11_plan_draw();
  dod_reset_doorsize();
}
void dod_d12_plan_draw()
{
  dod_frame_draw();
  dod_set_doorsize();
  dod_s12_plan_draw();
  dod_reset_doorsize();
}
void dod_set_doorsize()
{
  int type;

  switch(dod_FrameType)
  {
    case 1: type = dod_WoodFrame; break;
    case 2: type = dod_SteelFrame; break;
  }
  switch(type)
  {
    case 1:
    case 2:
    case 3: dod_DoorSize = dod_DoorSize - 60; break;
    case 4: dod_DoorSize = dod_DoorSize - 90; break;
  }
}
void dod_reset_doorsize()
{
  int type;


  switch(dod_FrameType)
  {
    case 1: type = dod_WoodFrame; break;
    case 2: type = dod_SteelFrame; break;
  }
  switch(type)
  {
    case 1:
    case 2:
    case 3: dod_DoorSize = dod_DoorSize + 60; break;
    case 4: dod_DoorSize = dod_DoorSize + 90; break;
  }
}

/*--- Door frame draw  -------------------------------------------------------*/
void dod_frame1_draw()
{
	ads_point pt1, pt2, pt3, pt4, pt5,
			  pt6, pt7, pt8, pt0, pt9,
			  tpt1, tpt2, tpt3, tpt4;

	set_color(dod_FrameColor);

	switch(dod_Frame_F)
	{
	case 0: 
		ads_point_set(dod_hpt, pt1);
		ads_polar(pt1, dod_ang, 30, pt2);
		ads_polar(pt2, dod_dang+DTR(180), 40, pt3);
		ads_polar(pt3, dod_ang, 15, pt4);
		ads_polar(pt1, dod_dang+DTR(180), dod_FrameSize, pt8);
		ads_polar(pt8, dod_ang, 30, pt7);
		ads_polar(pt7, dod_dang, 40, pt6);
		ads_polar(pt6, dod_ang, 15, pt5);
		break;
	case 1: 
		ads_point_set(dod_hpt, pt1);
		ads_point_set(dod_dpt, pt8);
		ads_polar(pt1, dod_ang, 30, pt2);
		ads_polar(pt2, dod_dang+DTR(180), 40, pt3);
		ads_polar(pt3, dod_ang, 15, pt4);
		ads_polar(pt8, dod_ang, 30, pt7);
		ads_polar(pt7, dod_dang, 40, pt6);
		ads_polar(pt6, dod_ang, 15, pt5);
		break;
	}

	ads_polar(pt1, dod_dang+DTR(180), 30, pt0);
	ads_polar(pt8, dod_dang, 30, pt9);

	switch(dod_FrameType)
	{
	case 1: ads_command(RTSTR,_T("pline"),RTPOINT,pt1,	
									  RTPOINT,pt2,
									  RTPOINT,pt3,
									  RTPOINT,pt4,
									  RTPOINT,pt5,
									  RTPOINT,pt6,
									  RTPOINT,pt7,
									  RTPOINT,pt8,
									  RTSTR,_T("c"),	
									  0);
			//autoscale_xdata("ASC_DOOR");
			break;
	case 2: ads_command(RTSTR,_T("pline"),RTPOINT,pt0,	
									  RTPOINT,pt1,
									  RTPOINT,pt2,
									  RTPOINT,pt3,
									  RTPOINT,pt4,
									  RTPOINT,pt5,
									  RTPOINT,pt6,
									  RTPOINT,pt7,
									  RTPOINT,pt8,
									  RTPOINT,pt9,
									  RTSTR,_T(""),	
									  0);
			//autoscale_xdata("ASC_DOOR");
			break;
	}
	dod_mirr_frame(pt1);

	if (dod_Threshold || dod_Sill)
	{
	set_color(dod_SillColor);
	ads_polar(pt2, dod_ang, dod_DoorSize-60, tpt1);
	ads_polar(pt4, dod_ang, dod_DoorSize-90, tpt2);
	ads_polar(pt5, dod_ang, dod_DoorSize-90, tpt3);
	ads_polar(pt7, dod_ang, dod_DoorSize-60, tpt4);
	switch(dod_Sill)
	{
	  case 1: ads_command(RTSTR,_T("line"),RTPOINT,pt5,RTPOINT,tpt3,RTSTR,_T(""),0);	
			  //autoscale_xdata("ASC_DOOR");
			  ads_command(RTSTR,_T("line"),RTPOINT,pt4,RTPOINT,tpt2,RTSTR,_T(""),0);	
			  //autoscale_xdata("ASC_DOOR");
	  case 0: ads_command(RTSTR,_T("line"),RTPOINT,pt2,RTPOINT,tpt1,RTSTR,_T(""),0);	
			  //autoscale_xdata("ASC_DOOR");
			  ads_command(RTSTR,_T("line"),RTPOINT,pt7,RTPOINT,tpt4,RTSTR,_T(""),0);	
			  //autoscale_xdata("ASC_DOOR");
			  break;
	}
	}
	ads_point_set(pt2, dod_hpt);
	set_color(dod_DoorColor);
}
void dod_frame2_draw()
{
  ads_point pt1, pt2, pt3, pt4, pt6, pt7, pt8,
            pt0, pt9, tpt1, tpt2, tpt3, tpt4;

  set_color(dod_FrameColor);

  switch(dod_Frame_F)
  {
    case 0: ads_point_set(dod_hpt, pt1);
			//ads_polar(dod_dpt, dod_dang,
              //                 ads_distance(dod_hpt, dod_dpt)/2,
                //               pt1);
            //ads_polar(pt1, dod_dang, dod_FrameSize/2, pt1);
            ads_polar(pt1, dod_ang, 30, pt2);
            ads_polar(pt2, dod_dang+DTR(180), 40, pt3);
            ads_polar(pt3, dod_ang, 15, pt4);
            ads_polar(pt1, dod_dang+DTR(180),
                           dod_FrameSize,
                           pt8);
            ads_polar(pt8, dod_ang, 30, pt7);
            ads_polar(pt7, dod_ang, 15, pt6);
            ads_polar(pt6, dod_dang, 40, pt6);//dod_FrameSize/2-20, pt6);
            break;
    case 1: ads_point_set(dod_hpt, pt1);
            ads_point_set(dod_dpt, pt8);
            ads_polar(pt1, dod_ang, 30, pt2);
            ads_polar(pt2, dod_dang+DTR(180), 40, pt3);
            ads_polar(pt3, dod_ang, 15, pt4);
            ads_polar(pt8, dod_ang, 30, pt7);
            ads_polar(pt7, dod_ang, 15, pt6);
            ads_polar(pt6, dod_dang,
                           ads_distance(dod_hpt, dod_dpt)/2-20,
                           pt6);
            break;
  }

  ads_polar(pt1, dod_dang+DTR(180), 30, pt0);
  ads_polar(pt8, dod_dang, 30, pt9);

  switch(dod_FrameType)
  {
    case 1: ads_command(RTSTR,_T("pline"),RTPOINT,pt1,	
                                      RTPOINT,pt2,
                                      RTPOINT,pt3,
                                      RTPOINT,pt4,
                                      RTPOINT,pt6,
                                      RTPOINT,pt7,
                                      RTPOINT,pt8,
                                      RTSTR,_T("c"),	
                                      0);
            //autoscale_xdata("ASC_DOOR");
            break;
    case 2: ads_command(RTSTR,_T("pline"),RTPOINT,pt0,	
                                      RTPOINT,pt1,
                                      RTPOINT,pt2,
                                      RTPOINT,pt3,
                                      RTPOINT,pt4,
                                      RTPOINT,pt6,
                                      RTPOINT,pt7,
                                      RTPOINT,pt8,
                                      RTPOINT,pt9,
                                      RTSTR,_T(""),	
                                      0);
            //autoscale_xdata("ASC_DOOR");
            break;
  }
  dod_mirr_frame(pt1);

  if (dod_Threshold || dod_Sill)
  {
    set_color(dod_SillColor);
    ads_polar(pt2, dod_ang, dod_DoorSize-60, tpt1);
    ads_polar(pt4, dod_ang, dod_DoorSize-90, tpt2);
    ads_polar(pt6, dod_ang, dod_DoorSize-90, tpt3);
    ads_polar(pt7, dod_ang, dod_DoorSize-60, tpt4);
    switch(dod_Sill)
    {
      case 1: ads_command(RTSTR,_T("line"),RTPOINT,pt6,RTPOINT,tpt3,RTSTR,_T(""),0);	
              //autoscale_xdata("ASC_DOOR");
              ads_command(RTSTR,_T("line"),RTPOINT,pt4,RTPOINT,tpt2,RTSTR,_T(""),0);	
              //autoscale_xdata("ASC_DOOR");
      case 0: ads_command(RTSTR,_T("line"),RTPOINT,pt2,RTPOINT,tpt1,RTSTR,_T(""),0);	
              //autoscale_xdata("ASC_DOOR");
              ads_command(RTSTR,_T("line"),RTPOINT,pt7,RTPOINT,tpt4,RTSTR,_T(""),0);	
              //autoscale_xdata("ASC_DOOR");
              break;
    }
  }
  ads_point_set(pt2, dod_hpt);
  set_color(dod_DoorColor);
}
void dod_frame3_draw()
{
  ads_point pt1, pt2, pt3, pt4, pt7, pt8,
            pt0, pt9, tpt1, tpt2, tpt3;

  set_color(dod_FrameColor);

  switch(dod_Frame_F)
  {
    case 0: //ads_polar(dod_dpt, dod_dang,
              //                 ads_distance(dod_hpt, dod_dpt)/2,
                //               pt1);
		ads_point_set(dod_hpt, pt1);
            //ads_polar(pt1, dod_dang, dod_FrameSize/2, pt1);
            ads_polar(pt1, dod_ang, 30, pt2);
            ads_polar(pt2, dod_dang+DTR(180), 40, pt3);
            ads_polar(pt3, dod_ang, 15, pt4);
            ads_polar(pt1, dod_dang+DTR(180), dod_FrameSize, pt8);
            ads_polar(pt8, dod_ang, 45, pt7);
            break;
    case 1: ads_point_set(dod_hpt, pt1);
            ads_point_set(dod_dpt, pt8);
            ads_polar(pt1, dod_ang, 30, pt2);
            ads_polar(pt2, dod_dang+DTR(180), 40, pt3);
            ads_polar(pt3, dod_ang, 15, pt4);
            ads_polar(pt8, dod_ang, 45, pt7);
            break;
  }

  ads_polar(pt1, dod_dang+DTR(180), 30, pt0);
  ads_polar(pt8, dod_dang, 30, pt9);

  switch(dod_FrameType)
  {
    case 1: ads_command(RTSTR,_T("pline"),RTPOINT,pt1,	
                                      RTPOINT,pt2,
                                      RTPOINT,pt3,
                                      RTPOINT,pt4,
                                      RTPOINT,pt7,
                                      RTPOINT,pt8,
                                      RTSTR,_T("c"),	
                                      0);
            //autoscale_xdata("ASC_DOOR");
            break;
    case 2: ads_command(RTSTR,_T("pline"),RTPOINT,pt0,	
                                      RTPOINT,pt1,
                                      RTPOINT,pt2,
                                      RTPOINT,pt3,
                                      RTPOINT,pt4,
                                      RTPOINT,pt7,
                                      RTPOINT,pt8,
                                      RTPOINT,pt9,
                                      RTSTR,_T(""),	
                                      0);
            //autoscale_xdata("ASC_DOOR");
            break;
  }
  dod_mirr_frame(pt1);

  if (dod_Threshold || dod_Sill)
  {
    set_color(dod_SillColor);
    ads_polar(pt2, dod_ang, dod_DoorSize-60, tpt1);
    ads_polar(pt4, dod_ang, dod_DoorSize-90, tpt2);
    ads_polar(pt7, dod_ang, dod_DoorSize-90, tpt3);
    switch(dod_Sill)
    {
      case 1: ads_command(RTSTR,_T("line"),RTPOINT,pt4,RTPOINT,tpt2,RTSTR,_T(""),0);	
              //autoscale_xdata("ASC_DOOR");
      case 0: ads_command(RTSTR,_T("line"),RTPOINT,pt2,RTPOINT,tpt1,RTSTR,_T(""),0);	
              //autoscale_xdata("ASC_DOOR");
              ads_command(RTSTR,_T("line"),RTPOINT,pt7,RTPOINT,tpt3,RTSTR,_T(""),0);	
              //autoscale_xdata("ASC_DOOR");
              break;
    }
  }
  ads_point_set(pt2, dod_hpt);
  set_color(dod_DoorColor);
}

void dod_frame4_draw()
{
  ads_point pt1, pt2, pt7, pt8,
            pt0, pt9, tpt1, tpt2;

  set_color(dod_FrameColor);

  switch(dod_Frame_F)
  {
    case 0:
		ads_point_set(dod_hpt, pt1);
			//ads_polar(dod_dpt, dod_dang,ads_distance(dod_hpt, dod_dpt)/2,pt1);
            //ads_polar(pt1, dod_dang, dod_FrameSize/2, pt1);
            ads_polar(pt1, dod_ang, 45, pt2);
            ads_polar(pt1, dod_dang+DTR(180), dod_FrameSize, pt8);
            ads_polar(pt8, dod_ang, 45, pt7);
            break;
    case 1: ads_point_set(dod_hpt, pt1);
            ads_point_set(dod_dpt, pt8);
            ads_polar(pt1, dod_ang, 45, pt2);
            ads_polar(pt8, dod_ang, 45, pt7);
            break;
  }

  ads_polar(pt1, dod_dang+DTR(180), 30, pt0);
  ads_polar(pt8, dod_dang, 30, pt9);

  switch(dod_FrameType)
  {
    case 1: ads_command(RTSTR,_T("pline"),RTPOINT,pt1,	
                                      RTPOINT,pt2,
                                      RTPOINT,pt7,
                                      RTPOINT,pt8,
                                      RTSTR,_T("c"),	
                                      0);
            //autoscale_xdata("ASC_DOOR");
            break;
    case 2: ads_command(RTSTR,_T("pline"),RTPOINT,pt0,	
                                      RTPOINT,pt1,
                                      RTPOINT,pt2,
                                      RTPOINT,pt7,
                                      RTPOINT,pt8,
                                      RTPOINT,pt9,
                                      RTSTR,_T(""),	
                                      0);
            //autoscale_xdata("ASC_DOOR");
            break;
  }
  dod_mirr_frame(pt1);

  if (dod_Threshold || dod_Sill)
  {
    set_color(dod_SillColor);
    ads_polar(pt2, dod_ang, dod_DoorSize-90, tpt1);
    ads_polar(pt7, dod_ang, dod_DoorSize-90, tpt2);
    switch(dod_Sill)
    {
      case 0:
      case 1: ads_command(RTSTR,_T("line"),RTPOINT,pt2,RTPOINT,tpt1,RTSTR,_T(""),0);	
              //autoscale_xdata("ASC_DOOR");
              ads_command(RTSTR,_T("line"),RTPOINT,pt7,RTPOINT,tpt2,RTSTR,_T(""),0);	
              //autoscale_xdata("ASC_DOOR");
              break;
    }
  }
  ads_point_set(pt2, dod_hpt);
  set_color(dod_DoorColor);
}
void dod_mirr_frame(ads_point pt1)
{
  ads_point pt2;
  ads_polar(pt1, dod_ang, dod_DoorSize/2, pt1);
  ads_polar(pt1, dod_dang, -1000, pt2);
  ads_command(RTSTR,_T("mirror"),RTSTR,_T("l"),	
                             RTSTR,_T(""),	
                             RTPOINT,pt1,
                             RTPOINT,pt2,
                             RTSTR,_T(""),	
                             0);
  //autoscale_xdata("ASC_DOOR");
}
void dod_frame_draw()
{
  set_color(dod_FrameColor);
  switch(dod_FrameType)
  {
    case 1: switch(dod_WoodFrame)
            {
              case 1: dod_frame1_draw(); break;
              case 2: dod_frame2_draw(); break;
              case 3: dod_frame3_draw(); break;
              case 4: dod_frame4_draw(); break;
            }
            break;
    case 2: switch(dod_SteelFrame)
            {
              case 1: dod_frame1_draw(); break;
              case 2: dod_frame2_draw(); break;
              case 3: dod_frame3_draw(); break;
              case 4: dod_frame4_draw(); break;
            }
            break;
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

/*--- Wall break --------------------------------------------------------------*/
void dod_wall_break()
{
  struct resbuf *rent=NULL, *rh8=NULL;
  TCHAR dod_fin[100]=_T("\0"), dod_col[100]=_T("\0"), dod_wal[100]=_T("\0");	

/*
//  strcpy(dod_fin,setlayer("C12"));
  setlayer(_T("C12"), dod_fin); // modified by lado - 2002/03/15	
*/
//-- ryu modify start...2007/10/30
	CString LAYER;
	Check_Layer(_T("C12"), dod_fin);	LAYER= dod_fin;
	setLayer(LAYER);
//-- ryu modify start...2007/10/30
  rent = ads_entget(dod_PO[0].sd);
  rh8 = assoc(rent, 8);

	dod_DoorSize += dod_Gap_Size * 2.0;

	// 좌표값이 큰 공간에서 door를 그려 넣을 때 생기던 문제 해결...
	SetTolerance(0.0001); // added by lado - 2002/02/25
  
  switch(dod_Len)
  {
    case 2:
		/*
        //strcpy(dod_col, setlayer("C02"));
		setlayer(_T("C02"), dod_col); // modified by lado - 2002/03/15	
		*/
		//-- ryu modify start...2007/10/30
		Check_Layer(_T("C02"), dod_col);	LAYER= dod_col;
		setLayer(LAYER);
		//-- ryu modify start...2007/10/30
        dod_wall_edit1(dod_PO[0].ipt, dod_PO[1].ipt, 0, 1);
        break;
    case 3:
		/*
        //strcpy(dod_col, setlayer("C02"));
		setlayer(_T("C02"), dod_col); // modified by lado - 2002/03/15	
		*/
		//-- ryu modify start...2007/10/30
		Check_Layer(_T("C02"), dod_col);	LAYER= dod_col;
		setLayer(LAYER);
		//-- ryu modify start...2007/10/30
        if (_tcsicmp(rh8->resval.rstring, dod_fin) == 0)	
        {
          if (dod_Type == 2) dod_fin_edit1(0);
          else dod_fin_edit2(0);
          dod_wall_edit1(dod_PO[1].ipt, dod_PO[2].ipt, 1, 2);
        }
        else
        {
          if (dod_Type == 2) dod_fin_edit1(1);
          else dod_fin_edit2(1);
          dod_wall_edit1(dod_PO[0].ipt, dod_PO[1].ipt, 0, 1);
        }
        break;
    case 4:
        if (_tcsicmp(rh8->resval.rstring, dod_fin) == 0)	
        {
		  /*
          //strcpy(dod_col, setlayer("C02"));
		  setlayer(_T("C02"), dod_col); // modified by lado - 2002/03/15	
		  */
		  //-- ryu modify start...2007/10/30
		  Check_Layer(_T("C02"), dod_col);	LAYER= dod_col;
		  setLayer(LAYER);
		  //-- ryu modify start...2007/10/30
          if (dod_Type == 2) dod_fin_edit1(0);
          else dod_fin_edit2(0);
          dod_wall_edit1(dod_PO[1].ipt, dod_PO[2].ipt, 1, 2);
        }
        else
        {
		  /*
          //strcpy(dod_col, setlayer("C02"));
		  setlayer(_T("C02"), dod_col); // modified by lado - 2002/03/15	
		  */
		  //-- ryu modify start...2007/10/30
		  Check_Layer(_T("C02"), dod_col);	LAYER= dod_col;
		  setLayer(LAYER);
		  //-- ryu modify start...2007/10/30
          dod_wall_edit1(dod_PO[0].ipt, dod_PO[3].ipt, 0, 3);
          /*
		  //strcpy(dod_wal, setlayer("C05"));
		  setlayer(_T("C05"), dod_wal); // modified by lado - 2002/03/15	
		  */
		  //-- ryu modify start...2007/10/30
		  Check_Layer(_T("C05"), dod_wal);	LAYER= dod_wal;
		  setLayer(LAYER);
		  //-- ryu modify start...2007/10/30
          dod_wall_edit2(dod_PO[1].ipt, dod_PO[2].ipt, 1, 2);
        }
        break;
    case 5:
        if (_tcsicmp(rh8->resval.rstring, dod_fin) == 0)	
        {
          if (dod_Type == 2) dod_fin_edit1(0);
          else dod_fin_edit2(0);
		  /*
          //strcpy(dod_col, setlayer("C02"));
		  setlayer(_T("C02"), dod_col); // modified by lado - 2002/03/15	
		  */
		  //-- ryu modify start...2007/10/30
		  Check_Layer(_T("C02"), dod_col);	LAYER= dod_col;
		  setLayer(LAYER);
		  //-- ryu modify start...2007/10/30
          dod_wall_edit1(dod_PO[1].ipt, dod_PO[4].ipt, 1, 4);
		  /*
          //strcpy(dod_wal, setlayer("C05"));
		  setlayer(_T("C05"), dod_wal); // modified by lado - 2002/03/15	
		  */
		  //-- ryu modify start...2007/10/30
		  Check_Layer(_T("C05"), dod_wal);	LAYER= dod_wal;
		  setLayer(LAYER);
		  //-- ryu modify start...2007/10/30
          dod_wall_edit2(dod_PO[2].ipt, dod_PO[3].ipt, 2, 3);
        }
        else
        {
          if (dod_Type == 2) dod_fin_edit1(1);
          else dod_fin_edit2(1);
		  /*
          //strcpy(dod_col, setlayer("C02"));
		  setlayer(_T("C02"), dod_col); // modified by lado - 2002/03/15	
		  */
		  //-- ryu modify start...2007/10/30
		  Check_Layer(_T("C02"), dod_col);	LAYER= dod_col;
		  setLayer(LAYER);
		  //-- ryu modify start...2007/10/30
          dod_wall_edit1(dod_PO[0].ipt, dod_PO[3].ipt, 0, 3);
		  /*
          //strcpy(dod_wal, setlayer("C05"));
		  setlayer(_T("C05"), dod_wal); // modified by lado - 2002/03/15	
		  */
		  //-- ryu modify start...2007/10/30
		  Check_Layer(_T("C05"), dod_wal);	LAYER= dod_wal;
		  setLayer(LAYER);
		  //-- ryu modify start...2007/10/30
          dod_wall_edit2(dod_PO[1].ipt, dod_PO[2].ipt, 1, 2);
        }
        break;
    case 6:
        if (dod_Type == 2) dod_fin_edit1(0);
        else dod_fin_edit2(0);
		/*
        //strcpy(dod_col, setlayer("C02"));
		setlayer(_T("C02"), dod_col); // modified by lado - 2002/03/15	
		*/
		//-- ryu modify start...2007/10/30
		Check_Layer(_T("C02"), dod_col);	LAYER= dod_col;
		setLayer(LAYER);
		//-- ryu modify start...2007/10/30
        dod_wall_edit1(dod_PO[1].ipt, dod_PO[4].ipt, 1, 4);
		/*
        //strcpy(dod_wal, setlayer("C05"));
		setlayer(_T("C05"), dod_wal); // modified by lado - 2002/03/15	
		*/
		//-- ryu modify start...2007/10/30
		Check_Layer(_T("C05"), dod_wal);	LAYER= dod_wal;
		setLayer(LAYER);
		//-- ryu modify start...2007/10/30
        dod_wall_edit2(dod_PO[2].ipt, dod_PO[3].ipt, 2, 3);
        break;
  }
  ads_relrb(rent);
  dod_DoorSize -= (dod_Gap_Size * 2.0);

  // tolerance를 초기값으로 되돌려줌...
	SetTolerance(-1); // added by lado - 2002/02/25
}

void dod_fin_edit1(int i)
{
	ads_point ipt1, ipt2;
	AcDbObjectId objId, newId1, newId2;

	switch(dod_Len)
	{
    case 3: if (i == 0)
            {
              ads_polar(dod_PO[0].ipt, dod_ang, dod_DoorSize, ipt1);			  
			  
			  acdbGetObjectId(objId, dod_PO[0].sd);
			  rxEntity::breakLine(objId, asPnt3d(dod_PO[0].ipt), asPnt3d(ipt1), newId1, newId2);
              /*ads_command(RTSTR, "break", RTENAME, dod_PO[0].sd,
                                          RTPOINT, dod_PO[0].ipt,
                                          RTPOINT, ipt1,
                                          0);*/
            }
            else
            {
              ads_polar(dod_PO[2].ipt, dod_ang, dod_DoorSize, ipt1);
              
			  acdbGetObjectId(objId, dod_PO[2].sd);
			  rxEntity::breakLine(objId, asPnt3d(dod_PO[2].ipt), asPnt3d(ipt1), newId1, newId2);
			  /*ads_command(RTSTR, "break", RTENAME, dod_PO[2].sd,
                                          RTPOINT, dod_PO[2].ipt,
                                          RTPOINT, ipt1,
                                          0);*/
            }
            break;
    case 4: ads_polar(dod_PO[0].ipt, dod_ang, dod_DoorSize, ipt1);
            ads_polar(dod_PO[3].ipt, dod_ang, dod_DoorSize, ipt2);
            
			acdbGetObjectId(objId, dod_PO[0].sd);
			rxEntity::breakLine(objId, asPnt3d(dod_PO[0].ipt), asPnt3d(ipt1), newId1, newId2);

			acdbGetObjectId(objId, dod_PO[3].sd);
			rxEntity::breakLine(objId, asPnt3d(dod_PO[3].ipt), asPnt3d(ipt2), newId1, newId2);
			/*ads_command(RTSTR, "break", RTENAME, dod_PO[0].sd,
                                        RTPOINT, dod_PO[0].ipt,
                                        RTPOINT, ipt1,
                                        0);
            ads_command(RTSTR, "break", RTENAME, dod_PO[3].sd,
                                        RTPOINT, dod_PO[3].ipt,
                                        RTPOINT, ipt2,
                                        0);*/
            break;
    case 5: if (i == 0)
            {
              ads_polar(dod_PO[0].ipt, dod_ang, dod_DoorSize, ipt1);
              
			  acdbGetObjectId(objId, dod_PO[0].sd);
			  rxEntity::breakLine(objId, asPnt3d(dod_PO[0].ipt), asPnt3d(ipt1), newId1, newId2);
			  /*ads_command(RTSTR, "break", RTENAME, dod_PO[0].sd,
                                          RTPOINT, dod_PO[0].ipt,
                                          RTPOINT, ipt1,
                                          0);*/
            }
            else
            {
              ads_polar(dod_PO[4].ipt, dod_ang, dod_DoorSize, ipt1);
              
			  acdbGetObjectId(objId, dod_PO[4].sd);
			  rxEntity::breakLine(objId, asPnt3d(dod_PO[4].ipt), asPnt3d(ipt1), newId1, newId2);
			  /*ads_command(RTSTR, "break", RTENAME, dod_PO[4].sd,
                                          RTPOINT, dod_PO[4].ipt,
                                          RTPOINT, ipt1,
                                          0);*/
            }
            break;
    case 6: ads_polar(dod_PO[0].ipt, dod_ang, dod_DoorSize, ipt1);
            ads_polar(dod_PO[5].ipt, dod_ang, dod_DoorSize, ipt2);
            
			acdbGetObjectId(objId, dod_PO[0].sd);
			rxEntity::breakLine(objId, asPnt3d(dod_PO[0].ipt), asPnt3d(ipt1), newId1, newId2);

			acdbGetObjectId(objId, dod_PO[5].sd);
			rxEntity::breakLine(objId, asPnt3d(dod_PO[5].ipt), asPnt3d(ipt2), newId1, newId2);
			/*ads_command(RTSTR, "break", RTENAME, dod_PO[0].sd,
                                        RTPOINT, dod_PO[0].ipt,
                                        RTPOINT, ipt1,
                                        0);
            ads_command(RTSTR, "break", RTENAME, dod_PO[5].sd,
                                        RTPOINT, dod_PO[5].ipt,
                                        RTPOINT, ipt2,
                                        0);*/
            break;
  }
}

void dod_fin_edit2(int i)
{
	switch(dod_Len)
	{
    case 3:
		if (i == 0) dod_fin_edit3(0);
		else dod_fin_edit3(2);
		break;
    case 4:
		dod_fin_edit3(0);
		dod_fin_edit3(3);
		break;
    case 5:
		if (i == 0) dod_fin_edit3(0);
		else dod_fin_edit3(4);
		break;
    case 6:
		dod_fin_edit3(0);
		dod_fin_edit3(5);
		break;
	}
}

void dod_fin_edit3(int i)
{
	TCHAR dod_fin[10]=_T("\0");	
	ads_real fin, fdist, ADD;
	ads_point dFpt1, dFpt2, Wpt;
	AcDbObjectId objId, newId1, newId2;
	CString LAYER;

	ADD = DTR(180);
	ads_polar(dod_PO[i].ipt, dod_ang, dod_DoorSize, Wpt);

	set_color(256);
	if (dod_Frame_F == 1)
	{
		switch(dod_Finish_F)
		{
		case 0: 
			fin = dod_Finish_W;
			break;
		case 1:
			if (dod_Margin == 0) fin = 0;
			else fin = dod_Finish_W;
			break;
		}

		if ((i == 0 && dod_Margin > 0) || (i != 0 && dod_Margin < 0))
		{
			ads_polar(dod_PO[i].ipt, dod_ang, fin, dod_PO[i].ipt);
			ads_polar(Wpt, dod_ang+ADD, fin, Wpt);
		}
		else
		{
			ads_polar(dod_PO[i].ipt, dod_ang, dod_Gap_Size, dod_PO[i].ipt);
			ads_polar(Wpt, dod_ang+ADD, dod_Gap_Size, Wpt);
		}

		/* finish line break... */
		acdbGetObjectId(objId, dod_PO[i].sd);
		rxEntity::breakLine(objId, asPnt3d(dod_PO[i].ipt), asPnt3d(Wpt), newId1, newId2);

		if ((i == 0 && dod_Margin > 0) || (i != 0 && dod_Margin < 0))
		{
			ads_polar(dod_PO[i].ipt, dod_dang+ADD, dod_Margin, dFpt1);
			ads_polar(Wpt, dod_dang+ADD, dod_Margin, dFpt2);
			/*
			//strcpy(dod_fin, setlayer("C12")); 
			setlayer(_T("C12"), dod_fin); // modified by lado - 2002/03/15	
			*/
			//-- ryu modify start...2007/10/30
			Check_Layer(_T("C12"), dod_fin);	LAYER= dod_fin;
			setLayer(LAYER);
			//-- ryu modify start...2007/10/30
			/* finish line draw... */
			ads_command(RTSTR,_T("line"),RTPOINT,dod_PO[i].ipt,RTPOINT,dFpt1,RTSTR,_T(""),0);	
			//autoscale_xdata("ASC_DOOR");
			ads_command(RTSTR,_T("line"),RTPOINT,Wpt,RTPOINT,dFpt2,RTSTR,_T(""),0);	
			//autoscale_xdata("ASC_DOOR");
		}
	}
	else
	{
		switch(i)
		{
		case  0: 
			if (m_pDoorCFG->getPosition() == 1) {
				//if (dod_Sld1 == 5 || dod_Sld1 == 6) {
				//	fdist = (ads_distance(dod_dpt, dod_hpt) - dod_FrameSize)/2;
				//}
				//else 
					fdist = dod_Margin;
			}
			else fdist = (ads_distance(dod_dpt, dod_hpt) - dod_FrameSize)/2;
			break;
		default: 
			if (m_pDoorCFG->getPosition() == 1) { 
				//if (dod_Sld1 == 5 || dod_Sld1 == 6) {
				//	fdist = (ads_distance(dod_dpt, dod_hpt) - dod_FrameSize)/2;
				//}
				//else 
					fdist = ads_distance(dod_dpt, dod_hpt) - (dod_FrameSize + dod_Margin);
			}
			else fdist = (ads_distance(dod_dpt, dod_hpt) - dod_FrameSize)/2;
			break;
		}

		fin = dod_Finish_W;

		if (fdist > 0)
		{
			ads_polar(dod_PO[i].ipt, dod_ang, fin, dod_PO[i].ipt);
			ads_polar(Wpt, dod_ang+ADD, fin, Wpt);
		}
		else
		{
			ads_polar(dod_PO[i].ipt, dod_ang, dod_Gap_Size, dod_PO[i].ipt);
			ads_polar(Wpt, dod_ang+ADD, dod_Gap_Size, Wpt);
		}

		if (fdist > 0)
		{
			switch(i)
			{
			case  0:
				ads_polar(dod_PO[i].ipt, dod_dang+ADD, fdist, dFpt1);
				ads_polar(Wpt, dod_dang+ADD, fdist, dFpt2);
				break;
			default:
				ads_polar(dod_PO[i].ipt, dod_dang, fdist, dFpt1);
				ads_polar(Wpt, dod_dang, fdist, dFpt2);
				break;
			}
			/*
			//strcpy(dod_fin, setlayer("C12"));
			setlayer(_T("C12"), dod_fin); // modified by lado - 2002/03/15	
			*/
			//-- ryu modify start...2007/10/30
			Check_Layer(_T("C12"), dod_fin);	LAYER= dod_fin;
			setLayer(LAYER);
			//-- ryu modify start...2007/10/30
			ads_command(RTSTR,_T("line"),RTPOINT,dod_PO[i].ipt,RTPOINT,dFpt1,RTSTR,_T(""),0);	
			//autoscale_xdata("ASC_DOOR");
			ads_command(RTSTR,_T("line"),RTPOINT,Wpt,RTPOINT,dFpt2,RTSTR,_T(""),0);	
			//autoscale_xdata("ASC_DOOR");
		}
		/* finish line break... */
		acdbGetObjectId(objId, dod_PO[i].sd);
		rxEntity::breakLine(objId, asPnt3d(dod_PO[i].ipt), asPnt3d(Wpt), newId1, newId2);
	}

}

void dod_wall_edit1(ads_point pt1,ads_point pt2, int i, int j)
{
  ads_point ipt1, ipt2;
  TCHAR dod_col[100]=_T("\0");	
  CString LAYER;	
  /*
  //strcpy(dod_col, setlayer("C02"));
  setlayer(_T("C02"), dod_col); // modified by lado - 2002/03/15	
  */
  //-- ryu modify start...2007/10/30
  Check_Layer(_T("C02"), dod_col);	LAYER= dod_col;
  setLayer(LAYER);
  //-- ryu modify start...2007/10/30
  ads_polar(pt1, dod_ang, dod_DoorSize, ipt1);
  ads_polar(pt2, dod_ang, dod_DoorSize, ipt2);
  
  AcDbObjectId objId, newId1, newId2;
  
  acdbGetObjectId(objId, dod_PO[i].sd);
  rxEntity::breakLine(objId, asPnt3d(pt1), asPnt3d(ipt1), newId1, newId2);

  acdbGetObjectId(objId, dod_PO[j].sd);
  rxEntity::breakLine(objId, asPnt3d(pt2), asPnt3d(ipt2), newId1, newId2);

  // 벽에 개구부가 생길 때 벽을 닫는 선분의 레이어를 자른 벽에 맞추어준다.
  // begin-lado
  AcDbEntity *pEnt2=NULL;
  acdbOpenObject(pEnt2, newId1, AcDb::kForRead);
  _tcscpy(dod_col, pEnt2->layer());	
  pEnt2->close();
  // end-lado

  rxEntity::createLine(asPnt3d(pt1), asPnt3d(pt2), dod_col);
  rxEntity::createLine(asPnt3d(ipt1), asPnt3d(ipt2), dod_col);

  /*ads_command(RTSTR, "break", RTENAME, dod_PO[i].sd,
                              RTPOINT, pt1,
                              RTPOINT, ipt1,
                              0);
  ads_command(RTSTR, "break", RTENAME, dod_PO[j].sd,
                              RTPOINT, pt2,
                              RTPOINT, ipt2,
                              0);
  ads_command(RTSTR,"line",RTPOINT,pt1,RTPOINT,pt2,RTSTR,"",0);
  ads_command(RTSTR,"line",RTPOINT,ipt1,RTPOINT,ipt2,RTSTR,"",0);*/
}
void dod_wall_edit2(ads_point pt1,ads_point pt2, int i, int j)
{
  TCHAR dod_wal[100]=_T("\0");	
  ads_point tpt1, tpt2, ipt1, ipt2;
  CString LAYER;

  ads_polar(pt1, dod_ang, dod_DoorSize, ipt1);
  ads_polar(pt2, dod_ang, dod_DoorSize, ipt2);
  switch(dod_TrimType)
  {
    case 1: ads_polar(pt1, dod_ang+DTR(180), 100, pt1);
            ads_polar(pt2, dod_ang+DTR(180), 100, pt2);
            ads_polar(ipt1, dod_ang, 100, ipt1);
            ads_polar(ipt2, dod_ang, 100, ipt2);
            break;
    case 2: ads_polar(pt1, dod_ang+DTR(180), 100, tpt1);
            ads_polar(pt2, dod_ang+DTR(180), 100, pt2);
            ads_polar(ipt1, dod_ang, 100, tpt2);
            ads_polar(ipt2, dod_ang, 100, ipt2);
            break;
    case 3: ads_polar(pt1, dod_ang+DTR(180), 100, pt1);
            ads_polar(pt2, dod_ang+DTR(180), 100, tpt1);
            ads_polar(ipt1, dod_ang, 100, ipt1);
            ads_polar(ipt2, dod_ang, 100, tpt2);
            break;
    case 4: break;
  }

  AcDbObjectId objId, newId1, newId2;
  /*
  //strcpy(dod_wal, setlayer("C05")); //****************************************
  setlayer(_T("C05"), dod_wal); // modified by lado - 2002/03/15	
  */
  //-- ryu modify start...2007/10/30
  Check_Layer(_T("C05"), dod_wal);	LAYER= dod_wal;
  setLayer(LAYER);
  //-- ryu modify start...2007/10/30
  acdbGetObjectId(objId, dod_PO[i].sd);
  rxEntity::breakLine(objId, asPnt3d(pt1), asPnt3d(ipt1), newId1, newId2);

  acdbGetObjectId(objId, dod_PO[j].sd);
  rxEntity::breakLine(objId, asPnt3d(pt2), asPnt3d(ipt2), newId1, newId2);

  /*ads_command(RTSTR, "break", RTENAME, dod_PO[i].sd,
                              RTPOINT, pt1,
                              RTPOINT, ipt1,
                              0);
  ads_command(RTSTR, "break", RTENAME, dod_PO[j].sd,
                              RTPOINT, pt2,
                              RTPOINT, ipt2,
                              0);*/

  // 벽에 개구부가 생길 때 벽을 닫는 선분의 레이어를 자른 벽에 맞추어준다.
  // begin-lado
  AcDbEntity *pEnt2=NULL;
  Acad::ErrorStatus es = acdbOpenObject(pEnt2, newId1, AcDb::kForRead);
  _tcscpy(dod_wal, pEnt2->layer());	
  pEnt2->close();
  // end-lado

  switch(dod_TrimType)
  {
    case 1:
    case 4: 
		rxEntity::createLine(asPnt3d(pt1), asPnt3d(pt2), dod_wal);
		rxEntity::createLine(asPnt3d(ipt1), asPnt3d(ipt2), dod_wal);
		//ads_command(RTSTR,"line",RTPOINT,pt1,RTPOINT,pt2,RTSTR,"",0);
		//ads_command(RTSTR,"line",RTPOINT,ipt1,RTPOINT,ipt2,RTSTR,"",0);
		break;
    case 2: 
		rxEntity::createLine(asPnt3d(pt2), asPnt3d(tpt1), dod_wal);
		rxEntity::createLine(asPnt3d(ipt2), asPnt3d(tpt2), dod_wal);
		//ads_command(RTSTR,"line",RTPOINT,pt2,RTPOINT,tpt1,RTSTR,"",0);
		//ads_command(RTSTR,"line",RTPOINT,ipt2,RTPOINT,tpt2,RTSTR,"",0);
		break;
    case 3: 
		rxEntity::createLine(asPnt3d(pt1), asPnt3d(tpt1), dod_wal);
		rxEntity::createLine(asPnt3d(ipt1), asPnt3d(tpt2), dod_wal);
		//ads_command(RTSTR,"line",RTPOINT,pt1,RTPOINT,tpt1,RTSTR,"",0);
		//ads_command(RTSTR,"line",RTPOINT,ipt1,RTPOINT,tpt2,RTSTR,"",0);
		break;
  }

}
void dod_simple_sill()
{
  struct resbuf *rent=NULL, *rh8=NULL;
  TCHAR dod_fin[100]=_T("\0");	
  CString LAYER;
  /*
  //strcpy(dod_fin,setlayer("C12"));
  setlayer(_T("C12"), dod_fin); // modified by lado - 2002/03/15	
  */
  //-- ryu modify start...2007/10/30
  Check_Layer(_T("C12"), dod_fin);	LAYER= dod_fin;
  setLayer(LAYER);
  //-- ryu modify start...2007/10/30
  rent = ads_entget(dod_PO[0].sd);
  rh8 = assoc(rent, 8);

  //strcpy(dod_Layer, setlayer("C07"));
  //ads_printf("\n3 .%s.", dod_Layer);getch();
  Make_Clayer(dod_Layer);
  switch(dod_Len)
  {
    case 2: dod_simple_sill_draw(0, 1); break;
    case 3: if (_tcsicmp(rh8->resval.rstring, dod_fin) == 0)	
            {
              dod_simple_sill_draw(1, 2);
              ads_polar(dod_hpt, dod_dang+DTR(180), 17, dod_hpt);
            }
            else
            {
              dod_simple_sill_draw(0, 1);
              ads_polar(dod_dpt, dod_dang, 17, dod_dpt);
            }
            break;
    case 4: if (_tcsicmp(rh8->resval.rstring, dod_fin) == 0)	
            {
              dod_simple_sill_draw(1, 2);
              ads_polar(dod_dpt, dod_dang, 17, dod_dpt);
              ads_polar(dod_hpt, dod_dang+DTR(180), 25, dod_hpt);
            }
            else
              dod_simple_sill_draw(0, 3);
            break;
    case 5: if (_tcsicmp(rh8->resval.rstring, dod_fin) == 0)	
            {
              dod_simple_sill_draw(1, 4);
              ads_polar(dod_hpt, dod_dang+DTR(180), 17, dod_hpt);
            }
            else
            {
              dod_simple_sill_draw(0, 3);
              ads_polar(dod_dpt, dod_dang, 17, dod_dpt);
            }
            break;
    case 6: dod_simple_sill_draw(1, 4);
            ads_polar(dod_dpt, dod_dang, 17, dod_dpt);
            ads_polar(dod_hpt, dod_dang+DTR(180), 17, dod_hpt);
            break;
  }
}
void dod_simple_sill_draw(int i, int j)
{
  ads_point ipt1, ipt2;

  ads_polar(dod_PO[i].ipt, dod_ang, dod_DoorSize, ipt1);
  ads_polar(dod_PO[j].ipt, dod_ang, dod_DoorSize, ipt2);
  ads_command(RTSTR,_T("line"),RTPOINT,dod_PO[i].ipt,RTPOINT,ipt1,RTSTR,_T(""),0);	
  ads_command(RTSTR,_T("line"),RTPOINT,dod_PO[j].ipt,RTPOINT,ipt2,RTSTR,_T(""),0);	
}
