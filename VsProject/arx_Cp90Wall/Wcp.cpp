#include "StdAfx.h"
/*----- Header file define -----*/
//#include "header.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "aced.h"
//#include "adslib.h"
//#include "adsdlg.h"
//#include "common.h"
//#include "CVar.h" // added by lado - blocked for IndeRelease
//#include "CpMacro.h" // added by lado


//#include "82.h"
#include "wcp.h"
#include "WallModifyCFG.h"


int autoscale_xdata(TCHAR *asc_str); 

extern CWallModifyCFG* m_pWallModifyCFG;
extern int wnt_Type;
/*----------------------------------------------------------------------------*/
void
WallCapModifyProc(void)
{
	if (m_pWallModifyCFG == NULL) {
		if (!InitWallModifyCFG())
			return;
	}

	// Wall modify method
	WM_Type = m_pWallModifyCFG->getMethod();

	// Cap distance
	WM_CapDist = (ads_real)m_pWallModifyCFG->getTrimWidth();

	// Different wall
	WM_diff = (int)m_pWallModifyCFG->getDiffWall();

	// Wall trim type
	wnt_Type = m_pWallModifyCFG->getTrimType();

	wcp();
}

void wcp()
{
  int retcode, type_case;

  set_var_int(_T("cmdecho"), 0); 
  set_var_int(_T("osmode"), 0); 
  set_var_int(_T("orthomode"), 0); 
  set_var_int(_T("blipmode"), 0); 

  if(_tcsicmp(fin_layer,_T("\0")) == 0) 
     //strcpy(fin_layer,setlayer("C12"));
	 setlayer(_T("C12"), fin_layer); // modified by lado   
  if(_tcsicmp(wall_layer,_T("\0")) == 0) 
     //strcpy(wall_layer,setlayer("C02"));
     setlayer(_T("C02"), wall_layer); // modified by lado   
  if(_tcsicmp(free_layer,_T("\0")) == 0) 
     //strcpy(free_layer,setlayer("C05"));
	 setlayer(_T("C05"), free_layer); // modified by lado   

  WM_Type = 4;
  int loop = TRUE;
  while(loop)
  {
    WM_Flag = 0;
    WM_len = 0;
    WM_len1 = 0;
    WM_len2 = 0;
    type_case = 1;

    /* input two point for crossing */
    //ads_initget(RSG_OTHER,"D U");
    //_MSGTable(931);
	//if((retcode = ads_getpoint(NULL,MsgBUF/*"\n>> First Corner [Dcl, Undo] [1.P] :"*/, WM_pt1)) < 0)
	//if((retcode = ads_getpoint(NULL,"\n>> First Corner [1.P] :", WM_pt1)) < 0)
	if((retcode = GetPoint(NULL,_T("\n시작점: "), WM_pt1)) < 0)  
    {
	  return;
    }
    else
    {
      if (retcode == 5000)
      {
		return;
      }
      //_MSGTable(575);
	  //ads_printf(MsgBUF/*" >> Other Corner [2.P] :"*/);
      //if(ads_getcorner(WM_pt1, NULL, WM_pt2) != RTNORM)
	  if(GetCorner(WM_pt1, _T("\n다음점: "), WM_pt2) != RTNORM)  
      {
		return;
      }
      ///* select valid entity 
      wmod_del_entity();
      	  
	  if (wmod_main_set(WM_pt1, WM_pt2) != RTNORM)
      {
        //_MSGTable(918);
		//ads_printf(MsgBUF);///*"\n>> Select incorrect wall...try again..."
		ads_printf(_T("\n<*ERROR*> 벽체를 정확하게 선택하세요.")); 
        continue;
      }
      else
      {
        ///* sort selected entity 
        wcp_entity_sort();

        if (wcp_check_wall() != RTNORM)
        {
          //_MSGTable(918);
		  //ads_printf(MsgBUF);//"\n>> Select incorrect wall...try again..."
		  ads_printf(_T("\n<*ERROR*> 벽체를 정확하게 선택하세요.")); 
          continue;
        }
      }
	  
    } 

	wcp_main();

    /*switch(type_case)
    {
      case  2: ddwmset(); break;
      case  3: ads_command(RTSTR,"UNDO",RTSTR,"END",0);
               ads_command(RTSTR,"UNDO",RTSTR,"2",0);
               break;
      default: wcp_main();
               ads_command(RTSTR,"UNDO",RTSTR,"END",0);
               break;
    }*/
  }
}

