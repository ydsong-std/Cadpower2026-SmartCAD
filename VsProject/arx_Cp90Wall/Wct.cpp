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
#include "wct.h"
#include "WallModifyCFG.h"


extern CWallModifyCFG* m_pWallModifyCFG;

/*----------------------------------------------------------------------------*/
void
WallCrossTrimProc(void)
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

	wct();
}

void wct()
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
    WM_len = 0;
    WM_len1 = 0;
    WM_len2 = 0;
    type_case = 1;

    /* input two point for crossing */
	//if((retcode = ads_getpoint(NULL,"\n>> First Corner [1.P] :", WM_pt1)) < 0)
	if((retcode = GetPoint(NULL,_T("\n시작점: "), WM_pt1)) < 0)   
    {
	  return;
    }
    else
    {
      if (retcode == 5000) {
		return;
      }
      //_MSGTable(575);
	  //ads_printf(MsgBUF/*" >> Other Corner [2.P] :"*/);
      //if(ads_getcorner(WM_pt1, NULL, WM_pt2) != RTNORM) {
	  if(GetCorner(WM_pt1, _T("\n다음점: "), WM_pt2) != RTNORM) {  
		return;
      }
  
	  /* select valid entity */
      //ads_command(RTSTR,"UNDO",RTSTR,"G",0);
      wmod_del_entity();
      if (wmod_main_set(WM_pt1, WM_pt2) != RTNORM) {
        //_MSGTable(918);
		//ads_printf(MsgBUF/*"\n>> Invalid wall selected..."*/);
		ads_printf(_T("\n<*ERROR*> 벽체를 정확하게 선택하세요."));  
        //ads_command(RTSTR,"UNDO",RTSTR,"END",0);
        continue;
      }
      else
      {
        /* sort selected entity */
        wct_entity_sort();

        if (wmod_check_wall() != RTNORM)
        {
          //_MSGTable(918);
		  //ads_printf(MsgBUF/*"\n>> Invalid selection..."*/);
		  ads_printf(_T("\n<*ERROR*> 벽체를 정확하게 선택하세요."));  
          //ads_command(RTSTR,"UNDO",RTSTR,"END",0);
          continue;
        }
        else if (WM_diff == 1)
        {
          //_MSGTable(932);
		  //ads_printf(MsgBUF/*">> Pick unbreak wall :"*/);
			ads_printf(_T("\n절단하지 않을 벽체 선택: "));  
          success = EntSel(NULL, entname, pk);
          switch(success)
          {
            case RTNORM: /* unbreak wall check */
                         WM_Unbrk = wmod_unbreak_wall_check(entname);
                         break;
            case  RTCAN: //ads_command(RTSTR,"UNDO",RTSTR,"END",0);
						 return;
            default: WM_diff = 0; break;
          }
        }
      }
    }
    if (WM_diff == 0) WM_Unbrk = 0;
    
	wct_main();

	/*switch(type_case)
    {
      case  3: 
		  ads_command(RTSTR,"UNDO",RTSTR,"END",0);
		  ads_command(RTSTR,"UNDO",RTSTR,"4",0);
               break;
      case  2: ddwmset(); break;
      default: 
               wct_main(); break;
    }*/
  }
}

void wmod_del_entity()
{
	ads_name ssname;
	Adesk::Int32 count=0;
	struct resbuf *filter=NULL;
	TCHAR finlayer[256], collayer[256], wallayer[256];  

	//sprintf(finlayer, "%s", Check_Layer("C12"));
	Check_Layer(_T("C12"), finlayer); // modified by lado   
	//sprintf(collayer, "%s", Check_Layer("C04"));
	Check_Layer(_T("C04"), collayer); // modified by lado   
	//sprintf(wallayer, "%s", Check_Layer("C05"));
	Check_Layer(_T("C05"), wallayer); // modified by lado   
	filter = ads_buildlist(-4, _T("<or"),  
						8, finlayer,
						8, wallayer,
						8, collayer,
						-4, _T("or>"),  
						NULL);
	if (filter) {
		ads_ssget(_T("W"), WM_pt1, WM_pt2, filter, ssname);  
		ads_relrb(filter);
	} else ads_ssget(_T("W"), WM_pt1, WM_pt2, NULL, ssname);  
	ads_sslength(ssname, (Adesk::Int32*)&count);
	if (count > 0) 
		ads_command(RTSTR, _T("erase"), RTPICKS, ssname, RTSTR, _T(""), 0);  
	ads_ssfree(ssname);
}

