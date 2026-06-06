/*----- Header file define -----*/
#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h"
//#include "rxlib.h"
//#include "CVar.h" // added by lado - blocked for IndeRelease
//#include "CpMacro.h" // added by lado
//#include "common.h"


//#include "header.h"
//#include "82.h"
#include "wtt.h"
#include "dbmain.h"
#include "WallModifyCFG.h"

// #include "hcom.h"




extern CWallModifyCFG* m_pWallModifyCFG;

/*----------------------------------------------------------------------------*/
void
WallTeeTrimProc(void)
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

	wtt();
}

void wtt()
{
  ads_point pk;
  int success, retcode, type_case;
  ads_name entname;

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

  int loop = TRUE;
  while(loop)
  {
    WM_Flag = 0;
    WM_len = 0L;
    WM_len1 = 0L;
    WM_len2 = 0L;
    wtt_Chk = 0;
    type_case = 1;

    /* input two point for crossing */
    //ads_initget(RSG_OTHER,"D U");
    //_MSGTable(931);
	//if((retcode = ads_getpoint(NULL,MsgBUF/*"\n>> First Corner [Dcl, Undo] [1.P] :"*/, WM_pt1)) < 0)
	//if((retcode = ads_getpoint(NULL,"\n>> First Corner [1.P] :", WM_pt1)) < 0)
	if((retcode = GetPoint(NULL,_T("\n시작점: "), WM_pt1)) < 0)  
    {
      /*if(retcode == RTKWORD && ads_getinput(get_key) == RTNORM)
      {
        if (!strcmpi(get_key, "D")) type_case = 2;
        else if (!strcmpi(get_key, "U")) type_case = 3;
        else
        {
          ads_command(RTSTR,"UNDO",RTSTR,"END",0);
          continue;
        }
      }
      else
      {
        ads_command(RTSTR,"UNDO",RTSTR,"END",0);
        ads_retvoid(); return;
      }*/
	  return;
    }
    else
    {
      if (retcode == 5000) {        
		return;
      }
      //_MSGTable(575);
	  //ads_printf(MsgBUF/*" >> Other Corner [2.P] :"*/);
      //if(ads_getcorner(WM_pt1, NULL, WM_pt2) != RTNORM)
	  if(GetCorner(WM_pt1, _T("\n다음점: "), WM_pt2) != RTNORM)   
      {        
		return;
      }
      /* select valid entity */
      wmod_del_entity();
      if (wmod_main_set(WM_pt1, WM_pt2) != RTNORM)
      {
			//_MSGTable(918);
			//ads_printf(MsgBUF/*"\n>> Invalid wall selected..."*/);
		    ads_printf(_T("\n<*ERROR*> 벽체를 정확하게 선택하세요."));   
			continue;
      }
      else
      {
        /* sort selected entity */
			wtt_entity_sort();

        if (wtt_Chk == 1)
        {
          //_MSGTable(918);
		  //ads_printf(MsgBUF/*"\n>> Invalid selection..."*/);
		  ads_printf(_T("\n<*ERROR*> 벽체를 정확하게 선택하세요."));  
          continue;
        }
        
		if (wmod_check_wall() != RTNORM)
        {
			//_MSGTable(918);
			//ads_printf(MsgBUF/*"\n>> Invalid selection..."*/);
			ads_printf(_T("\n<*ERROR*> 벽체를 정확하게 선택하세요."));  
			continue;
        }
        else if (WM_diff == 1)
        {
          //_MSGTable(932);
		  //ads_printf(MsgBUF/*">> Pick unbreak wall :"*/);
			ads_printf(_T("\n절단되지 않은 벽체 선택: "));  
          success = EntSel(NULL, entname, pk);
          
		  switch(success)
          {
            case RTNORM: /* unbreak wall check */
                         WM_Unbrk = wmod_unbreak_wall_check(entname);
                         break;
            case  RTCAN: return;
            default: WM_diff = 0; break;
          }
        }
      }
    }
    if (WM_diff == 0) WM_Unbrk = 0;
    
	wtt_main(); 

	/*switch(type_case)
    {
      case  2: 
		  ddwmset(); 
		  break;
      case  3: 
		  ads_command(RTSTR,"UNDO",RTSTR,"5",0);
		  break;
      default: 
		  wtt_main(); 
		  break;
    }*/
  }
}

void wtt_inters(int i, int j, int x,int  y)
{
  ads_inters(WM_list1[i].WSP, WM_list1[i].WEP,
             WM_list2[j].WSP, WM_list2[j].WEP, 0, WP[x][y].pt);

//  ads_command(RTSTR,"circle",RTPOINT,WP[x][y].pt,
//                             RTSTR,"10",0);_getch();
}

void wtt_break(int i, int j, int x1, int y1, int x2, int y2)
{
//	char buf[256];
//	ads_getkword("test", buf);

	AcDbObjectId objId, newId1, newId2;

	switch(i)
	{
    case 1: 
//-- by iknow... 2003.09.22 --// 
//		0점에서 크게 벗어나면 엔티티가 지워지는 breakLine의 버그로,
//		이전에 사용되었던. ads_command로 다시 되돌렸음. 괜찬을지..
//		차후. rxEntity::breakLine 수정 계획중...
//
//		acdbGetObjectId(objId, WM_list1[j].SD);
//		rxEntity::breakLine(objId, asPnt3d(WP[x1][y1].pt), asPnt3d(WP[x2][y2].pt),
//			newId1, newId2);
//		acdbGetAdsName(WM_list1[j].SD, newId1);
		ads_command(RTSTR, _T("break"), RTENAME, WM_list1[j].SD,  
					RTSTR, _T("f"),		// Arx 버젼에서는 작동이 안됨..   
					RTPOINT, WP[x1][y1].pt,
					RTPOINT, WP[x2][y2].pt, 0);
		break;
    case 2: 
//-- by iknow... 2003.09.22 --//	
//		acdbGetObjectId(objId, WM_list2[j].SD);
//		rxEntity::breakLine(objId, asPnt3d(WP[x1][y1].pt), asPnt3d(WP[x2][y2].pt),
//			newId1, newId2);
//		acdbGetAdsName(WM_list2[j].SD, newId1);
		ads_command(RTSTR, _T("break"), RTENAME, WM_list2[j].SD,   
					RTSTR, _T("f"),  
					RTPOINT, WP[x1][y1].pt,
					RTPOINT, WP[x2][y2].pt, 0);
		break;
	}
}

