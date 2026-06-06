/////////////////////////////////////////////////////////////////////
// New CADPower 9.0
/////////////////////////////////////////////////////////////////////
#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h"
//#include "rxLib.h"
//#include "common.h"
//#include "CVar.h" // added by lado - blocked for IndeRelease
//#include "CpMacro.h" // added by lado


#include "WallOpenCFG.h"
#include "WallOpenDlg.h" // added by lado
//#include "ExportFunc.h"

/*----- Header file define -----*/
//#include "header.h"
//#include "81.h"
#include "wot.h"			   



//static HWND hWndACAD = NULL; // blocked by lado
CWallOpenCFG* m_pWallOpenCFG = NULL;

#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

// begin-lado
int m_nDoorWindowWallOpen = 0; // Cp90Lib에서 사용.. - by lado
double dWallThick = 0.0; // Cp90Lib에서 사용..

int CallWallOpenDlg(int nWidth, bool bPlan)
{
	int result = 0;

	if (m_pWallOpenCFG == NULL) {
		if (!InitWallOpenCFG()) {
			return -1;
		}		
	}

	m_pWallOpenCFG->setWidth(nWidth);

	if (bPlan) {
		m_nDoorWindowWallOpen = 1;

		CAcModuleResourceOverride thisResource;
		CWallOpenDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));			
		if (dlg.DoModal() == IDOK) result = 1;
	}

	return result;
}

// return value
// 1 : normal
// 0 : cancel, disable, error...
// -1 : for CpAoWall
int Wot4Export(int Wid_Wot_Flag
			   , int * angle_check
			   , double * wall_width
			   , double * wall_thick
			   , int * draw_sill
			   , double * bkin_angle
			   , double * bkin_point
			   , double * lm_base_point)
{
	WID_WOT_Flag = Wid_Wot_Flag;
	int result = WOT();
	*wall_width = (int)m_pWallOpenCFG->getWidth();
	*draw_sill = (int)m_pWallOpenCFG->getSill();
	if (dWallThick > 0.0) {
		*wall_thick = dWallThick;
		dWallThick = 0.0;
	}
	*angle_check = ang_chk;
	*bkin_angle = bkin_ang;
	ads_point_set(bkin_pt, bkin_point);
	ads_point_set(lm_base_pt, lm_base_point);
	return result;
}

bool checkCpAoWall(ads_point ptInsert, ads_real dAngle)
{
	ads_name ssname;
	struct resbuf *pRb = ads_newrb(0);
	pRb->resval.rstring = _tcsdup(_T("CPAOWALL"));  
	int ret = ads_ssget(_T("C"), ptInsert, ptInsert, pRb, ssname);  
	ads_relrb(pRb);
	if (ret == RTNORM) {
		ads_point_set(ptInsert, bkin_pt);
		bkin_ang = dAngle;
		ads_ssfree(ssname);
		return true;
	}
	return false;
}

bool WallOpenTrimEx(ads_point ptBase, ads_real angDist, struct WallOpenTrim* pWOT)
{
	WOTCFG = *pWOT;

	WOT_WallOpenTrim(ptBase, angDist);

	return true;
}
// end-lado

void
WallOpenTrimProc(void)
{
	if (m_pWallOpenCFG == NULL) {
		if (!InitWallOpenCFG()) {
			return;
		}
	}

	/////////////////////////////////////////////////////////////////////////
	// Modal dialog
	CAcModuleResourceOverride thisResource;
	CWallOpenDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if (dlg.DoModal() == IDOK) {
		// 1999.02.24 추가
		WID_WOT_Flag = 0;

		WOT();
	}
}

BOOL InitWallOpenCFG()
{
	if ((m_pWallOpenCFG = new CWallOpenCFG()) == NULL) {
		AfxMessageBox(_T("메모리가 부족합니다."));  
		return FALSE;
	}

	/////////////////////////////////////////////////////////////////////////
	// 초기 설정을 한다.
	/////////////////////////////////////////////////////////////////////////		
	CString szTemp;

	// Opening size
	m_pWallOpenCFG->setWidth(900);

	// Method
	m_pWallOpenCFG->setMethod(CWallOpenCFG::AutoPick);

	// Distnace
	m_pWallOpenCFG->setDist(500);

	// Sill lines
	m_pWallOpenCFG->setSill(TRUE);

	// Trim type
	m_pWallOpenCFG->setTrimType(CWallOpenCFG::TrimType1);

	// Trim Width - added by lado
	m_pWallOpenCFG->setTrimWidth(100.0);

	return TRUE;
}