void wct_entity_sort()
{
  ads_point ipt1, ipt2, ipt3, ipt4;
  struct resbuf *rent = NULL, *rh10 = NULL, *rh11 = NULL;
  int  R1, R2, R3, R4, ltype;
  long i=0;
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

    if (R1 == RTNORM && R2 == RTNORM) ltype = 1;
    else if (R3 == RTNORM && R4 == RTNORM) ltype = 2;
    else continue;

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
  wtt_save_inters(WM_pt1);

  //wtt_sort_data(WM_len1, 1);
  //wtt_sort_data(WM_len2, 2);

  wtt_sort_data1();
  wtt_sort_data2();
}

void wct_main()
{
  int f1, f2;

  f1 = wtt_fin_check(WM_list1[0].SD, 1) +
       wtt_fin_check(WM_list1[WM_len1-1].SD, 2);
  f2 = wtt_fin_check(WM_list2[0].SD, 1) +
       wtt_fin_check(WM_list2[WM_len2-1].SD, 2);

  Make_Clayer(free_layer);

  if (WM_Unbrk != 1)
  {
	  if ((WM_len1 == 4 && f1 == 0) || (WM_len1 > 4))
	  {
		  wct_wal_mod1(f1, f2);
	  }
  }

  if (WM_Unbrk != 2)
  {
    if ((WM_len2 == 4 && f2 == 0) || (WM_len2 > 4))
	{
		wct_wal_mod2(f1, f2);
	}
  }

  wct_fin_col_mod(f1, f2);
}

