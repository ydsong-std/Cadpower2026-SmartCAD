
#include "stdafx.h"
//#include "rxLib.h"
#include "dbsymtb.h"

/*----- Header file define -----*/
#include "header.h"
//#include "common.h"
#include "tsd.h"


//-- by iknow... 2005.5.12 --//
//#include "CpVersion.h"
//#include "IsActiveCmd.h"
//#include "CVar.h" // added by lado
//#include "swLock.h" // added by lado
//#include "CpMacro.h" // added by lado

void StyleSearch(void);

extern struct resbuf cu_ltscl; // added by lado



extern "C"
void TagSymbolDraw()
{
   ads_printf(_T("\n>> Tag Symbol Draw")); 

   if (!LOCK_OK())
   {
	   LOCK_ERROR_MSG(6);
	   return;
   }	

   CString DwgName;
   if (isActiveCmd(DwgName)) 
   {
	   DwgName.MakeUpper();
	   ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
	   return;
   }

	TSD();
}
/*********************************************************/
int TSD()
{
	Flag = TRUE;
	cpads_init();

	TCHAR buf[_MAX_PATH]; 
	SearchDCLPath(_T("TSD.DCL"), buf); 
  //if (ads_load_dialog(SearchDCLPath("TSD.DCL"), &dcl_id) != RTNORM)
	if (ads_load_dialog(buf, &dcl_id) != RTNORM) // modified by lado
  {
     cpads_reco();
     ads_retvoid();
     return RTNORM;
  }

 while(Flag)
 {
  if(ads_new_dialog(_T("tsd"),dcl_id,NULLCB,&hdlg) != RTNORM) 
    {
    //_MSGTable(815);
	//ads_printf(MsgBUF/*"Unable to initialize dialogue box"*/);
	ads_printf(_T("\n<*ERROR*> 대화상자를 초기화 할 수 없습니다.")); 
    ads_unload_dialog(dcl_id);
    cpads_reco();
    ads_retvoid();
    return   RTERROR;
    }
    if(which_radio == 1)
    {
       ads_set_tile(hdlg, _T("radio_key1"), _T("1")); 
       sld_disp1();
    }
    if(which_radio == 2)
    {
       ads_set_tile(hdlg, _T("radio_key2"), _T("1")); 
       sld_disp2();
    }
    ads_action_tile(hdlg,_T("0"),  (CLIENTFUNC)TSD_IC); 
    ads_action_tile(hdlg,_T("1"),  (CLIENTFUNC)TSD_IC); 
    ads_action_tile(hdlg,_T("2"),  (CLIENTFUNC)TSD_IC); 
    ads_action_tile(hdlg,_T("3"),  (CLIENTFUNC)TSD_IC); 
    ads_action_tile(hdlg,_T("4"),  (CLIENTFUNC)TSD_IC); 
    ads_action_tile(hdlg,_T("5"),  (CLIENTFUNC)TSD_IC); 
    ads_action_tile(hdlg,_T("6"),  (CLIENTFUNC)TSD_IC); 
    ads_action_tile(hdlg,_T("7"),  (CLIENTFUNC)TSD_IC); 
    ads_action_tile(hdlg,_T("8"),  (CLIENTFUNC)TSD_IC); 
    ads_action_tile(hdlg,_T("9"),  (CLIENTFUNC)TSD_IC); 
    ads_action_tile(hdlg,_T("10"), (CLIENTFUNC)TSD_IC); 
    ads_action_tile(hdlg,_T("11"), (CLIENTFUNC)TSD_IC); 
    ads_action_tile(hdlg,_T("radio_key1"),  (CLIENTFUNC)RADIO_KEY1_RTN); 
    ads_action_tile(hdlg,_T("radio_key2"),  (CLIENTFUNC)RADIO_KEY2_RTN); 

    ads_start_dialog(hdlg,&dbstatus);

    switch(dbstatus)
          {
           case 0  :  Flag  =  FALSE; break ;
           case 1  :
               switch(tsd_status)
               {
                case 1: IC1_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 2: IC2_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 3: IC3_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 4: IC4_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 5: IC5_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 6: IC6_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 7: IC7_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 8: IC8_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 9: IC9_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 10: IC10_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 11: IC11_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 12: IC12_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;

                case 13: IC13_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 14: IC14_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 15: IC15_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 16: IC16_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 17: IC17_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 18: IC18_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
                case 19: IC19_RTN_EXECUTE();
                         Flag  =  FALSE;
                         break;
               }
          }
     }
    ads_unload_dialog(dcl_id);
    cpads_reco();
    ads_retvoid();
    return   RTNORM;
}
/*****************************************************************/
void   Clear_image_RTN (void)
{
    c_sld_image(hdlg, _T("0"),  _T(" ")); 
    c_sld_image(hdlg, _T("1"),  _T(" ")); 
    c_sld_image(hdlg, _T("2"),  _T(" "));
    c_sld_image(hdlg, _T("3"),  _T(" ")); 
    c_sld_image(hdlg, _T("4"),  _T(" ")); 
    c_sld_image(hdlg, _T("5"),  _T(" ")); 
    c_sld_image(hdlg, _T("6"),  _T(" ")); 
    c_sld_image(hdlg, _T("7"),  _T(" ")); 
    c_sld_image(hdlg, _T("8"),  _T(" ")); 
    c_sld_image(hdlg, _T("9"),  _T(" ")); 
    c_sld_image(hdlg, _T("10"),  _T(" ")); 
    c_sld_image(hdlg, _T("11"),  _T(" ")); 
}
void sld_disp1()
{
    c_sld_image(hdlg, _T("0"),  _T("cadp0(a-ma01)")); 
    c_sld_image(hdlg, _T("1"),  _T("cadp0(a-ma27)")); 
    c_sld_image(hdlg, _T("2"),  _T("cadp0(a-ma02)")); 
    c_sld_image(hdlg, _T("3"),  _T("cadp0(a-ma03)")); 
    c_sld_image(hdlg, _T("4"),  _T("cadp0(a-ma13)")); 
    c_sld_image(hdlg, _T("5"),  _T("cadp0(a-ma04)")); 
    c_sld_image(hdlg, _T("6"),  _T("cadp0(a-ma05)")); 
    c_sld_image(hdlg, _T("7"),  _T("cadp0(a-ma06)")); 
    c_sld_image(hdlg, _T("8"),  _T("cadp0(a-ma07)")); 
    c_sld_image(hdlg, _T("9"),  _T("cadp0(a-ma08)")); 
    c_sld_image(hdlg, _T("10"), _T("cadp0(a-ma09)")); 
    c_sld_image(hdlg, _T("11"), _T("cadp0(a-ma10)")); 
}
void sld_disp2()
{
    c_sld_image(hdlg, _T("0"),  _T("cadp0(a-ma11)")); 
    c_sld_image(hdlg, _T("1"),  _T("cadp0(a-ma12)"));  
    c_sld_image(hdlg, _T("2"),  _T("cadp0(a-ma28)")); 
    c_sld_image(hdlg, _T("3"),  _T("cadp0(a-ma29)")); 
    c_sld_image(hdlg, _T("4"),  _T("cadp3(nsm-01)"));  
    c_sld_image(hdlg, _T("5"),  _T("cadp3(nsm-02)")); 
    c_sld_image(hdlg, _T("6"),  _T("cadp3(nsm-03)")); 
}
/*****************************************************************/
void   CALLB  RADIO_KEY1_RTN ()
{
    which_radio  = 1;
    Clear_image_RTN();
    ads_set_tile(hdlg, _T("radio_key1"), _T("1")); 
    ads_set_tile(hdlg, _T("radio_key2"), _T("0")); 
    sld_disp1();
}
/*****************************************************************/
void   CALLB  RADIO_KEY2_RTN ()
{
    which_radio  = 2;
    Clear_image_RTN();
    ads_set_tile(hdlg, _T("radio_key2"), _T("1")); 
    ads_set_tile(hdlg, _T("radio_key1"), _T("0")); 
    sld_disp2();
}
/***************************************************************/
void   CALLB  TSD_IC (ads_callback_packet  *cpkt)
{
    TCHAR tsd_i[TILE_STR_LIMIT]; 
    ads_get_attr_string(cpkt->tile, _T("key"), tsd_i, TILE_STR_LIMIT); 
    if ( which_radio  == 1)
        tsd_status = _ttoi(tsd_i)+1; 
    else if ( which_radio  == 2)
        tsd_status = _ttoi(tsd_i)+1+12; 
    ads_done_dialog(cpkt->dialog,DLGOK);
}
/***************************************************************/

void   IC1_RTN_EXECUTE()
{
      double sc,dl,k_lsc,al;
      ads_point p1,p2,p3,p4,p5,p6,p7,p8,p9;
      int result;
	  TCHAR TMP[10] = {0};

      k_lsc     = cu_ltscl.resval.rreal;
      sc        = k_lsc    *   2.0;
	  if  ((result = GetPoint(NULL,_T("\n시작점: "),p1)) !=RTNORM)
          return;
	  if  ((result = GetPoint(p1,_T("\n다음점: "),p2)) !=RTNORM)
          return;

     dl  =   ads_distance   (p1,p2);
     al  =   ads_angle      (p1,p2);
     ads_polar   (p2, (DTR(90)+al), (dl  * 0.4),p3);
     ads_polar   (p1, al, (dl/2),p4);
     ads_polar   (p4, (DTR(90)+al), ((dl/2)  * 0.4),p5);
     ads_polar   (p1, al, ((dl/2)  - (0.5 * sc)),p6);
     ads_polar   (p6, (DTR(90)+al), (((dl/2)  - (sc *  0.5))   * 0.4),p7);
     ads_polar   (p1, al, ((dl/2)  + (sc *  0.5)),p8);
     ads_polar   (p8, (DTR(90)+al), (((dl/2)  + (sc *  0.5))   * 0.4),p9);
	 setlayer(_T("C20"), TMP);

	 memset(tsd_dir, 0, sizeof(tsd_dir));
     _stprintf ( tsd_dir, _T("%s\\symb\\gcd1901\0"),acpxDataLocation(8));

	 com_rtstart(0, 0, 0, sc, 0, 0);
	 ads_command(RTSTR, _T("insert"), RTSTR, tsd_dir, RTPOINT, p5, RTSTR_R, s4, RTSTR, _T(""), RTSTR, _T(""), RTNONE);
	 com_rtsend();

     ads_command(RTSTR, _T("line"), RTPOINT, p1, RTPOINT, p7, RTSTR, _T(""), RTNONE);
     ads_command(RTSTR, _T("line"), RTPOINT, p9, RTPOINT, p3, RTSTR, _T(""), RTNONE);
}