// KYS CAD Laboratory New Source
/*-------------------------------------------------------------------------------*/
int WOT(void)
{
	//int ret;
	int ret = 1; // modified by lado

	int nOsmode;
	get_var_int(_T("osmode"), nOsmode);		//-- by iknow... 2003.10.08 --//    
		
	//WID_WOT_Flag = 0;	// WID : 1, WOT : 0, LM : 2

	// EUN JOUNG        97.11.10
	//	if(WOT_flag || !WID_WOT_Flag)	// WID_WOT_Flag ==> WID : 1, WOT : 0, LM : 2
	if (WOT_flag) {
		WOTCFG.opensize=900;
		WOTCFG.method=WOT_AUTOPICK;
		WOTCFG.autowid=500;
		WOTCFG.sill=1;
		WOTCFG.trimtype=WOT_TRIMTYPE1;

		WOT_flag=0;
	}

	WOTCFG.opensize = m_pWallOpenCFG->getWidth();
	WOTCFG.method = (short)m_pWallOpenCFG->getMethod();
	WOTCFG.autowid = m_pWallOpenCFG->getDist();
	WOTCFG.sill = (short)m_pWallOpenCFG->getSill();
	WOTCFG.trimtype = (short)m_pWallOpenCFG->getTrimType();
	WOTCFG.trimwidth = m_pWallOpenCFG->getTrimWidth(); // added by lado

	WOT_basedist = WOTCFG.autowid;
	wid_Gap_Size1 = WOTCFG.trimwidth; // added by lado
	
	while(1)	
	{
		int re;
		re = MAIN_RTN_EXECUTE();

		if (re == -1) {
			set_var_int(_T("osmode"), nOsmode);	//-- by iknow... 2003.10.08 --//   
			return -1; // added by lado
		}

		// Eun code --------------------------------98.1.23
		// 1. lm명령으로 시작된것의 cancel을 확실히 하자.
		// 2. MAIN_RTN_EXECUTE 자체에서 cancel할때 
		//또는 LM실행시엔 한번만 실행. 반복문제어권을 LM에서 갖게 한다.
		if (re == 0) { 	
			ads_retvoid();
			set_var_int(_T("osmode"), nOsmode);	//-- by iknow... 2003.10.08 --//    
			return 0;
		}
		else if(WID_WOT_Flag == 2)	
			break;
	}

	set_var_int(_T("osmode"), nOsmode);		//-- by iknow... 2003.10.08 --//     
	return ret;  
}

/*-------------------------------------------------------------------------------*/
int MAIN_RTN_EXECUTE(void)
{
	short loop = 1;
	int ret;
	TCHAR tbuf[100];   
	ads_real ang;
	ads_point bpt, dpt, npt;

	// 변수 초기화
	wid_BasePoint_D = 0.0;

	// WID_WOT_Flag ==> WID : 1, WOT : 0, LM : 2
	if(WID_WOT_Flag == 2)	
		WOTCFG.method = WOT_AUTOPICK; //LM

	switch(WOTCFG.method)
	{
	case WOT_AUTOPICK:
		while(loop)
		{
			set_var_int(_T("osmode"),512);   
			//ret=ads_getpoint(NULL,"\n>> Base  point [1.P] <*NEA*> :",bpt);
			ret=GetPoint(NULL,_T("\n기준점: "),bpt);   
			switch(ret)
			{
			case RTCAN:
			case RTNONE:				
				loop=0;
				return 0;
			case RTNORM:
				ads_point_set(bpt,wid_hpt);
				ads_point_set(bpt,wid_dpt);
				ang=WOT_GetWallAngle(bpt);
				if(ang<0){
					//_MSGTable(916);
					//ads_printf(MsgBUF); //"\nNo wall line found..."
					ads_printf(_T("\n<*ERROR*> 벽체를 정확하게 선택하세요."));   
					loop=0;
					break;
				}

//				  wid_check_line();
//				wid_check_direction();

				// Eun code -------------------------------- 98.2.9
				// wid_check_direction()에서 wid_dpt값을 알아냈는데 적용을 해야지...
				//WOT_WallOpenTrim(bpt,ang);

				//ads_command(RTSTR, "undo", RTSTR, "group", RTNONE);
				//WOT_basedist = WOTCFG.autowid;
				
				ads_polar(wid_dpt, ang, WOT_basedist, wid_dpt);

				if (checkCpAoWall(wid_dpt, ang)) return -1; // added by lado

				WOT_WallOpenTrim(wid_dpt,ang);
				
				if(WID_WOT_Flag == 2)	
					return 1; // LM이면..
				
				/*if(WID_WOT_Flag == 1) {
					wid_plan_draw();  // wid면
				}*/

				//ads_command(RTSTR, "undo", RTSTR, "end", RTNONE);
				break;
			}				
		}
		break;
	case WOT_BASEPOINT:
		while(loop)
		{
			//ads_command(RTSTR, "UNDO", RTSTR, "group", 0);

			set_var_int(_T("osmode"), 512);   
			//ret = ads_getpoint(NULL,"\n>> Base  point [1.P] <*NEA*> :", bpt);
			ret = GetPoint(NULL,_T("\n기준점: "), bpt);    
			switch(ret)
			{
			case RTCAN:
			case RTNONE:				
				loop=0;
				return 0;
			case RTNORM:
				ads_point_set(bpt, wid_bpt);	// 첨 찍은 점
				//ads_point_set(bpt,lm_base_pt);
				//if(ads_getpoint(bpt, "\n>> Direction point <Dcl, Undo> [2.P] <*NEA*> :", dpt) != RTNORM)
				if(GetPoint(bpt, _T("\n방향: "), dpt) != RTNORM)   
				{
					loop=0;
					break;
				}
				ads_point_set(dpt, wid_hpt);	// 두번째 찍은 점

				//sprintf(tbuf, "\n>> Distance <%.2f> : ", WOT_basedist);				
				_stprintf(tbuf, _T("\n거리 <%.2f>: "), WOT_basedist);	   			
				ret = ads_getreal(tbuf, &WOT_basedist);
				if (ret == RTCAN || ret == RTERROR) {
					loop = 0;
					break;
				}

				wid_BasePoint_D = WOT_basedist;

				/*if(ret==RTNONE) 
				{
					wid_BasePoint_D = tmpBasedist;
					if (wid_BasePoint_D != WOT_basedist)	return RTERROR;										
				}
				else if(ret==RTNORM) 
				{
					wid_BasePoint_D = tmpBasedist = WOT_basedist;
					if (wid_BasePoint_D != WOT_basedist)	return RTERROR;										
				}
				else
				{
					loop=0;
					break;
				}*/

//				if( !wid_check_line())	return RTERROR;
//				if( !wid_check_direction())	return RTERROR;


				// Eun code -------------------------------- 98.2.9
				// wid_check_direction()에서 wid_dpt값을 알아냈는데 적용을 해야지...
				// ads_polar(wid_dpt, ads_angle(bpt, dpt), WOT_basedist, npt); //bpt

				// dist값이 2배가 되어 버림..위의 코드는 틀렸음..98.4.11 by dochee
				ads_polar(bpt, ads_angle(bpt,dpt), WOT_basedist, npt);	// npt : 윈도가 그려지는 시작점				

				//ads_command(RTSTR, "undo", RTSTR, "group", RTNONE);
				
				if (checkCpAoWall(npt, ads_angle(bpt, dpt))) return -1; // added by lado

				WOT_WallOpenTrim(npt, ads_angle(bpt, dpt));
				
				if(WID_WOT_Flag == 2)		// LM이면..
					return 1;				// dochee idea : lm에서의 리턴값을 검사..
				/*if(WID_WOT_Flag == 1)		// wid면	
					wid_plan_draw();  
				*/

				//ads_command(RTSTR, "undo", RTSTR, "end", RTNONE);
				break;
			}						
		}// end while
		break;
	}
	
	return 1;
}