void wct_fin_col_mod(int f1, int f2)
{
  int L1, L2;

  L1 = WM_len1;
  L2 = WM_len2;

  switch(f1)
  {
    case 0: switch(f2)
            {
              case 0: wtt_inters(0,       0, 1, 1);
                      wtt_inters(0,    L2-1, 1, 4);
                      wtt_inters(L1-1,    0, 4, 1);
                      wtt_inters(L1-1, L2-1, 4, 4);

                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                        case 1: wtt_break(2,    0, 1, 1, 4, 1);
                                wtt_break(2, L2-1, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                                break;
                      }
                      break;
              case 1: wtt_inters(0,       0, 1, 0);
                      wtt_inters(0,       1, 1, 1);
                      wtt_inters(0,    L2-1, 1, 4);
                      wtt_inters(L1-1,    0, 4, 0);
                      wtt_inters(L1-1,    1, 4, 1);
                      wtt_inters(L1-1, L2-1, 4, 4);

                      wtt_break(2,    0, 1, 0, 4, 0);
                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                        case 1: wtt_break(2,    1, 1, 1, 4, 1);
                                wtt_break(2, L2-1, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                                break;
                      }
                      break;
              case 2: wtt_inters(0,       0, 1, 1);
                      wtt_inters(0,    L2-2, 1, 4);
                      wtt_inters(0,    L2-1, 1, 5);
                      wtt_inters(L1-1,    0, 4, 1);
                      wtt_inters(L1-1, L2-2, 4, 4);
                      wtt_inters(L1-1, L2-1, 4, 5);

                      wtt_break(2, L2-1, 1, 5, 4, 5);
                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                        case 1: wtt_break(2,    0, 1, 1, 4, 1);
                                wtt_break(2, L2-2, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                                break;
                      }
                      break;
              case 3: wtt_inters(0,       0, 1, 0);
                      wtt_inters(0,       1, 1, 1);
                      wtt_inters(0,    L2-2, 1, 4);
                      wtt_inters(0,    L2-1, 1, 5);
                      wtt_inters(L1-1,    0, 4, 0);
                      wtt_inters(L1-1,    1, 4, 1);
                      wtt_inters(L1-1, L2-2, 4, 4);
                      wtt_inters(L1-1, L2-1, 4, 5);

                      wtt_break(2,    0, 1, 0, 4, 0);
                      wtt_break(2, L2-1, 1, 5, 4, 5);
                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                        case 1: wtt_break(2,    1, 1, 1, 4, 1);
                                wtt_break(2, L2-2, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                                break;
                      }
                      break;
            }
            break;
    case 1: switch(f2)
            {
              case 0: wtt_inters(0,       0, 0, 1);
                      wtt_inters(0,    L2-1, 0, 4);
                      wtt_inters(1,       0, 1, 1);
                      wtt_inters(1,    L2-1, 1, 4);
                      wtt_inters(L1-1,    0, 4, 1);
                      wtt_inters(L1-1, L2-1, 4, 4);


                      wtt_break(1,    0, 0, 1, 0, 4);
                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                        case 1: wtt_break(2,    0, 1, 1, 4, 1);
                                wtt_break(2, L2-1, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                                break;
                      }
                      break;
              case 1: wtt_inters(0,       0, 0, 0);
                      wtt_inters(0,    L2-1, 0, 4);
                      wtt_inters(1,       1, 1, 1);
                      wtt_inters(1,    L2-1, 1, 4);
                      wtt_inters(L1-1,    0, 4, 0);
                      wtt_inters(L1-1,    1, 4, 1);
                      wtt_inters(L1-1, L2-1, 4, 4);

                      wtt_break(1,    0, 0, 0, 0, 4);
                      wtt_break(2,    0, 0, 0, 4, 0);
                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                        case 1: wtt_break(2,    1, 1, 1, 4, 1);
                                wtt_break(2, L2-1, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                                break;
                      }
                      break;
              case 2: wtt_inters(0,       0, 0, 1);
                      wtt_inters(0,    L2-1, 0, 5);
                      wtt_inters(1,       0, 1, 1);
                      wtt_inters(1,    L2-2, 1, 4);
                      wtt_inters(L1-1,    0, 4, 1);
                      wtt_inters(L1-1, L2-2, 4, 4);
                      wtt_inters(L1-1, L2-1, 4, 5);

                      wtt_break(1,    0, 0, 1, 0, 5);
                      wtt_break(2, L2-1, 0, 5, 4, 5);
                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                        case 1: wtt_break(2,    0, 1, 1, 4, 1);
                                wtt_break(2, L2-2, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                                break;
                      }
                      break;
              case 3: wtt_inters(0,       0, 0, 0);
                      wtt_inters(0,    L2-1, 0, 5);
                      wtt_inters(1,       1, 1, 1);
                      wtt_inters(1,    L2-2, 1, 4);
                      wtt_inters(L1-1,    0, 4, 0);
                      wtt_inters(L1-1,    1, 4, 1);
                      wtt_inters(L1-1, L2-2, 4, 4);
                      wtt_inters(L1-1, L2-1, 4, 5);

                      wtt_break(1,    0, 0, 0, 0, 5);
                      wtt_break(2,    0, 0, 0, 4, 0);
                      wtt_break(2, L2-1, 0, 5, 4, 5);
                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                        case 1: wtt_break(2,    1, 1, 1, 4, 1);
                                wtt_break(2, L2-2, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-1, 4, 1, 4, 4);
                                break;
                      }
                      break;
            }
            break;
    case 2: switch(f2)
            {
              case 0: wtt_inters(0,       0, 1, 1);
                      wtt_inters(0,    L2-1, 1, 4);
                      wtt_inters(L1-2,    0, 4, 1);
                      wtt_inters(L1-2, L2-1, 4, 4);
                      wtt_inters(L1-1,    0, 5, 1);
                      wtt_inters(L1-1, L2-1, 5, 4);

                      wtt_break(1, L1-1, 5, 1, 5, 4);
                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                        case 1: wtt_break(2,    0, 1, 1, 4, 1);
                                wtt_break(2, L1-2, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                                break;
                      }
                      break;
              case 1: wtt_inters(0,       0, 1, 0);
                      wtt_inters(0,       1, 1, 1);
                      wtt_inters(0,    L2-1, 1, 4);
                      wtt_inters(L1-2,    1, 4, 1);
                      wtt_inters(L1-2, L2-1, 4, 4);
                      wtt_inters(L1-1,    0, 5, 0);
                      wtt_inters(L1-1, L2-1, 5, 4);

                      wtt_break(1, L1-1, 5, 0, 5, 4);
                      wtt_break(2,    0, 1, 0, 5, 4);
                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                        case 1: wtt_break(2,    1, 1, 1, 4, 1);
                                wtt_break(2, L2-1, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                                break;
                      }
                      break;
              case 2: wtt_inters(0,       0, 1, 1);
                      wtt_inters(0,    L2-2, 1, 4);
                      wtt_inters(0,    L2-1, 1, 5);
                      wtt_inters(L1-2,    0, 4, 1);
                      wtt_inters(L1-2, L2-2, 4, 4);
                      wtt_inters(L1-2, L2-1, 4, 5);
                      wtt_inters(L1-1,    0, 5, 1);
                      wtt_inters(L1-1, L2-1, 5, 5);

                      wtt_break(1, L1-1, 5, 1, 5, 5);
                      wtt_break(2, L2-1, 1, 5, 5, 5);
                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                        case 1: wtt_break(2,    0, 1, 1, 4, 1);
                                wtt_break(2, L2-2, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                                break;
                      }
                      break;
              case 3: wtt_inters(0,       0, 1, 0);
                      wtt_inters(0,       1, 1, 1);
                      wtt_inters(0,    L2-2, 1, 4);
                      wtt_inters(0,    L2-1, 1, 5);
                      wtt_inters(L1-2,    1, 4, 1);
                      wtt_inters(L1-2, L2-2, 4, 4);
                      wtt_inters(L1-2, L2-1, 4, 5);
                      wtt_inters(L1-1,    0, 5, 0);
                      wtt_inters(L1-1, L2-1, 5, 5);

                      wtt_break(1, L1-1, 5, 0, 5, 5);
                      wtt_break(2,    0, 1, 0, 5, 0);
                      wtt_break(2, L2-1, 1, 5, 5, 5);
                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                        case 1: wtt_break(2,    1, 1, 1, 4, 1);
                                wtt_break(2, L2-2, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    0, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                                break;
                      }
                      break;
            }
            break;
    case 3: switch(f2)
            {
              case 0: wtt_inters(0,       0, 0, 1);
                      wtt_inters(0,    L2-1, 0, 4);
                      wtt_inters(1,       0, 1, 1);
                      wtt_inters(1,    L2-1, 1, 4);
                      wtt_inters(L1-2,    0, 4, 1);
                      wtt_inters(L1-2, L2-1, 4, 4);
                      wtt_inters(L1-1,    0, 5, 1);
                      wtt_inters(L1-1, L2-1, 5, 4);

                      wtt_break(1,    0, 0, 1, 0, 4);					  
                      wtt_break(1, L1-1, 5, 1, 5, 4);					  
                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                        case 1: wtt_break(2,    0, 1, 1, 4, 1);
                                wtt_break(2, L2-1, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                                break;
                      }
                      break;
              case 1: wtt_inters(0,       0, 0, 0);
                      wtt_inters(0,    L2-1, 0, 4);
                      wtt_inters(1,       1, 1, 1);
                      wtt_inters(1,    L2-1, 1, 4);
                      wtt_inters(L1-2,    1, 4, 1);
                      wtt_inters(L1-2, L2-1, 4, 4);
                      wtt_inters(L1-1,    0, 5, 0);
                      wtt_inters(L1-1, L2-1, 5, 4);

                      wtt_break(1,    0, 0, 0, 0, 4);
                      wtt_break(1, L1-1, 5, 0, 5, 4);
                      wtt_break(2,    0, 0, 0, 5, 0);
                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                        case 1: wtt_break(2,    1, 1, 1, 4, 1);
                                wtt_break(2, L2-1, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                                break;
                      }
                      break;
              case 2: wtt_inters(0,       0, 0, 1);
                      wtt_inters(0,    L2-1, 0, 5);
                      wtt_inters(1,       0, 1, 1);
                      wtt_inters(1,    L2-2, 1, 4);
                      wtt_inters(L1-2,    0, 4, 1);
                      wtt_inters(L1-2, L2-2, 4, 4);
                      wtt_inters(L1-1,    0, 5, 1);
                      wtt_inters(L1-1, L2-1, 5, 5);

                      wtt_break(1,    0, 0, 1, 0, 5);
                      wtt_break(1, L1-1, 5, 1, 5, 5);
                      wtt_break(2, L2-1, 0, 5, 5, 5);
                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                        case 1: wtt_break(2,    0, 1, 1, 4, 1);
                                wtt_break(2, L2-2, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                                break;
                      }
                      break;
              case 3: wtt_inters(0,       0, 0, 0);
                      wtt_inters(0,    L2-1, 0, 5);
                      wtt_inters(1,       1, 1, 1);
                      wtt_inters(1,    L2-2, 1, 4);
                      wtt_inters(L1-2,    1, 4, 1);
                      wtt_inters(L1-2, L2-2, 4, 4);
                      wtt_inters(L1-1,    0, 5, 0);
                      wtt_inters(L1-1, L2-1, 5, 5);

                      wtt_break(1,    0, 0, 0, 0, 5);
                      wtt_break(1, L1-1, 5, 0, 5, 5);
                      wtt_break(2,    0, 0, 0, 5, 0);
                      wtt_break(2, L2-1, 0, 5, 5, 5);
                      switch(WM_Unbrk)
                      {
                        case 0: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                        case 1: wtt_break(2,    1, 1, 1, 4, 1);
                                wtt_break(2, L2-2, 1, 4, 4, 4);
                                break;
                        case 2: wtt_break(1,    1, 1, 1, 1, 4);
                                wtt_break(1, L1-2, 4, 1, 4, 4);
                                break;
                      }
                      break;
            }
            break;
  }
}