void wcp_entity_sort()
{
  ads_point ipt1, ipt2, ipt3, ipt4;
  struct resbuf *rent = NULL, *rh10 = NULL, *rh11 = NULL;
  int i, R1, R2, R3, R4, ltype, ttype;

  wtt_set_corner_point();

  for(i=0; i<WM_len; i++)
  {
    rent = ads_entget(WM_list[i].SD);
    rh10 = assoc(rent, 10);
    rh11 = assoc(rent, 11);

    R1 = ads_inters(WM_pt1,WM_pt3,rh10->resval.rpoint,rh11->resval.rpoint,1,ipt1);
    R2 = ads_inters(WM_pt2,WM_pt4,rh10->resval.rpoint,rh11->resval.rpoint,1,ipt2);
    R3 = ads_inters(WM_pt1,WM_pt4,rh10->resval.rpoint,rh11->resval.rpoint,1,ipt3);
    R4 = ads_inters(WM_pt2,WM_pt3,rh10->resval.rpoint,rh11->resval.rpoint,1,ipt4);

    if (R1 == RTNORM && R2 != RTNORM)
    {
      ltype = 1; ttype = 1;
    }
    else if (R1 != RTNORM && R2 == RTNORM)
    {
      ltype = 1; ttype = 3;
    }
    else if (R3 == RTNORM && R4 != RTNORM)
    {
      ltype = 1; ttype = 2;
    }
    else if (R3 != RTNORM && R4 == RTNORM)
    {
      ltype = 1; ttype = 4;
    }
    else if (R1 == RTNORM && R2 == RTNORM) ltype = 2;
    else if (R3 == RTNORM && R4 == RTNORM) ltype = 2;

    switch(ltype)
    {
      case 1: WM_list1[WM_len1].SD[0] = WM_list[i].SD[0];
              WM_list1[WM_len1].SD[1] = WM_list[i].SD[1];
              Cpoint(WM_list1[WM_len1].WEP, rh10->resval.rpoint);
              Cpoint(WM_list1[WM_len1].WSP, rh11->resval.rpoint);
              WM_len1++; break;
      case 2: break;
    }
    if (rent != NULL) ads_relrb(rent);
    if (WM_len1 == 6) break;
  }
  switch(ttype)
  {
    case 1: wcp_save_inters(WM_pt1); break;
    case 2: wcp_save_inters(WM_pt4); break;
    case 3: wcp_save_inters(WM_pt2); break;
    case 4: wcp_save_inters(WM_pt3); break;
  }
  //wtt_sort_data(WM_len1, 1);
  wtt_sort_data1();
  wcp_check_CenterPoint();
}

int wcp_check_wall(void)
{
  struct resbuf *rent = NULL, *rh81 = NULL, *rh82 = NULL;
  TCHAR Layer1[256], Layer2[256]; 

  if (WM_len1 < 2) return RTERROR;

  switch(WM_len1)
  {
    case 2: rent = ads_entget(WM_list1[0].SD);
            rh81 = assoc(rent, 8); 
			_stprintf(Layer1, _T("%s"), rh81->resval.rstring);
            if (rent != NULL) ads_relrb(rent);
            if (_tcsicmp(Layer1, fin_layer) == 0) return RTERROR;   
            rent = ads_entget(WM_list1[1].SD);
            rh82 = assoc(rent, 8);
			_stprintf(Layer1, _T("%s"), rh81->resval.rstring);  
            if (rent != NULL) ads_relrb(rent);
            if (_tcsicmp(Layer1, fin_layer) == 0) return RTERROR;  
            break;
    case 3:  rent = ads_entget(WM_list1[0].SD);
            rh81 = assoc(rent, 8);
			_stprintf(Layer1, _T("%s"), rh81->resval.rstring);  
            if (rent != NULL) ads_relrb(rent);

            rent = ads_entget(WM_list1[2].SD);
            rh82 = assoc(rent, 8);
			_stprintf(Layer2, _T("%s"), rh82->resval.rstring);  
            if (rent != NULL) ads_relrb(rent);
            if (_tcsicmp(Layer1, fin_layer) == 0 && 
                _tcsicmp(Layer2, fin_layer) == 0) 
              return RTERROR;
            break;
  }
  return RTNORM;
}