/*-------------------------------------------------------------------------------*/
void WOT_WallOpenTrim(ads_point bpt, ads_real ang)
{
	ads_real tang, tdist;
	long collen=0, finlen=0, wallen=0;
	ads_point bpt1,bpt2,tpt1,tpt2,tpt3,tpt4,tpt,spt1,spt2,spt3,spt4;
	
	ads_polar(bpt,ang+DTR(90),400,bpt1);
	ads_polar(bpt,ang-DTR(90),400,bpt2); // 양 직각 방향으로 400만큼... 이라...

	WOT_GetColEnt(bpt1,bpt2,&collen);
	WOT_GetFinEnt(bpt1,bpt2,&finlen);
	WOT_GetWalEnt(bpt1,bpt2,&wallen);

	if (collen < 1 && wallen < 1 && finlen < 1) return;

	///////////////////////////////////////////////////////////////
	//col 레이어가 없이 단독으로 생성이 된다 하더라도 돌아갈수 있도록 조정
	if (!collen) {
		if (wallen) {
			for (int i=0; i<2; i++) {
				ads_point_set(WotWal[i].ipt, WotCol[i].ipt);
				WotCol[i].dist = WotWal[i].dist;
				ads_name_set(WotWal[i].ename, WotCol[i].ename);
			}
		} else if (finlen) {
			for (int i=0; i<2; i++) {
				ads_point_set(WotFin[i].ipt, WotCol[i].ipt);
				WotCol[i].dist = WotFin[i].dist;
				ads_name_set(WotFin[i].ename, WotCol[i].ename);
			}
		}
	}
	///////////////////////////////////////////////////////////////

	set_var_int(_T("osmode"),0);  
	
	tang=ads_angle(WotCol[0].ipt,WotCol[1].ipt);
	tdist=ads_distance(WotCol[0].ipt,WotCol[1].ipt)/2;
	ads_polar(WotCol[0].ipt,tang,tdist,bkin_pt);

	bkin_ang=ang;
	dWallThick = ads_distance(WotCol[0].ipt,WotCol[1].ipt); // added by lado

	ads_polar(WotCol[0].ipt,ang,WOTCFG.opensize,tpt1);
	AcDbObjectId objId, newId1, newId2;
	acdbGetObjectId(objId, WotCol[0].ename);
	rxEntity::breakLine(objId, asPnt3d(WotCol[0].ipt), asPnt3d(tpt1), newId1, newId2);
	acdbGetAdsName(WotCol[0].ename, newId1);
	//ads_command(RTSTR,"_.break",
	//			RTENAME,WotCol[0].ename,RTPOINT,WotCol[0].ipt,RTPOINT,tpt1,RTNONE);
	ads_point_set(WotCol[0].ipt,spt1);
	ads_point_set(tpt1,spt2);

	ads_polar(WotCol[1].ipt,ang,WOTCFG.opensize,tpt2);
	//ads_command(RTSTR,"_.break",
	//			RTENAME,WotCol[1].ename,RTPOINT,WotCol[1].ipt,RTPOINT,tpt2,RTNONE);
	acdbGetObjectId(objId, WotCol[1].ename);
	rxEntity::breakLine(objId, asPnt3d(WotCol[1].ipt), asPnt3d(tpt2), newId1, newId2);
	acdbGetAdsName(WotCol[1].ename, newId1);
	ads_point_set(WotCol[1].ipt,spt3);
	ads_point_set(tpt2,spt4);

	// Eun code ---------------------- 98. 1.25
	// autopick point 찍은 방향에 따른 inside와 outside방향을 체크한다.
	// -- wall의 double문 일때 insert point값을 조절한다.
	{	
		ads_point test1, test2, test3;
		ads_real test_ang;
		int tt;

		ads_polar(bpt, tang, 100, test1);
		ads_polar(bkin_pt, tang+DTR(90), 100, test2);

		IntersPoint(bpt, test1, bkin_pt, test2, 0, test3);
		test_ang = ads_angle(bpt, test3);

		tt = (int)RTD(tang)-(int)RTD(test_ang);

		if(tt >= 0 && tt <= 1)	 // 270/180 반대방향
		{	
			ang_chk = 0; 
			Cpoint(lm_base_pt,WotCol[1].ipt);
		}
		else // 90/0
		{	
			ang_chk = 1;
			Cpoint(lm_base_pt,WotCol[0].ipt);
		}	
	}

	//setlayer("C02"); //COL layer
	//선택된 개체의 레이어로 변경되도록 유도..
	AcDbEntity *pEnt=NULL;
	acdbGetObjectId(objId, WotCol[0].ename);
	Acad::ErrorStatus es = acdbOpenObject(pEnt, objId, AcDb::kForRead);	// 2007.1 x64 Migration
	if (es != Acad::eOk) return;	// 2007.1 x64 Migration

	Make_Clayer(pEnt->layer());
	pEnt->close();
	ads_command(RTSTR,_T("_.line"), 
				RTPOINT,WotCol[0].ipt,RTPOINT,WotCol[1].ipt,RTSTR,_T(""),RTNONE); 
	ads_command(RTSTR,_T("_.line"), 
				RTPOINT,tpt1,RTPOINT,tpt2,RTSTR,_T(""),RTNONE); 

	if(finlen>0){
		switch(finlen){
		case 1:
			ads_polar(WotFin[0].ipt,ang,WOTCFG.opensize,tpt);
			
			ads_polar(WotFin[0].ipt,ang,25,tpt1);
			ads_polar(tpt,ang+DTR(180),25,tpt2);
			acdbGetObjectId(objId, WotFin[0].ename);
			rxEntity::breakLine(objId, asPnt3d(tpt1), 
				asPnt3d(tpt2), newId1, newId2);
			acdbGetAdsName(WotFin[0].ename, newId1);
			//ads_command(RTSTR,"_.break",
			//			RTENAME,WotFin[0].ename,RTPOINT,tpt1,RTPOINT,tpt2,RTNONE);			

			if(ads_distance(WotFin[0].ipt,WotCol[0].ipt)<ads_distance(WotFin[0].ipt,WotCol[1].ipt)){
				ads_point_set(tpt1,spt1);
				ads_point_set(tpt2,spt2);

				ads_polar(WotCol[1].ipt,ang,25,tpt);
				setlayer(_T("C12")); 
				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,tpt1,RTPOINT,tpt,RTSTR,_T(""),RTNONE); 
				ads_point_set(tpt,spt3);

				ads_polar(WotCol[1].ipt,ang,WOTCFG.opensize-25,tpt);
				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,tpt2,RTPOINT,tpt,RTSTR,_T(""),RTNONE); 
				ads_point_set(tpt,spt4);

				ads_polar(spt3, ads_angle(spt4,spt3),25,tpt);
				ads_command(RTSTR, _T("_.line"), 
					RTPOINT,spt3,RTPOINT,tpt,RTSTR,_T(""),RTNONE); 
				ads_polar(spt4, ads_angle(spt3,spt4),25,tpt);
				ads_command(RTSTR, _T("_.line"), 
					RTPOINT,spt4,RTPOINT,tpt,RTSTR,_T(""),RTNONE); 
			}
			else{
				ads_point_set(tpt1,spt3);
				ads_point_set(tpt2,spt4);

				ads_polar(WotCol[0].ipt,ang,25,tpt);
				setlayer(_T("C12")); 
				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,tpt1,RTPOINT,tpt,RTSTR,_T(""),RTNONE); 
				ads_point_set(tpt,spt1);

				ads_polar(WotCol[0].ipt,ang,WOTCFG.opensize-25,tpt);
				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,tpt2,RTPOINT,tpt,RTSTR,_T(""),RTNONE); 
				ads_point_set(tpt,spt2);

				ads_polar(spt1, ads_angle(spt2,spt1),25,tpt);
				ads_command(RTSTR, _T("_.line"), 
					RTPOINT,spt1,RTPOINT,tpt,RTSTR,_T(""),RTNONE); 
				ads_polar(spt2, ads_angle(spt1,spt2),25,tpt);
				ads_command(RTSTR, _T("_.line"), 
					RTPOINT,spt2,RTPOINT,tpt,RTSTR,_T(""),RTNONE); 
			}
			break;
		case 2:
			ads_polar(WotFin[0].ipt,ang,WOTCFG.opensize,tpt);
			
			ads_polar(WotFin[0].ipt,ang,25,tpt1);
			ads_polar(tpt,ang+DTR(180),25,tpt2);
			acdbGetObjectId(objId, WotFin[0].ename);
			rxEntity::breakLine(objId, asPnt3d(tpt1), asPnt3d(tpt2), newId1, newId2);
			acdbGetAdsName(WotFin[0].ename, newId1);
			//ads_command(RTSTR,"_.break",
			//			RTENAME,WotFin[0].ename,RTPOINT,tpt1,RTPOINT,tpt2,RTNONE);			
			ads_point_set(tpt1,spt1);
			ads_point_set(tpt2,spt2);

			ads_polar(WotFin[1].ipt,ang,WOTCFG.opensize,tpt);
			
			ads_polar(WotFin[1].ipt,ang,25,tpt3);
			ads_polar(tpt,ang+DTR(180),25,tpt4);
			acdbGetObjectId(objId, WotFin[1].ename);
			rxEntity::breakLine(objId, asPnt3d(tpt3), asPnt3d(tpt4), newId1, newId2);
			acdbGetAdsName(WotFin[1].ename, newId1);
			//ads_command(RTSTR,"_.break",
			//			RTENAME,WotFin[1].ename,RTPOINT,tpt3,RTPOINT,tpt4,RTNONE);			
			ads_point_set(tpt3,spt3);
			ads_point_set(tpt4,spt4);

			setlayer(_T("C12")); 
			ads_command(RTSTR,_T("_.line"), 
						RTPOINT,tpt1,RTPOINT,tpt3,RTSTR,_T(""),RTNONE); 

			ads_command(RTSTR,_T("_.line"), 
						RTPOINT,tpt2,RTPOINT,tpt4,RTSTR,_T(""),RTNONE); 
			break;
		}
	}


	// Eun Code ----------------------------------------------------------------- 98.1. 21
	// sill line의 color가 setting값으로 바뀌지 않는다.
	// 그리고 layer도 finish로 setting.
	//
	if(WOTCFG.sill){
		setlayer(_T("C12")); 
		//set_color((short)wid_SillColor);
		ads_command(RTSTR,_T("_.line"), 
					RTPOINT,spt1,RTPOINT,spt2,RTSTR,_T(""),RTNONE); 
		ads_command(RTSTR,_T("_.line"), 
					RTPOINT,spt3,RTPOINT,spt4,RTSTR,_T(""),RTNONE); 
	}

	//------------------------------------------------------------------------------------------


	if(collen>0 && wallen>0){
		switch(WOTCFG.trimtype){
		case WOT_TRIMTYPE1:
			ads_polar(WotWal[0].ipt,ang,WOTCFG.opensize,tpt);
			ads_polar(WotWal[0].ipt,ang+DTR(180),wid_Gap_Size1,tpt1);
			ads_polar(tpt,ang,wid_Gap_Size1,tpt2);
			acdbGetObjectId(objId, WotWal[0].ename);
			rxEntity::breakLine(objId, asPnt3d(tpt1), asPnt3d(tpt2), newId1, newId2);
			acdbGetAdsName(WotWal[0].ename, newId1);
			//ads_command(RTSTR,"_.break",
			//			RTENAME,WotWal[0].ename,RTPOINT,tpt1,RTPOINT,tpt2,RTNONE);

			ads_polar(WotWal[1].ipt,ang,WOTCFG.opensize,tpt);
			ads_polar(WotWal[1].ipt,ang+DTR(180),wid_Gap_Size1,tpt3);
			ads_polar(tpt,ang,wid_Gap_Size1,tpt4);
			acdbGetObjectId(objId, WotWal[1].ename);
			rxEntity::breakLine(objId, asPnt3d(tpt3), asPnt3d(tpt4), newId1, newId2);
			acdbGetAdsName(WotWal[1].ename, newId1);
			//ads_command(RTSTR,"_.break",
			//			RTENAME,WotWal[1].ename,RTPOINT,tpt3,RTPOINT,tpt4,RTNONE);

			setlayer(_T("C05")); 
			ads_command(RTSTR,_T("_line"), 
						RTPOINT,tpt1,RTPOINT,tpt3,RTSTR,_T(""),RTNONE); 
			ads_command(RTSTR,_T("_.line"), 
						RTPOINT,tpt2,RTPOINT,tpt4,RTSTR,_T(""),RTNONE); 
			break;
		case WOT_TRIMTYPE2:
			ads_polar(WotWal[0].ipt,ang,WOTCFG.opensize,tpt);
			ads_polar(WotWal[0].ipt,ang+DTR(180),wid_Gap_Size1,tpt1);
			ads_polar(tpt,ang,wid_Gap_Size1,tpt2);
			acdbGetObjectId(objId, WotWal[0].ename);
			rxEntity::breakLine(objId, asPnt3d(tpt1), asPnt3d(tpt2), newId1, newId2);
			acdbGetAdsName(WotWal[0].ename, newId1);
			//ads_command(RTSTR,"_.break",
			//			RTENAME,WotWal[0].ename,RTPOINT,tpt1,RTPOINT,tpt2,RTNONE);

			ads_polar(WotWal[1].ipt,ang,WOTCFG.opensize,tpt);
			ads_polar(WotWal[1].ipt,ang+DTR(180),wid_Gap_Size1,tpt3);
			ads_polar(tpt,ang,wid_Gap_Size1,tpt4);
			acdbGetObjectId(objId, WotWal[1].ename);
			rxEntity::breakLine(objId, asPnt3d(WotWal[1].ipt), asPnt3d(tpt), 
				newId1, newId2);
			acdbGetAdsName(WotWal[1].ename, newId1);
			//ads_command(RTSTR,"_.break",
			//			RTENAME,WotWal[1].ename,RTPOINT,WotWal[1].ipt,RTPOINT,tpt,RTNONE);

			setlayer(_T("C05")); 
			ads_command(RTSTR,_T("_line"), 
						RTPOINT,tpt1,RTPOINT,tpt3,RTSTR,_T(""),RTNONE); 
			ads_command(RTSTR,_T("_.line"), 
						RTPOINT,tpt2,RTPOINT,tpt4,RTSTR,_T(""),RTNONE); 
			break;
		case WOT_TRIMTYPE3:
			ads_polar(WotWal[0].ipt,ang,WOTCFG.opensize,tpt);
			ads_polar(WotWal[0].ipt,ang+DTR(180),wid_Gap_Size1,tpt1);
			ads_polar(tpt,ang,wid_Gap_Size1,tpt2);
			acdbGetObjectId(objId, WotWal[0].ename);
			rxEntity::breakLine(objId, asPnt3d(WotWal[0].ipt), asPnt3d(tpt), newId1, newId2);
			acdbGetAdsName(WotWal[0].ename, newId1);
			//ads_command(RTSTR,"_.break",
			//			RTENAME,WotWal[0].ename,RTPOINT,WotWal[0].ipt,RTPOINT,tpt,RTNONE);

			ads_polar(WotWal[1].ipt,ang,WOTCFG.opensize,tpt);
			ads_polar(WotWal[1].ipt,ang+DTR(180),wid_Gap_Size1,tpt3);
			ads_polar(tpt,ang,wid_Gap_Size1,tpt4);
			acdbGetObjectId(objId, WotWal[1].ename);
			rxEntity::breakLine(objId, asPnt3d(tpt3), asPnt3d(tpt4), newId1, newId2);
			acdbGetAdsName(WotWal[1].ename, newId1);
			//ads_command(RTSTR,"_.break",
			//			RTENAME,WotWal[1].ename,RTPOINT,tpt3,RTPOINT,tpt4,RTNONE);

			setlayer(_T("C05")); 
			ads_command(RTSTR,_T("_line"), 
						RTPOINT,tpt1,RTPOINT,tpt3,RTSTR,_T(""),RTNONE); 
			ads_command(RTSTR,_T("_.line"), 
						RTPOINT,tpt2,RTPOINT,tpt4,RTSTR,_T(""),RTNONE); 
			break;
		case WOT_TRIMTYPE4:
			ads_polar(WotWal[0].ipt,ang,WOTCFG.opensize,tpt1);
			acdbGetObjectId(objId, WotWal[0].ename);
			rxEntity::breakLine(objId, asPnt3d(WotWal[0].ipt), asPnt3d(tpt1), newId1, newId2);
			acdbGetAdsName(WotWal[0].ename, newId1);
			//ads_command(RTSTR,"_.break",
			//			RTENAME,WotWal[0].ename,RTPOINT,WotWal[0].ipt,RTPOINT,tpt1,RTNONE);
			ads_polar(WotWal[1].ipt,ang,WOTCFG.opensize,tpt2);
			acdbGetObjectId(objId, WotWal[1].ename);
			rxEntity::breakLine(objId, asPnt3d(WotWal[1].ipt), asPnt3d(tpt2), newId1, newId2);
			acdbGetAdsName(WotWal[1].ename, newId1);
			//ads_command(RTSTR,"_.break",
			//			RTENAME,WotWal[1].ename,RTPOINT,WotWal[1].ipt,RTPOINT,tpt2,RTNONE);
			break;
		}
	}


}