void wct_wal_mod1(int f1, int f2)
{
  int L1, L2;

  L1 = WM_len1;
  L2 = WM_len2;

  switch(f1)
  {
    case 0:
    case 2: switch(f2)
            {
              case 0: wtt_inters(1,    0, 2, 1);
                      wtt_inters(1, L2-1, 2, 4);
                      wtt_inters(2,    0, 3, 1);
                      wtt_inters(2, L2-1, 3, 4);
                      break;
              case 1: wtt_inters(1,    1, 2, 1);
                      wtt_inters(1, L2-1, 2, 4);
                      wtt_inters(2,    1, 3, 1);
                      wtt_inters(2, L2-1, 3, 4);
                      break;
              case 2: wtt_inters(1,    0, 2, 1);
                      wtt_inters(1, L2-2, 2, 4);
                      wtt_inters(2,    0, 3, 1);
                      wtt_inters(2, L2-2, 3, 4);
                      break;
              case 3: wtt_inters(1,    1, 2, 1);
                      wtt_inters(1, L2-2, 2, 4);
                      wtt_inters(2,    1, 3, 1);
                      wtt_inters(2, L2-2, 3, 4);
                      break;
            }
            wtt_set_capdist1();
            wtt_break(1, 1, 2, 1, 2, 4);
            wtt_break(1, 2, 3, 1, 3, 4);
            break;
    case 1:
    case 3: switch(f2)
            {
              case 0: wtt_inters(2,    0, 2, 1);
                      wtt_inters(2, L2-1, 2, 4);
                      wtt_inters(3,    0, 3, 1);
                      wtt_inters(3, L2-1, 3, 4);
                      break;
              case 1: wtt_inters(2,    1, 2, 1);
                      wtt_inters(2, L2-1, 2, 4);
                      wtt_inters(3,    1, 3, 1);
                      wtt_inters(3, L2-1, 3, 4);
                      break;
              case 2: wtt_inters(2,    0, 2, 1);
                      wtt_inters(2, L2-2, 2, 4);
                      wtt_inters(3,    0, 3, 1);
                      wtt_inters(3, L2-2, 3, 4);
                      break;
              case 3: wtt_inters(2,    1, 2, 1);
                      wtt_inters(2, L2-2, 2, 4);
                      wtt_inters(3,    1, 3, 1);
                      wtt_inters(3, L2-2, 3, 4);
                      break;
            }
            wtt_set_capdist1();
            wtt_break(1, 2, 2, 1, 2, 4);
            wtt_break(1, 3, 3, 1, 3, 4);
            break;
  }

  //sline_draw(WP[2][1].pt, WP[3][1].pt);
  ads_command(RTSTR, _T("line"), RTPOINT, WP[2][1].pt, RTPOINT, WP[3][1].pt, RTSTR, _T(""), 0); // modified by lado   
  //line_draw(WP[2][4].pt, WP[3][4].pt);
  ads_command(RTSTR, _T("line"), RTPOINT, WP[2][4].pt, RTPOINT, WP[3][4].pt, RTSTR, _T(""), 0); // modified by lado  
}