void wtt_mod(int i, int x, int y)
{
	struct resbuf *rent=NULL, *rh10=NULL, *rh11=NULL;
	//ads_real ang;

	rent = ads_entget(WM_list1[i].SD);
	rh10 = assoc(rent, 10);
	rh11 = assoc(rent, 11);

	ads_point spt;
	ads_point_set(rh10->resval.rpoint, spt);
	//ang = ads_angle(rh10->resval.rpoint, rh11->resval.rpoint);

	/*if ((int)ang == (int)wtt_ANG)
	{
	Cpoint(rh10->resval.rpoint, WP[x][y].pt);
	}
	else
	{
	Cpoint(rh11->resval.rpoint, WP[x][y].pt);
	}*/

	double minX, minY, maxX, maxY;
	if (WM_pt1[X] < WM_pt2[X]) {
		minX = WM_pt1[X];
		maxX = WM_pt2[X];
	} else {
		minX = WM_pt2[X];
		maxX = WM_pt1[X];
	}
	if (WM_pt1[Y] < WM_pt2[Y]) {
		minY = WM_pt1[Y];
		maxY = WM_pt2[Y];
	} else {
		minY = WM_pt2[Y];
		maxY = WM_pt1[Y];
	}

	if (spt[X] > minX && spt[X] < maxX && spt[Y] > minY && spt[Y] < maxY) 
		//시작점이 영역에 포함된다면.... 수정..
		ads_point_set(WP[x][y].pt, rh10->resval.rpoint);
	else ads_point_set(WP[x][y].pt, rh11->resval.rpoint);

	ads_entmod(rent);
	if (rent != NULL) ads_relrb(rent);
}

void wtt_entity_sort()
{
  ads_point ipt1, ipt2, ipt3, ipt4;
  struct resbuf *rent = NULL, *rh10 = NULL, *rh11 = NULL;
  int i, R1, R2, R3, R4, ltype, ttype;

  wtt_set_corner_point();

  for(i=0; i<WM_len; i++)
  {
    rent=ads_entget(WM_list[i].SD);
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
      case 2: WM_list2[WM_len2].SD[0] = WM_list[i].SD[0];
              WM_list2[WM_len2].SD[1] = WM_list[i].SD[1];
              Cpoint(WM_list2[WM_len2].WEP, rh10->resval.rpoint);
              Cpoint(WM_list2[WM_len2].WSP, rh11->resval.rpoint);
              WM_len2++; break;
    }
  }
  ads_relrb(rent);

  switch(ttype)
  {
    case 1: wtt_save_inters(WM_pt1); break;
    case 2: wtt_save_inters(WM_pt4); break;
    case 3: wtt_save_inters(WM_pt2); break;
    case 4: wtt_save_inters(WM_pt3); break;
  }
  //wtt_sort_data(WM_len1, 1);
  //wtt_sort_data(WM_len2, 2);

  wtt_sort_data1();
  wtt_sort_data2();
  wtt_check_data(ttype);
  wtt_check_angle();
}

void wtt_check_data(int type)
{
  int i;
  ads_point pt;

  for(i=0; i<WM_len1; i++)
  {
    switch(type)
    {
      case 1: if (ads_inters(WM_pt1,WM_pt3,
                             WM_list1[i].WSP,WM_list1[i].WEP,
                             1,pt) != RTNORM) wtt_Chk = 1; break;
      case 2: if (ads_inters(WM_pt1,WM_pt4,
                             WM_list1[i].WSP,WM_list1[i].WEP,
                             1,pt) != RTNORM) wtt_Chk = 1; break;
      case 3: if (ads_inters(WM_pt2,WM_pt4,
                             WM_list1[i].WSP,WM_list1[i].WEP,
                             1,pt) != RTNORM) wtt_Chk = 1; break;
      case 4: if (ads_inters(WM_pt2,WM_pt3,
                             WM_list1[i].WSP,WM_list1[i].WEP,
                             1,pt) != RTNORM) wtt_Chk = 1; break;
    }
  }
}

void wtt_save_inters(ads_point pt1)
{
  int i;
  ads_real ang;
  ads_point ipt, tpt;

  ang = ads_angle(WM_list1[0].WSP, WM_list1[0].WEP);
  ads_polar(pt1,ang+DTR(90),1000,tpt);

  for(i=0; i<WM_len1; i++)
  {
    ads_inters(WM_list1[i].WSP,WM_list1[i].WEP,pt1,tpt,0,ipt);
    Cpoint(WM_list1[i].IP, ipt);
    WM_list1[i].DT = ads_distance(pt1, ipt);
  }

  ang = ads_angle(WM_list2[0].WSP, WM_list2[0].WEP);
  ads_polar(pt1,ang+DTR(90),1000,tpt);

  for(i=0; i<WM_len2; i++)
  {
    ads_inters(WM_list2[i].WSP,WM_list2[i].WEP,pt1,tpt,0,ipt);
    Cpoint(WM_list2[i].IP, ipt);
    WM_list2[i].DT = ads_distance(pt1, ipt);
  }
}