/***************************************************************/
void   IC2_RTN_EXECUTE()
{
      TCHAR  id[3] = _T("U"),inp[3],prompt[100],prompt2[100]; 
      TCHAR  NO1[10],NO2[10]; 
      double sc,k_lsc,al,ang,arrow=0.0,lt_arrow;
      ads_point p1,p2,p3;
      int result,adk;
      TCHAR TMP[10]=_T("\0"); 

      k_lsc     = cu_ltscl.resval.rreal;
      _tcscpy(inp, _T("\0")); 
      //sprintf(prompt,"\n>> <U>p/<D>own <%s>:",id);
	  _stprintf(prompt,_T("\n윗쪽(U)/아래쪽(D) <%s>: "),id); 
      if (ads_getstring(0,prompt,inp) != RTNORM)
          return;
      if (_tcslen(inp) == 0)   _tcscpy(inp, id); 
      _tcsupr(inp); 
      if (arrow <  1)    arrow  = 300;
      ads_rtos(arrow,2,0,NO1);
      lt_arrow    =   arrow  /  k_lsc   ;
      ads_rtos(lt_arrow,2,0,NO2);
      
	  //_MSGTable(862);
	  //sprintf(prompt2,MsgBUF/*"\n>> Arrow Wide<%s|%s>"*/,NO1,NO2);
	  _stprintf(prompt2,_T("\n화살표 폭 <%s|%s>: "),NO1,NO2); 

      if (( result = ads_getint(prompt2,&adk)) == RTKWORD)
         arrow = adk;

      //_MSGTable(780);
	  //if  ((result  =  ads_getpoint(NULL,MsgBUF/*"\n>>Start  point  [1,P]:"*/,p1)) !=RTNORM)
	  if  ((result  =  GetPoint(NULL,_T("\n시작점: "),p1)) !=RTNORM) 
          return;

	  com_rtstart(0, 0, 0, (k_lsc/2), 0, 0);
       ads_command(RTSTR,_T("circle"), RTPOINT,p1,  RTSTR_R,s4, 
                   RTNONE);
	   com_rtsend();

     //_MSGTable(532);
	 //if   ((result  =   ads_getpoint(p1,MsgBUF/*"\n>>Next   point  [N,P]:"*/,p2)) !=RTNORM)
	   if   ((result  =   GetPoint(p1,_T("\n다음점: "),p2)) !=RTNORM) 
          return;

     sc         =   k_lsc    *   5.0;
     al         =   ads_angle      (p2,p1);
     ads_polar   (p1, al, sc,p3);
     sc         =   k_lsc    *   3.0;
     if ( ads_toupper(inp[0])   ==  _T('D'))  { 
     
		 com_rtstart(0, 0, 0, sc, 0, 0);
		 ads_command(RTSTR,_T("text"), RTSTR,_T("m"),RTPOINT,p3, RTSTR_R,s4, 
		 	         RTSTR,_T("0"),     RTSTR  ,_T("DN"),RTNONE); 
		 com_rtsend(); 
	 }
     if ( ads_toupper(inp[0])   == _T('U')) { 
		 com_rtstart(0, 0, 0, sc, 0, 0);
		 ads_command(RTSTR,_T("text"), RTSTR,_T("m"),RTPOINT,p3, RTSTR_R,s4, 
					 RTSTR,_T("0"),     RTSTR  ,_T("UP"),RTNONE); 
		 com_rtsend();
	 }
	 setlayer(_T("C20"), TMP);	//	modified by iknow   
//   sprintf(TMP, "%s", setlayer("C20"));
     ads_command(RTSTR,_T("line"), RTPOINT,p1,RTPOINT,p2,RTSTR,_T(""),RTNONE); 
     Cpoint(p3,p1);
     Cpoint(p1,p2);
     //_MSGTable(532);
	 //while((result    =    ads_getpoint(p1,MsgBUF/*"\n>>Next   point[N,P]:"*/,p2)) ==RTNORM)
	 while((result    =    GetPoint(p1,_T("\n다음점: "),p2)) ==RTNORM) 
            {
              ads_command(RTSTR,_T("line"), RTPOINT,p1,RTPOINT,p2,RTSTR,_T(""),RTNONE); 
              Cpoint(p3,p1);
              Cpoint(p1,p2);
            }

     al         =   ads_angle      (p2,p3);
     ang        =   ((al  *  180 ) / PI);
     sc         =   (k_lsc  / 100)  *   arrow;

	 setlayer(_T("C17"), TMP);	//	modified by iknow  
//   sprintf(TMP, "%s", setlayer("C17"));
     _tcsncpy(tsd_dir,_T("\0"),2048); 
     _stprintf ( tsd_dir, _T("%s\0"),acpxDataLocation(8));	//	modified by iknow   
     _tcscat (tsd_dir, _T("\\symb\\arrow1\0")); 
//   sprintf ( tsd_dir, "%s\0",acpxDataLocation());
//   strcat (tsd_dir, "\\libr\\symb\\arrow1\0");

	 com_rtstart(0, 0, 0, (sc*2), ang, 0);
     ads_command(RTSTR, _T("insert"), RTSTR, tsd_dir,  
                 RTPOINT, p2,RTSTR_R,s4, RTSTR,_T(""), RTSTR_R,s5, RTNONE); 
	 com_rtsend();

}
/***************************************************************/
void   IC3_RTN_EXECUTE()
{
      TCHAR inp[3],prompt[100],id[3] = _T("C");  
      double k_lsc,scf,h;
      ads_point p1,p2;
      int result;
      TCHAR TMP[10]=_T("\0"); 

      k_lsc     = cu_ltscl.resval.rreal;
      scf        =   (k_lsc  / 100)  ;

      _tcscpy(inp, _T("\0")); 
      //sprintf(prompt,"\n>> <S>imple/<C>omplex Symbol <%s>:",id);
	  _stprintf(prompt,_T("\nSingle(S)/Complex(C) 심볼<%s>: "),id);  
      if (ads_getstring(0,prompt,inp) != RTNORM) return;
      if (_tcslen(inp) == 0)   _tcscpy(inp, id);  
      _tcsupr(inp); 
      if (_tcsicmp(inp,_T("C")) == 0) 
       {
          //_MSGTable(863);
		  //if ((result = ads_getpoint(NULL,MsgBUF/*"\n>>   Ei-mark   location [1,P]:"*/,p1)) !=RTNORM)
		   if ((result = GetPoint(NULL,_T("\nEi-Mark 위치: "),p1)) !=RTNORM)  
             return;

          ads_polar(p1,0.0,(750 * scf),p2);
          ads_polar(p2,(PI * 1.5),(150 * scf),p2);
          h  =  scf  *  300;

		 setlayer(_T("C22"), TMP);	//	modified by iknow  
//       sprintf(TMP, "%s", setlayer("C22"));

         _tcsncpy(tsd_dir,_T("\0"),2048);  
         _stprintf ( tsd_dir, _T("%s\0"),acpxDataLocation(8));	//	modified by iknow     
         _tcscat (tsd_dir, _T("\\symb\\GCD1902\0")); 
//       sprintf ( tsd_dir, "%s\0",acpxDataLocation());
//       strcat (tsd_dir, "\\libr\\symb\\GCD1902\0");

		 com_rtstart(0, 0, 0, (scf * 3),(scf * 3), 0);
         ads_command(RTSTR, _T("insert"), RTSTR, tsd_dir, 
                     RTPOINT, p1, RTSTR_R,s4, RTSTR_R,s5, RTSTR,_T("0.0"), RTNONE); 
		 com_rtsend();

		 setlayer(_T("C22"), TMP);	//	modified by iknow       
//       sprintf(TMP, "%s", setlayer("C22"));

         //ads_printf("\n>> Text <dtext>:");
		 com_rtstart(0, 0, 0, h, 0, 0 );
         ads_command(RTSTR,_T("dtext"), RTPOINT,p2, RTSTR_R,s4, RTSTR,_T("0.0"),    
			         RTNONE);
		 com_rtsend();

       }
      else
       {  
		  //_MSGTable(863);
		  //if   ((result  =   ads_getpoint(NULL,MsgBUF/*"\n>>Ei-mark   location [1,P]:"*/,p1)) !=RTNORM)
		  if   ((result  =   GetPoint(NULL,_T("\nEi-Mark 위치"),p1)) !=RTNORM)  
             return;

          ads_polar(p1,0.0,(750 * scf),p2);
          ads_polar(p2,(PI * 1.5),(150 * scf),p2);
          h  =  scf  *  300;

          _tcsncpy(tsd_dir,_T("\0"),2048);  
          _stprintf ( tsd_dir, _T("%s\0"),acpxDataLocation(8));	//	modified by iknow   
          _tcscat (tsd_dir, _T("\\symb\\GCD1903\0"));   
//        sprintf ( tsd_dir, "%s\0",acpxDataLocation());
//        strcat (tsd_dir, "\\libr\\symb\\GCD1903\0");

          com_rtstart(0, 0, 0, (scf * 3), (scf * 3), 0);    
          ads_command(RTSTR, _T("insert"), RTSTR,tsd_dir, RTPOINT, p1,       
			          RTSTR_R,s4,        RTSTR_R,s5,      RTSTR,_T("0.0"), RTNONE);  
		  com_rtsend();

		  setlayer(_T("C22"), TMP);	//	modified by iknow    
//        sprintf(TMP, "%s", setlayer("C22"));

          //ads_printf("\n>> Text <dtext>:");
		  com_rtstart(0, 0, 0, h, 0, 0);    
          ads_command(RTSTR,_T("dtext"), RTPOINT,p2,  
                      RTSTR_R,s4,      RTSTR,_T("0.0"), RTNONE);  
		  com_rtsend();
     }
}