/*-------------------------------------------------------------------------------*/
ads_real WOT_GetWallAngle(ads_point pt)
{
	short chk=0;
	long i = 0; Adesk::Int32 sslen = 0;
	TCHAR Col[20],Fin[20],Wal[20]; 
	ads_real ang=-0.0001;
	ads_point spt,ept,mpt;
	ads_name ssgrp,ssname;
	struct resbuf *ebuf,*rb;

	set_var_int(_T("osmode"),0); 

	//strcpy(Col,setlayer("C02"));
	setlayer(_T("C02"), Col); // modified by lado   
	//strcpy(Fin,setlayer("C12"));
	setlayer(_T("C12"), Fin); // modified by lado  
	//strcpy(Wal,setlayer("C05"));
	setlayer(_T("C05"), Wal); // modified by lado   

	if(ads_ssget(_T("C"),pt,pt,NULL,ssgrp)==RTNORM)   
	{
		ads_sslength(ssgrp,&sslen);
		for(i=0L;i<sslen;i++)
		{
			if(chk) break;
			ads_ssname(ssgrp,i,ssname);
			ebuf=ads_entget(ssname);
			rb=assoc(ebuf,8);
			if(_tcscmp(rb->resval.rstring,Col)==0 || _tcscmp(rb->resval.rstring,Fin)==0 
				|| _tcscmp(rb->resval.rstring,Wal)==0){ 
				rb=assoc(ebuf,10);
				ads_point_set(rb->resval.rpoint,spt);
				
				rb=assoc(ebuf,11); 
				ads_point_set(rb->resval.rpoint,ept);
				
				//ads_relrb(ebuf);
				//ads_ssfree(ssgrp);
				chk=1;
			}
			ads_relrb(ebuf);
		}

		ads_polar(spt,ang,ads_distance(spt,ept)/2,mpt);
		if(ads_distance(spt,pt)<ads_distance(spt,mpt))
		{
			ang=ads_angle(spt,ept);
		}
		else
		{
			ang=ads_angle(ept,spt);
		}
		// Eun code ---------------------- 98. 1.26
		// 회전문의 insert point 계산을 위해 opening angle값을 계산.
		open_ang=ads_angle(spt,ept);

		if(ads_distance(spt,pt)<ads_distance(ept,pt))
			ads_polar(spt,ang,WOTCFG.autowid,pt);
		else
			ads_polar(ept,ang,WOTCFG.autowid,pt);

		ads_ssfree(ssgrp);
	}
	else
	{
		//ads_printf("\n>> Select correct wall line..");
		ads_printf(_T("\n<*ERROR*> 벽체를 정확하게 선택하세요."));  
		return -1;
	}
	
	return ang;
}