void wtt_set_corner_point()
{
  ads_point tpt;

  WM_pt3[0] = WM_pt2[0]; WM_pt3[1] = WM_pt1[1];
  WM_pt4[0] = WM_pt1[0]; WM_pt4[1] = WM_pt2[1];


  if (WM_pt1[0] > WM_pt3[0])
  {
    Cpoint(tpt, WM_pt1); Cpoint(WM_pt1, WM_pt3); Cpoint(WM_pt3, tpt);
    Cpoint(tpt, WM_pt2); Cpoint(WM_pt2, WM_pt4); Cpoint(WM_pt4, tpt);
  }
  if (WM_pt1[1] > WM_pt4[1])
  {
    Cpoint(tpt, WM_pt1); Cpoint(WM_pt1, WM_pt4); Cpoint(WM_pt4, tpt);
    Cpoint(tpt, WM_pt2); Cpoint(WM_pt2, WM_pt3); Cpoint(WM_pt3, tpt);
  }
}
void wtt_sort_data(long WM_len,int type)
{
  long i=0, j=0;

  for (i=0L; i<WM_len-1; i++)
  {
    for (j=i+1; j<WM_len; j++)
    {
      if (WM_list[i].DT > WM_list[j].DT)
      {
		switch(type)
		{
		case 1:
			WM_tmp[0L] = WM_list1[i];
			WM_list1[i] = WM_list1[j];
			WM_list1[j] = WM_tmp[0L];
		case 2:
			WM_tmp[0L] = WM_list2[i];
			WM_list2[i] = WM_list2[j];
			WM_list2[j] = WM_tmp[0L];

		}
        //change_data(1,i,j);
        
      }
    }
  }
}

void wtt_sort_data1()
{
  long i=0, j=0;

  for (i=0L; i<WM_len1-1; i++)
  {
    for (j=i+1; j<WM_len1; j++)
    {
      if (WM_list1[i].DT > WM_list1[j].DT)
      {

        //change_data(1,i,j);
        WM_tmp[0L] = WM_list1[i];
        WM_list1[i] = WM_list1[j];
        WM_list1[j] = WM_tmp[0L];
      }
    }
  }
}

void wtt_sort_data2()
{
  long i=0, j=0;

  for (i=0L; i<WM_len2-1; i++)
  {
    for (j=i+1; j<WM_len2; j++)
    {
      if (WM_list2[i].DT > WM_list2[j].DT)
      {
      //     change_data(2,i,j);
        WM_tmp[0] = WM_list2[i];
        WM_list2[i] = WM_list2[j];
        WM_list2[j] = WM_tmp[0];
      }
    }
  }
}

void wtt_set_capdist1()
{
	ads_polar(WP[2][1].pt, ads_angle(WP[2][4].pt,WP[2][1].pt),
                         WM_CapDist,
                         WP[2][1].pt);

  ads_polar(WP[3][1].pt, ads_angle(WP[3][4].pt,WP[3][1].pt),
                         WM_CapDist,
                         WP[3][1].pt);

  ads_polar(WP[2][4].pt, ads_angle(WP[2][1].pt,WP[2][4].pt),
                         WM_CapDist,
                         WP[2][4].pt);

  ads_polar(WP[3][4].pt, ads_angle(WP[3][1].pt,WP[3][4].pt),
                         WM_CapDist,
                         WP[3][4].pt);
}

void wtt_set_capdist2()
{
  ads_polar(WP[1][2].pt, ads_angle(WP[4][2].pt,WP[1][2].pt),
                         WM_CapDist,
                         WP[1][2].pt);
  ads_polar(WP[1][3].pt, ads_angle(WP[4][3].pt,WP[1][3].pt),
                         WM_CapDist,
                         WP[1][3].pt);
  ads_polar(WP[4][2].pt, ads_angle(WP[1][2].pt,WP[4][2].pt),
                         WM_CapDist,
                         WP[4][2].pt);
  ads_polar(WP[4][3].pt, ads_angle(WP[1][3].pt,WP[4][3].pt),
                         WM_CapDist,
                         WP[4][3].pt);
}

void wtt_main()
{
	int f1, f2;

	Make_Clayer(wall_layer);
	wtt_fin_col_mod();

  f1 = wtt_fin_check(WM_list1[0].SD, 1) +
       wtt_fin_check(WM_list1[WM_len1-1].SD, 2);
  f2 = wtt_fin_check(WM_list2[0].SD, 1) +
       wtt_fin_check(WM_list2[WM_len2-1].SD, 2);

  Make_Clayer(free_layer);
  if ((WM_len1 == 4 && f1 == 0) || (WM_len1 > 4)) wtt_wal_mod1();

  if (WM_Unbrk == 1)
  {
    if ((WM_len2 == 4 && f2 == 0) || (WM_len2 > 4)) wtt_wal_mod2();
  }

}