void wcp_save_inters(ads_point pt1)
{
  int i;
  ads_point ipt, tpt;
  ads_real ang;

  ang = ads_angle(WM_list1[0].WSP, WM_list1[0].WEP);
  ads_polar(pt1,ang+DTR(90),1000,tpt);

  for(i=0; i<WM_len1; i++)
  {
    ads_inters(WM_list1[i].WSP, WM_list1[i].WEP, pt1, tpt, 0, ipt);
    Cpoint(WM_list1[i].IP, ipt);
    WM_list1[i].DT = ads_distance(pt1, ipt);
  }
}

void wcp_main()
{
  int f1;

  f1 = wtt_fin_check(WM_list1[0].SD, 1) +
       wtt_fin_check(WM_list1[WM_len1-1].SD, 2);

  wcp_Fin_Width(f1);
  wcp_ColPoint(f1);
  wcp_fin_col_mod();

  if ((WM_len1 == 4 && f1 == 0) || (WM_len1 > 4)) wcp_wal_main();
}

void wcp_Fin_Width(int fin)
{
  long i = 0;

  switch(fin)
  {
    case 1:
    case 3: wcp_cal_finwidth(i, i+1); break;
    case 2: wcp_cal_finwidth(WM_len1-1, WM_len1-2); break;
  }
}
void wcp_cal_finwidth(long i, long j)
{
  ads_point ipt;

  ads_polar(WM_list1[i].WSP,ads_angle(WM_list1[i].WSP,WM_list1[i].WEP)+DTR(90),
            1000,ipt);
  ads_inters(WM_list1[i].WSP, ipt, WM_list1[j].WSP, WM_list1[j].WEP, 0, ipt);
  wcp_FinWidth = ads_distance(WM_list1[i].WSP, ipt);
}

void wcp_ColPoint(int fin)
{
  switch(fin)
  {
    case 0: wcp_make_ipt(0, WM_len1-1); break;
    case 1: wcp_make_ipt(1, WM_len1-1); break;
    case 2: wcp_make_ipt(0, WM_len1-2); break;
    case 3: wcp_make_ipt(1, WM_len1-2); break;
  }
}
void wcp_make_ipt(int i, int j)
{
  ads_real sdist, edist;

  sdist = ads_distance(WM_cpt, WM_list1[i].WSP);
  edist = ads_distance(WM_cpt, WM_list1[i].WEP);

  if (sdist > edist)
  {
    Cpoint(WM_list1[0].IP, WM_list1[i].WEP);
  }
  else
  {
    Cpoint(WM_list1[0].IP, WM_list1[i].WSP);
  }

  sdist = ads_distance(WM_cpt, WM_list1[j].WSP);
  edist = ads_distance(WM_cpt, WM_list1[j].WEP);

  if (sdist > edist)
  {
    Cpoint(WM_list1[1].IP, WM_list1[j].WEP);
  }
  else
  {
    Cpoint(WM_list1[1].IP, WM_list1[j].WSP);
  }
}

void wcp_fin_col_mod()
{
  int f1, L;

  L = WM_len1;
  f1 = wtt_fin_check(WM_list1[0].SD, 1) +
       wtt_fin_check(WM_list1[WM_len1-1].SD, 2);

  switch(f1)
  {
    case 0: wcp_draw(2, 0, L-1); break;
    case 1: wcp_fin_mod(0);
            wcp_draw(2, 1, L-1); break;
    case 2: wcp_fin_mod(L-1);
            wcp_draw(2, 0, L-2); break;
    case 3: wcp_fin_mod(0);
            wcp_fin_mod(L-1);
            wcp_draw(2, 1, L-2);
            wcp_draw(1, 0, L-1);
            break;
  }
}

void wcp_wal_main()
{
  int f1, L;

  L = WM_len1;
  f1 = wtt_fin_check(WM_list1[0].SD, 1) +
       wtt_fin_check(WM_list1[WM_len1-1].SD, 2);

  switch(f1)
  {
    case 0:
    case 2: wcp_wal_mod(1, 1);
            wcp_wal_mod(2, 2);
            wcp_draw(3, 1, 2); break;
    case 1:
    case 3: wcp_wal_mod(2, 1);
            wcp_wal_mod(3, 2);
            wcp_draw(3, 2, 3); break;
  }
}