void wct_wal_mod2(int f1, int f2)
{
  int L1, L2;

  L1 = WM_len1;
  L2 = WM_len2;

  switch(f1)
  {
    case 0: switch(f2)
            {
              case 0:
              case 2: wtt_inters(0,    1, 1, 2);
                      wtt_inters(0,    2, 1, 3);
                      wtt_inters(L1-1, 1, 4, 2);
                      wtt_inters(L1-1, 2, 4, 3);
                      wtt_set_capdist2();
                      wtt_break(2, 1, 1, 2, 4, 2);
                      wtt_break(2, 2, 1, 3, 4, 3);
                      break;
              case 1:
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
              case 0:
              case 2: wtt_inters(1,    1, 1, 2);
                      wtt_inters(1,    2, 1, 3);
                      wtt_inters(L1-1, 1, 4, 2);
                      wtt_inters(L1-1, 2, 4, 3);
                      wtt_set_capdist2();
                      wtt_break(2, 1, 1, 2, 4, 2);
                      wtt_break(2, 2, 1, 3, 4, 3);
                      break;
              case 1:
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
              case 0:
              case 2: wtt_inters(0,    1, 1, 2);
                      wtt_inters(0,    2, 1, 3);
                      wtt_inters(L1-2, 1, 4, 2);
                      wtt_inters(L1-2, 2, 4, 3);
                      wtt_set_capdist2();
                      wtt_break(2, 1, 1, 2, 4, 2);
                      wtt_break(2, 2, 1, 3, 4, 3);
                      break;
              case 1:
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
              case 0:
              case 2: wtt_inters(1,    1, 1, 2);
                      wtt_inters(1,    2, 1, 3);
                      wtt_inters(L1-2, 1, 4, 2);
                      wtt_inters(L1-2, 2, 4, 3);
                      wtt_set_capdist2();
                      wtt_break(2, 1, 1, 2, 4, 2);
                      wtt_break(2, 2, 1, 3, 4, 3);
                      break;
              case 1:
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