void wtt_fin_col_mod()
{
	int L1, L2, f1, f2;

	L1 = WM_len1;
	L2 = WM_len2;

	f1 = wtt_fin_check(WM_list1[0].SD, 1) +
		 wtt_fin_check(WM_list1[WM_len1-1].SD, 2);
	f2 = wtt_fin_check(WM_list2[0].SD, 1) +
		 wtt_fin_check(WM_list2[WM_len2-1].SD, 2);

	switch(f1)
	{
    case 0: 
		switch(f2)
		{
		case 0:		  
			wtt_inters(0,       0, 1, 1);
			wtt_inters(0,    L2-1, 1, 4);
			wtt_inters(L1-1,    0, 4, 1);
			wtt_inters(L1-1, L2-1, 4, 4);
			
			switch(WM_Unbrk)
			{
			case 2: 
				wtt_mod(   0, 1, 1);
				wtt_mod(L1-1, 4, 1);
				break;
			case 1: 
				wtt_break(2, 0, 1, 1, 4, 1);
				wtt_mod(   0, 1, 4);
				wtt_mod(L1-1, 4, 4);
				break;
			case 0: 
				wtt_break(2, 0, 1, 1, 4, 1);
				wtt_mod(   0, 1, 1);
				wtt_mod(L1-1, 4, 1);
				break;
			} // end switch WM_Unbrk
			break;
			
			case 1: 
				wtt_inters(0,       0, 1, 0);
				wtt_inters(0,       1, 1, 1);
				wtt_inters(0,    L2-1, 1, 4);
				wtt_inters(L1-1,    0, 4, 0);
				wtt_inters(L1-1,    1, 4, 1);
				wtt_inters(L1-1, L2-1, 4, 4);

                      wtt_break(2, 0, 1, 0, 4, 0);
                      switch(WM_Unbrk)
                      {
                        case 2: wtt_mod(   0, 1, 1);
                                wtt_mod(L1-1, 4, 1);
                                break;
                        case 1: wtt_break(2, 1, 1, 1, 4, 1);
                                wtt_mod(   0, 1, 4);
                                wtt_mod(L1-1, 4, 4);
                                break;
                        case 0: wtt_break(2, 1, 1, 1, 4, 1);
                                wtt_mod(   0, 1, 1);
                                wtt_mod(L1-1, 4, 1);
                                break;
                      }
                      break;
              case 2: wtt_inters(0,       0, 1, 1);
                      wtt_inters(0,    L2-2, 1, 4);
                      wtt_inters(L1-1,    0, 4, 1);
                      wtt_inters(L1-1, L2-2, 4, 4);

                      switch(WM_Unbrk)
                      {
                        case 2: wtt_mod(   0, 1, 1);
                                wtt_mod(L1-1, 4, 1);
                                break;
                        case 1: wtt_break(2, 0, 1, 1, 4, 1);
                                wtt_mod(   0, 1, 4);
                                wtt_mod(L1-1, 4, 4);
                                break;
                        case 0: wtt_break(2, 0, 1, 1, 4, 1);
                                wtt_mod(   0, 1, 1);
                                wtt_mod(L1-1, 4, 1);
                                break;
                      }
                      break;
              case 3: wtt_inters(0,       0, 1, 0);
                      wtt_inters(0,       1, 1, 1);
                      wtt_inters(0,    L2-2, 1, 4);
                      wtt_inters(L1-1,    0, 4, 0);
                      wtt_inters(L1-1,    1, 4, 1);
                      wtt_inters(L1-1, L2-2, 4, 4);

                      wtt_break(2, 0, 1, 0, 4, 0);
                      switch(WM_Unbrk)
                      {
                        case 2: wtt_mod(   0, 1, 1);
                                wtt_mod(L1-1, 4, 1);
                                break;
                        case 1: wtt_break(2, 1, 1, 1, 4, 1);
                                wtt_mod(   0, 1, 4);
                                wtt_mod(L1-1, 4, 4);
                                break;
                        case 0: wtt_break(2, 1, 1, 1, 4, 1);
                                wtt_mod(   0, 1, 1);
                                wtt_mod(L1-1, 4, 1);
                                break;
                      }
                      break;
            }
            break;
    case 1: switch(f2)
            {
              case 0: wtt_inters(0,       0, 0, 1);
                      wtt_inters(1,       0, 1, 1);
                      wtt_inters(1,    L2-1, 1, 4);
                      wtt_inters(L1-1,    0, 4, 1);
                      wtt_inters(L1-1, L2-1, 4, 4);

                      switch(WM_Unbrk)
                      {
                        case 2: wtt_mod(   1, 1, 1);
                                wtt_mod(L1-1, 4, 1);
                                break;
                        case 1: wtt_break(2, 0, 1, 1, 4, 1);
                                wtt_mod(   1, 1, 4);
                                wtt_mod(L1-1, 4, 4);
                                break;
                        case 0: wtt_break(2, 0, 1, 1, 4, 1);
                                wtt_mod(   1, 1, 1);
                                wtt_mod(L1-1, 4, 1);
                                break;
                      }
                      wtt_mod(0, 0, 1);
                      break;
              case 1: wtt_inters(0,       0, 0, 0);
                      wtt_inters(1,       1, 1, 1);
                      wtt_inters(1,    L2-1, 1, 4);
                      wtt_inters(L1-1,    0, 4, 0);
                      wtt_inters(L1-1,    1, 4, 1);
                      wtt_inters(L1-1, L2-1, 4, 4);

                      wtt_break(2, 0, 0, 0, 4, 0);
                      switch(WM_Unbrk)
                      {
                        case 2: wtt_mod(   1, 1, 1);
                                wtt_mod(L1-1, 4, 1);
                                break;
                        case 1: wtt_break(2, 1, 1, 1, 4, 1);
                                wtt_mod(   1, 1, 4);
                                wtt_mod(L1-1, 4, 4);
                                break;
                        case 0: wtt_break(2, 1, 1, 1, 4, 1);
                                wtt_mod(   1, 1, 1);
                                wtt_mod(L1-1, 4, 1);
                                break;
                      }
                      wtt_mod(0, 0, 0);
                      break;
              case 2: wtt_inters(0,       0, 0, 1);
                      wtt_inters(1,       0, 1, 1);
                      wtt_inters(1,    L2-2, 1, 4);
                      wtt_inters(L1-1,    0, 4, 1);
                      wtt_inters(L1-1, L2-2, 4, 4);

                      switch(WM_Unbrk)
                      {
                        case 2: wtt_mod(   1, 1, 1);
                                wtt_mod(L1-1, 4, 1);
                                break;
                        case 1: wtt_break(2, 0, 1, 1, 4, 1);
                                wtt_mod(   1, 1, 4);
                                wtt_mod(L1-1, 4, 4);
                                break;
                        case 0: wtt_break(2, 0, 1, 1, 4, 1);
                                wtt_mod(   1, 1, 1);
                                wtt_mod(L1-1, 4, 1);
                                break;
                      }
                      wtt_mod(0, 0, 1);
                      break;
              case 3: wtt_inters(0,       0, 0, 0);
                      wtt_inters(1,       1, 1, 1);
                      wtt_inters(1,    L2-2, 1, 4);
                      wtt_inters(L1-1,    0, 4, 0);
                      wtt_inters(L1-1,    1, 4, 1);
                      wtt_inters(L1-1, L2-2, 4, 4);

                      wtt_break(2, 0, 0, 0, 4, 0);
                      switch(WM_Unbrk)
                      {
                        case 2: wtt_mod(   1, 1, 1);
                                wtt_mod(L1-1, 4, 1);
                                break;
                        case 1: wtt_break(2, 1, 1, 1, 4, 1);
                                wtt_mod(   1, 1, 4);
                                wtt_mod(L1-1, 4, 4);
                                break;
                        case 0: wtt_break(2, 1, 1, 1, 4, 1);
                                wtt_mod(   1, 1, 1);
                                wtt_mod(L1-1, 4, 1);
                                break;
                      }
                      wtt_mod(0, 0, 0);
                      break;
            }
            break;
    case 2: switch(f2)
            {
              case 0: wtt_inters(0,       0, 1, 1);
                      wtt_inters(0,    L2-1, 1, 4);
                      wtt_inters(L1-2,    0, 4, 1);
                      wtt_inters(L1-2, L2-1, 4, 4);
                      wtt_inters(L1-1,    0, 5, 0);

                      switch(WM_Unbrk)
                      {
                        case 2: wtt_mod(   0, 1, 1);
                                wtt_mod(L1-2, 4, 1);
                                break;
                        case 1: wtt_break(2, 0, 1, 1, 4, 1);
                                wtt_mod(   0, 1, 4);
                                wtt_mod(L1-2, 4, 4);
                                break;
                        case 0: wtt_break(2, 0, 1, 1, 4, 1);
                                wtt_mod(   0, 1, 1);
                                wtt_mod(L1-2, 4, 1);
                                break;
                      }
                      wtt_mod(L1-1, 5, 0);
                      break;
              case 1: wtt_inters(0,       0, 1, 0);
                      wtt_inters(0,       1, 1, 1);
                      wtt_inters(0,    L2-1, 1, 4);
                      wtt_inters(L1-2,    1, 4, 1);
                      wtt_inters(L1-2, L2-1, 4, 4);
                      wtt_inters(L1-1,    0, 5, 0);

                      wtt_break(2, 0, 1, 0, 5, 0);
                      switch(WM_Unbrk)
                      {
                        case 2: wtt_mod(   0, 1, 1);
                                wtt_mod(L1-2, 4, 1);
                                break;
                        case 1: wtt_break(2, 1, 1, 1, 4, 1);
                                wtt_mod(   0, 1, 4);
                                wtt_mod(L1-2, 4, 4);
                                break;
                        case 0: wtt_break(2, 1, 1, 1, 4, 1);
                                wtt_mod(   0, 1, 1);
                                wtt_mod(L1-2, 4, 1);
                                break;
                      }
                      wtt_mod(L1-1, 5, 0);
                      break;
              case 2: wtt_inters(0,       0, 1, 1);
                      wtt_inters(0,    L2-2, 1, 4);
                      wtt_inters(L1-2,    0, 4, 1);
                      wtt_inters(L1-2, L2-2, 4, 4);
                      wtt_inters(L1-1,    0, 5, 0);

                      switch(WM_Unbrk)
                      {
                        case 2: wtt_mod(   0, 1, 1);
                                wtt_mod(L1-2, 4, 1);
                                break;
                        case 1: wtt_break(2, 0, 1, 1, 4, 1);
                                wtt_mod(   0, 1, 4);
                                wtt_mod(L1-2, 4, 4);
                                break;
                        case 0: wtt_break(2, 0, 1, 1, 4, 1);
                                wtt_mod(   0, 1, 1);
                                wtt_mod(L1-2, 4, 1);
                                break;
                      }
                      wtt_mod(L1-1, 5, 0);
                      break;
              case 3: wtt_inters(0,       0, 1, 0);
                      wtt_inters(0,       1, 1, 1);
                      wtt_inters(0,    L2-2, 1, 4);
                      wtt_inters(L1-2,    1, 4, 1);
                      wtt_inters(L1-2, L2-2, 4, 4);
                      wtt_inters(L1-1,    0, 5, 0);

                      wtt_break(2, 0, 1, 0, 5, 0);
                      switch(WM_Unbrk)
                      {
                        case 2: wtt_mod(   0, 1, 1);
                                wtt_mod(L1-2, 4, 1);
                                break;
                        case 1: wtt_break(2, 1, 1, 1, 4, 1);
                                wtt_mod(   0, 1, 4);
                                wtt_mod(L1-2, 4, 4);
                                break;
                        case 0: wtt_break(2, 1, 1, 1, 4, 1);
                                wtt_mod(   0, 1, 1);
                                wtt_mod(L1-2, 4, 1);
                                break;
                      }
                      wtt_mod(L1-1, 5, 0);
                      break;
            }
            break;
    
	case 3: 
		switch(f2)
		{
		case 0: wtt_inters(0,       0, 0, 1);
                      wtt_inters(1,       0, 1, 1);
                      wtt_inters(1,    L2-1, 1, 4);
                      wtt_inters(L1-2,    0, 4, 1);
                      wtt_inters(L1-2, L2-1, 4, 4);
                      wtt_inters(L1-1,    0, 5, 1);

                      switch(WM_Unbrk)
                      {
                        case 2: wtt_mod(   1, 1, 1);
                                wtt_mod(L1-2, 4, 1);
                                break;
                        case 1: wtt_break(2, 0, 1, 1, 4, 1);
                                wtt_mod(   1, 1, 4);
                                wtt_mod(L1-2, 4, 4);
                                break;
                        case 0: wtt_break(2, 0, 1, 1, 4, 1);
                                wtt_mod(   1, 1, 1);
                                wtt_mod(L1-2, 4, 1);
                                break;
                      }
                      wtt_mod(   0, 0, 1);
                      wtt_mod(L1-1, 5, 1);
                      break;
              case 1: wtt_inters(0,       0, 0, 0);
                      wtt_inters(1,       1, 1, 1);
                      wtt_inters(1,    L2-1, 1, 4);
                      wtt_inters(L1-2,    1, 4, 1);
                      wtt_inters(L1-2, L2-1, 4, 4);
                      wtt_inters(L1-1,    0, 5, 0);

                      wtt_break(2, 0, 0, 0, 5, 0);
                      switch(WM_Unbrk)
                      {
                        case 2: wtt_mod(   1, 1, 1);
                                wtt_mod(L1-2, 4, 1);
                                break;
                        case 1: wtt_break(2, 1, 1, 1, 4, 1);
                                wtt_mod(   1, 1, 4);
                                wtt_mod(L1-2, 4, 4);
                                break;
                        case 0: wtt_break(2, 1, 1, 1, 4, 1);
                                wtt_mod(   1, 1, 1);
                                wtt_mod(L1-2, 4, 1);
                                break;
                      }
                      wtt_mod(   0, 0, 0);
                      wtt_mod(L1-1, 5, 0);
                      break;
              case 2: wtt_inters(0,       0, 0, 1);
                      wtt_inters(1,       0, 1, 1);
                      wtt_inters(1,    L2-2, 1, 4);
                      wtt_inters(L1-2,    0, 4, 1);
                      wtt_inters(L1-2, L2-2, 4, 4);
                      wtt_inters(L1-1,    0, 5, 1);

                      switch(WM_Unbrk)
                      {
                        case 2: wtt_mod(   1, 1, 1);
                                wtt_mod(L1-2, 4, 1);
                                break;
                        case 1: wtt_break(2, 0, 1, 1, 4, 1);
                                wtt_mod(   1, 1, 4);
                                wtt_mod(L1-2, 4, 4);
                                break;
                        case 0: wtt_break(2, 0, 1, 1, 4, 1);
                                wtt_mod(   1, 1, 1);
                                wtt_mod(L1-2, 4, 1);
                                break;
                      }
                      wtt_mod(   0, 0, 1);
                      wtt_mod(L1-1, 5, 1);
                      break;
		case 3: // f2 에러가 나는 부분...
			wtt_inters(0,       0, 0, 0);
			wtt_inters(1,       1, 1, 1);
			wtt_inters(1,    L2-2, 1, 4);
			wtt_inters(L1-2,    1, 4, 1);
			wtt_inters(L1-2, L2-2, 4, 4);
			wtt_inters(L1-1,    0, 5, 0);

			wtt_break(2, 0, 0, 0, 5, 0);
			switch(WM_Unbrk)
			{
			case 2: wtt_mod(   1, 1, 1);
                                wtt_mod(L1-2, 4, 1);
                                break;
                        case 1: wtt_break(2, 1, 1, 1, 4, 1);
                                wtt_mod(   1, 1, 4);
                                wtt_mod(L1-2, 4, 4);
                                break;
            case 0: 
				wtt_break(2, 1, 1, 1, 4, 1);
				wtt_mod(   1, 1, 1);
				wtt_mod(L1-2, 4, 1);
				break;
			}
			wtt_mod(   0, 0, 0);
			wtt_mod(L1-1, 5, 0);
			break;
        }
		break;
  }
}