void wcp_check_CenterPoint()
{
  ads_point ipt1, ipt2;
  ads_real ang, dist;

  ang = ads_angle(WM_pt1,WM_pt2),
  dist = ads_distance(WM_pt1, WM_pt2);
  ads_polar(WM_pt1, ang, dist/2, WM_cpt);

  ads_inters(WM_list1[0].WSP, WM_list1[0].WEP,
             WM_list2[0].WSP, WM_list2[0].WEP, 0, ipt1);
  ads_inters(WM_list1[0].WSP, WM_list1[0].WEP,
             WM_list2[1].WSP, WM_list2[1].WEP, 0, ipt2);
  wnt_ANG1 = ads_angle(ipt2, ipt1);

  ads_inters(WM_list2[0].WSP, WM_list2[0].WEP,
             WM_list1[0].WSP, WM_list1[0].WEP, 0, ipt1);
  ads_inters(WM_list2[0].WSP, WM_list2[0].WEP,
             WM_list1[1].WSP, WM_list1[1].WEP, 0, ipt2);
  wnt_ANG2 = ads_angle(ipt2, ipt1);
}

void wcp_draw(int i, int x, int y)
{
  struct resbuf *rent = NULL, *rh10 = NULL, *rh11 = NULL;
  ads_real sdist, edist;
  ads_point pt1, pt2, pt11, pt22;//, ipt, ppt;
  int first, second;

  rent = ads_entget(WM_list1[x].SD);
  rh10 = assoc(rent, 10);
  rh11 = assoc(rent, 11);
  sdist = ads_distance(rh10->resval.rpoint, WM_cpt);
  edist = ads_distance(rh11->resval.rpoint, WM_cpt);

  if (sdist < edist) {
    ads_point_set(rh10->resval.rpoint, pt1);
	ads_point_set(rh11->resval.rpoint, pt11);
	first = 1;
  } else {
    ads_point_set(rh11->resval.rpoint, pt1);
	ads_point_set(rh10->resval.rpoint, pt11);
	first = 2;
  }
  if (rent != NULL) ads_relrb(rent);

  rent = ads_entget(WM_list1[y].SD);
  rh10 = assoc(rent, 10);
  rh11 = assoc(rent, 11);
  sdist = ads_distance(rh10->resval.rpoint, WM_cpt);
  edist = ads_distance(rh11->resval.rpoint, WM_cpt);

  if (sdist < edist) {
    ads_point_set(rh10->resval.rpoint, pt2);
	ads_point_set(rh11->resval.rpoint, pt22);
	second = 1;
  } else {
    ads_point_set(rh11->resval.rpoint, pt2);
	ads_point_set(rh10->resval.rpoint, pt22);
	second = 2;
  }
  if (rent != NULL) ads_relrb(rent);

  /*보류..........
  ads_point_set(WM_cpt, ppt);
  perpendicular(pt1, pt11, ppt);
  sdist = ads_distance(pt1, ppt);
  perpendicular(pt2, pt22, ppt);
  edist = ads_distance(pt2, ppt);
  if (sdist < edist) {
		ads_point_set(pt2, ipt);
		rent = ads_entget(WM_list1[x].SD);
		perpendicular(pt1, pt11, ipt);
		rh10 = assoc(rent, 10);
		rh11 = assoc(rent, 11);
		if (first == 1) 
			ads_point_set(ipt, rh10->resval.rpoint);
		else ads_point_set(ipt, rh11->resval.rpoint);
		ads_point_set(ipt, pt1);
  } else {
	  ads_point_set(pt1, ipt);
	  rent = ads_entget(WM_list1[y].SD);
	  perpendicular(pt2, pt22, ipt);
	  rh10 = assoc(rent, 10);
	  rh11 = assoc(rent, 11);
	  if (second == 1) 
		ads_point_set(ipt, rh10->resval.rpoint);
	  else ads_point_set(ipt, rh11->resval.rpoint);
	  ads_point_set(ipt, pt2);
  }
  ads_entmod(rent);
  ads_relrb(rent);*/

  switch(i)
  {
    case 1: Make_Clayer(fin_layer);
            ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt2,RTSTR,_T(""),0); 
            autoscale_xdata(_T("ASC_FINISH")); 
            break;
    case 2: Make_Clayer(wall_layer);
            ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt2,RTSTR,_T(""),0); 
            break;
    case 3: Make_Clayer(free_layer);
            ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt2,RTSTR,_T(""),0); 
            break;
  }
}