/*-------------------------------------------------------------------------------*/
void WOT_GetColEnt(ads_point bpt1,ads_point bpt2,long *collen)
{
	long i=0,j=0; Adesk::Int32 sslen=0L;
	ads_real tdist;
	ads_point tspt,tept,tipt;
	ads_name ssgrp,ssname,tname;
	struct resbuf rb1,rb2,*ebuf,*rb,*plist;

	set_var_int(_T("osmode"),0);  

	rb2.restype=8;
	rb2.resval.rstring=(TCHAR *)malloc(10); 
	//sprintf(rb2.resval.rstring,"%s",setlayer("C02"));
	setlayer(_T("C02"), rb2.resval.rstring); // modified by lado   
	rb2.rbnext=NULL;

	rb1.restype=0;
	rb1.resval.rstring=(TCHAR *)malloc(10);  
	_stprintf(rb1.resval.rstring,_T("LINE"));  
	rb1.rbnext=&rb2;

	plist=ads_buildlist(RTPOINT,bpt1,RTPOINT,bpt2,RTNONE);
	ads_ssget(_T("F"),plist,NULL,&rb1,ssgrp);  
	ads_sslength(ssgrp,&sslen); 
	
	*collen=sslen;

	for(i=0L;i<sslen;i++){
		ads_ssname(ssgrp,i,ssname);
		ads_name_set(ssname,WotCol[i].ename);
		ebuf=ads_entget(ssname);
		rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,tspt);
		rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint,tept);
		
		ads_inters(bpt1,bpt2,tspt,tept,1,tipt);
		ads_point_set(tipt,WotCol[i].ipt);

		WotCol[i].dist=ads_distance(bpt1,tipt);

		ads_relrb(ebuf);
	}

	if(sslen>1){
		for(i=1L;i<sslen;i++){
			for(j=i-1;j>=0;j--){
				if(WotCol[j].dist > WotCol[j+1].dist){
					ads_name_set(WotCol[j].ename,tname);
					ads_point_set(WotCol[j].ipt,tipt);
					tdist=WotCol[j].dist;

					ads_name_set(WotCol[j+1].ename,WotCol[j].ename);
					ads_point_set(WotCol[j+1].ipt,WotCol[j].ipt);
					WotCol[j].dist=WotCol[j+1].dist;

					ads_name_set(tname,WotCol[j+1].ename);
					ads_point_set(tipt,WotCol[j+1].ipt);
					WotCol[j+1].dist=tdist;
				}
			}
		}
	} // if loop

	if(rb1.resval.rstring!=NULL) 
		free(rb1.resval.rstring);
	if(rb2.resval.rstring) 
		free(rb2.resval.rstring);
	if(plist!=NULL) 
		ads_relrb(plist);
	ads_ssfree(ssgrp);
}