void wtt_wal_mod1()
{
  int L1, L2, f1, f2;

  L1 = WM_len1;
  L2 = WM_len2;

  f1 = wtt_fin_check(WM_list1[0].SD, 1) +
       wtt_fin_check(WM_list1[WM_len1-1].SD, 2);
  f2 = wtt_fin_check(WM_list2[0].SD, 1) +
       wtt_fin_check(WM_list2[WM_len2-1].SD, 2);

  switch(f1)
  {
    case 0: switch(f2)
            {
              case 0: wtt_inters(1,    0, 2, 1);
                      wtt_inters(2,    0, 3, 1);
                      wtt_inters(1, L2-1, 2, 4);
                      wtt_inters(2, L2-1, 3, 4);

                      wtt_set_capdist1();

                      wtt_mod(   1, 2, 1);
                      wtt_mod(   2, 3, 1);
                      break;
              case 1: wtt_inters(1, 1, 2, 1);
                      wtt_inters(2, 1, 3, 1);
                      wtt_inters(1, L2-1, 2, 4);
                      wtt_inters(2, L2-1, 3, 4);

                      wtt_set_capdist1();

                      wtt_mod(   1, 2, 1);
                      wtt_mod(   2, 3, 1);
                      break;
              case 2: wtt_inters(1,    0, 2, 1);
                      wtt_inters(2,    0, 3, 1);
                      wtt_inters(1, L2-2, 2, 4);
                      wtt_inters(2, L2-2, 3, 4);

                      wtt_set_capdist1();

                      wtt_mod(   1, 2, 1);
                      wtt_mod(   2, 3, 1);
                      break;
              case 3: wtt_inters(1, 1, 2, 1);
                      wtt_inters(2, 1, 3, 1);
                      wtt_inters(1, L2-2, 2, 4);
                      wtt_inters(2, L2-2, 3, 4);

                      wtt_set_capdist1();

                      wtt_mod(   1, 2, 1);
                      wtt_mod(   2, 3, 1);
                      break;
            }
            break;
    case 1: switch(f2)
            {
              case 0: wtt_inters(2,    0, 2, 1);
                      wtt_inters(3,    0, 3, 1);
                      wtt_inters(2, L2-1, 2, 4);
                      wtt_inters(3, L2-1, 3, 4);

                      wtt_set_capdist1();

                      wtt_mod(   2, 2, 1);
                      wtt_mod(   3, 3, 1);
                      break;
              case 1: wtt_inters(2,    1, 2, 1);
                      wtt_inters(3,    1, 3, 1);
                      wtt_inters(2, L2-1, 2, 4);
                      wtt_inters(3, L2-1, 3, 4);

                      wtt_set_capdist1();

                      wtt_mod(   2, 2, 1);
                      wtt_mod(   3, 3, 1);
                      break;
              case 2: wtt_inters(2,    0, 2, 1);
                      wtt_inters(3,    0, 3, 1);
                      wtt_inters(2, L2-2, 2, 4);
                      wtt_inters(3, L2-2, 3, 4);

                      wtt_set_capdist1();

                      wtt_mod(   2, 2, 1);
                      wtt_mod(   3, 3, 1);
                      break;
              case 3: wtt_inters(2,    1, 2, 1);
                      wtt_inters(3,    1, 3, 1);
                      wtt_inters(2, L2-2, 2, 4);
                      wtt_inters(3, L2-2, 3, 4);

                      wtt_set_capdist1();

                      wtt_mod(   2, 2, 1);
                      wtt_mod(   3, 3, 1);
                      break;
            }
            break;
    case 2: switch(f2)
            {
              case 0: wtt_inters(1,    0, 2, 1);
                      wtt_inters(2,    0, 3, 1);
                      wtt_inters(1, L2-1, 2, 4);
                      wtt_inters(2, L2-1, 3, 4);

                      wtt_set_capdist1();

                      wtt_mod(   1, 2, 1);
                      wtt_mod(   2, 3, 1);
                      break;
              case 1: wtt_inters(1, 1, 2, 1);
                      wtt_inters(2, 1, 3, 1);
                      wtt_inters(1, L2-1, 2, 4);
                      wtt_inters(2, L2-1, 3, 4);

                      wtt_set_capdist1();

                      wtt_mod(   1, 2, 1);
                      wtt_mod(   2, 3, 1);
                      break;
              case 2: wtt_inters(1,    0, 2, 1);
                      wtt_inters(2,    0, 3, 1);
                      wtt_inters(1, L2-2, 2, 4);
                      wtt_inters(2, L2-2, 3, 4);

                      wtt_set_capdist1();

                      wtt_mod(   1, 2, 1);
                      wtt_mod(   2, 3, 1);
                      break;
              case 3: wtt_inters(1, 1, 2, 1);
                      wtt_inters(2, 1, 3, 1);
                      wtt_inters(1, L2-2, 2, 4);
                      wtt_inters(2, L2-2, 3, 4);

                      wtt_set_capdist1();

                      wtt_mod(   1, 2, 1);
                      wtt_mod(   2, 3, 1);
                      break;
            }
            break;
    case 3: switch(f2)
            {
              case 0: wtt_inters(2,    0, 2, 1);
                      wtt_inters(3,    0, 3, 1);
                      wtt_inters(2, L2-1, 2, 4);
                      wtt_inters(3, L2-1, 3, 4);

                      wtt_set_capdist1();

                      wtt_mod(   2, 2, 1);
                      wtt_mod(   3, 3, 1);
                      break;
              case 1: wtt_inters(2,    1, 2, 1);
                      wtt_inters(3,    1, 3, 1);
                      wtt_inters(2, L2-1, 2, 4);
                      wtt_inters(3, L2-1, 3, 4);

                      wtt_set_capdist1();

                      wtt_mod(   2, 2, 1);
                      wtt_mod(   3, 3, 1);
                      break;
              case 2: wtt_inters(2,    0, 2, 1);
                      wtt_inters(3,    0, 3, 1);
                      wtt_inters(2, L2-2, 2, 4);
                      wtt_inters(3, L2-2, 3, 4);

                      wtt_set_capdist1();

                      wtt_mod(   2, 2, 1);
                      wtt_mod(   3, 3, 1);
                      break;
              case 3: wtt_inters(2,    1, 2, 1);
                      wtt_inters(3,    1, 3, 1);
                      wtt_inters(2, L2-2, 2, 4);
                      wtt_inters(3, L2-2, 3, 4);

                      wtt_set_capdist1();
                      wtt_mod(   2, 2, 1);
                      wtt_mod(   3, 3, 1);
                      break;
            }
            break;
  }
  //sline_draw(WP[2][1].pt, WP[3][1].pt);
  ads_command(RTSTR, _T("line"), RTPOINT, WP[2][1].pt, RTPOINT, WP[3][1].pt, RTSTR, _T(""), 0); // modified by lado    
}