void wcp_fin_mod(int i)
{
  struct resbuf *rent = NULL, *rh10 = NULL, *rh11 = NULL;
  ads_real sdist, edist, ang;
  ads_point pt;

  rent = ads_entget(WM_list1[i].SD);
  rh10 = assoc(rent, 10);
  rh11 = assoc(rent, 11);
  sdist = ads_distance(rh10->resval.rpoint, WM_cpt);
  edist = ads_distance(rh11->resval.rpoint, WM_cpt);
  ang = ads_angle(rh11->resval.rpoint, rh10->resval.rpoint);

  ads_inters(WM_list1[0].IP, WM_list1[1].IP,
             rh10->resval.rpoint, rh11->resval.rpoint,
             0, pt);

  if (sdist < edist)
  {
    Cpoint(rh10->resval.rpoint, pt);
    ads_polar(rh10->resval.rpoint, ang, wcp_FinWidth, pt);
    Cpoint(rh10->resval.rpoint, pt);
  }
  else
  {
    Cpoint(rh11->resval.rpoint, pt);
    ads_polar(rh11->resval.rpoint, ang+DTR(180), wcp_FinWidth, pt);
    Cpoint(rh11->resval.rpoint, pt);
  }

  ads_entmod(rent);
  if (rent != NULL) ads_relrb(rent);
}

void wcp_wal_mod(int i, int first)
{
  struct resbuf *rent = NULL, *rh10 = NULL, *rh11 = NULL;
  ads_real sdist, edist, ang;
  ads_point pt;

  rent = ads_entget(WM_list1[i].SD);
  rh10 = assoc(rent, 10);
  rh11 = assoc(rent, 11);
  sdist = ads_distance(rh10->resval.rpoint, WM_cpt);
  edist = ads_distance(rh11->resval.rpoint, WM_cpt);
  ang = ads_angle(rh11->resval.rpoint, rh10->resval.rpoint);

  ads_inters(WM_list1[0].IP, WM_list1[1].IP,
             rh10->resval.rpoint, rh11->resval.rpoint,
             0, pt);

  if (sdist < edist) {
    Cpoint(rh10->resval.rpoint, pt);
	/*switch (wnt_Type) {
	case 1 : break; //선에 붙는 선..
	case 2 : 
		ads_polar(rh10->resval.rpoint, ang+DTR(180), WM_CapDist, pt);
		Cpoint(rh10->resval.rpoint, pt);
		break;
	case 3 : if (first == 1) break;
		ads_polar(rh10->resval.rpoint, ang+DTR(180), WM_CapDist, pt);
		Cpoint(rh10->resval.rpoint, pt);
		break;
	case 4 : if (first == 2) break;*/
		ads_polar(rh10->resval.rpoint, ang+DTR(180), WM_CapDist, pt);
		Cpoint(rh10->resval.rpoint, pt);
	//}
  } else {
    Cpoint(rh11->resval.rpoint, pt);
	/*switch (wnt_Type) {
	case 1 : break; //선에 붙는 선..
	case 2 : 
		ads_polar(rh11->resval.rpoint, ang, WM_CapDist, pt);
		Cpoint(rh11->resval.rpoint, pt);
		break;
	case 3 : if (first == 1) break;
		ads_polar(rh11->resval.rpoint, ang, WM_CapDist, pt);
		Cpoint(rh11->resval.rpoint, pt);
		break;
	case 4 : if (first == 2) break;*/
		ads_polar(rh11->resval.rpoint, ang, WM_CapDist, pt);
		Cpoint(rh11->resval.rpoint, pt);
	//}
  }

  ads_entmod(rent);
  if (rent != NULL) ads_relrb(rent);
}
/*----- Wall Modify Common Function -----------------------------------------*/
int wmod_unbreak_wall_check(ads_name entname)
{
  struct resbuf *rent = NULL, *rh10 = NULL, *rh11 = NULL;
  ads_real ang;

  rent = ads_entget(entname);
  rh10 = assoc(rent, 10);
  rh11 = assoc(rent, 11);
  if (rent != NULL) ads_relrb(rent);

  ang = ads_angle(rh10->resval.rpoint, rh11->resval.rpoint);

  if ((int)ang == (int)ads_angle(WM_list1[0].WSP, WM_list1[0].WEP) ||
      (int)ang == (int)ads_angle(WM_list1[0].WEP, WM_list1[0].WSP))
  {
    return 1;
  }
  else
  {
    return 2;
  }
}