/*-------------------------------------------------------------------------------*/
void WOT_GetFinEnt(ads_point bpt1,ads_point bpt2,long *finlen)
{
	long i=0,j=0; Adesk::Int32 sslen=0L;
	ads_real tdist;
	ads_point tspt,tept,tipt;
	ads_name ssgrp,ssname,tname;
	struct resbuf rb1,rb2,*ebuf,*rb,*plist;

	set_var_int(_T("osmode"),0);  

	rb2.restype=8;
	rb2.resval.rstring=(TCHAR *)malloc(10);  
	//sprintf(rb2.resval.rstring,"%s",setlayer("C12"));
	setlayer(_T("C12"), rb2.resval.rstring); // modified by lado   
	rb2.rbnext=NULL;

	rb1.restype=0;
	rb1.resval.rstring=(TCHAR *)malloc(10);   
	_stprintf(rb1.resval.rstring,_T("LINE"));   
	rb1.rbnext=&rb2;

	plist=ads_buildlist(RTPOINT,bpt1,RTPOINT,bpt2,RTNONE);
	ads_ssget(_T("F"),plist,NULL,&rb1,ssgrp);  
	ads_sslength(ssgrp,&sslen);
	
	*finlen=sslen;

	for(i=0L;i<sslen;i++){
		ads_ssname(ssgrp,i,ssname);
		ads_name_set(ssname,WotFin[i].ename);
		ebuf=ads_entget(ssname);
		rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,tspt);
		rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint,tept);
		
		ads_inters(bpt1,bpt2,tspt,tept,1,tipt);
		ads_point_set(tipt,WotFin[i].ipt);

		WotFin[i].dist=ads_distance(bpt1,tipt);

		ads_relrb(ebuf);
	}

	if(sslen>1){
		for(i=1L;i<sslen;i++){
			for(j=i-1;j>=0;j--){
				if(WotFin[j].dist > WotFin[j+1].dist){
					ads_name_set(WotFin[j].ename,tname);
					ads_point_set(WotFin[j].ipt,tipt);
					tdist=WotFin[j].dist;

					ads_name_set(WotFin[j+1].ename,WotFin[j].ename);
					ads_point_set(WotFin[j+1].ipt,WotFin[j].ipt);
					WotFin[j].dist=WotFin[j+1].dist;

					ads_name_set(tname,WotFin[j+1].ename);
					ads_point_set(tipt,WotFin[j+1].ipt);
					WotFin[j+1].dist=tdist;
				}
			}
		}
	} // if loop

	if(rb1.resval.rstring!=NULL) 
		free(rb1.resval.rstring);
	if(rb2.resval.rstring) 
		free(rb2.resval.rstring);
	if(plist!=NULL) 
		ads_relrb(plist);
	ads_ssfree(ssgrp);
}