/***************************************************************/
void   IC4_RTN_EXECUTE()
{
      double dl,k_lsc,al;
      ads_point p1,p2,p3,p4,p5,p6,p7;
      int result;
      TCHAR TMP[10]=_T("\0"); 

      set_var_int(_T("ORTHOMODE"),1); 

      k_lsc     = cu_ltscl.resval.rreal;

      //_MSGTable(780);
	  //if  ((result  =  ads_getpoint(NULL,MsgBUF/*"\n>>Start  point  [1,P]:"*/,p1)) !=RTNORM)
	  if  ((result  =  GetPoint(NULL,_T("\n시작점: "),p1)) !=RTNORM) 
          return;
      //_MSGTable(342);
	  //if   ((result   =   ads_getpoint(p1,MsgBUF/*"\n>>End  point   [2,P]:"*/,p2)) !=RTNORM)
	  if   ((result   =   GetPoint(p1,_T("\n다음점: "),p2)) !=RTNORM) 
          return;
     dl  =   ads_distance   (p1,p2);
     al  =   ads_angle      (p1,p2);
     ads_polar   (p1, al, (dl/2),p3);
     ads_polar   (p3, (DTR(180)+al), k_lsc,p4);
     ads_polar   (p3, (DTR(270)+al), (k_lsc * 2.5),p5);
     ads_polar   (p3, (DTR(90)+al), (k_lsc * 2.5),p6);
     ads_polar   (p3, al,  k_lsc,p7);

	 setlayer(_T("C22"), TMP);	//	modified by iknow    
//   sprintf(TMP, "%s", setlayer("C22"));

     ads_command(RTSTR,_T("pline"), RTPOINT,p1,RTPOINT,p4, 
                                RTPOINT,p5,RTPOINT,p6,
                                RTPOINT,p7,RTPOINT,p2,
                                RTSTR,_T(""),RTNONE); 
}
/***************************************************************/
void   IC5_RTN_EXECUTE()
{
      double dl,k_lsc,al;
      ads_point p1,p2,p3,p4,p5,p6,p7,p8,p9,p10;
      int result ,i;
	  Adesk::Int32 ww=0;
      ads_name  ss1,ss2;
      TCHAR TMP[10]=_T("\0"); 

      set_var_int(_T("ORTHOMODE"),1); 

      k_lsc     = cu_ltscl.resval.rreal;

      //_MSGTable(780);
	  //if  ((result  =  ads_getpoint(NULL,MsgBUF/*"\n>>Start  point  [1,P]:"*/,p1))  !=RTNORM)
	  if  ((result  =  GetPoint(NULL,_T("\n시작점: "),p1))  !=RTNORM) 
          return;
      //_MSGTable(342);
	  //if   ((result   =   ads_getpoint(p1,MsgBUF/*"\n>>End  point   [2,P]:"*/,p2)) !=RTNORM)
	  if ((result = GetPoint(p1,_T("\n끝점: "),p2)) !=RTNORM)  
          return;
     dl  =   ads_distance   (p1,p2);
     al  =   ads_angle      (p1,p2);
     ads_polar   (p1, al, (dl/2),p3);
     ads_polar   (p3, (DTR(180)+al), k_lsc,p4);
     ads_polar   (p3, (DTR(270)+al), (k_lsc * 2.5),p5);
     ads_polar   (p3, (DTR(90)+al), (k_lsc * 2.5),p6);
     ads_polar   (p3, al,  k_lsc,p7);
     ads_polar   (p3, (DTR(270)+al), k_lsc,p8);
     ads_polar   (p8, al, (k_lsc * 0.4),p9);

	 setlayer(_T("C22"), TMP);	//	modified by iknow 
//   sprintf(TMP, "%s", setlayer("C22"));

     ads_command(RTSTR,_T("pline"), RTPOINT,p1,RTPOINT,p4, 
                                RTPOINT,p5,RTPOINT,p6,
                                RTPOINT,p7,RTPOINT,p2,
                                RTSTR,_T(""),RTNONE); 

     ads_polar(p3, (DTR(90)+al), (k_lsc ),p10);
     ads_command(RTSTR,_T("copy"),  RTSTR,_T("L"),RTSTR,_T(""),RTPOINT,p3,RTPOINT,p10, 
                                RTNONE);
     ads_command(RTSTR,_T("move"),  RTSTR,_T("P"),RTSTR,_T(""),RTPOINT,p3,RTPOINT,p9, 
                                RTNONE);

     ads_ssget( _T("C"),p1,p2,NULL,ss1); 
     ads_sslength(ss1, &ww);
     for ( i = 0; i < ww; i++)
        {
            ads_ssname(ss1,i,ss2);
            ads_redraw(ss2,1);
        }
     ads_ssfree(ss1);
}
/***************************************************************/
void   IC6_RTN_EXECUTE()
{
      struct   resbuf *ret,  *tmp;	  //*asso,
      double  k_lsc,scf,hi,wi,rang=0 ,dang,ang ;
      ads_point p1,p2,p3,p4,p5,p6,p7,p10,p11,p12,p13,p21,p22,
                p31,p33,p32,p34;
      int result, TT,TTT;
      TCHAR  CST[20],CCST[20],prompt[80],NO1[10], TMP[10]=_T("\0"); 
      ads_name  Ename;

      k_lsc     = cu_ltscl.resval.rreal;
      scf       = k_lsc  /  100;

      //_MSGTable(864);
	  //if  ((result  =   ads_getpoint(NULL,MsgBUF/*"\n>>Pick  room  box    location [1,P]<middle>:"*/,p1)) !=RTNORM)
	  if  ((result  =   GetPoint(NULL,_T("\n실명 박스 위치: "),p1)) !=RTNORM)  
          return;
      dang  =  RTD(rang);
      ads_rtos(dang,2,0,NO1);
      //sprintf(prompt,"\n>>Angle [1.P]<%s>",NO1);
	  _stprintf(prompt,_T("\n각도 <%s>: "),NO1); 
	  result = GetAngle(p1, prompt, &ang);
	  if (result != RTCAN && result != RTNORM) {
		  result = RTNORM;
		  ang = _tstof(NO1); 
	  }
      if (result != RTNORM) return;
      //if ((result = ads_getangle(p1,prompt,&ang)) == RTNORM)
      rang   =   ang  ;

      dang =    RTD(rang);

      set_var_int(_T("OSMODE"),0); 

     _tcscpy( CST, cu_ost.resval.rstring); 

    TT  =  TRUE;
  while(TT)
   {
     _tcscpy( CST, cu_ost.resval.rstring); 
     //_MSGTable(865);
	 //sprintf(prompt,MsgBUF/*"\n>> Text Style Name<%s>:"*/,CST);
//-- by iknow... 2003.06.11 --//
	 _stprintf(prompt,_T("\n문자 유형 <%s>: "),CST); 
//	 sprintf(prompt,"\n문자 <%s>: ",CST);
     _tcsncpy(CCST, _T("\0"),20); 
     if (ads_getstring(0,prompt,CCST) != RTNORM) return;
     if (_tcslen(CCST) == 0)   _tcscpy(CCST,CST); 
     _tcscpy (CST,    CCST); 
     _tcsupr(CST); 

     {//--------- R14 BY HAN
     int i;
     StyleSearch();

     for(i = 0;i < DMA_TableLen;i++){
        if (_tcsicmp(CST, STYArray[i].StyleName)==0) {   
			TTT  =   FALSE;
            TT   =   FALSE;
		}
     }
     }//--------- R14 BY HAN

     if ( TTT  == TRUE ) {
        // _MSGTable(866);
	    //ads_printf (MsgBUF/*"It,s not exist"*/);
		ads_printf(_T("\n<*ERROR*> 문자 유형이 존재하지 않습니다.")); 
	    }
   }

     ads_polar(p1, ((PI * 0.5)+ rang),(scf*200),p11);

     //_MSGTable(867);
	 //sprintf(prompt,MsgBUF/*"\n>> Room Name:"*/);
	 _stprintf(prompt,_T("\n실명: ")); 
     if (ads_getstring(1,prompt,CCST) != RTNORM) return;

	 if (_tcslen(CCST) == 0) return;
	 setlayer(_T("C17"), TMP);	//	modified by iknow  
//	 sprintf(TMP, "%s", setlayer("C17"));

	 if (!VarSetString(_T("TEXTSTYLE"), CST)) {	//-- by iknow... 2003.06.11 --// 문자 유형 없을때 에러방지  
		 _tcscpy(CST, _T("STANDARD"));  
	 }

	 com_rtstart(0, 0, 0, (scf*300), dang, 0);
     ads_command(RTSTR,_T("text"), RTSTR,_T("S"),RTSTR,CST,RTSTR,_T("m"),RTPOINT,p11, 
                 RTSTR_R,s4, RTSTR_R,s5, RTSTR ,CCST,RTNONE);
	 com_rtsend();

    ads_entlast(Ename);
    ret  =  ads_entget(Ename);
    tmp  =  assoc(ret,10);
    Cpoint(p21,tmp->resval.rpoint);

    ads_polar(p11,rang,1,p31);
    ads_polar(p21,(rang+(PI*0.5)) ,1,p32);

    ads_inters(p11,p31,p21,p32,0,p22);
    hi =  ads_distance(p11,p22);
    if (hi > (scf * 750 ))
       hi = ((scf * 150) + hi);
       else hi = (scf * 900);

    ads_polar(p1,(rang+ (PI * 1.5)), (scf * 450),p2);
    ads_polar(p2,(rang+ PI), hi,p2);
    ads_polar(p2,rang, (hi * 2),p3);
    ads_polar(p3,(rang+ (PI * 0.5)), (scf * 900),p4);
    ads_polar(p2,(rang+ (PI * 0.5)), (scf * 900),p5);
    ads_polar(p2,rang,(scf * 900) ,p6);
    ads_polar(p2,(rang+ (PI * 0.5)), (scf * 400),p7);
    ads_polar(p2,(rang+ (PI * 0.5)), (scf * 200),p10);
    ads_polar(p10,rang,(scf * 450),p12);
    wi  =  ((hi * 2) - (900 * scf)) / 2;
    ads_polar(p3,(rang+ (PI * 0.5)), (scf * 200),p10);
    ads_polar(p10,(rang+ PI), wi,p13);

	setlayer(_T("C22"), TMP);	//	modified by iknow    
//  sprintf(TMP, "%s", setlayer("C22"));

    ads_command(RTSTR,_T("pline"),RTPOINT,p2,RTSTR,_T("w"),RTSTR,_T("0"),RTSTR,_T("0"), 
                RTPOINT,p3,RTPOINT,p4,RTPOINT,p4,RTPOINT,p5,RTSTR,_T("c"),RTNONE); 
    ads_polar(p6,(rang+ (PI * 0.5)), (scf * 400),p33);
    ads_command(RTSTR,_T("line"),RTPOINT,p6,RTPOINT,p33,RTSTR,_T(""),RTNONE); 
    ads_polar(p7,rang, (hi * 2),p34); 
    ads_command(RTSTR,_T("line"),RTPOINT,p7,RTPOINT,p34,RTSTR,_T(""),RTNONE); 
	setlayer(_T("C17"), TMP);	//	modified by iknow     
//  sprintf(TMP, "%s", setlayer("C17"));

    //_MSGTable(868);
	//sprintf(prompt,MsgBUF/*"\n>> Room  Number:"*/);
	_stprintf(prompt,_T("\n실 번호: "));  
    if (ads_getstring(1,prompt,CCST) != RTNORM) return;

	com_rtstart(0, 0, 0, scf*200, dang, 0);
    ads_command(RTSTR,_T("text"),RTSTR,_T("m"),RTPOINT,p12, 
                RTSTR_R,s4,  RTSTR_R,s5, RTSTR ,CCST,RTNONE);
	com_rtsend();


    //_MSGTable(869);
	//sprintf(prompt,MsgBUF/*"\n>> Ceiling Height<mm>:"*/);
	_stprintf(prompt,_T("\nCeiling 높이: "));  
    if (ads_getstring(1,prompt,CCST) != RTNORM) return;

    com_rtstart(0, 0, 0, scf*200, dang, 0);
    ads_command(RTSTR,_T("text"), RTSTR,_T("m"), RTPOINT,p13, 
                RTSTR_R,s4,     RTSTR_R,s5,  RTSTR ,CCST, RTNONE);
	com_rtsend();

      set_var_int(_T("OSMODE"),0); 
}
/***************************************************************/
void   IC7_RTN_EXECUTE()
{
      struct   resbuf *ret, *tmp;	//*asso, 
      double  k_lsc,scf,hi,rang=0 ,dang,ang ;
      ads_point p1,p2,p3,p4,pt1,pt2,pt3,
                p31,p32;
      int result, TT,TTT;
      TCHAR  CST[20],CCST[20],prompt[80],NO1[10], TMP[10]=_T("\0"); 
      ads_name  Ename;

      k_lsc     = cu_ltscl.resval.rreal;
      scf       = k_lsc  /  100;

      //_MSGTable(864);
	  //if  ((result  =  ads_getpoint(NULL,MsgBUF/*"\n>>  Pick  room box    location [1,P]<middle>:"*/,pt1)) !=RTNORM)
	  if  ((result  =  GetPoint(NULL,_T("\n실명 박스 위치: "),pt1)) !=RTNORM) 
          return;
      dang  =  RTD(rang);
      ads_rtos(dang,2,0,NO1);
      
	  //_MSGTable(870);
	  //sprintf(prompt,MsgBUF/*"\n>> Angle first point [1,P]<%s>"*/,NO1);
	  _stprintf(prompt,_T("\n각도 시작점 <%s>: "),NO1); 
	  result = GetAngle(pt1, prompt, &ang);
	  if (result != RTCAN && result != RTNORM) {
		  result = RTNORM;
		  ang = _tstof(NO1); 
	  }
      if (result != RTNORM) return;

      //if ((result = ads_getangle(pt1,prompt,&ang)) == RTNORM)
          rang   =   ang  ;

      dang =    RTD(rang);


     _tcscpy( CST, cu_ost.resval.rstring); 

    TT  =  TRUE;
  while(TT)
   {
     _tcscpy( CST, cu_ost.resval.rstring); 
     //_MSGTable(865);
	 //sprintf(prompt,MsgBUF/*"\n>> Text Style Name <%s>:"*/,CST);
	 _stprintf(prompt,_T("\n문자 유형 <%s>: "),CST); 
     _tcsncpy(CCST, _T("\0"),20); 
	 if (ads_getstring(0,prompt,CCST) != RTNORM) return;
     if (_tcslen(CCST) == 0)   _tcscpy(CCST,CST); 
     _tcscpy (CST,    CCST); 
     _tcsupr(CST); 

     {//--------- R14 BY HAN
     int i;
     StyleSearch();

     for(i = 0;i < DMA_TableLen;i++){
        if (_tcsicmp(CST, STYArray[i].StyleName)==0) 
           { TTT  =   FALSE;
             TT   =   FALSE;}
        }
     }//--------- R14 BY HAN

    if ( TTT  == TRUE ) {
       //_MSGTable(866);
	   //ads_printf (MsgBUF/*"It,s not exist"*/);
	  ads_printf(_T("\n<*ERROR*> 문자 유형이 존재하지 않습니다.")); 
	}
   }
     _tcscpy(CCST,_T("\0")); 
     //_MSGTable(867);
	 //if (ads_getstring(0,MsgBUF/*"\n>> Room Name :"*/,CCST) != RTNORM) 
//-- by iknow... 2003.06.11 --//
	 if (ads_getstring(1,_T("\n실명: "),CCST) != RTNORM) return;  
//	 if (ads_getstring(0,"\n실명: ",CCST) != RTNORM) return;

	 if (_tcslen(CCST) == 0) return;  
	 setlayer(_T("C17"), TMP);	//	modified by iknow 
//	 sprintf(TMP, "%s", setlayer("C17"));

	 if (!VarSetString(_T("TEXTSTYLE"), CST)) {	//-- by iknow... 2003.06.11 --// 문자 유형 없을때 에러방지       
		 _tcscpy(CST, _T("STANDARD")); 
	 }

     com_rtstart(0, 0, 0, scf*350, dang, 0);  
     ads_command(RTSTR,_T("text"), RTSTR,_T("S"),RTSTR,CST,RTSTR,_T("m"),RTPOINT,pt1, 
                 RTSTR_R,s4, RTSTR_R,s5,RTSTR,CCST,RTNONE);
	 com_rtsend();

	setlayer(_T("C22"), TMP);	//	modified by iknow       
//  sprintf(TMP, "%s", setlayer("C22"));
    ads_entlast(Ename);
    ret  =  ads_entget(Ename);
    tmp  =  assoc(ret,10);
    Cpoint(pt2,tmp->resval.rpoint);

    ads_polar(pt1,rang,1,p31);
    ads_polar(pt2,(rang+(PI*0.5)) ,1,p32);

    ads_inters(pt1,p31,pt2,p32,0,pt3);
    hi =  ads_distance(pt1,pt3);

    ads_polar(pt1,(rang+ (PI * 1.5)), (scf * 250),p1);
    ads_polar(p1,(rang+ PI ), (hi + (scf * 300)),p1);
    ads_polar(p1,rang, (((scf * 300)+hi) * 2),p2);
    ads_polar(p2,(rang+ (PI * 0.5)),(scf * 500) ,p3);
    ads_polar(p1,(rang+ (PI * 0.5)),(scf * 500) ,p4);

    ads_command(RTSTR,_T("pline"),RTPOINT,p1,RTSTR,_T("w"),RTSTR,_T("0"),RTSTR,_T("0"), 
                RTPOINT,p2,RTPOINT,p3,RTPOINT,p4,RTSTR,_T("c"),RTNONE);  
} 
/***************************************************************/
void   IC8_RTN_EXECUTE()
{
      double  k_lsc,scf,rang=0 ,dang,ang ;
      ads_point pt1,p1,p2,p3,p4,p5;
      int result;
      TCHAR  prompt[80],NO1[10],tmp[30], TMP[10]=_T("\0");  

      k_lsc     = cu_ltscl.resval.rreal;
      scf       = k_lsc  /  100;

      set_var_int(_T("OSMODE"),0);  


      //_MSGTable(864);
	  //if  ((result  =  ads_getpoint(NULL,MsgBUF/*"\n>>  Pick  room box    location [1,P]<lowerleft>:"*/,pt1)) !=RTNORM)
	  if  ((result  =  GetPoint(NULL,_T("\n실명 박스 위치: "),pt1)) !=RTNORM)  
          return;

      dang  =  RTD(rang);
      ads_rtos(dang,2,0,NO1);
      //_MSGTable(870);
	  //sprintf(prompt,MsgBUF/*"\n>> Angle [2,P]<%s>"*/,NO1);
	  _stprintf(prompt,_T("\n각도 <%s>: "),NO1);  
	  result = GetAngle(pt1, prompt, &ang);
	  if (result != RTCAN && result != RTNORM) {
		  result = RTNORM;
		  ang = _tstof(NO1); 
	  }
      if (result != RTNORM) return;
      //if ((result = ads_getangle(pt1,prompt,&ang)) == RTNORM)
       rang   =   ang  ;

      dang =    RTD(rang);

     ads_polar   (pt1, rang ,(scf * 2600), p1);
     ads_polar   (p1, (rang + (PI * 0.5)),(scf * 1850),p1);
     ads_polar   (pt1, rang, (scf * 1300),p5);
     ads_polar   (p5, (rang + (PI * 0.5)), (scf * 70), p5);
     ads_polar   (p5, (rang + (PI * 0.5)), (scf * 1200), p2);
     ads_polar   (p5, (rang + (PI * 0.5)), (scf * 800), p3);
     ads_polar   (p5, (rang + (PI * 0.5)), (scf * 400), p4);

      set_var_int(_T("OSMODE"),0); 
	 setlayer(_T("C22"), TMP);	//	modified by iknow   
//   sprintf(TMP, "%s", setlayer("C22"));

     _tcsncpy(tsd_dir,_T("\0"),2048); 
     _stprintf ( tsd_dir, _T("%s\0"),acpxDataLocation(8));	//	modified by iknow     
     _tcscat (tsd_dir, _T("\\symb\\mk-rb3\0")); 
//   sprintf ( tsd_dir, "%s\0",acpxDataLocation());
//   strcat (tsd_dir, "\\libr\\symb\\mk-rb3\0");

	 com_rtstart(0, 0, 0, scf, dang, 0);
     ads_command(RTSTR, _T("insert"), RTSTR, tsd_dir, 
                 RTPOINT, pt1, RTSTR_R,s4, RTSTR,_T(""),RTSTR_R,s5, RTNONE); 
	 com_rtsend();

	 setlayer(_T("C17"), TMP);	//	modified by iknow    
//   sprintf(TMP, "%s", setlayer("C17"));

     //_MSGTable(789);
	 //if (ads_getstring(0,MsgBUF/*"\n>> Text :"*/, tmp) != RTNORM) return;
//-- by iknow... 2003.06.11 --//
	 if (ads_getstring(1,_T("\n문자: "), tmp) != RTNORM) return;  
//	 if (ads_getstring(0,"\n문자: ", tmp) != RTNORM) return;
	 com_rtstart(0, 0, 0, scf*300, dang, 0);
     ads_command(RTSTR, _T("text"), RTSTR,_T("m"),RTPOINT,p1, 
		         RTSTR_R,s4,  RTSTR_R,s5, RTSTR,tmp,RTNONE);
	 com_rtsend();

     //_MSGTable(789);
	 //if (ads_getstring(0,MsgBUF/*"\n>> Text :"*/, tmp) != RTNORM) return;
//-- by iknow... 2003.06.11 --//    
	 if (ads_getstring(1,_T("\n문자: "), tmp) != RTNORM) return;   
//	 if (ads_getstring(0,"\n문자: ", tmp) != RTNORM) return; 
	 com_rtstart(0, 0, 0, scf*280, dang, 0);
     ads_command(RTSTR, _T("text"),RTPOINT,p2,  
		         RTSTR_R,s4,  RTSTR_R,s5,RTSTR,tmp,RTNONE);
	 com_rtsend();

     //_MSGTable(789);
	 //if (ads_getstring(0,MsgBUF/*"\n>> Text :"*/, tmp) != RTNORM) return;
//-- by iknow... 2003.06.11 --//
	 if (ads_getstring(1,_T("\n문자: "), tmp) != RTNORM) return; 
//	 if (ads_getstring(0,"\n문자: ", tmp) != RTNORM) return;
	 com_rtstart(0, 0, 0, scf*280, dang, 0);
     ads_command(RTSTR, _T("text"),RTPOINT,p3, 
		         RTSTR_R,s4,  RTSTR_R,s5,  RTSTR,tmp,RTNONE);
	 com_rtsend();

     //_MSGTable(789);
	 //if (ads_getstring(0,MsgBUF/*"\n>> Text :"*/, tmp) != RTNORM) return;
//-- by iknow... 2003.06.11 --//
	 if (ads_getstring(1,_T("\n문자: "), tmp) != RTNORM) return; 
//	 if (ads_getstring(0,"\n문자: ", tmp) != RTNORM) return;
	 com_rtstart(0, 0, 0, scf*280, dang, 0);
     ads_command(RTSTR, _T("text"),RTPOINT,p4, 
		         RTSTR_R,s4,  RTSTR_R,s5, RTSTR,tmp,RTNONE);
	 com_rtsend();

     //_MSGTable(789);
	 //if (ads_getstring(0,MsgBUF/*"\n>> Text :"*/, tmp) != RTNORM) return;
//-- by iknow... 2003.06.11 --//
	 if (ads_getstring(1,_T("\n문자: "), tmp) != RTNORM) return; 
//	 if (ads_getstring(0,"\n문자: ", tmp) != RTNORM) return;
	 com_rtstart(0, 0, 0, scf*280, dang, 0);
     ads_command(RTSTR, _T("text"),  RTPOINT,p5, 
		         RTSTR_R,s4,  RTSTR_R,s5,  RTSTR,tmp,RTNONE);
	 com_rtsend();
}
/***************************************************************/
void   IC9_RTN_EXECUTE()
{
      double  k_lsc,scf,ang,ang1 ;
      ads_point pt1,pt2,pt3,pt4, pt5, pt6;
      TCHAR  CCST[20],prompt[80], TMP[10]=_T("\0"); 
      int  result;

      k_lsc     = cu_ltscl.resval.rreal;
      scf       = k_lsc  /  50;

      //_MSGTable(430);
	  //if  ((result  =  ads_getpoint(NULL,MsgBUF/*"\n>>First point  [1,P]:"*/,pt1))!=RTNORM)
	  if  ((result  =  GetPoint(NULL,_T("\n첫번째 점: "),pt1))!=RTNORM) 
          return;
      //_MSGTable(678);
	  //if  ((result  =  ads_getpoint(pt1,MsgBUF/*"\n>>Second point  [2,P]:"*/,pt2))!=RTNORM)
	  if  ((result  =  GetPoint(pt1,_T("\n두번째 점: "),pt2))!=RTNORM) 
          return;
      //_MSGTable(871);
	  //if  ((result  =  ads_getpoint(pt2,MsgBUF/*"\n>>Third  point  [3,P]:"*/,pt3))!=RTNORM)
	  if  ((result  =  GetPoint(pt2,_T("\n세번째 점: "),pt3))!=RTNORM) 
          return;

	  // Eun code start ----------- 96.6.23
		//ads_polar(pt2,  ads_angle(pt1, pt2), ads_distance(pt1, pt2)/3,pt5);
		ads_polar(pt1,  ads_angle(pt1, pt2), ads_distance(pt1, pt3)/2,pt5);
		ads_polar(pt5,  ads_angle(pt1, pt2)-DTR(90), k_lsc * 3,pt5);

		//ads_polar(pt2,  ads_angle(pt1, pt2), ads_distance(pt1, pt2)/3,pt6);
		ads_polar(pt5,  ads_angle(pt1, pt2)+DTR(90), k_lsc * 6,pt6);
	  // Eun code end ----------- 96.6.23

		ang   =   ads_angle (pt2,pt3);
      ang1   =   RTD(ads_angle (pt3,pt2));
      ads_polar(pt3,  ang, (scf * 600),pt4);
	 setlayer(_T("C22"), TMP);	//	modified by iknow 
//   sprintf(TMP, "%s", setlayer("C22"));
     ads_command(RTSTR,_T("pline"),RTPOINT,pt1,RTSTR,_T("w"),RTSTR,_T("0"),RTSTR,_T("0"), 
                 RTPOINT,pt2,RTPOINT,pt3,RTSTR,_T(""),RTNONE);

     _tcsncpy(tsd_dir,_T("\0"),2048);  
     _stprintf ( tsd_dir, _T("%s\0"),acpxDataLocation(8));	//	modified by iknow   
     _tcscat (tsd_dir, _T("\\symb\\mk-ref\0")); 
//   sprintf ( tsd_dir, "%s\0",acpxDataLocation());
//   strcat (tsd_dir, "\\libr\\symb\\mk-ref\0");
	 
	  com_rtstart(0, 0, 0, scf, ang1, 0);
      ads_command(RTSTR, _T("insert"), RTSTR, tsd_dir,  
                  RTPOINT, pt4,    RTSTR_R,s4,   RTSTR,_T(""),  RTSTR_R,s5, RTNONE); 
	  com_rtsend();

      ads_polar(pt4,  DTR(RTD(ang) + 90) , (scf * 250),pt1);
      ads_polar(pt4,  DTR(RTD(ang) - 90) , (scf * 250),pt2);
      ads_polar(pt2,  ang , (scf * 250),pt3);
	  ads_polar(pt2, ang + DTR(180), (scf * 250), pt4);
      //ads_polar(pt2,  DTR(RTD(ang) - 180), (scf * 250),pt4);

	 setlayer(_T("C17"), TMP);	//	modified by iknow   
//   sprintf(TMP, "%s", setlayer("C17"));
     
	 //_MSGTable(872);
	 //ads_printf(MsgBUF/*"\n>> Enter dwg. number :"*/);
	 ads_printf(_T("\n도면 번호: ")); 

    //_MSGTable(789);
	//sprintf(prompt,MsgBUF/*"\n>> Text :"*/);
	 _stprintf(prompt,_T("\n문자: ")); 
    if (ads_getstring(1,prompt,CCST) != RTNORM) return;

	com_rtstart(0, 0, 0, scf*250, ang1, 0);
    ads_command(RTSTR,_T("text"),RTSTR,_T("m"),RTPOINT,pt1, 
                RTSTR_R,s4,  RTSTR_R,s5,   RTSTR ,CCST,RTNONE);
    com_rtsend();

    //_MSGTable(789);
	//sprintf(prompt,MsgBUF/*"\n>> Text :"*/);
	_stprintf(prompt,_T("\n문자: ")); 
    if (ads_getstring(1,prompt,CCST) != RTNORM) return;

    com_rtstart(0, 0, 0, scf*250, ang1, 0);
    ads_command(RTSTR,_T("text"),RTSTR,_T("m"),RTPOINT,pt3, 
                RTSTR_R,s4,  RTSTR_R,s5,RTSTR ,CCST,RTNONE);
	com_rtsend();

    //_MSGTable(789);
	//sprintf(prompt,MsgBUF/*"\n>> Text :"*/);
	_stprintf(prompt,_T("\n문자: ")); 
    if (ads_getstring(1,prompt,CCST) != RTNORM) return;

    com_rtstart(0, 0, 0, scf*250, ang1, 0);
    ads_command(RTSTR,_T("text"),RTSTR,_T("m"),RTPOINT,pt4, 
               RTSTR_R,s4,  RTSTR_R,s5,RTSTR ,CCST,RTNONE);
	com_rtsend();

	  // Eun code start ----------- 96.6.23
    // drawing name
    {
		//sprintf(prompt,"\n>> Drawing name :");
		_stprintf(prompt,_T("\n도면명: ")); 
		if (ads_getstring(1,prompt,CCST) != RTNORM) return;
		com_rtstart(0, 0, 0, (scf*250) * 2.5, ang1, 0);
		ads_command(RTSTR,_T("text"),RTSTR,_T("BC"),RTPOINT,pt5, 
				   RTSTR_R,s4,  RTSTR_R,s5,RTSTR ,CCST,RTNONE);
		com_rtsend();
	}
	  // Eun code end ----------- 96.6.23

		  // Eun code start ----------- 96.7.1
    // SCALE
    {
		//sprintf(prompt,"\n>> Drawing Scale : ");
		_stprintf(prompt,_T("\n도면 축척: "));
		if (ads_getstring(1,prompt,CCST) != RTNORM) return;
		com_rtstart(0, 0, 0, (scf*250) * 1.3, ang1, 0); 
		ads_command(RTSTR,_T("text"),RTSTR,_T("TL"),RTPOINT,pt6, 			//RTSTR,"f",         
				   RTSTR_R,s4,  RTSTR_R,s5,RTSTR ,CCST,RTNONE);
		com_rtsend();
	}
	  // Eun code end ----------- 96.7.1
}
/***************************************************************/
void   IC10_RTN_EXECUTE()
{
      double  k_lsc,scf,ang,tang,ang1,ang2 ;
      ads_point pt1,pt2,pt3,pt4,tp1,tp2,tp3,tp4,p31,p32, pt5;
      int result;
      TCHAR  CST[20],CCST[20],CST3[20],CST4[20],prompt[80]; 
      TCHAR  tsd_dir1[255]=_T("\0"),tsd_dir2[255]=_T("\0"),tsd_dir3[255]=_T("\0"), TMP[255]=_T("\0"); 

      k_lsc     = cu_ltscl.resval.rreal;
      scf       = k_lsc  /  100;

      //_MSGTable(873);
	  //if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Head-mark location [1,P]:"*/,pt1)) !=RTNORM)
	  if((result = GetPoint(NULL,_T("\nHead-Mark 위치: "),pt1)) !=RTNORM) 
          return;
      //_MSGTable(874);
	  //if((result = ads_getpoint(pt1,MsgBUF/*"\n>>First trim point [N,P1]:"*/,pt2)) !=RTNORM)
	  if((result = GetPoint(pt1,_T("\n절단 첫번째 점: "),pt2)) !=RTNORM) 
          return;
      ang1  =  ads_angle(pt1,pt2);

	  com_rtstart(0, 0, 0, RTD(ang1), 0, 0);
     ads_command(RTSTR, _T("snap"), RTSTR,_T("r"),RTSTR,_T(""),RTSTR_R,s4,RTNONE); 
	 com_rtsend();

     ads_command(RTSTR, _T("ortho"), RTSTR,_T("on"),RTNONE); 
     //_MSGTable(875);
	 //if((result = ads_getpoint(pt2,MsgBUF/*"\n>>Second trim point [N,P2]:"*/,pt3)) !=RTNORM)
	 if((result = GetPoint(pt2,_T("\n절단 두번째 점: "),pt3)) !=RTNORM)
          return;
     //_MSGTable(876);
	 //if((result = ads_getpoint(pt3,MsgBUF/*"\n>>Foot-marklocation [N,P3]:"*/,pt4)) !=RTNORM)
	 if((result = GetPoint(pt3,_T("\nFoot-Mark 위치: "),pt4)) !=RTNORM)   
          return;
      //_MSGTable(877);
	  //sprintf(prompt,MsgBUF/*"\n>>View direction [N,P4]"*/);
	 _stprintf(prompt,_T("\nView 방향: "));  
      //if ((result = ads_getangle(pt4,prompt,&ang)) == RTNORM)
      if ((result = GetAngle(pt4, prompt, &ang)) != RTNORM)
	  {
		return;
	  }

	  // Eun code start ----------- 96.6.23

  		ads_polar(pt3,  ads_angle(pt3, pt4), ads_distance(pt3, pt4)/2,pt5);
		ads_polar(pt5,  ads_angle(pt3, pt4)+DTR(90), k_lsc * 3,pt5);
	  // Eun code end ----------- 96.6.23


      ang2 =    RTD(ang1);

	 setlayer(_T("C22"), TMP);	//	modified by iknow 
//   sprintf(TMP, "%s", setlayer("C22"));

//   sprintf (tsd_dir1, "%s\0",acpxDataLocation());	//modified by iknow
//   sprintf (tsd_dir2, "%s\0",acpxDataLocation());
//   sprintf (tsd_dir3, "%s\0",acpxDataLocation());
     _stprintf (tsd_dir1, _T("%s\0"),acpxDataLocation(8)); 
     _stprintf (tsd_dir2, _T("%s\0"),acpxDataLocation(8)); 
     _stprintf (tsd_dir3, _T("%s\0"),acpxDataLocation(8)); 
     _tcscat (tsd_dir1, _T("\\symb\\mk-sech1\0")); 
     _tcscat (tsd_dir2, _T("\\symb\\mk-sech2\0")); 
     _tcscat (tsd_dir3, _T("\\symb\\mk-secf\0")); 

     ads_polar   (pt3, ang1 ,(scf * 100), p31);
     ads_polar   (pt3, ang1 ,(scf * 250), p32);
     ads_command(RTSTR,_T("line"),RTPOINT,pt3,RTPOINT,p31,RTSTR,_T(""),RTNONE); 
     ads_command(RTSTR,_T("line"),RTPOINT,p32,RTPOINT,pt4,RTSTR,_T(""),RTNONE); 

	 com_rtstart(0, 0, 0, scf, ang2+90, 0);
     ads_command(RTSTR, _T("insert"), RTSTR, tsd_dir1, 
                 RTPOINT, pt1,    RTSTR_R,s4, RTSTR,_T(""),RTSTR_R,s5,RTNONE); 
	 com_rtsend();

     com_rtstart(0, 0, 0, scf, ang2, 0);
     ads_command(RTSTR, _T("insert"), RTSTR, tsd_dir2, 
                 RTPOINT, pt1,RTSTR_R,s4, RTSTR,_T(""),RTSTR_R,s5,RTNONE); 
	 com_rtsend();

           ads_polar   (pt1, DTR(ang2+90),(scf * 250), tp1);
           ads_polar   (pt1, DTR(ang2-90),(scf * 250), tp2);
           ads_polar   (tp2, DTR(ang2+180),(scf * 250), tp3);
           ads_polar   (tp2, DTR(ang2),(scf * 250), tp4);
           tang = RTD(ang1);

     com_rtstart(0, 0, 0, scf, ang2+90, 0); 
     ads_command(RTSTR, _T("insert"), RTSTR, tsd_dir3, 
                 RTPOINT, pt4,    RTSTR_R,s4,  RTSTR,_T(""), RTSTR_R,s5,RTNONE); 
	 com_rtsend();

     //_MSGTable(878);
	 //sprintf(prompt,MsgBUF/*"\n>> Dwg.number<1>:"*/);
	 _stprintf(prompt,_T("\n도면 번호 <1>: ")); 
     _tcsncpy(CCST, _T("\0"),20); 
     if (ads_getstring(0,prompt,CCST) != RTNORM) return;
     if (_tcslen(CCST) == 0)   _tcscpy(CCST,_T("1")); 

     //_MSGTable(879);
	 //sprintf(prompt,MsgBUF/*"\n>> Dwg.index<a-00>:"*/);
	 _stprintf(prompt,_T("\n도면 인덱스 <A-00>: ")); 
     _tcsncpy(CST, _T("\0"),20); 
     _tcsncpy(CST3, _T("\0"),20); 
     _tcsncpy(CST4, _T("\0"),20); 
     if (ads_getstring(0,prompt,CST) != RTNORM) return;
     if (_tcslen(CST) == 0) 
      {  _tcscpy(CST3,_T("A")); 
         _tcscpy(CST4,_T("00")); 
      }
     else
      {  _tcsncpy(CST3,CST,1); 
         _tcsncpy(CST4,CST+2,2); 
      }
	setlayer(_T("C17"), TMP);	//	modified by iknow       
//  sprintf(TMP, "%s", setlayer("C17"));

	com_rtstart(0, 0, 0, (scf*200), tang, 0);
    ads_command(RTSTR,_T("text"),RTSTR,_T("m"),RTPOINT,tp1, 
                RTSTR_R,s4,  RTSTR_R,s5, RTSTR ,CCST,RTNONE);
	com_rtsend();

	com_rtstart(0, 0, 0, tang, 0, 0);
    ads_command(RTSTR,_T("text"), RTSTR,_T("m"),  RTPOINT,tp3, 
                RTSTR,_T(""),     RTSTR_R,s4, RTSTR,CST3,  RTNONE);  
	com_rtsend();

	com_rtstart(0, 0, 0, tang, 0, 0);
    ads_command(RTSTR,_T("text"),RTSTR,_T("m"),RTPOINT,tp4, 
                RTSTR,_T(""), RTSTR_R,s4,RTSTR ,CST4,RTNONE); 
	com_rtsend();

     ads_command(RTSTR, _T("ortho"), RTSTR,_T("off"),RTNONE); 

	 // Eun code start ----------- 96.6.23
    // drawing name
    {
		//sprintf(prompt,"\n>> drawing name :");
		_stprintf(prompt,_T("\n도면명: ")); 
		if (ads_getstring(1,prompt,CCST) != RTNORM) return;
		com_rtstart(0, 0, 0, scf*250, ang1, 0);
		ads_command(RTSTR,_T("text"),RTSTR,_T("m"),RTPOINT,pt5, 
				   RTSTR_R,s4,  RTSTR_R,s5,RTSTR ,CCST,RTNONE);
		com_rtsend();
	}
	  // Eun code end ----------- 96.6.23
}
/***************************************************************/
void   IC11_RTN_EXECUTE()
{
      double  k_lsc,scf,ang,dis ;
      ads_point pt1,pt2,pt3,pt4;
      TCHAR  CCST[20],prompt[80], TMP[10]=_T("\0");  
      int   result;
      k_lsc     = cu_ltscl.resval.rreal;
      scf       = k_lsc  /  100;

      //_MSGTable(780);
	  //if  ((result  =  ads_getpoint(NULL,MsgBUF/*"\n>>Start point  [1,P]:"*/,pt1)) !=RTNORM)
	  if  ((result  =  GetPoint(NULL,_T("\n시작점: "),pt1)) !=RTNORM) 
          return;
      //_MSGTable(342);
	  //if  ((result   =  ads_getpoint(pt1,MsgBUF/*"\n>>End   point  [2,P]:"*/,pt2)) !=RTNORM)
	  if  ((result   =  GetPoint(pt1,_T("\n끝점: "),pt2)) !=RTNORM)   
          return; 
      ang  =  ads_angle( pt1,pt2);
      dis  =  ads_distance( pt1,pt2);

     ads_polar   (pt2, (ang +( PI * ( 8.0 / 9.0))) ,(scf * 300), pt3);
     ads_polar   (pt1, ang, (dis/2), pt4);
     ads_polar   (pt4, (ang + (PI * 0.5)), (scf * 50), pt4);

      ang =    RTD(ang);

	 setlayer(_T("C22"), TMP);	//	modified by iknow    
//   sprintf(TMP, "%s", setlayer("C22"));

     ads_command(RTSTR,_T("pline"),RTPOINT,pt1,RTSTR,_T("w"),RTSTR,_T("0"),RTSTR,_T("0"), 
                 RTPOINT,pt2,RTPOINT,pt3,RTSTR,_T(""),RTNONE); 
	 setlayer(_T("C17"), TMP);	//	modified by iknow  
//   sprintf(TMP, "%s", setlayer("C17"));

     //_MSGTable(789);
	 //sprintf(prompt,MsgBUF/*"\n>> Text :"*/);
	 _stprintf(prompt,_T("\n문자: "));  
     _tcsncpy(CCST, _T("\0"),20);  
     if (ads_getstring(1,prompt,CCST) != RTNORM) return;

	 com_rtstart(0, 0, 0, scf*250, ang, 0);
    ads_command(RTSTR,_T("text"), RTSTR,_T("c"), RTPOINT,pt4,  
                RTSTR_R,s4,     RTSTR_R,s5,  RTSTR,CCST,  RTNONE);
	com_rtsend();
}
/***************************************************************/
void   IC12_RTN_EXECUTE()
{
      double  k_lsc,scf,ang,ang1,dist1,dist2,rate ;
      ads_point pt1,pt2,pt3,pt4,pt5,pt6,p31;
      TCHAR  NO1[10], TMP[10]=_T("\0");  
      int result;

      k_lsc     = cu_ltscl.resval.rreal;
      scf       = k_lsc  /  100.0;

     ads_command(RTSTR, _T("ortho"), RTSTR,_T("off"),RTNONE);  
     //_MSGTable(780);
	 //if  ((result  =  ads_getpoint(NULL,MsgBUF/*"\n>>Start point  [1,P]:"*/,pt1)) !=RTNORM)
	 if  ((result  =  GetPoint(NULL,_T("\n첫번째 점: "),pt1)) !=RTNORM) 
          return;
     //_MSGTable(342);
	 //if  ((result   =  ads_getpoint(pt1,MsgBUF/*"\n>>End   point  [2,P]:"*/,pt2)) !=RTNORM)
	 if  ((result   =  GetPoint(pt1,_T("\n두번째 점: "),pt2)) !=RTNORM) 
          return;
     ads_command(RTSTR, _T("ortho"), RTSTR,_T("on"),RTNONE);  
     //_MSGTable(871);
	 //if  ((result  =  ads_getpoint(pt2,MsgBUF/*"\n>>Third  point  [3,P]:"*/,pt3)) !=RTNORM)
	 if  ((result  =  GetPoint(pt2,_T("\n세번째 점: "),pt3)) !=RTNORM) 
          return;
      ang  =  ads_angle( pt2,pt3);
      ads_polar(pt3, ((PI * 1.5) +ang),1.0, p31) ;
      ads_inters( pt1,pt2,pt3,p31,0,pt4);
      dist1  =  ads_distance( pt2,pt3);
      dist2  =  ads_distance( pt3,pt4);
      rate   =  (dist2 / dist1) ;
      rate   =  rate   *  10;
      ads_rtos(rate,2,1,NO1);

     ads_polar   (pt2, ang, ( dist1 / 2),pt5);
     ads_polar   (pt5, (ang - 1.5708), (scf * 500), pt5);
     ang1  =  ads_angle( pt3,pt4);
     ads_polar   (pt3, ang1,( dist2 / 2),pt6);
     ads_polar   (pt6, ang,( scf * 100),pt6);

	 setlayer(_T("C22"), TMP);	//	modified by iknow   
//   sprintf(TMP, "%s", setlayer("C22"));

     ads_command(RTSTR,_T("pline"),RTPOINT,pt2,RTSTR,_T("w"),RTSTR,_T("0.0"),RTSTR,_T("0.0"),  
                 RTPOINT,pt3,RTPOINT,pt4,RTSTR,_T("c"),RTNONE);  
	 setlayer(_T("C17"), TMP);	//	modified by iknow    
//   sprintf(TMP, "%s", setlayer("C17"));

    com_rtstart(0, 0, 0, scf*250, 0, 0);
    ads_command(RTSTR,_T("text"), RTSTR,_T("c"),   RTPOINT,pt5, 
                RTSTR_R,s4,     RTSTR,_T("0.0"), RTSTR ,_T("10.0"), RTNONE); 
	com_rtsend();

    if ( ang  <  ( PI * 0.5) )
       { ads_command(RTSTR,_T("text"),RTPOINT,pt6, 
                   RTSTR,_T(""),RTSTR,_T(""),RTSTR ,NO1,RTNONE); 
       }
    else
       {ads_command(RTSTR,_T("text"),RTSTR,_T("r"),RTPOINT,pt6, 
                   RTSTR,_T(""),RTSTR,_T(""),RTSTR ,NO1,RTNONE); 
       }
}
/***************************************************************/
void   IC13_RTN_EXECUTE()
{
      TCHAR PATH[_MAX_PATH];	 //*path,        
      double  k_lsc,scf,ang,rang ;
      ads_point pt,p1,p2,p3,p4;
      TCHAR  prompt[80],CST[20], TMP[10]=_T("\0"); 
      int result;

      k_lsc     = cu_ltscl.resval.rreal;
      scf       = k_lsc  /  100.0;

      //_MSGTable(880);
	  //if  ((result  =   ads_getpoint(NULL,MsgBUF/*"\n>>View  mark  location  point [1,P]:"*/,pt)) !=RTNORM)
	  if  ((result  =   GetPoint(NULL,_T("\nView-Mark 위치: "),pt)) !=RTNORM) 
          return;
      //_MSGTable(881);
	  //sprintf(prompt,MsgBUF/*"\n>>View direction [2,P]"*/);
	  _stprintf(prompt,_T("\nView 방향: ")); 
      //if ((result = ads_getangle(pt,prompt,&ang)) == RTNORM)
      if ((result = GetAngle(pt, prompt, &ang)) != RTNORM)
	  {
  		 return;
	  }

      rang   =   ang  ;
      if  (rang   <  0 )  rang   =  0.0;

	 setlayer(_T("C22"), TMP);	//	modified by iknow  
//   sprintf(TMP, "%s", setlayer("C22"));

     _stprintf(PATH, _T("%s"), acpxDataLocation(8));	//	modified by iknow   
     _stprintf(tsd_dir, _T("%s\\symb\\%s\0"), PATH,_T("mk-view") );   
//   sprintf(PATH, "%s", acpxDataLocation());
//   sprintf(tsd_dir, "%s\\libr\\symb\\%s\0", PATH,"mk-view" );

	 com_rtstart(0, 0, 0, scf, ((180/PI)*rang), 0);
     ads_command(RTSTR, _T("insert"), RTSTR, tsd_dir,   
                 RTPOINT, pt, RTSTR_R,s4, RTSTR,_T(""), RTSTR_R,s5, RTNONE); 
     com_rtsend();

     ads_polar   (pt, rang, ( 350 * scf),p1);
     ads_polar   (pt, (rang+(PI * 1.5)), ( 350 * scf),p2);
     ads_polar   (pt, (rang+PI), ( 350 * scf),p3);
     ads_polar   (pt, (rang+(PI * 0.5)), ( 350 * scf),p4);  
	 setlayer(_T("C17"), TMP);	//	modified by iknow
//   sprintf(TMP, "%s", setlayer("C17"));

    //_MSGTable(789);
	//sprintf(prompt,MsgBUF/*"\n>> Text :"*/);
	 _stprintf(prompt,_T("\n문자: "));  
     _tcsncpy(CST, _T("\0"),20);  
     if (ads_getstring(1,prompt,CST) != RTNORM) return;

    com_rtstart(0, 0, 0, (scf*250), (rang*(180/PI)), 0 );
    ads_command(RTSTR,_T("text"), RTSTR,_T("m"), RTPOINT,p1,  
                RTSTR_R,s4,     RTSTR_R,s5,  RTSTR ,CST, RTNONE);
	com_rtsend();

     //_MSGTable(789);
	 //sprintf(prompt,MsgBUF/*"\n>> Text :"*/);
	_stprintf(prompt,_T("\n문자: ")); 
     _tcsncpy(CST, _T("\0"),20); 
     if (ads_getstring(1,prompt,CST) != RTNORM) return;

	 com_rtstart(0, 0, 0, (scf*250), (rang *(180/PI)), 0);
     ads_command(RTSTR,_T("text"),RTSTR,_T("m"),RTPOINT,p2, 
                 RTSTR_R,s4,     RTSTR_R,s5, RTSTR ,CST,RTNONE);
	 com_rtsend();

     //_MSGTable(789);
	 //sprintf(prompt,MsgBUF/*"\n>> Text :"*/);
	 _stprintf(prompt,_T("\n문자: ")); 
     _tcsncpy(CST, _T("\0"),20); 
     if (ads_getstring(1,prompt,CST) != RTNORM) return;

	 com_rtstart(0, 0, 0, (scf*250), ((180/PI)*rang), 0 );
    ads_command(RTSTR,_T("text"),RTSTR,_T("m"), RTPOINT,p3, 
                RTSTR_R,s4,     RTSTR_R,s5, RTSTR ,CST,RTNONE);
	com_rtsend();

     //_MSGTable(789);
	 //sprintf(prompt,MsgBUF/*"\n>> Text :"*/);
	_stprintf(prompt,_T("\n문자: ")); 
     _tcsncpy(CST, _T("\0"),20); 
     if (ads_getstring(1,prompt,CST) != RTNORM) return;

	 com_rtstart(0, 0, 0, (scf*250), ((180/PI)*rang),0 );
    ads_command(RTSTR,_T("text"),RTSTR,_T("m"), RTPOINT,p4,  
                RTSTR_R,s4,     RTSTR_R,s5, RTSTR ,CST,RTNONE);
	com_rtsend();
}
/***************************************************************/
void   IC14_RTN_EXECUTE()
{
      double  k_lsc,scf,ang=0 ;
      ads_point pt;
      TCHAR  prompt[80],CST[80],CCST[80], TMP[10]=_T("\0");  
      int result;

      k_lsc     = cu_ltscl.resval.rreal;
      scf       = k_lsc  /  100.0;

      //_MSGTable(882);
	  //if  ((result  =   ads_getpoint(NULL,MsgBUF/*"\n>>Mark  point  [1,P]:"*/,pt)) !=RTNORM)
	  if  ((result  =   GetPoint(NULL,_T("\nMark  기준점: "),pt)) !=RTNORM)    
          return;
      //_MSGTable(883);
	  //sprintf(prompt,MsgBUF/*"\n>>Mark direction [2,P]<0>:"*/);
	  _stprintf(prompt,_T("\nMark 방향 <0>: ")); 
	  result = GetAngle(pt, prompt, &ang);
	  if (result != RTCAN && result != RTNORM) {
		  result = RTNORM;
		  ang = 0;
	  }
      if (result != RTNORM) return;

     //_MSGTable(884);
	 //sprintf(prompt,MsgBUF/*"\n>> Window number<1>:"*/);
	  _stprintf(prompt,_T("\n창호 번호 <1>: ")); 
     _tcsncpy(CST, _T("\0"),20); 
     if (ads_getstring(1,prompt,CST) != RTNORM) return;

     if (_tcslen(CST) < 1 )  _tcscpy ( CST,_T("1")); 

     //_MSGTable(885);
	 //sprintf(prompt,MsgBUF/*"\n>> Window ttype<aw>:"*/);
	 _stprintf(prompt,_T("\n창호 유형 <AW>: ")); 
     _tcsncpy(CCST, _T("\0"),20); 
     if (ads_getstring(1,prompt,CCST) != RTNORM) return;

     if (_tcslen(CCST) < 1 )  _tcscpy ( CCST,_T("AW")); 

	 setlayer(_T("C22"), TMP);	//	modified by iknow
//   sprintf(TMP, "%s", setlayer("C22"));

     _tcsncpy(tsd_dir,_T("\0"),2048); 
     _stprintf ( tsd_dir, _T("%s\0"),acpxDataLocation(8));	//	modified by iknow   
     _tcscat (tsd_dir, _T("\\symb\\windex\0")); 
//   sprintf ( tsd_dir, "%s\0",acpxDataLocation());
//   strcat (tsd_dir, "\\libr\\symb\\windex\0");
     
	 com_rtstart(0, 0, 0, scf, RTD(ang),0 );
     ads_command(RTSTR, _T("insert"), RTSTR, tsd_dir,RTPOINT, pt,RTSTR_R,s4, 
                 RTSTR,_T(""),RTSTR_R,s5, RTSTR,CST,RTSTR,CCST,RTNONE); 
	 com_rtsend();
}
/***************************************************************/
void   IC15_RTN_EXECUTE()
{
      //struct   resbuf *ret, *asso;
      double  k_lsc,scf ;			
      ads_point p1,p2;
      int result, TT,TTT,th=0;
      TCHAR  CST[32],CCST[32],prompt[80],NO1[10], TMP[10]=_T("\0"); 

      //_MSGTable(886);
	  //if   ((result   =   ads_getpoint(NULL,MsgBUF/*"\n>>Elevation   mark   insert point[1,P]:"*/,p1)) !=RTNORM)
	  if   ((result   =   GetPoint(NULL,_T("\nElevation-Mark 위치: "),p1)) !=RTNORM) 
          return;

     _tcscpy( CST, cu_ost.resval.rstring); 

    TT  =  TRUE;
  while(TT)
   {
     _tcscpy( CST, cu_ost.resval.rstring); 
     //_MSGTable(865);
	 //sprintf(prompt,MsgBUF/*"\n>> Text style name <%s>:"*/,CST);
	 _stprintf(prompt,_T("\n문자 유형 <%s>: "),CST); 
     _tcsncpy(CCST, _T("\0"),20); 
     if (ads_getstring(0,prompt,CCST) != RTNORM) return;
     if (_tcslen(CCST) == 0)   _tcscpy(CCST,CST); 
     _tcsupr(CCST); 

     {//--------- R14 BY HAN
     int i;
     StyleSearch();

     for(i = 0;i < DMA_TableLen;i++){ 
        if (_tcsicmp(CST, STYArray[i].StyleName)==0) 
           { TTT  =   FALSE;
             TT   =   FALSE;}
        }
     }//--------- R14 BY HAN

    if ( TTT  == TRUE ) {
		//_MSGTable(866);
		//ads_printf (MsgBUF/*"It,s not exist"*/);
		ads_printf(_T("\n문자 유형이 존재하지 않습니다.")); 
	}
   }

      k_lsc     = cu_ltscl.resval.rreal;
      scf       = k_lsc  *  3;

      ads_rtos(scf,2,0,NO1);
      //_MSGTable(887);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter  Text Height<%s>"*/,NO1);
	  _stprintf(prompt,_T("\n문자 높이 <%s>: "),NO1); 
	  result = ads_getint(prompt,&th);
	  if (result != RTCAN && result != RTNORM) {
		  result = RTNORM;
		th = _ttoi(NO1); 
	  }
      if (result != RTNORM) return;

	if (th <  1)   th  = (int)scf ;
      ads_polar(p1, DTR(90),(k_lsc * 3.5),p2) ;

	 setlayer(_T("C22"), TMP);	//	modified by iknow   
//   sprintf(TMP, "%s", setlayer("C22"));

     _tcsncpy(tsd_dir,_T("\0"),2048); 
     _stprintf ( tsd_dir, _T("%s\0"),acpxDataLocation(8));	//	modified by iknow       
     _tcscat (tsd_dir, _T("\\symb\\el-mark\0")); 
//   sprintf ( tsd_dir, "%s\0",acpxDataLocation());	
//   strcat (tsd_dir, "\\libr\\symb\\el-mark\0");

	 com_rtstart(0, 0, 0, k_lsc, 0, 0);
     ads_command(RTSTR, _T("insert"), RTSTR, tsd_dir,  
                 RTPOINT, p1, RTSTR_R,s4, RTSTR,_T(""),RTSTR,_T("0"),RTNONE);   
	 com_rtsend(); 

	 setlayer(_T("C17"), TMP);	//	modified by iknow   
//   sprintf(TMP, "%s", setlayer("C17"));

     //_MSGTable(789);
	 //sprintf(prompt,MsgBUF/*"\n>> Text :"*/);
	 _stprintf(prompt,_T("\n문자: "));  
     _tcsncpy(CST, _T("\0"),20);   
     if (ads_getstring(1,prompt,CST) != RTNORM) return;
    
	 com_rtstart(th, 0, 0, 0 ,0 ,0);
     ads_command(RTSTR,_T("text"), RTSTR,_T("s"), RTSTR,CCST, RTPOINT,p2,  
                 RTSTR_S,s1,     RTSTR,_T("0"), RTSTR,CST,  RTNONE);  
	 com_rtsend();
}
/***************************************************************/
void   IC16_RTN_EXECUTE()
{
      //struct   resbuf *ret, *asso;
      double  k_lsc,scf,hs=0 ;
      ads_point p1,p2;
      int result, TT,TTT;
      TCHAR  CST[32],CCST[32],prompt[80],NO1[10],tc[30], TMP[10]=_T("\0");   

      //_MSGTable(886);
	  //if   ((result   =   ads_getpoint(NULL,MsgBUF/*"\n>>Elevation   mark   insert point[1,P]:"*/,p1)) !=RTNORM)
	  if   ((result   =   GetPoint(NULL,_T("\nElevation-Mark 삽입점: "),p1)) !=RTNORM)   
          return;

     _tcscpy( CST, cu_ost.resval.rstring);   

    TT  =  TRUE;
  while(TT)
   {
     _tcscpy( CST, cu_ost.resval.rstring);   
     //_MSGTable(865);
	 //sprintf(prompt,MsgBUF/*"\n>> Text Style Name <%s>:"*/,CST);
	 _stprintf(prompt,_T("\n문자 유형 <%s>: "),CST);  
     _tcsncpy(CCST, _T("\0"),20);  
     if (ads_getstring(0,prompt,CCST) != RTNORM) return;
     if (_tcslen(CCST) == 0)   _tcscpy(CCST,CST);  
     _tcsupr(CCST);   

     {//--------- R14 BY HAN
     int i;
     StyleSearch();

     for(i = 0;i < DMA_TableLen;i++){
        if (_tcsicmp(CST, STYArray[i].StyleName)==0)   
           { TTT  =   FALSE;
             TT   =   FALSE;}
        }
     }//--------- R14 BY HAN

    if ( TTT  == TRUE )
	{
       //_MSGTable(866);
	   //ads_printf (MsgBUF/*"It,s not exist"*/);
		ads_printf(_T("\n<*ERROR*> 문자 유형이 존재하지 않습니다."));   
	}
   }

      k_lsc     = cu_ltscl.resval.rreal;
      scf       = k_lsc  *  2;

      ads_rtos(scf,2,0,NO1);
      //_MSGTable(887);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter Text Height <%s>"*/,NO1);
	  _stprintf(prompt,_T("\n문자 높이 <%s>: "),NO1);  
	  result = ads_getreal(prompt,&hs);
	  if (result != RTCAN && result != RTNORM) {
		  result = RTNORM;
		  hs = _tstof(NO1);  
	  }
	  if (result != RTNORM) {
		 if(result == 1) {
			hs = _tstof(NO1);  
		 }
		 else return;
	  }

	  if (hs <  1.0)   hs  =  scf ;

      while (TRUE)
      {
		  _tcscpy  ( tc, _T("FL :"));  
        //_MSGTable(888);
		//sprintf(prompt,MsgBUF/*"\n>> Text<%s>:"*/,tc);
		  _stprintf(prompt,_T("\n문자 <%s>: "),tc);  
        _tcsncpy(CST, _T("\0"),20); 
        if (ads_getstring(1,prompt,CST) != RTNORM) return;
        p2[0] = p1[0] + (k_lsc * 4);
        p2[1] = p1[1] + k_lsc ;

        _tcscat (tc,CST);  
		setlayer(_T("C22"), TMP);	//	modified by iknow   
//      sprintf(TMP, "%s", setlayer("C22"));
 
        _tcsncpy(tsd_dir,_T("\0"),2048);  
		_stprintf ( tsd_dir, _T("%s\0"),acpxDataLocation(8));	//	modified by iknow   
        _tcscat (tsd_dir, _T("\\symb\\le-mark\0"));  
//      sprintf ( tsd_dir, "%s\0",acpxDataLocation());
//      strcat (tsd_dir, "\\libr\\symb\\le-mark\0");

        com_rtstart(0, 0, 0, k_lsc, hs, 0); 
        ads_command(RTSTR, _T("insert"), RTSTR,tsd_dir, RTPOINT, p1,      
			        RTSTR_R,s4,      RTSTR,_T(""),       RTSTR,_T(""),    RTNONE);  
		setlayer(_T("C17"), TMP);	//	modified by iknow
//		sprintf(TMP, "%s", setlayer("C17"));
        ads_command(RTSTR,_T("text"),   RTSTR,_T("s"),   RTSTR,CCST, RTPOINT,p2, 
                    RTSTR_R,s5,     RTSTR,_T("0"), RTSTR,tc,   RTNONE); 
		com_rtsend();

         //if  ((result  =  ads_getpoint(NULL,"\n>>Elevation mark  insert  point[1,P]:",p1)) !=RTNORM)
		if  ((result  =  GetPoint(NULL,_T("\nElevation-Mark 삽입점: "),p1)) !=RTNORM)  
             break;
      }
}
/***************************************************************/
void   IC17_RTN_EXECUTE()
{
      TCHAR  *aaa3,*aaa4,atext[5]; 
      struct  pt_list *TMP,*OLD;
      struct   resbuf Tarea;	//*ret, *asso,
      double  k_lsc,ang,rang=0.0,dang,REAL_AREA,REAL_PUNG ;
      ads_point p1,p2,p3,p5,p6,p31,p32,p33,p36,p34;
      int result, TT,TTT;
      TCHAR  CST[32],CCST[32],prompt[80],NO1[10],rn[30]; 
      TCHAR  tttx[32],ttt[32],*ttt1,*ttt2,ttext[5]; 
      TCHAR TMPLAY[10]=_T("\0"); 
      int rc;
      TCHAR kw[20]; 

        k_lsc     = cu_ltscl.resval.rreal;

      ads_initget(0,_T("Point Boundary")); 
      //rc = ads_getkword("\n>> Point/Boundary/<Boundary> :",kw);
	  rc = ads_getkword(_T("\n좌표 입력(P)/<경계선 추출(B)>: "),kw);  
      if(rc == RTNONE){
        _tcscpy(kw,_T("Boundary")); 
        rc = RTNORM;
      }
      if(rc != RTNORM) return;
      
      if(_tcsicmp(kw,_T("Point")) == 0)  
      {
        set_var_int(_T("OSMODE"),32); 
        set_var_int(_T("BLIPMODE"),1); 

        //_MSGTable(780);
		//if ((result = ads_getpoint(NULL,MsgBUF/*"\n>>First point:"*/,p1)) !=RTNORM)
		if ((result = GetPoint(NULL,_T("\n시작점: "),p1)) !=RTNORM) 
          return;

        PT_HEAD         =  ptAlloc();
        Cpoint(PT_HEAD->pt,p1);
        OLD             =  PT_HEAD;

        //_MSGTable(532);
		//while((result   =   ads_getpoint(NULL,MsgBUF/*"\n>>Next      point:"*/,p2)) ==RTNORM)
		while((result   =   GetPoint(NULL,_T("\n다음점: "),p2)) ==RTNORM)  
            {
              TMP         =  ptAlloc();
              Cpoint(TMP->pt,p2);
              OLD->next   =  TMP;
              OLD         =  TMP;
            }
        OLD->next    =   NULL;
        TMP          =   PT_HEAD;

        set_var_int(_T("OSMODE"),0); 

        ads_command(RTSTR, _T("area"),RTNONE); 
        while (TMP  !=  NULL)
         { ads_command (RTPOINT,TMP->pt,RTNONE);
           TMP  =  TMP-> next;
         }
         ads_command(RTSTR, _T(""),RTNONE); 
         free(PT_HEAD);
         free(TMP);

      }
      else if(_tcsicmp(kw,_T("Boundary")) == 0) 
      {
          //if ((result = ads_getpoint(NULL,"\n>> Boundary Area Point:",p1)) !=RTNORM)
		  if ((result = GetPoint(NULL,_T("\n내부점 입력: "),p1)) !=RTNORM)  
              return;
 		//-------------------------------------------------------------------------
		// Eun code ---------------- 98.1.20
		// R12에서 bounday 명령이 없고, area명령시 entity선택은 'e'이다.나머지 버젼은'o'.
		  if (ads_wcmatch(AcadVer.resval.rstring, _T("12*")) == RTNORM)	// r12이면   
		  {
		    struct resbuf *selhb=NULL, *arglist=NULL;
  		
			arglist=ads_buildlist(RTSTR,_T("C:bpoly"),RTPOINT,p1,0);  
			if(arglist==NULL)
			{
				//_MSGTable(814);
				//ads_printf(MsgBUF);//"\nUnable to build list for C:HAD\n"
				ads_printf(_T("\n<*ERROR*> BPOLY를 실행할 수 없습니다."));  
			}
			
			if(ads_invoke(arglist,&selhb)!=RTNORM)
			{
				//ads_printf("\n can not boundary..");
				ads_printf(_T("\n<*ERROR*> 경계선을 찾을 수 없습니다.")); 
			}
 
		     ads_command(RTSTR,_T("area"),RTSTR,_T("e"),RTSTR,_T("l"),0); 
			 ads_command(RTSTR,_T("erase"),RTSTR,_T("l"),RTSTR,_T(""),0); 
             ads_redraw(NULL,1);
		  }
		  else
		  {
			 ads_command(RTSTR,_T("-boundary"),RTPOINT,p1,RTSTR,_T(""),0); 
		     ads_command(RTSTR,_T("area"),RTSTR,_T("o"),RTSTR,_T("l"),0); 
			 ads_command(RTSTR,_T("erase"),RTSTR,_T("l"),RTSTR,_T(""),0); 
		  }
		//----------------------------------------------------------------------
      }
      else
         return;
      ads_getvar(_T("AREA"), &Tarea);  
      REAL_AREA   = Tarea.resval.rreal/ 1000000.0 ;
      REAL_PUNG   = REAL_AREA / 3.3058;

      //_MSGTable(864);
	  //if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Pick     room    box point[1,P]<middle>:"*/,p1)) !=RTNORM)
	  if((result = GetPoint(NULL,_T("\n실명 박스 기준점: "),p1)) !=RTNORM)  
          return;
      ang = RTD(rang);
      ads_rtos(ang,2,0,NO1);
      //sprintf(prompt,"\n>>Angle [2.P]<%s>:",NO1);
	  _stprintf(prompt,_T("\n각도 <%s>: "),NO1); 
	  result = GetAngle(p1,prompt,&ang);
	  if (result != RTNORM && result != RTCAN) {
		  result = RTNORM;
		  ang = _tstof(NO1);  
	  }
      if (result != RTNORM)
	  {
		 if(result == 1)
		 {
			ang = _tstof(NO1);  
		 }
		 else return;
	  }
      rang  =  ang;
      dang  =  RTD(ang);

      set_var_int(_T("OSMODE"),0);  

     _tcscpy( CST, cu_ost.resval.rstring);  

    TT  =  TRUE;
  while(TT)
   {
     _tcscpy( CST, cu_ost.resval.rstring);  
     //_MSGTable(865);
	 //sprintf(prompt,MsgBUF/*"\n>> Text Style Name <%s>:"*/,CST);
	 _stprintf(prompt,_T("\n문자 유형 <%s>: "),CST); 
     _tcsncpy(CCST, _T("\0"),20); 
     if (ads_getstring(0,prompt,CCST) != RTNORM) return;
     if (_tcslen(CCST) == 0)   _tcscpy(CCST,CST); 

     _tcsupr(CCST) ;  

     {//--------- R14 BY HAN
     int i;
     StyleSearch();

     for(i = 0;i < DMA_TableLen;i++){
        if (_tcsicmp(CST, STYArray[i].StyleName)==0) 
           { TTT  =   FALSE;
             TT   =   FALSE;}
        }
     }//--------- R14 BY HAN

    if ( TTT  == TRUE ) {
       //_MSGTable(866);
	   //ads_printf (MsgBUF/*"It,s not exist"*/);
		ads_printf(_T("\n<*ERROR*>  문자 유형을 찾을 수 없습니다."));  
	}
   }

   _tcscpy(CCST,CST);  

   ads_polar(p1,(rang + 4.71239), (k_lsc * 10.8),p33) ;
   ads_polar(p33,(rang + PI), (k_lsc * 19.2),p1)      ;
   ads_polar(p1,(rang + 1.5708), (k_lsc * 7.2),p2)   ;
   ads_polar(p1,(rang + 1.5708), (k_lsc * 21.6),p31)  ;
   ads_polar(p31,rang, (k_lsc * 38.4),p3)             ;
   ads_polar(p2,(ads_angle(p2,p3)),((ads_distance(p2,p3)) / 2),p3);

	 setlayer(_T("C17"), TMPLAY);	//	modified by iknow   
//   sprintf(TMPLAY, "%s", setlayer("C17"));
     //_MSGTable(867);
	 //sprintf(prompt,MsgBUF/*"\n>> Room Name:"*/);
	 _stprintf(prompt,_T("\n실명: ")); 
     _tcsncpy(rn, _T("\0"),20); 
     if (ads_getstring(1,prompt,rn) != RTNORM) 
		 return;

	 com_rtstart(0, 0, 0, (k_lsc*3.6), dang, 0);
     ads_command(RTSTR,_T("text"), RTSTR,_T("s"), RTSTR,CST, RTSTR,_T("m"), RTPOINT,p3, 
                 RTSTR_R,s4,     RTSTR_R,s5,  RTSTR,rn,  RTNONE);
     com_rtsend();

	 setlayer(_T("C22"), TMPLAY);	//	modified by iknow     
//   sprintf(TMPLAY, "%s", setlayer("C22"));

   ads_polar(p1,(rang + 1.5708), (k_lsc * 3.6),p2) ;
   ads_polar(p2,rang,  (k_lsc * 8.96),p3) ;

   ads_rtos(REAL_AREA,2,3,ttt);
    ttt1 =  _tcstok(ttt,_T(".")); 
    ttt2 =  _tcstok(NULL,_T(".")); 
	if(ttt2 == NULL)	_tcscpy(ttext, _T("00")); 
    else _tcscpy(ttext,ttt2); 
    _tcscat(ttt1,_T(".")); 

   ads_rtos(REAL_PUNG,2,3,tttx);

    aaa3 =  _tcstok(tttx,_T(".")); 
    aaa4 =  _tcstok(NULL,_T(".")); 
	if(aaa4 == NULL)	_tcscpy(atext, _T("00")); 
    _tcscpy(atext,aaa4); 
    _tcscat(aaa3,_T(".")); 

   ads_polar(p1,rang,(k_lsc * 38.4),p32);
   ads_polar(p32,(rang+1.5708),(k_lsc * 21.6),p33);
   ads_polar(p33,(rang+PI),(k_lsc * 38.4),p34);

    ads_command(RTSTR,_T("line"),RTPOINT,p1,RTPOINT,p32,RTPOINT,p33, 
                RTPOINT,p34, RTSTR,_T("c"),RTNONE); 

   ads_polar(p1,(rang+1.5708),(k_lsc * 7.2),p5);
   ads_polar(p5,rang,(k_lsc * 38.4),p6);

    ads_command(RTSTR,_T("line"),RTPOINT,p5,RTPOINT,p6, 
                RTSTR,_T(""),RTNONE); 

    ads_polar(p5,rang,(k_lsc * 19.2),p5);
    ads_polar(p5,(rang+4.71239),(k_lsc * 7.2),p36);
    ads_command(RTSTR,_T("line"),RTPOINT,p5,RTPOINT,p36, 
                RTSTR,_T(""),RTNONE); 

    setlayer(_T("C17"), TMPLAY);	//	modified by iknow        
//  sprintf(TMPLAY, "%s", setlayer("C17"));

    ads_polar(p2,rang,(k_lsc * 8.96), p36);
    com_rtstart(0, 0, 0, (k_lsc*2.4), dang,0 );
    ads_command(RTSTR,_T("text"),RTSTR,_T("mr"),RTPOINT,p36, 
                RTSTR_R,s4, RTSTR_R,s5,   RTSTR ,ttt1,RTNONE);
	com_rtsend();

   // ads_polar(p2,rang,(k_lsc * 1.44), p36); 28.80
    ads_polar(p2,rang,(k_lsc * 9.3),p36);
    com_rtstart(0, 0, 0, (k_lsc*1.44), dang, 0);
    ads_command(RTSTR,_T("text"),RTPOINT,p36, RTSTR_R,s4, RTSTR_R,s5,    
		        RTSTR ,ttext,RTNONE);
	com_rtsend();

    ads_polar(p2,rang,(k_lsc * 15.20),p36);
	com_rtstart(0, 0, 0, (k_lsc*2.24), dang,0 );
    ads_command(RTSTR,_T("text"),RTSTR,_T("m"),RTPOINT,p36,  
                RTSTR_R,s4, RTSTR_R,s5, RTSTR ,_T("M"),RTNONE);  
	com_rtsend();

    ads_polar(p2,rang,(k_lsc * 16.80),p36);
	com_rtstart(0, 0, 0, (k_lsc*1.44), dang,0 );
    ads_command(RTSTR,_T("text"),RTPOINT,p36,  
                RTSTR_R,s4, RTSTR_R,s5,RTSTR ,_T("2"),RTNONE);  
	com_rtsend();

    ads_polar(p2,rang,(k_lsc * 28.16),p36);
    com_rtstart(0, 0, 0, (k_lsc*2.4), dang, 0);
    ads_command(RTSTR,_T("text"),RTSTR,_T("mr"),RTPOINT,p36,  
                RTSTR_R,s4, RTSTR_R,s5,RTSTR ,aaa3,RTNONE);
    com_rtsend();

    ads_polar(p2,rang,(k_lsc * 28.80),p36);
    com_rtstart(0, 0, 0, (k_lsc*1.44), dang, 0);
    ads_command(RTSTR,_T("text"),RTPOINT,p36,  
                RTSTR_R,s4, RTSTR_R,s5,RTSTR ,atext,RTNONE);
	com_rtsend();

    ads_polar(p2,rang,(k_lsc * 35.20),p36);
    com_rtstart(0, 0, 0, (k_lsc*2.24), dang, 0);
    ads_command(RTSTR,_T("text"),RTSTR,_T("m"),RTPOINT,p36,  
                // Unicode: Leaving as char type
                RTSTR_R,s4, RTSTR_R,s5,RTSTR ,_T("Py"),RTNONE); 
	com_rtsend();
}
/***************************************************************/
void   IC18_RTN_EXECUTE()
{
      struct  pt_list *TMP,*OLD;
      struct   resbuf Tarea;	//*ret, *asso,
      double  k_lsc,ang,rang=0.0,dang,REAL_AREA,REAL_PUNG ;
      ads_point p1,p2,p3,p5,p6,p31,p32,p33,p36,p34;
      int result, TT,TTT;
      TCHAR  CST[32],CCST[32],prompt[80],NO1[10],rn[30]; 
      TCHAR  tttx[32],ttt[32],*ttt1,*ttt2,*aaa3,*aaa4,ttext[5],atext[5]; 
      TCHAR TMPLAY[10]=_T("\0"); 
      int rc;
      TCHAR kw[20]; 

        k_lsc     = cu_ltscl.resval.rreal;

      ads_initget(0,_T("Point Boundary")); 
      //rc = ads_getkword("\n>> Point/Boundary/<Boundary> :",kw);
	  rc = ads_getkword(_T("\n좌표 입력(P)/<경계선 추출(B)>: "),kw); 
      if(rc == RTNONE){
        _tcscpy(kw,_T("Boundary")); 
        rc = RTNORM;
      }
      if(rc != RTNORM) return;
      
      if(_tcsicmp(kw,_T("Point")) == 0)  
      {
        set_var_int(_T("OSMODE"),32); 
        set_var_int(_T("BLIPMODE"),1); 

        //_MSGTable(780);
		//if ((result = ads_getpoint(NULL,MsgBUF/*"\n>>First point:"*/,p1)) !=RTNORM)
		if ((result = GetPoint(NULL,_T("\n시작점: "),p1)) !=RTNORM)   
          return;

        PT_HEAD         =  ptAlloc();
        Cpoint(PT_HEAD->pt,p1);
        OLD             =  PT_HEAD;

        //_MSGTable(532);
		//while((result = ads_getpoint(NULL,MsgBUF/*"\n>>Next      point:"*/,p2)) ==RTNORM)
		while((result = GetPoint(NULL,_T("\n다음점: "),p2)) ==RTNORM)   
            {
              TMP         =  ptAlloc();
              Cpoint(TMP->pt,p2);
              OLD->next   =  TMP;
              OLD         =  TMP;
            }
        OLD->next    =   NULL;
        TMP          =   PT_HEAD;

        set_var_int(_T("OSMODE"),0); 

        ads_command(RTSTR, _T("area"),RTNONE); 
        while (TMP  !=  NULL)
        { ads_command (RTPOINT,TMP->pt,RTNONE); 
          TMP  =  TMP-> next;
        }
        ads_command(RTSTR, _T(""),RTNONE); 
        free(PT_HEAD);
        free(TMP);
      }
      else if(_tcsicmp(kw,_T("Boundary")) == 0) 
      {
          //if ((result = ads_getpoint(NULL,"\n>> Boundary Area Point:",p1)) !=RTNORM)
		  if ((result = GetPoint(NULL,_T("\n내부점 입력: "),p1)) !=RTNORM)  
              return;
		//-------------------------------------------------------------------------
		// Eun code ---------------- 98.1.20
		// R12에서 bounday 명령이 없고, area명령시 entity선택은 'e'이다.나머지 버젼은'o'.
 		  if (ads_wcmatch(AcadVer.resval.rstring, _T("12*")) == RTNORM)	// r12이면   
		  {
		    struct resbuf *selhb=NULL, *arglist=NULL;
  		
			arglist=ads_buildlist(RTSTR,_T("C:bpoly"),RTPOINT,p1,0);  
			if(arglist==NULL)
			{
				//_MSGTable(814);
				//ads_printf(MsgBUF);//"\nUnable to build list for C:HAD\n"
				ads_printf(_T("\nBPOLY를 실행할 수 없습니다."));  
			}
			
			if(ads_invoke(arglist,&selhb)!=RTNORM)
			{
				//ads_printf("\n can not boundary..");
				ads_printf(_T("\n<*ERROR*> 경계선을 찾을 수 없습니다.")); 
			}

		     ads_command(RTSTR,_T("area"),RTSTR,_T("e"),RTSTR,_T("l"),0); 
			 ads_command(RTSTR,_T("erase"),RTSTR,_T("l"),RTSTR,_T(""),0); 
             ads_redraw(NULL,1);
		  }
		  else
		  {
			 ads_command(RTSTR,_T("-boundary"),RTPOINT,p1,RTSTR,_T(""),0); 
		     ads_command(RTSTR,_T("area"),RTSTR,_T("o"),RTSTR,_T("l"),0); 
			 ads_command(RTSTR,_T("erase"),RTSTR,_T("l"),RTSTR,_T(""),0); 
		  }
		//-----------------------------------------------------------------------
      }
      else
         return;

      ads_getvar(_T("AREA"), &Tarea); 
      REAL_AREA   = Tarea.resval.rreal/ 1000000.0 ;
      REAL_PUNG   = REAL_AREA / 3.3058;

      //_MSGTable(864);
	  //if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Pick room box point[1,P]<middle>:"*/,p1)) !=RTNORM)
	  if((result = GetPoint(NULL,_T("\n실명 박스 기준점: "),p1)) !=RTNORM) 
          return;
      ang = RTD(rang);
      ads_rtos(ang,2,0,NO1);
      //_MSGTable(870);
	  //sprintf(prompt,MsgBUF/*"\n>>Angle [2.P]<%s>:"*/,NO1);
	  _stprintf(prompt,_T("\n각도 <%s>: "),NO1); 
	  result = GetAngle(p1,prompt,&ang);
	  if (result != RTCAN && result != RTNORM) {
		  result = RTNORM;
		  ang = _tstof(NO1); 
	  }
      if (result != RTNORM) return;
      rang  =  ang;
      dang  =  RTD(ang);

      set_var_int(_T("OSMODE"),0); 

     _tcscpy( CST, cu_ost.resval.rstring); 

    TT  =  TRUE;
  while(TT)
   {
     _tcscpy( CST, cu_ost.resval.rstring); 
     //_MSGTable(865);
	 //sprintf(prompt,MsgBUF/*"\n>> Text Style Name <%s>:"*/,CST);
	 _stprintf(prompt,_T("\n문자 유형 <%s>: "),CST); 
     _tcsncpy(CCST, _T("\0"),20); 
     if (ads_getstring(0,prompt,CCST) != RTNORM) return;
     if (_tcslen(CCST) == 0)   _tcscpy(CCST,CST); 

     _tcsupr(CCST) ; 

     {//--------- R14 BY HAN
     int i;
     StyleSearch();

     for(i = 0;i < DMA_TableLen;i++){
        if (_tcsicmp(CST, STYArray[i].StyleName)==0) 
           { TTT  =   FALSE;
             TT   =   FALSE;}
        }
     }//--------- R14 BY HAN

    if ( TTT  == TRUE ) {
       //_MSGTable(866);
	   //ads_printf (MsgBUF/*"It,s not exist"*/);
		ads_printf(_T("\n<*ERROR*> 문자 유형을 찾을 수 없습니다.")); 
	}
   }

   ads_polar(p1,(rang + 4.71239), (k_lsc * 10.8),p33) ;
   ads_polar(p33,(rang + PI), (k_lsc * 17.3),p1)      ;
   ads_polar(p1,(rang + 1.5708), (k_lsc * 7.2),p2)   ;
   ads_polar(p1,(rang + 1.5708), (k_lsc * 21.6),p31)  ;
   ads_polar(p31,rang, (k_lsc * 34.6),p3)             ;
   ads_polar(p2,(ads_angle(p2,p3)),((ads_distance(p2,p3)) / 2),p3);

     setlayer(_T("C17"), TMPLAY);	//	modified by iknow 
//   sprintf(TMPLAY, "%s", setlayer("C17"));
     //_MSGTable(867);
	 //sprintf(prompt,MsgBUF/*"\n>> Room Name:"*/); 
	 _stprintf(prompt,_T("\n실명: "));
     _tcsncpy(rn, _T("\0"),20);  
     if (ads_getstring(1,prompt,rn) != RTNORM) 
		 return;
	 com_rtstart(0, 0, 0, (k_lsc*3.6), dang, 0);
     ads_command(RTSTR,_T("text"),RTSTR,_T("s"), RTSTR,CCST, RTSTR,_T("m"), RTPOINT,p3, 
                 RTSTR_R,s4,    RTSTR_R,s5,  RTSTR ,rn,  RTNONE);
	 com_rtsend();

     setlayer(_T("C22"), TMPLAY);	//	modified by iknow 
//   sprintf(TMPLAY, "%s", setlayer("C22"));

   ads_polar(p1,(rang + 1.5708), (k_lsc * 3.6),p2) ;
   ads_polar(p2,rang,  (k_lsc * 8.96),p3) ;

   ads_rtos(REAL_AREA,2,3,ttt);

    ttt1 =  _tcstok(ttt,_T(".")); 
    ttt2 =  _tcstok(NULL,_T(".")); 
	if(ttt2 == NULL)	_tcscpy(ttext, _T("00")); 
    _tcscpy(ttext,ttt2); 
    _tcscat(ttt1,_T(".")); 

   ads_rtos(REAL_PUNG,2,3,tttx);

    aaa3 =  _tcstok(tttx,_T(".")); 
    aaa4 =  _tcstok(NULL,_T(".")); 
	if(aaa4 == NULL)	_tcscpy(atext, _T("00")); 
    _tcscpy(atext,aaa4); 
    _tcscat(aaa3,_T(".")); 

   ads_polar(p1,rang,(k_lsc * 34.6),p32);
   ads_polar(p32,(rang+1.5708),(k_lsc * 21.6),p33);
   ads_polar(p33,(rang+PI),(k_lsc * 34.6),p34);

    ads_command(RTSTR,_T("line"),RTPOINT,p1,RTPOINT,p32,RTPOINT,p33, 
                RTPOINT,p34, RTSTR,_T("c"),RTNONE);

   ads_polar(p1,(rang+1.5708),(k_lsc * 7.2),p5);
   ads_polar(p5,rang,(k_lsc * 34.6),p6);

    ads_command(RTSTR,_T("line"),RTPOINT,p5,RTPOINT,p6, 
                RTSTR,_T(""),RTNONE); 

   setlayer(_T("C17"), TMPLAY);	//	modified by iknow       
// sprintf(TMPLAY, "%s", setlayer("C17"));

   ads_polar(p2,rang,(k_lsc * 16.76),p36);
    com_rtstart(0, 0, 0,(k_lsc*2.24), dang,0);
    ads_command(RTSTR,_T("text"), RTSTR,_T("mr"), RTPOINT,p36, 
                RTSTR_R,s4,     RTSTR_R,s5,   RTSTR,ttt1,  RTNONE);
	com_rtsend();

   ads_polar(p2,rang,(k_lsc * 17.40),p36);
   com_rtstart(0, 0, 0,(k_lsc*1.44), dang,0);
    ads_command(RTSTR,_T("text"),RTPOINT,p36, 
                RTSTR_R,s4,     RTSTR_R,s5,  RTSTR ,ttext,RTNONE);
	com_rtsend();

   ads_polar(p2,rang,(k_lsc * 23.00),p36);
   com_rtstart(0, 0, 0,(k_lsc*2.24), dang,0);
    ads_command(RTSTR,_T("text"),RTSTR,_T("m"), RTPOINT,p36, 
                RTSTR_R,s4,     RTSTR_R,s5, RTSTR ,_T("M"),RTNONE); 
	com_rtsend();

   ads_polar(p2,rang,(k_lsc * 24.60),p36);
   com_rtstart(0, 0, 0,(k_lsc*2.24), dang,0);
    ads_command(RTSTR,_T("text"),RTPOINT,p36, 
                RTSTR_R,s4,     RTSTR_R,s5,   RTSTR ,_T("2"),RTNONE); 
	com_rtsend();

}
/***************************************************************/
void   IC19_RTN_EXECUTE()
{
      struct  pt_list *TMP,*OLD;
      struct   resbuf Tarea;  //*ret, *asso,
      double  k_lsc,ang,rang=0.0,dang,REAL_AREA,REAL_PUNG ;
      ads_point p1,p2,p3,p5,p6,p31,p32,p33,p36,p34;
      int result, TT,TTT;
      TCHAR  CST[32],CCST[32],prompt[80],NO1[10],rn[30]; 
      TCHAR  tttx[32],ttt[32],*ttt1,*ttt2,*aaa3,*aaa4,atext[5]; 
      TCHAR TMPLAY[10]=_T("\0"); 
      int rc;
      TCHAR kw[20]; 

        k_lsc     = cu_ltscl.resval.rreal;

      ads_initget(0,_T("Point Boundary")); 
      //rc = ads_getkword("\n>> Point/Boundary/<Boundary> :",kw);
	  rc = ads_getkword(_T("\n좌표 입력(P)/<경계선 추출(B)>: "),kw);   
      if(rc == RTNONE){
        _tcscpy(kw,_T("Boundary")); 
        rc = RTNORM;
      }
      if(rc != RTNORM) return;
      
      if(_tcsicmp(kw,_T("Point")) == 0)  
      {
        set_var_int(_T("OSMODE"),32); 
        set_var_int(_T("BLIPMODE"),1); 

        //_MSGTable(780);
		//if ((result = ads_getpoint(NULL,MsgBUF/*"\n>>First point:"*/,p1)) !=RTNORM)
		if ((result = GetPoint(NULL,_T("\n시작점: "),p1)) !=RTNORM)  
             return;

         PT_HEAD         =  ptAlloc();
         Cpoint(PT_HEAD->pt,p1);
         OLD             =  PT_HEAD;

         //_MSGTable(342);
		 //while((result = ads_getpoint(NULL,MsgBUF/*"\n>>End  point:"*/,p2)) ==RTNORM)
		 while((result = GetPoint(NULL,_T("\n다음점: "),p2)) ==RTNORM)  
            {
              TMP         =  ptAlloc();
              Cpoint(TMP->pt,p2);
              OLD->next   =  TMP;
              OLD         =  TMP;
              Cpoint(p1,p2);
            }
          OLD->next    =   NULL;
          TMP          =   PT_HEAD;

          set_var_int(_T("OSMODE"),0);  

          ads_command(RTSTR, _T("area"),RTNONE);  
          while (TMP  !=  NULL)
          { ads_command (RTPOINT,TMP->pt,RTNONE);
             TMP  =  TMP-> next;
           }
           ads_command(RTSTR, _T(""),RTNONE);  
           free(PT_HEAD);
           free(TMP);
      }
      else if(_tcsicmp(kw,_T("Boundary")) == 0)  
      {
          //if ((result = ads_getpoint(NULL,"\n>> Boundary Area Point:",p1)) !=RTNORM)
		  if ((result = GetPoint(NULL,_T("\n내부점 입력: "),p1)) !=RTNORM)  
              return;
		//-------------------------------------------------------------------------
		// Eun code ---------------- 98.1.20
		// R12에서 bounday 명령이 없고, area명령시 entity선택은 'e'이다.나머지 버젼은'o'.
		  if (ads_wcmatch(AcadVer.resval.rstring, _T("12*")) == RTNORM)	// r12이면    
		  {
		    struct resbuf *selhb=NULL, *arglist=NULL;
  		
			arglist=ads_buildlist(RTSTR,_T("C:bpoly"),RTPOINT,p1,0);   
			if(arglist==NULL)
			{
				//_MSGTable(814);
				//ads_printf(MsgBUF);//"\nUnable to build list for C:HAD\n"
				ads_printf(_T("\n<*ERROR*> BPOLY를 실핼할 수 없습니다."));   
			}
			
			if(ads_invoke(arglist,&selhb)!=RTNORM)
			{
				//ads_printf("\n can not boundary..");
				ads_printf(_T("\n<*ERROR*> 경계선을 찾을 수 없습니다."));   
			}

		     ads_command(RTSTR,_T("area"),RTSTR,_T("e"),RTSTR,_T("l"),0); 
			 ads_command(RTSTR,_T("erase"),RTSTR,_T("l"),RTSTR,_T(""),0); 
             ads_redraw(NULL,1);
		  }
		  else
		  {
			 ads_command(RTSTR,_T("-boundary"),RTPOINT,p1,RTSTR,_T(""),0); 
		     ads_command(RTSTR,_T("area"),RTSTR,_T("o"),RTSTR,_T("l"),0); 
			 ads_command(RTSTR,_T("erase"),RTSTR,_T("l"),RTSTR,_T(""),0); 
		  }
		//-------------------------------------------------------------------------

      }
      else
         return;

      ads_getvar(_T("AREA"), &Tarea); 
      REAL_AREA   = Tarea.resval.rreal/ 1000000.0 ;
      REAL_PUNG   = REAL_AREA / 3.3058;

      //_MSGTable(864);
	  //if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Pick room box point[1,P]<middle>:"*/,p1)) !=RTNORM)
	  if((result = GetPoint(NULL,_T("\n실명 박스 기준점: "),p1)) !=RTNORM) 
          return;
      ang = RTD(rang);
      ads_rtos(ang,2,0,NO1);
      //_MSGTable(870);
	  //sprintf(prompt,MsgBUF/*"\n>>Angle [2.P]<%s>:"*/,NO1);
	  _stprintf(prompt,_T("\n각도 <%s>: "),NO1); 
	  result = GetAngle(p1,prompt,&ang);
	  if (result != RTCAN && result != RTNORM) {
		  result = RTNORM;
		  ang = _tstof(NO1); 
	  }
      if (result != RTNORM) return;
      rang  =  ang;
      dang  =  RTD(ang);

      set_var_int(_T("OSMODE"),0); 

     _tcscpy( CST, cu_ost.resval.rstring); 

    TT  =  TRUE;
  while(TT)
   {
     _tcscpy( CST, cu_ost.resval.rstring); 
     //_MSGTable(865);
	 //sprintf(prompt,MsgBUF/*"\n>> Text Style Name <%s>:"*/,CST);
	 _stprintf(prompt,_T("\n문자 유형 <%s>: "),CST); 
     _tcsncpy(CCST, _T("\0"),20); 
     if (ads_getstring(0,prompt,CCST) != RTNORM) return;
     if (_tcslen(CCST) == 0)   _tcscpy(CCST,CST); 
     _tcsupr(CCST) ; 

     {//--------- R14 BY HAN
     int i;
     StyleSearch();

     for(i = 0;i < DMA_TableLen;i++){
        if (_tcsicmp(CST, STYArray[i].StyleName)==0) 
           { TTT  =   FALSE;
             TT   =   FALSE;}
        }
     }//--------- R14 BY HAN

    if ( TTT  == TRUE ) {
       //_MSGTable(866);
	   //ads_printf (MsgBUF/*"It,s not exist"*/);
		ads_printf(_T("\n<*ERROR*> 문자 유형을 찾을 수 없습니다.")); 
	}
   }

   ads_polar(p1,(rang + 4.71239), (k_lsc * 10.8),p33) ;
   ads_polar(p33,(rang + PI), (k_lsc * 17.3),p1)      ;
   ads_polar(p1,(rang + 1.5708), (k_lsc * 7.2),p2)   ;
   ads_polar(p1,(rang + 1.5708), (k_lsc * 21.6),p31)  ;
   ads_polar(p31,rang, (k_lsc * 34.6),p3)             ;
   ads_polar(p2,(ads_angle(p2,p3)),((ads_distance(p2,p3)) / 2),p3);

   setlayer(_T("C17"), TMPLAY);	//	modified by iknow   
// sprintf(TMPLAY, "%s", setlayer("C17"));
     //_MSGTable(867);
	 //sprintf(prompt,MsgBUF/*"\n>> Room Name:"*/);
   _stprintf(prompt,_T("\n실명: ")); 
     _tcsncpy(rn, _T("\0"),20); 
     if (ads_getstring(1,prompt,rn) != RTNORM) 
		 return;
	 com_rtstart(0, 0, 0, (k_lsc*3.6), dang ,0 );
    ads_command(RTSTR,_T("text"),RTSTR,_T("s"), RTSTR,CCST,RTSTR,_T("m"),RTPOINT,p3, 
                RTSTR_R,s4,    RTSTR_R,s5, RTSTR ,rn,RTNONE);
	com_rtsend();

    setlayer(_T("C22"), TMPLAY);	//	modified by iknow           
//  sprintf(TMPLAY, "%s", setlayer("C22"));

   ads_polar(p1,(rang + 1.5708), (k_lsc * 3.6),p2) ;
   ads_polar(p2,rang,  (k_lsc * 8.96),p3) ;

   ads_rtos(REAL_AREA,2,3,ttt);

    ttt1 =  _tcstok(ttt,_T(".")); 
    ttt2 =  _tcstok(NULL,_T(".")); 
    _tcscat(ttt1,_T(".")); 

   ads_rtos(REAL_PUNG,2,3,tttx);

    aaa3 =  _tcstok(tttx,_T(".")); 
    aaa4 =  _tcstok(NULL,_T(".")); 
	if(aaa4 == NULL)	_tcscpy(atext, _T("00")); 
    _tcscpy(atext,aaa4); 
    _tcscat(aaa3,_T(".")); 

   ads_polar(p1,rang,(k_lsc * 34.6),p32);
   ads_polar(p32,(rang+1.5708),(k_lsc * 21.6),p33);
   ads_polar(p33,(rang+PI),(k_lsc * 34.6),p34);

    ads_command(RTSTR,_T("line"),RTPOINT,p1,RTPOINT,p32,RTPOINT,p33, 
                RTPOINT,p34, RTSTR,_T("c"),RTNONE); 

   ads_polar(p1,(rang+1.5708),(k_lsc * 7.2),p5);
   ads_polar(p5,rang,(k_lsc * 34.6),p6);

    ads_command(RTSTR,_T("line"),RTPOINT,p5,RTPOINT,p6, 
                RTSTR,_T(""),RTNONE); 

    setlayer(_T("C17"), TMPLAY);	//	modified by iknow         
//  sprintf(TMPLAY, "%s", setlayer("C17"));

    ads_polar(p2,rang,(k_lsc * 16.76),p36);
    com_rtstart(0, 0, 0, (k_lsc*2.4), dang, 0);
    ads_command(RTSTR,_T("text"),RTSTR,_T("mr"), RTPOINT,p36, 
                RTSTR_R,s4,    RTSTR_R,s5,   RTSTR ,aaa3,RTNONE);
	com_rtsend();

   ads_polar(p2,rang,(k_lsc * 17.40),p36);
   com_rtstart(0, 0, 0, (k_lsc*1.44), dang, 0);
    ads_command(RTSTR,_T("text"),RTPOINT,p36, 
                RTSTR_R,s4,    RTSTR_R,s5,    RTSTR ,atext,RTNONE);
	com_rtsend();

   ads_polar(p2,rang,(k_lsc * 23.80),p36);
   com_rtstart(0, 0, 0, (k_lsc*2.24), dang, 0);
    ads_command(RTSTR,_T("text"),RTSTR,_T("m"), RTPOINT,p36, 
                RTSTR_R,s4,    RTSTR_R,s5,  RTSTR ,_T("Py"),RTNONE);
	com_rtsend();
}

struct  pt_list  *ptAlloc(void)		// added by iknow
{
  return (( struct  pt_list *) malloc(sizeof(struct pt_list)));
}

// from Common.cpp - by lado
void StyleSearch(void)
{
	DMA_TableLen = 0;
	AcDbTextStyleTable *pTable = NULL;
	Acad::ErrorStatus es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;
	AcDbTextStyleTableIterator *pIter = NULL;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return;
	}
	TCHAR *stylename=NULL; 
	AcDbTextStyleTableRecord *pRecord = NULL;
	for (; !pIter->done(); pIter->step()) {
		pIter->getRecord(pRecord, AcDb::kForRead);
		pRecord->getName(stylename);
		_tcscpy(STYArray[DMA_TableLen++].StyleName, stylename); 
		pRecord->close();
	}
	delete pIter;
	pTable->close();
}