int wmod_main_set(ads_point pt1, ads_point pt2)
{
  ads_name ss, sd;
  Adesk::Int32 len=0;
  struct resbuf *rent = NULL, *rh0 = NULL, *rh8 = NULL;
  long  i=0;
  TCHAR wmod_cen[10]=_T("\0");  

  //strcpy(wmod_cen,setlayer("C01"));
  setlayer(_T("C01"), wmod_cen); // modified by lado  
  WM_cen[0] = 0L;
  WM_cen[1] = 0L;
  if (ads_ssget(_T("C"), pt1, pt2, NULL, ss) != RTNORM) /* select entity */   
  {
    //_MSGTable(381);
	//ads_printf(MsgBUF/*"\n>> entity not found..."*/);
	ads_printf(_T("\n<*ERROR*> 선택된 엔티티가 없습니다."));   
    return RTERROR;
  }

  ads_sslength(ss, &len);

//ZZ3
  for(i=0L; i<len; i++)
  {
    ads_ssname(ss, i, sd);
    rent = ads_entget(sd);
    rh8 = assoc(rent, 8);
    rh0 = assoc(rent, 0); 
    if ((_tcsicmp(rh8->resval.rstring, wmod_cen) != 0 &&  /* Layer & Entity Check */   
      (_tcsicmp(rh8->resval.rstring, wall_layer) == 0 || 
       _tcsicmp(rh8->resval.rstring, free_layer) == 0 || 
       _tcsicmp(rh8->resval.rstring, fin_layer) == 0)) && 
      (_tcsicmp(rh0->resval.rstring, _T("LINE")) == 0 || 
       _tcsicmp(rh0->resval.rstring, _T("PLINE")) == 0)) 
    {
      WM_list[WM_len].SD[0] = sd[0];
      WM_list[WM_len].SD[1] = sd[1];
      WM_len++;
    }
    else if (_tcsicmp(rh8->resval.rstring, wmod_cen) == 0 && WM_cen[0] == 0)   
    {
      WM_cen[0] = sd[0];
      WM_cen[1] = sd[1];
    }
    if (rent != NULL) ads_relrb(rent);
  }
  ads_ssfree(ss);
  ads_ssfree(sd);
  return RTNORM;
}


int wtt_fin_check(ads_name sd,int i)
{
	struct resbuf *rent = NULL, *rh8 = NULL;
	int c = 0;

	rent = ads_entget(sd);
	rh8 = assoc(rent, 8);

	if (_tcsicmp(rh8->resval.rstring, fin_layer) == 0) c = i;   

	if (rent != NULL) ads_relrb(rent);
	
	return c;
}

int wmod_fin_check1()
{
  struct resbuf *rent = NULL, *rh8 = NULL;

  rent = ads_entget(WM_list1[0].SD);
  rh8 = assoc(rent, 8);
  if (rent != NULL) ads_relrb(rent);

  if (_tcsicmp(rh8->resval.rstring, fin_layer) == 0) return 1;  
  else return 0;
}

int wmod_fin_check2()
{
  struct resbuf *rent = NULL, *rh8 = NULL;

  rent = ads_entget(WM_list2[0].SD);
  rh8 = assoc(rent, 8);
  if (rent != NULL) ads_relrb(rent);

  if (_tcsicmp(rh8->resval.rstring, fin_layer) == 0) return 1;  
  else return 0;
}