/*-------------------------------------------------------------------------------*/
void WOT_GetWalEnt(ads_point bpt1,ads_point bpt2,long *wallen)
{
	long i=0,j=0; Adesk::Int32 sslen=0L;
	ads_real tdist;
	ads_point tspt,tept,tipt;
	ads_name ssgrp,ssname,tname;
	struct resbuf rb1,rb2,*ebuf,*rb,*plist;

	set_var_int(_T("osmode"),0);  

	rb2.restype=8;
	rb2.resval.rstring=(TCHAR *)malloc(10);  
	//sprintf(rb2.resval.rstring,"%s",setlayer("C05"));
	setlayer(_T("C05"), rb2.resval.rstring); // modified by lado     
	rb2.rbnext=NULL;

	rb1.restype=0;
	rb1.resval.rstring=(TCHAR *)malloc(10);  
	_stprintf(rb1.resval.rstring,_T("LINE"));  
	rb1.rbnext=&rb2;

	plist=ads_buildlist(RTPOINT,bpt1,RTPOINT,bpt2,RTNONE);
	ads_ssget(_T("F"),plist,NULL,&rb1,ssgrp);  
	ads_sslength(ssgrp,&sslen);
	
	*wallen=sslen;

	for(i=0L;i<sslen;i++){
		ads_ssname(ssgrp,i,ssname);
		ads_name_set(ssname,WotWal[i].ename);
		ebuf=ads_entget(ssname);
		rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,tspt);
		rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint,tept);
		
		ads_inters(bpt1,bpt2,tspt,tept,1,tipt);
		ads_point_set(tipt,WotWal[i].ipt);

		WotWal[i].dist=ads_distance(bpt1,tipt);

		ads_relrb(ebuf);
	}

	if(sslen>1){
		for(i=1L;i<sslen;i++){
			for(j=i-1;j>=0;j--){
				if(WotWal[j].dist > WotWal[j+1].dist){
					ads_name_set(WotWal[j].ename,tname);
					ads_point_set(WotWal[j].ipt,tipt);
					tdist=WotWal[j].dist;

					ads_name_set(WotWal[j+1].ename,WotWal[j].ename);
					ads_point_set(WotWal[j+1].ipt,WotWal[j].ipt);
					WotWal[j].dist=WotWal[j+1].dist;

					ads_name_set(tname,WotWal[j+1].ename);
					ads_point_set(tipt,WotWal[j+1].ipt);
					WotWal[j+1].dist=tdist;
				}
			}
		}
	} // if loop

	if(rb1.resval.rstring!=NULL) 
		free(rb1.resval.rstring);
	if(rb2.resval.rstring) 
		free(rb2.resval.rstring);
	if(plist!=NULL) 
		ads_relrb(plist);
	ads_ssfree(ssgrp);
}