void wtt_wal_mod2()
{
  int L1, L2, f1, f2;

  L1 = WM_len1;
  L2 = WM_len2;

  f1 = wtt_fin_check(WM_list1[0].SD, 1) +
       wtt_fin_check(WM_list1[WM_len1-1].SD, 2);
  f2 = wtt_fin_check(WM_list2[0].SD, 1) +
       wtt_fin_check(WM_list2[WM_len2-1].SD, 2);

  switch(f1)
  {
    case 0: switch(f2)
            {
              case 0: wtt_inters(0,    1, 1, 2);
                      wtt_inters(0,    2, 1, 3);
                      wtt_inters(L1-1, 1, 4, 2);
                      wtt_inters(L1-1, 2, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 1, 1, 2, 4, 2);
                      wtt_break(2, 2, 1, 3, 4, 3);
                      break;
              case 1: wtt_inters(0,    2, 1, 2);
                      wtt_inters(0,    3, 1, 3);
                      wtt_inters(L1-1, 2, 4, 2);
                      wtt_inters(L1-1, 3, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 2, 1, 2, 4, 2);
                      wtt_break(2, 3, 1, 3, 4, 3);
                      break;
              case 2: wtt_inters(0,    1, 1, 2);
                      wtt_inters(0,    2, 1, 3);
                      wtt_inters(L1-1, 1, 4, 2);
                      wtt_inters(L1-1, 2, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 1, 1, 2, 4, 2);
                      wtt_break(2, 2, 1, 3, 4, 3);
                      break;
              case 3: wtt_inters(0,    2, 1, 2);
                      wtt_inters(0,    3, 1, 3);
                      wtt_inters(L1-1, 2, 4, 2);
                      wtt_inters(L1-1, 3, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 2, 1, 2, 4, 2);
                      wtt_break(2, 3, 1, 3, 4, 3);
                      break;
            }
            break;
    case 1: switch(f2)
            {
              case 0: wtt_inters(1,    1, 1, 2);
                      wtt_inters(1,    2, 1, 3);
                      wtt_inters(L1-1, 1, 4, 2);
                      wtt_inters(L1-1, 2, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 1, 1, 2, 4, 2);
                      wtt_break(2, 2, 1, 3, 4, 3);
                      break;
              case 1: wtt_inters(1,    2, 1, 2);
                      wtt_inters(1,    3, 1, 3);
                      wtt_inters(L1-1, 2, 4, 2);
                      wtt_inters(L1-1, 3, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 2, 1, 2, 4, 2);
                      wtt_break(2, 3, 1, 3, 4, 3);
                      break;
              case 2: wtt_inters(1,    1, 1, 2);
                      wtt_inters(1,    2, 1, 3);
                      wtt_inters(L1-1, 1, 4, 2);
                      wtt_inters(L1-1, 2, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 1, 1, 2, 4, 2);
                      wtt_break(2, 2, 1, 3, 4, 3);
                      break;
              case 3: wtt_inters(1,    2, 1, 2);
                      wtt_inters(1,    3, 1, 3);
                      wtt_inters(L1-1, 2, 4, 2);
                      wtt_inters(L1-1, 3, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 2, 1, 2, 4, 2);
                      wtt_break(2, 3, 1, 3, 4, 3);
                      break;
            }
            break;
    case 2: switch(f2)
            {
              case 0: wtt_inters(0,    1, 1, 2);
                      wtt_inters(0,    2, 1, 3);
                      wtt_inters(L1-2, 1, 4, 2);
                      wtt_inters(L1-2, 2, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 1, 1, 2, 4, 2);
                      wtt_break(2, 2, 1, 3, 4, 3);
                      break;
              case 1: wtt_inters(0,    2, 1, 2);
                      wtt_inters(0,    3, 1, 3);
                      wtt_inters(L1-2, 2, 4, 2);
                      wtt_inters(L1-2, 3, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 2, 1, 2, 4, 2);
                      wtt_break(2, 3, 1, 3, 4, 3);
                      break;
              case 2: wtt_inters(0,    1, 1, 2);
                      wtt_inters(0,    2, 1, 3);
                      wtt_inters(L1-2, 1, 4, 2);
                      wtt_inters(L1-2, 2, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 1, 1, 2, 4, 2);
                      wtt_break(2, 2, 1, 3, 4, 3);
                      break;
              case 3: wtt_inters(0,    2, 1, 2);
                      wtt_inters(0,    3, 1, 3);
                      wtt_inters(L1-2, 2, 4, 2);
                      wtt_inters(L1-2, 3, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 2, 1, 2, 4, 2);
                      wtt_break(2, 3, 1, 3, 4, 3);
                      break;
            }
            break;
    case 3: switch(f2)
            {
              case 0: wtt_inters(1,    1, 1, 2);
                      wtt_inters(1,    2, 1, 3);
                      wtt_inters(L1-2, 1, 4, 2);
                      wtt_inters(L1-2, 2, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 1, 1, 2, 4, 2);
                      wtt_break(2, 2, 1, 3, 4, 3);
                      break;
              case 1: wtt_inters(1,    2, 1, 2);
                      wtt_inters(1,    3, 1, 3);
                      wtt_inters(L1-2, 2, 4, 2);
                      wtt_inters(L1-2, 3, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 2, 1, 2, 4, 2);
                      wtt_break(2, 3, 1, 3, 4, 3);
                      break;
              case 2: wtt_inters(1,    1, 1, 2);
                      wtt_inters(1,    2, 1, 3);
                      wtt_inters(L1-2, 1, 4, 2);
                      wtt_inters(L1-2, 2, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 1, 1, 2, 4, 2);
                      wtt_break(2, 2, 1, 3, 4, 3);
                      break;
              case 3: wtt_inters(1,    2, 1, 2);
                      wtt_inters(1,    3, 1, 3);
                      wtt_inters(L1-2, 2, 4, 2);
                      wtt_inters(L1-2, 3, 4, 3);

                      wtt_set_capdist2();

                      wtt_break(2, 2, 1, 2, 4, 2);
                      wtt_break(2, 3, 1, 3, 4, 3);
                      break;
            }
            break;
  }
  //sline_draw(WP[1][2].pt, WP[1][3].pt);
  ads_command(RTSTR, _T("line"), RTPOINT, WP[1][2].pt, RTPOINT, WP[1][3].pt, RTSTR, _T(""), 0); // modified by lado  
  //sline_draw(WP[4][2].pt, WP[4][3].pt);
  ads_command(RTSTR, _T("line"), RTPOINT, WP[4][2].pt, RTPOINT, WP[4][3].pt, RTSTR, _T(""), 0); // modified by lado  
}

void wtt_check_angle(void)
{
  ads_point ipt1, ipt2;

  ads_inters(WM_list1[0].WSP, WM_list1[0].WEP,
             WM_list2[0].WSP, WM_list2[0].WEP, 0, ipt1);
  ads_inters(WM_list1[0].WSP, WM_list1[0].WEP,
             WM_list2[1].WSP, WM_list2[1].WEP, 0, ipt2);
  wtt_ANG = ads_angle(ipt2, ipt1);
}