int wmod_check_wall()
{
  struct resbuf *rent = NULL, *rh81 = NULL, *rh82 = NULL;

  if (WM_len1 < 2 || WM_len2 < 2) return RTERROR;

  switch(WM_len1)
  {
    case 2: rent = ads_entget(WM_list1[0].SD);    // BY HAN 5.24
            rh81 = assoc(rent, 8);
            if (_tcsicmp(rh81->resval.rstring, fin_layer) == 0){  
                ads_relrb(rent);
                return RTERROR;
                }
            ads_relrb(rent);
			rent = ads_entget(WM_list1[1].SD);
            rh82 = assoc(rent, 8);
            if (_tcsicmp(rh82->resval.rstring, fin_layer) == 0){  
                ads_relrb(rent);
                return RTERROR;
                }
            ads_relrb(rent);
            break;
    case 3: rent = ads_entget(WM_list1[0].SD);
            rh81 = assoc(rent, 8);
            // ads_relrb(rent);
            rent = ads_entget(WM_list1[2].SD);
            rh82 = assoc(rent, 8);  
            if (_tcsicmp(rh81->resval.rstring, fin_layer) == 0 &&   
                _tcsicmp(rh82->resval.rstring, fin_layer) == 0) {   
                ads_relrb(rent);
                return RTERROR;
                }
            ads_relrb(rent);
            break;
  }
  switch(WM_len2)
  {
    case 2: rent = ads_entget(WM_list2[0].SD);
            rh81 = assoc(rent, 8);
            if (_tcsicmp(rh81->resval.rstring, fin_layer) == 0){  
               ads_relrb(rent);
               return RTERROR;
               }
            ads_relrb(rent);
            rent = ads_entget(WM_list2[1].SD);
            rh82 = assoc(rent, 8);
            if (_tcsicmp(rh82->resval.rstring, fin_layer) == 0){  
               ads_relrb(rent);
               return RTERROR;
               }
            ads_relrb(rent);
            break;
    case 3: rent = ads_entget(WM_list2[0].SD);
            rh81 = assoc(rent, 8);
            // ads_relrb(rent);
            rent = ads_entget(WM_list2[2].SD);
            rh82 = assoc(rent, 8);
            if (_tcsicmp(rh81->resval.rstring, fin_layer) == 0 && 
                _tcsicmp(rh82->resval.rstring, fin_layer) == 0) { 
                ads_relrb(rent);
                return RTERROR;
                }
            ads_relrb(rent);
            break;
  }
  return RTNORM;
}

void wmod_de_sort1()
{
  long i=0,j=0;

  for(i=0L; i<WM_len1; i++)
  {
    for(j=i+1; j<WM_len1; j++)
    {
      if (WM_list1[i].DT > WM_list1[j].DT)
      {
        WM_tmp[0] = WM_list1[i];
        WM_list1[i] = WM_list1[j];
        WM_list1[j] = WM_tmp[0];
      }
    }
  }
}

void wmod_de_sort2()
{
  long i=0, j=0;

  for(i=0L; i<WM_len2; i++)
  {
    for(j=i+1; j<WM_len2; j++)
    {
      if (WM_list2[i].DT > WM_list2[j].DT)
      {
        WM_tmp[0] = WM_list2[i];
        WM_list2[i] = WM_list2[j];
        WM_list2[j] = WM_tmp[0];
      }
    }
  }
}

// from common.cpp... - by lado
/*----------------------------------------------------------------------------*/

//-- by iknow... 2007.4.4 --// CommonArx 사용...
//struct resbuf *lastrb(struct resbuf *rb)
//{
//    while (rb->rbnext != NULL)
//        rb = rb->rbnext;
//    return rb;
//}

int autoscale_xdata(TCHAR *asc_str) 
{
    ads_name ssGet, ssName;
    struct resbuf *rbList = NULL, *rbtail = NULL, *xdata = NULL;

    if (ads_ssget(_T("L"), NULL, NULL, NULL, ssGet) != RTNORM) 
        return FALSE;
    ads_ssname(ssGet, 0L, ssName);
    if ((rbList = ads_entget(ssName)) != NULL)
    {
        if (ads_tblsearch(_T("APPID"), asc_str, 0) == NULL) 
            ads_regapp(asc_str);

        xdata = ads_buildlist(-3,1001,asc_str,1000,_T("AUTOSCALE"),0); 
        rbtail = lastrb(rbList);
        rbtail->rbnext = xdata;

        if (ads_entmod(rbList) != RTNORM)
        {
            ads_relrb(xdata);
            ads_relrb(rbList);
            ads_ssfree(ssGet);
            return FALSE;
        }
    }
    ads_ssfree(ssGet);
    return TRUE;
}
/*----------------------------------------------------------------------------*/