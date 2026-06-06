#include "stdafx.h"
/*----- Header file define -----*/
#include "header.h"

//#include "common.h"
#include "smd.h"

//#include "CpVersion.h"
//#include "IsActiveCmd.h"
//#include "swLock.h" // added by lado
//#include "CpMacro.h" // added by lado



extern struct resbuf cu_ltscl; // added by lado

extern "C"
void StructMarkDraw()
{
	ads_printf(_T("\n>> Structure Make Draw")); 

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

	SMD();
}
/*********************************************************/
int  SMD()
{
	int Flag = TRUE;
	cpads_init();

	TCHAR buf[_MAX_PATH]; 
	SearchDCLPath(_T("SMD.DCL"), buf); 
	  //if (ads_load_dialog("SMD.DCL", &dcl_id) != RTNORM)
	//if (ads_load_dialog(SearchDCLPath("SMD.DCL"), &dcl_id) != RTNORM)  {
	if (ads_load_dialog(buf, &dcl_id) != RTNORM) {
		 cpads_reco(); ads_retvoid();
		 return RTNORM;
	  }

	  while(Flag)  {
		  if(ads_new_dialog(_T("smd"),dcl_id,NULLCB,&hdlg) != RTNORM)  {       
			//_MSGTable(815);
			//ads_printf(MsgBUF/*"Unable to initialize dialogue box called "*/);
			ads_printf(_T("\n<*ERROR*> 대화상자를 초기화 할 수 없습니다."));   
			ads_unload_dialog(dcl_id);
			cpads_reco(); ads_retvoid();
			return   RTERROR;
		  }

		ads_action_tile(hdlg,_T("1"),  SMD_IC); 
		ads_action_tile(hdlg,_T("2"),  SMD_IC); 
		ads_action_tile(hdlg,_T("3"),  SMD_IC); 
		ads_action_tile(hdlg,_T("4"),  SMD_IC); 
		ads_action_tile(hdlg,_T("5"),  SMD_IC); 
		ads_action_tile(hdlg,_T("6"),  SMD_IC); 
		ads_action_tile(hdlg,_T("7"),  SMD_IC); 

		c_sld_image(hdlg, _T("1"),  _T("cadp0(61gird)")); 
		c_sld_image(hdlg, _T("2"),  _T("cadp0(61slab)")); 
		c_sld_image(hdlg, _T("3"),  _T("cadp0(61wall)")); 
		c_sld_image(hdlg, _T("4"),  _T("cadp0(61colu)")); 
		c_sld_image(hdlg, _T("5"),  _T("cadp0(61foot)")); 
		c_sld_image(hdlg, _T("6"),  _T("cadp0(61beam)")); 
		c_sld_image(hdlg, _T("7"),  _T("cadp3(stext)")); 

		ads_start_dialog(hdlg,&dbstatus);

		switch(dbstatus)  {
		case 0 : Flag = FALSE; 
				 break ;
		case 1 :
				 switch(smd_status)  {
				 case 1: SMD_IC1_RTN_EXECUTE();
			     		 Flag  =  FALSE;
						 break;
		  		 case 2: SMD_IC2_RTN_EXECUTE();
			 			 Flag  =  FALSE;
						 break;
				 case 3: SMD_IC3_RTN_EXECUTE();
						 Flag  =  FALSE;
						 break;
				 case 4: SMD_IC4_RTN_EXECUTE();
						 Flag  =  FALSE;
						 break;
				 case 5: SMD_IC5_RTN_EXECUTE();
						 Flag  =  FALSE;
						 break;
				 case 6: SMD_IC6_RTN_EXECUTE();
						 Flag  =  FALSE;
						 break;
				 case 7: SMD_IC7_RTN_EXECUTE();
						 Flag  =  FALSE;
						 break;
				 } 
		 }
	  }//while
	  ads_unload_dialog(dcl_id);
	  cpads_reco();
	  ads_retvoid();
	  return   RTNORM;

}

/***************************************************************/
void   CALLB  SMD_IC (ads_callback_packet  *cpkt)
{
    TCHAR smd_i[TILE_STR_LIMIT];    //TILE_STR_LIMIT->255  
    ads_get_attr_string(cpkt->tile, _T("key"), smd_i, TILE_STR_LIMIT); 
    smd_status = _ttoi(smd_i);  
    ads_done_dialog(cpkt->dialog,DLGOK);
}

/***************************************************************/
void   SMD_IC1_RTN_EXECUTE()
{
      ads_name tts,tts1,Ename1,Ename2,Ename3,Ename4;
      struct  resbuf *ab,*ac;
      double rr,k_lsc,al,rra,ra=0,drra,ddrra,dang,txsz,txszt,txz;
      ads_point p1,p2;
      int result,ty,inp;
      TCHAR NO1[10], NO2[10],rtw[10],rts[10],gt1[10],gt2[10],prompt[80]; 
      TCHAR TMP[10]=_T("\0");  

      k_lsc = cu_ltscl.resval.rreal;
      txsz  = k_lsc * 3.0;

      ads_rtos(txsz,2,0,NO1);
      rr = txsz / k_lsc;
      ads_rtos(rr,2,0,NO2);

      //_MSGTable(889);
	  //sprintf(prompt, MsgBUF/*"\n>>Enter Text Height<%s|%s>"*/, NO1,NO2);
	  _stprintf(prompt, _T("\n문자 높이 <%s|%s>: "), NO1,NO2);  
      result = ads_getreal(prompt, &txszt);
      switch(result)  {
          case RTNORM : txsz = txszt; 
			            break;
          case RTCAN  : return;
      }

      txz  = txsz;

      //_MSGTable(890);
	  //if ((result = ads_getpoint(NULL,MsgBUF/*"\n>>Girder insert point [1,P]:"*/,p1)) !=RTNORM)
	  if ((result = GetPoint(NULL,_T("\nGirder 삽입점: "),p1)) !=RTNORM) 
          return;

      dang = RTD(ra);
      ads_rtos(dang,2,0,NO1);
      
	  //_MSGTable(870);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter or pick angle [2,P]<%s>"*/,NO1);
	  _stprintf(prompt,_T("\n각도 <%s>: "),NO1); 
      result = GetAngle(p1, prompt, &al);
      switch(result)
      {
          case RTNORM : ra = al; break;
          case RTCAN  : return;
      }

      rra    = ra;
      ddrra   = RTD(rra);
      ra     = 0;
      drra   = RTD(ra);

      ty     = 2;
      _itot(ty,NO1,10);  

      //_MSGTable(895);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter Number [2]Group [3]Group<%s>"*/,NO1);
	  _stprintf(prompt,_T("\n그룹 갯수 <2/3>: "));  
      result = ads_getint(prompt, &inp);
      switch(result)
      {
          case RTNORM : ty = inp; break;
          case RTCAN  : return;
      }
      //if ((result = ads_getint(prompt,&inp)) == RTNORM)
      //    ty      =   inp;

      _tcscpy(rtw,_T("1")); 

      while (TRUE)
      {
		 setlayer(_T("C17"), TMP);	//	modified by iknow   
//       sprintf(TMP, "%s", setlayer("C17"));
       if (ty == 2)  {
            _tcscpy(rts, _T("\0")); 
            //_MSGTable(891);
			//sprintf(prompt,MsgBUF/*"\n>> Enter  girder number <%s>:"*/,rtw);
			_stprintf(prompt,_T("\nGirder 번호 <%s>: "),rtw);  
            result = ads_getstring(0,prompt,rts);
            if (result == RTCAN) return;
            if (_tcslen(rts) != 0)   _tcscpy(rtw ,rts);  

            p2[0]  =  p1[0]  -  ( txz * 0.4);
            p2[1]  =  p1[1];

			com_rtstart(0, 0, 0, txz, drra, txz * 0.6);
            ads_command(RTSTR,_T("text"), RTSTR,_T("m"),  RTPOINT,p2,  RTSTR_R,s4,  
                        RTSTR_R,s5,   RTSTR,_T("G"),  RTNONE);  
            
			ads_entlast(Ename1);
            
			p2[0]  =  p1[0]  +  ( txz * 0.2);
            p2[1]  =  p1[1]  -  ( txz * 0.5);
            ads_command(RTSTR,_T("text"),   RTSTR,_T("j"),   RTSTR, _T("bl"),  RTPOINT,p2, 
				        RTSTR_R,s6,     RTSTR_R,s5,  RTSTR,rtw,    RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1);  
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);
            ads_entlast(Ename2);
         }
       else
         {
            //_MSGTable(892);
			//result  =  ads_getstring(1,MsgBUF/*"\n>>  Enter  girder  First  number :"*/,gt1);
			 result  =  ads_getstring(1,_T("\nGirder의 첫번째 번호: "),gt1);  
            if (result == RTCAN) 
				return;
            
			//_MSGTable(893);
			//result  =  ads_getstring(1,MsgBUF/*"\n>>  Enter girder  Second  number :"*/,gt2);
			result  =  ads_getstring(1,_T("\nGirder의 두번째 번호: "),gt2);  
            if (result == RTCAN) 
				return;

            p2[0] = p1[0] - ( txz * 0.6);
            p2[1] = p1[1] - ( txz * 0.5);

			com_rtstart(0, 0, 0, txz*0.6, drra, 0);   
			ads_command(RTSTR,_T("text"), RTSTR,_T("j"),   RTSTR, _T("br"), RTPOINT,p2,  
				        RTSTR_R,s4,   RTSTR_R,s5,  RTSTR,gt1,   RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1);  
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);

            ads_entlast(Ename1);

			com_rtstart(0, 0, 0, txz, drra, txz * 0.6); 				
            ads_command( RTSTR,_T("text"),  RTSTR,_T("m"),   RTPOINT,p1,   
			  	         RTSTR_R,s4,    RTSTR_R,s5,  RTSTR,_T("G"),    RTNONE); 

            ads_ssget(_T("L"),NULL,NULL,NULL,tts);  
            ads_entlast(Ename2);
            p2[0]  =  p1[0]  +  (txz * 0.6);
            p2[1]  =  p1[1]  -  (txz * 0.5);

			ads_command( RTSTR,_T("text"),  RTSTR,_T("j"),  RTSTR, _T("bl"),  RTPOINT,p2,  
				         RTSTR_R,s6,    RTSTR_R,s5, RTSTR,gt2,    RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1);  
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);
            ads_entlast(Ename3);
         }
	  setlayer(_T("C20"), TMP);	//	modified by iknow  
//    sprintf(TMP, "%s", setlayer("C20"));

     //smd_path   =  getenv ("CADP8");
     _tcsncpy(smd_dir,_T("\0"),2048);  
 
     _stprintf ( smd_dir, _T("%s\0"),acpxDataLocation(8));	//	modified by iknow         
     _tcscat (smd_dir, _T("\\symb\\rw\0")); 
//   sprintf ( smd_dir, "%s\0",acpxDataLocation());
//   strcat (smd_dir, "\\libr\\symb\\rw\0");

	 com_rtstart(0, 0, 0, txz/2, drra, 0);
     ads_command(RTSTR, _T("insert"), RTSTR,smd_dir, RTPOINT, p1, 
		         RTSTR_R,s4,     RTSTR,_T(""),      RTSTR_R,s5,    RTNONE); 
	 com_rtsend();

     ads_entlast(Ename4);

	 setlayer(_T("C17"), TMP);	//	modified by iknow  
//   sprintf(TMP, "%s", setlayer("C17"));
    if ( ddrra   >  0.0 )
       {
        if ( ty == 2)  {
			 com_rtstart(0, 0, 0, ddrra, 0, 0);
			 ads_command(RTSTR, _T("rotate"), RTENAME,Ename1, RTENAME,Ename2, RTENAME,Ename4, 
                         RTSTR,_T(""),        RTPOINT,p1,     RTSTR_R,s4,       RTNONE);  
			 com_rtsend();
		}
        else {
			com_rtstart(0, 0, 0, ddrra, 0, 0);
			ads_command(RTSTR, _T("rotate"), RTENAME,Ename1, RTENAME,Ename2, RTENAME,Ename3,  
                        RTENAME,Ename4,  RTSTR,_T(""),       RTPOINT,p1,     RTSTR_R,s4,  RTNONE);   
			com_rtsend();
		}
      }
      //if ((result = ads_getpoint(NULL,"\n>>Girder insert point [1,P]:",p1)) !=RTNORM)  
	if ((result = GetPoint(NULL,_T("\nGirder 삽입점: "),p1)) !=RTNORM)
          return;
   }
}

/***************************************************************/
void   SMD_IC2_RTN_EXECUTE()
{
      ads_name tts,tts1,Ename1,Ename2,Ename3,Ename4;
      struct  resbuf *ab,*ac;
      double rr,k_lsc,al,rra,ra=0,drra,ddrra,dang,txsz,txszt,txz;
      ads_point p1,p2,p3;
      int result,ty,inp;
      TCHAR NO1[10], NO2[10],rtw[10],rts[10],gt1[10],gt2[10],prompt[80]; 
      TCHAR TMP[10]=_T("\0"); 

      k_lsc     = cu_ltscl.resval.rreal;
      txsz      = k_lsc    *   3.0;

      ads_rtos(txsz,2,0,NO1);
      rr = txsz / k_lsc;
      ads_rtos(rr,2,0,NO2);

      //_MSGTable(889);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter Text Height<%s|%s>"*/,NO1,NO2);
	  _stprintf(prompt,_T("\n문자 높이 <%s|%s>: "),NO1,NO2);  
      result = ads_getreal(prompt, &txszt);
      switch(result)
      {
          case RTNORM : 
			            txsz = txszt; 
						break;
          case RTCAN  : return;
      }

      txz     =   txsz;

      //_MSGTable(894);
	  //if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Slap insert point [1,P]:"*/,p1)) !=RTNORM)
	  if((result = GetPoint(NULL,_T("\nSlap 삽입점: "),p1)) !=RTNORM)  
          return;

      dang  =  RTD(ra);
      ads_rtos(dang,2,0,NO1);
      
	  //_MSGTable(870);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter or pick angle [2,P]<%s>"*/,NO1);
	  _stprintf(prompt,_T("\n각도 <%s>: "),NO1);  
      result = GetAngle(p1, prompt, &al);
      switch(result)
      {
          case RTNORM : ra = al; break;
          case RTCAN  : return;
      }

      rra    = ra;
      ddrra   = RTD(rra);
      ra     = 0;
      drra   = RTD(ra);

      ty     = 2;
      _itot(ty,NO1,10); 
      //_MSGTable(895);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter Number [2]Group [3]Group<%s>"*/,NO1);
	  _stprintf(prompt,_T("\n그룹 갯수 <2/3>: ")); 
      result = ads_getint(prompt, &inp);
      switch(result)
      {
          case RTNORM : ty = inp; break;
          case RTCAN  : return;
      }

      _tcscpy(rtw,_T("1"));  

      while (TRUE)
       {
		 setlayer(_T("C17"), TMP);	//	modified by iknow  
//       sprintf(TMP, "%s", setlayer("C17"));
       if ( ty == 2)
         {
            _tcscpy(rts, _T("\0"));  
            //_MSGTable(891);
			//sprintf(prompt,MsgBUF/*"\n>> Enter  girder number <%s>:"*/,rtw);
			_stprintf(prompt,_T("\nGirder 번호 <%s>: "),rtw);  
            result = ads_getstring(0,prompt,rts);  
			if (result == RTCAN) return;
            if (_tcslen(rts) != 0)  
			{
				_tcscpy(rtw ,rts);  
			}

            p2[0]  =  p1[0]  -  ( txz * 0.4);
            p2[1]  =  p1[1];

			com_rtstart(0, 0, 0, txz, drra, txz * 0.6);
            ads_command(RTSTR,_T("text"), RTSTR,_T("m"),   RTPOINT,p2,  RTSTR_R, s4,  
                        RTSTR_R,s5,   RTSTR  ,_T("S"), RTNONE);  

            ads_entlast(Ename1);

            p2[0]  =  p1[0]  +  ( txz * 0.2);
            p2[1]  =  p1[1]  -  ( txz * 0.5);
			
            ads_command(RTSTR,_T("text"),  RTSTR,_T("j"),  RTSTR,_T("bl"),  RTPOINT,p2,  
				        RTSTR_R,s6,    RTSTR_R,s5,  RTSTR,rtw,   RTNONE);
			com_rtsend();


            ads_ssget(_T("L"),NULL,NULL,NULL,tts1);  
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);
            ads_entlast(Ename2);
         }
       else
         {
            //_MSGTable(892);
			//result = ads_getstring(1,MsgBUF/*"\n>> Enter slab First number :"*/,gt1);
			 result = ads_getstring(1,_T("\nSlab의 첫번째 번호: "),gt1);  
            if (result == RTCAN) return;
            //_MSGTable(893);
			//result = ads_getstring(1,MsgBUF/*"\n>> Enter slab Second number :"*/,gt2);
			result = ads_getstring(1,_T("\nSlab의 두번째 번호: "),gt2);  
            if (result == RTCAN) return;

            p2[0]  =  p1[0]  -  ( txz * 0.6);
            p2[1]  =  p1[1]  -  ( txz * 0.5);

			com_rtstart(0, 0, 0, txz * 0.6, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR, _T("br"), RTPOINT,p2, RTSTR_R,s4,  
                        RTSTR_R,s5,     RTSTR,gt1, RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1); 
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);

            ads_entlast(Ename1);
			com_rtstart(0, 0, 0, txz , drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("m"),   RTPOINT,p1, RTSTR_R,s4, 
                        RTSTR_R,s5,     RTSTR  ,_T("S"), RTNONE); 
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts);  
            ads_entlast(Ename2);
            p2[0]  =  p1[0]  +  ( txz * 0.6);
            p2[1]  =  p1[1]  -  ( txz * 0.5);

			com_rtstart(0, 0, 0, txz*0.6, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR, _T("bl"), RTPOINT,p2, RTSTR_R,s4,
                        RTSTR_R,s5,     RTSTR,gt2, RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1); 
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);
            ads_entlast(Ename3);
         }
	  setlayer(_T("C20"), TMP);	//	modified by iknow  
//    sprintf(TMP, "%s", setlayer ("C20"));
      ads_polar(p1,ra,(txz * 1.7),p3);
	  
	  com_rtstart(0, 0, 0, ((txz*1.7)/2), 0, 0);
      ads_command(RTSTR,_T("ellipse"), RTSTR, _T("c"),RTPOINT, p1,RTPOINT,p3,  
                  RTSTR_R,s4,        RTNONE);
	  com_rtsend();

      ads_entlast(Ename4);
	  setlayer(_T("C17"), TMP);	//	modified by iknow  
//    sprintf(TMP, "%s", setlayer ("C17"));

    if ( ddrra   >  0.0 )
       {
        if ( ty == 2)  {
           com_rtstart(0, 0, 0, ddrra, 0, 0);
           ads_command(RTSTR,_T("rotate"),  RTENAME,Ename1,  RTENAME,Ename2,  RTENAME,Ename4,  
                       RTSTR,_T(""),    RTPOINT,p1,   RTSTR_R,s4,  RTNONE);  
		   com_rtsend();
		}
		   
         else { 
			 com_rtstart(0, 0, 0, ddrra,0, 0);
			 ads_command(RTSTR, _T("rotate"),  RTENAME,Ename1,  RTENAME,Ename2,  RTENAME,Ename3,  
                         RTENAME,Ename4,   RTSTR,_T(""),        RTPOINT,p1,      RTSTR_R,s4,  RTNONE);   
			   com_rtsend();
		 }
		   
       }

      //_MSGTable(894);
	  //if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Slap insert point [1,P]:"*/,p1)) !=RTNORM)
	if((result = GetPoint(NULL,_T("\nSlab 삽입점: "),p1)) !=RTNORM)  
          return;
   }
}

/***************************************************************/
void   SMD_IC3_RTN_EXECUTE()
{
      ads_name tts,tts1,Ename1,Ename2,Ename3,Ename4;
      struct  resbuf *ab,*ac;
      double rr,k_lsc,al,rra,ra=0,drra,ddrra,dang,txsz,txszt,txz;
      ads_point p1,p2;
      int result,ty,inp;
      TCHAR NO1[10], NO2[10],rtw[10],rts[10],gt1[10],gt2[10],prompt[80];  
      TCHAR TMP[10]=_T("\0");  

      k_lsc     = cu_ltscl.resval.rreal;
      txsz      = k_lsc    *   3.0;

      ads_rtos(txsz,2,0,NO1);
      rr = txsz / k_lsc;
      ads_rtos(rr,2,0,NO2);

      //_MSGTable(889);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter Text Height<%s|%s>"*/,NO1,NO2);
	  _stprintf(prompt,_T("\n문자 높이<%s|%s>: "),NO1,NO2);  
      result = ads_getreal(prompt, &txszt);
      switch(result)
      {
          case RTNORM : txsz = 	txszt; 
			            break;
          case RTCAN  : return;
      }

      txz     =   txsz;

      //_MSGTable(896);
	  //if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Wall insert point [1,P]:"*/,p1)) !=RTNORM)
	  if((result = GetPoint(NULL,_T("\nWall 삽입점: "),p1)) !=RTNORM)  
          return;

      dang  =  RTD(ra);
      ads_rtos(dang,2,0,NO1);
      //_MSGTable(870);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter or pick angle [2,P]<%s>"*/,NO1);
	  _stprintf(prompt,_T("\n각도 <%s>: "),NO1);  
      result = GetAngle(p1, prompt, &al);
      switch(result)
      {
          case RTNORM : ra = al; break;
          case RTCAN  : return;
      }

      rra    = ra;
      ddrra  = RTD(rra);
      ra     = 0;
      drra   = RTD(ra);

      ty     = 2;
      _itot(ty,NO1,10);  
      //_MSGTable(895);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter Number [2]Group [3]Group<%s>"*/,NO1);
	  _stprintf(prompt,_T("\n그룹 갯수 <2/3>: "));  
      result = ads_getint(prompt, &inp);
      switch(result)
      {
          case RTNORM : ty = inp; break;
          case RTCAN  : return;
      }

      _tcscpy(rtw,_T("1"));  

      while (TRUE)
       {
	     setlayer(_T("C17"), TMP);	//	modified by iknow
//       sprintf(TMP, "%s", setlayer("C17"));  
       if ( ty == 2)
         {
            _tcscpy(rts, _T("\0"));  
            //_MSGTable(897);
			//sprintf(prompt,MsgBUF/*"\n>> Enter  Wall number <%s>:"*/,rtw);
			_stprintf(prompt,_T("\nWall 번호 <%s>: "),rtw);  
            result = ads_getstring(0,prompt,rts);
            if (result == RTCAN) return;
            if (_tcslen(rts) != 0)   _tcscpy(rtw ,rts);  

            p2[0]  =  p1[0]  -  ( txz * 0.4);
            p2[1]  =  p1[1];

            com_rtstart(0, 0, 0, txz, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("m"), RTPOINT,p2, RTSTR_R,s4,  
                        RTSTR_R,s5,     RTSTR,_T("W"), RTNONE);  
			com_rtsend();

            ads_entlast(Ename1);

            p2[0]  =  p1[0]  +  ( txz * 0.2);
            p2[1]  =  p1[1]  -  ( txz * 0.5);
            
			com_rtstart(0, 0, 0, txz * 0.6, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR, _T("bl"), RTPOINT,p2, RTSTR_R,s4,  
                        RTSTR_R,s5,     RTSTR,rtw, RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1);  
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);
            ads_entlast(Ename2);
         }
       else
         {
            //_MSGTable(892);
			//result = ads_getstring(1,MsgBUF/*"\n>> Enter First number :"*/,gt1);
			 result = ads_getstring(1,_T("\nWall의 첫번째 번호: "),gt1);  
            if (result == RTCAN) return;
            //_MSGTable(893);
			//result = ads_getstring(1,MsgBUF/*"\n>> Enter Second number :"*/,gt2);
			result = ads_getstring(1,_T("\nWall의 두번째 번호: "),gt2);  
            if (result == RTCAN) return;

            p2[0]  =  p1[0]  -  ( txz * 0.7);
            p2[1]  =  p1[1]  -  ( txz * 0.5);
    

			com_rtstart(0, 0, 0, txz*0.6, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR, _T("br"), RTPOINT,p2, RTSTR_R,s4,   
                        RTSTR_R,s5,     RTSTR,gt1, RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1); 
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);

            ads_entlast(Ename1);

			com_rtstart(0, 0, 0, txz, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("m"), RTPOINT,p1, RTSTR_R,s4,  
                        RTSTR_R,s5,     RTSTR,_T("W"), RTNONE);  
			com_rtsend();


            ads_ssget(_T("L"),NULL,NULL,NULL,tts);  
            ads_entlast(Ename2);
            p2[0]  =  p1[0]  +  ( txz * 0.6);
            p2[1]  =  p1[1]  -  ( txz * 0.5);

			com_rtstart(0, 0, 0, txz*0.6, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR, _T("bl"), RTPOINT,p2, RTSTR_R,s4,  
                        RTSTR_R,s5,  RTSTR  ,gt2,RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1); 
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);
            ads_entlast(Ename3);
         }
	  setlayer(_T("C20"), TMP);	//	modified by iknow  
//    sprintf(TMP, "%s", setlayer ("C20"));

     //smd_path   =  getenv ("CADP8");
     _tcsncpy(smd_dir,_T("\0"),2048);  

     _stprintf ( smd_dir, _T("%s\0"),acpxDataLocation(8));	//	modified by iknow   
     _tcscat (smd_dir, _T("\\symb\\rw\0")); 
//   sprintf ( smd_dir, "%s\0",acpxDataLocation());
//   strcat (smd_dir, "\\libr\\symb\\rw\0");

	 com_rtstart(0, 0, 0, txz/2, drra, 0);
     ads_command(RTSTR, _T("insert"), RTSTR, smd_dir, RTPOINT, p1, 
		         RTSTR_R,s4,        RTSTR,_T(""),       RTSTR_R,s5,   RTNONE); 
	 com_rtsend();

     ads_entlast(Ename4);
	 setlayer(_T("C17"), TMP);	//	modified by iknow  
//   sprintf(TMP, "s", setlayer ("C17"));

    if ( ddrra   >  0.0 )
    {
        if ( ty == 2) {
			com_rtstart(0, 0, 0, drra, 0, 0);
			ads_command(RTSTR, _T("rotate"), RTENAME,Ename1, RTENAME,Ename2, RTENAME,Ename4, 
                        RTSTR,_T(""), RTPOINT,p1, RTSTR_R,s4, RTNONE); 
		    com_rtsend();
		}
        else  {
			 com_rtstart(0, 0, 0, ddrra, 0, 0);
			 ads_command(RTSTR, _T("rotate"), RTENAME,Ename1,RTENAME,Ename2,RTENAME,Ename3, 
                         RTENAME,Ename4,  RTSTR,_T(""),RTPOINT,p1, RTSTR_R,s4,RTNONE);  
			 com_rtsend();
		}

    }

    //_MSGTable(896);
	//if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Wall insert point [1,P]:"*/,p1)) !=RTNORM)
	if((result = GetPoint(NULL,_T("\nWall 삽입점: "),p1)) !=RTNORM)  
          return;
   }
}

/***************************************************************/
void   SMD_IC4_RTN_EXECUTE()
{
      ads_name tts,tts1;
      struct  resbuf *ab,*ac;
      double rr,k_lsc,ra=0,drra,txsz,txszt,txz;
      ads_point p1,p2;
      int result,ty,inp;
      TCHAR NO1[10], NO2[10],rtw[10],rts[10],gt1[10],gt2[10],prompt[80]; 
      TCHAR TMP[10]=_T("\0"); 

      k_lsc     = cu_ltscl.resval.rreal;
      txsz      = k_lsc    *   3.0;

      ads_rtos(txsz,2,0,NO1);
      rr = txsz / k_lsc;
      ads_rtos(rr,2,0,NO2);

      //_MSGTable(889);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter Text Height<%s|%s>"*/,NO1,NO2);
	  _stprintf(prompt,_T("\n문자 높이 <%s|%s>: "),NO1,NO2); 
      result = ads_getreal(prompt, &txszt);
      switch(result)
      {
          case RTNORM : 
			             txsz = txszt; 
						 break;
          case RTCAN  : return;
      }

      txz     =   txsz;

      //_MSGTable(898);
	  //if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Colum insert point [1,P]:"*/,p1)) !=RTNORM)
	  if((result = GetPoint(NULL,_T("\nColum 삽입점: "),p1)) !=RTNORM) 
          return;

      ra     = 0.0;
      drra   = RTD(ra);

      ty     = 2;
      _itot(ty,NO1,10); 
      //_MSGTable(865);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter Number [2]Group [3]Group<%s>"*/,NO1);
	  _stprintf(prompt,_T("\n그룹 갯수 <2/3>: ")); 
      result = ads_getint(prompt, &inp);
      switch(result)
      {
          case RTNORM : ty = inp; break;
          case RTCAN  : return;
      }

      _tcscpy(rtw,_T("1")); 

      while (TRUE)
       {
		setlayer(_T("C20"), TMP);	//	modified by iknow   
//      sprintf(TMP, "%s", setlayer ("C20"));

        com_rtstart(0, 0, 0, txz*1.6, 0, 0);
        ads_command(RTSTR, _T("polygon"), RTSTR, _T("6"),  
                    RTPOINT, p1, RTSTR,_T("I"), RTSTR_R,s4,RTNONE); 
		com_rtsend();

		setlayer(_T("C17"), TMP);	//	modified by iknow  
//      sprintf(TMP, "%s", setlayer ("C17"));
        if ( ty == 2)
         {
            _tcscpy(rts, _T("\0")); 
            //_MSGTable(899);
			//sprintf(prompt,MsgBUF/*"\n>> Enter Column number <%s>:"*/,rtw);
			_stprintf(prompt,_T("\nColumn 번호 <%s>: "),rtw); 
            result = ads_getstring(0,prompt,rts);
            if (result == RTCAN) return;
            if (_tcslen(rts) != 0)   _tcscpy(rtw ,rts); 

            p2[0]  =  p1[0]  -  ( txz * 0.4);
            p2[1]  =  p1[1];

			com_rtstart(0, 0, 0, txz, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("m"),RTPOINT,p2, RTSTR_R,s4,  
                        RTSTR_R,s5,  RTSTR  ,_T("C"),RTNONE); 
			com_rtsend();

            p2[0]  =  p1[0]  +  ( txz * 0.2);
            p2[1]  =  p1[1]  -  ( txz * 0.5);

			com_rtstart(0, 0, 0, txz*0.6, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR, _T("bl"), RTPOINT,p2,RTSTR_R,s4, 
                        RTSTR_R,s5,  RTSTR,rtw, RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1); 
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);
         }
       else
         {
            //_MSGTable(892);
			//result = ads_getstring(1,MsgBUF/*"\n>> Enter First number :"*/,gt1);
			 result = ads_getstring(1,_T("\nColumn의 첫번째 번호: "),gt1);  
            if (result == RTCAN) return;
            //_MSGTable(893);
			//result = ads_getstring(1,MsgBUF/*"\n>> Enter Second number :"*/,gt2);
			result = ads_getstring(1,_T("\nColumn의 두번째 번호: "),gt2);  
            if (result == RTCAN) return;

            p2[0]  =  p1[0]  -  ( txz * 0.6);
            p2[1]  =  p1[1]  -  ( txz * 0.5);

			com_rtstart(0, 0, 0, txz*0.6, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR, _T("br"), RTPOINT,p2, 
				        RTSTR_R,s4, RTSTR_R,s5,  RTSTR,gt1, RTNONE);
			com_rtsend();

            ads_ssget(_T("L"), NULL, NULL, NULL, tts1); 
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);

			com_rtstart(0, 0, 0, txz, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("m"), RTPOINT,p1,RTSTR_R,s4, 
                        RTSTR_R,s5,     RTSTR,_T("C"), RTNONE); 
			com_rtsend();

            p2[0]  =  p1[0]  +  ( txz * 0.6);
            p2[1]  =  p1[1]  -  ( txz * 0.5);

			com_rtstart(0, 0, 0, txz*0.6, drra, 0);
            ads_command(RTSTR,_T("text"),  RTSTR,_T("j"), RTSTR, _T("bl"), RTPOINT,p2,  
				        RTSTR_R,s4,    RTSTR_R,s5,  RTSTR,gt2,   RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1); 
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);
         }


      //_MSGTable(898);
	  //if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Column insert point [1,P]:"*/,p1)) !=RTNORM)
		if((result = GetPoint(NULL,_T("\nColumn 삽입점: "),p1)) !=RTNORM) 
          return;
   }
}

/***************************************************************/
void   SMD_IC5_RTN_EXECUTE()
{
      ads_name tts,tts1;
      struct  resbuf *ab,*ac;
      double rr,k_lsc,ra=0,drra,txsz,txszt,txz;
      ads_point p1,p2;
      int result,ty,inp;
      TCHAR NO1[10], NO2[10],rtw[10],rts[10],gt1[10],gt2[10],prompt[80]; 
      TCHAR TMP[10]=_T("\0"); 

      k_lsc     = cu_ltscl.resval.rreal;
      txsz      = k_lsc    *   3.0;


      ads_rtos(txsz,2,0,NO1);   
      rr = txsz / k_lsc;
      ads_rtos(rr,2,0,NO2);

      //_MSGTable(889);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter Text Height<%s|%s>"*/,NO1,NO2);
	  _stprintf(prompt,_T("\n문자 높이 <%s|%s>: "),NO1,NO2); 
      result = ads_getreal(prompt, &txszt);
      switch(result)
      {
          case RTNORM : txsz = txszt; break;
          case RTCAN  : return;
      }

      txz     =   txsz;

      //_MSGTable(900);
	  //if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Footing insert point [1,P]:"*/,p1)) !=RTNORM)
	  if((result = GetPoint(NULL,_T("\nFooting 삽입점: "),p1)) !=RTNORM) 
          return;

      ra     = 0.0;
      drra   = RTD(ra);

      ty     = 2;
      _itot(ty,NO1,10); 
      //_MSGTable(895);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter Number [2]Group [3]Group<%s>"*/,NO1);
	  _stprintf(prompt,_T("\n그룹 갯수 <2/3>: ")); 
      result = ads_getint(prompt, &inp);
      switch(result)
      {
          case RTNORM : ty = inp; break;
          case RTCAN  : return;
      }

      _tcscpy(rtw,_T("1")); 
                     
      while (TRUE)
       { 
		setlayer(_T("C20"), TMP);	//	modified by iknow
//      sprintf(TMP, "%s", setlayer ("C20"));

        com_rtstart(0, 0, 0, txz*1.6, 0, 0);
		ads_command(RTSTR,_T("polygon"),  RTSTR, _T("5"), 
                    RTPOINT,p1, RTSTR,_T("I"), RTSTR_R,s4, RTNONE); 
		com_rtsend();
		setlayer(_T("C17"), TMP);	//	modified by iknow
//      sprintf(TMP, "%s", setlayer ("C17"));
       if ( ty == 2)
         {
            _tcscpy(rts, _T("\0")); 
            //_MSGTable(899);
			//sprintf(prompt,MsgBUF/*"\n>> Enter Column number <%s>:"*/,rtw);
			_stprintf(prompt,_T("\nFooting 번호 <%s>: "),rtw);  
            result = ads_getstring(0,prompt,rts);
            if (result == RTCAN) return;
            if (_tcslen(rts) != 0)   _tcscpy(rtw ,rts); 

            p2[0]  =  p1[0]  -  ( txz * 0.3);
            p2[1]  =  p1[1];

			com_rtstart(0, 0, 0, txz, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("m"),RTPOINT,p2, RTSTR_R,s4, 
				        RTSTR_R,s5,  RTSTR  ,_T("F"),RTNONE); 
			com_rtsend();

            p2[0]  =  p1[0]  +  ( txz * 0.2);
            p2[1]  =  p1[1]  -  ( txz * 0.5);

			com_rtstart(0, 0, 0, txz*0.6, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR, _T("bl"), RTPOINT,p2, RTSTR_R,s4, 
                        RTSTR_R,s5,     RTSTR,rtw, RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1); 
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);
         }
       else
         {
            //_MSGTable(892);
			//result = ads_getstring(1,MsgBUF/*"\n>> Enter First number :"*/,gt1);
			 result = ads_getstring(1,_T("\nFooting의 첫번째 번호: "),gt1);  
            if (result == RTCAN) return;
            //_MSGTable(892);
			//result = ads_getstring(1,MsgBUF/*"\n>> Enter Second number :"*/,gt2);
			result = ads_getstring(1,_T("\nFooting의 두번째 번호: "),gt2);  
            if (result == RTCAN) return;

            p2[0]  =  p1[0]  -  ( txz * 0.7);
            p2[1]  =  p1[1]  -  ( txz * 0.5);

			com_rtstart(0, 0, 0, txz*0.6, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("j"),RTSTR,_T("br"),RTPOINT,p2, RTSTR_R,s4,  
                        RTSTR_R,s5,  RTSTR  ,gt1,RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1); 
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);

			com_rtstart(0, 0, 0, txz, drra, txz*0.6);
            ads_command(RTSTR,_T("text"), RTSTR,_T("m"),RTPOINT,p1,RTSTR_R,s4, 
                        RTSTR_R,s5,  RTSTR,_T("F"),RTNONE); 

            p2[0]  =  p1[0]  +  ( txz * 0.4);
            p2[1]  =  p1[1]  -  ( txz * 0.5);

            ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR,_T("bl"), RTPOINT,p2,RTSTR_R ,s6, 
                        RTSTR_R,s5,  RTSTR ,gt2,RTNONE);
			com_rtsend();
			ads_ssget(_T("L"),NULL,NULL,NULL,tts1); 
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);
         }


      //_MSGTable(900);
	  //if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Footing insert point [1,P]:"*/,p1)) !=RTNORM)
	   if((result = GetPoint(NULL,_T("\nFooting 삽입점: "),p1)) !=RTNORM)  
          return;
   }
}
/***************************************************************/
void   SMD_IC6_RTN_EXECUTE()
{
      ads_name tts,tts1,Ename1,Ename2,Ename3,Ename4;
      struct  resbuf *ab,*ac;
      double rr,k_lsc,al,rra,ra=0,drra,ddrra,dang,txsz,txszt,txz;
      ads_point p1,p2,p3;
      int result,ty,inp;
      TCHAR NO1[10], NO2[10],rtw[10],rts[10],gt1[10],gt2[10],prompt[80]; 
      TCHAR TMP[10]=_T("\0"); 

      k_lsc     = cu_ltscl.resval.rreal;
      txsz      = k_lsc    *   3.0;

      ads_rtos(txsz,2,0,NO1);
      rr = txsz / k_lsc;
      ads_rtos(rr,2,0,NO2);

      //_MSGTable(889);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter Text Height<%s|%s>"*/,NO1,NO2);
	  _stprintf(prompt,_T("\n문자 높이 <%s|%s>: "),NO1,NO2); 
      result = ads_getreal(prompt, &txszt);
      switch(result)
      {
          case RTNORM : txsz = txszt; break;
          case RTCAN  : return;
      }

      txz     =   txsz;

      //_MSGTable(901);
	  //if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Beam insert point [1,P]:"*/,p1)) !=RTNORM)
	  if((result = GetPoint(NULL,_T("\nBeam 삽입점: "),p1)) !=RTNORM)  
          return;

      dang  =  RTD(ra);
      ads_rtos(dang,2,0,NO1);
      //_MSGTable(870);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter or pick angle [2,P]<%s>"*/,NO1);
	  _stprintf(prompt, _T("\n각도 <%s>: "), NO1);  
      result = GetAngle(p1, prompt, &al);
      switch(result)
      {
          case RTNORM : ra = al; break;
          case RTCAN  : return;
      }

      rra    = ra;
      ddrra   = RTD(rra);
      ra     = 0;
      drra   = RTD(ra);

      ty     = 2;
      _itot(ty,NO1,10);  
      //_MSGTable(895);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter Number [2]Group [3]Group<%s>"*/,NO1);
	  _stprintf(prompt,_T("\n그룹 갯수 <2/3>: "));  
      result = ads_getint(prompt, &inp);
      switch(result)
      {
          case RTNORM : ty = inp; break;
          case RTCAN  : return;
      }
      
      _tcscpy(rtw,_T("1"));  

      while (TRUE)
       {
		 setlayer(_T("C17"), TMP);	//	modified by iknow         
//       sprintf(TMP, "%s", setlayer("C17"));
       if ( ty == 2)
         {
            _tcscpy(rts, _T("\0"));  
            //_MSGTable(902);
			//sprintf(prompt,MsgBUF/*"\n>> Enter beam number <%s>:"*/,rtw);
			_stprintf(prompt,_T("\nBeam 번호 <%s>: "),rtw);  
            result = ads_getstring(0,prompt,rts);
            if (result == RTCAN) return;
            if (_tcslen(rts) != 0)   _tcscpy(rtw ,rts);  

            p2[0]  =  p1[0]  -  ( txz * 0.4);
            p2[1]  =  p1[1];

			com_rtstart(0, 0, 0, txz, drra, txz*0.6);
            ads_command(RTSTR,_T("text"), RTSTR,_T("m"),RTPOINT,p2,RTSTR_R ,s4,   
                        RTSTR_R,s5,  RTSTR  ,_T("B"),RTNONE);  

            ads_entlast(Ename1);

            p2[0]  =  p1[0]  +  ( txz * 0.2);
            p2[1]  =  p1[1]  -  ( txz * 0.5);
            ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR,_T("bl"),  RTPOINT,p2,  
				        RTSTR_R ,s6,    RTSTR_R,s5,  RTSTR,rtw,   RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1);   
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);
            ads_entlast(Ename2);
         }
       else
         {
            //_MSGTable(892);
			//result = ads_getstring(1,MsgBUF/*"\n>> Enter First number :"*/,gt1);
			 result = ads_getstring(1,_T("\nBeam의 첫번째 번호: "),gt1);   
            if (result == RTCAN) return;
            //_MSGTable(893);
			//result = ads_getstring(1,MsgBUF/*"\n>> Enter Second number :"*/,gt2);
			result = ads_getstring(1,_T("\nBeam의 두번째 번호: "),gt2);   
            if (result == RTCAN) return;

            p2[0]  =  p1[0]  -  ( txz * 0.6);
            p2[1]  =  p1[1]  -  ( txz * 0.5);

			com_rtstart(0, 0, 0, txz*0.6, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("j"),RTSTR,_T("br"), RTPOINT,p2, RTSTR_R,s4,   
                        RTSTR_R,s5,  RTSTR  ,gt1,RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1);   
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);

            ads_entlast(Ename1);
			com_rtstart(0, 0, 0, txz, drra, txz*0.6);
            ads_command(RTSTR,_T("text"), RTSTR,_T("m"),RTPOINT,p1,RTSTR_R ,s4,   
                        RTSTR_R,s5,  RTSTR  ,_T("B"),RTNONE);   
            ads_ssget(_T("L"),NULL,NULL,NULL,tts);  
            ads_entlast(Ename2);
            p2[0]  =  p1[0]  +  ( txz * 0.6);
            p2[1]  =  p1[1]  -  ( txz * 0.5);

            ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR,_T("bl"),RTPOINT,p2,RTSTR_R ,s6,   
                        RTSTR_R,s5,  RTSTR  ,gt2,RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1);   
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);
            ads_entlast(Ename3);
         }
	  setlayer(_T("C20"), TMP);	//	modified by iknow     
//    sprintf(TMP, "%s", setlayer ("C20"));
      ads_polar(p1,ra,(txz * 1.7),p3);
	  com_rtstart(0, 0, 0, ((txz * 1.7) /2), 0, 0);
      ads_command(RTSTR, _T("ellipse"), RTSTR, _T("c"),RTPOINT, p1,RTPOINT,p3,   
                  RTSTR_R,s4, RTNONE);
	  com_rtsend();

     ads_entlast(Ename4);
	 setlayer(_T("C17"), TMP);	//	modified by iknow    
//   sprintf(TMP, "%s", setlayer ("C17"));

    if ( ddrra   >  0.0 )
       {
        if ( ty == 2) {
			com_rtstart(0, 0, 0, ddrra, 0, 0);
			ads_command(RTSTR, _T("rotate"), RTENAME,Ename1,RTENAME,Ename2,RTENAME,Ename4,   
                         RTSTR,_T(""),RTPOINT,p1,RTSTR_R,s4 ,RTNONE);   
			com_rtsend();
		}
         else {
			 com_rtstart(0, 0, 0, ddrra, 0, 0);
			 ads_command(RTSTR, _T("rotate"), RTENAME,Ename1,RTENAME,Ename2,RTENAME,Ename3,   
                         RTENAME,Ename4,RTSTR,_T(""),RTPOINT,p1,RTSTR_R,s4,RTNONE);    
			 com_rtsend();
		 }
       }

      //_MSGTable(901);
	  //if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Beam insert point [1,P]:"*/,p1)) !=RTNORM)
	if((result = GetPoint(NULL,_T("\nBeam 삽입점: "),p1)) !=RTNORM)   
          return;
   }
}

/***************************************************************/
void   SMD_IC7_RTN_EXECUTE()
{
      ads_name tts,tts1,Ename1,Ename2,Ename3;
      struct  resbuf *ab,*ac;
      double rr,k_lsc,al,rra,ra=0,drra,ddrra,dang,txsz,txszt,txz, t1;
      ads_point p1,p2;
      int result,ty,inp;
      TCHAR NO1[10], NO2[10],rtw[10],rts[10],gt1[10],gt2[10],prompt[80],TT[20];   
      TCHAR TMP[10]=_T("\0");   

      k_lsc     = cu_ltscl.resval.rreal;
      txsz      = k_lsc    *   3.0;

      ads_rtos(txsz,2,0,NO1);
      rr = txsz / k_lsc;
      ads_rtos(rr,2,0,NO2);

      //_MSGTable(889);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter Text Height<%s|%s>"*/,NO1,NO2);
	  _stprintf(prompt,_T("\n문자 높이 <%s|%s>: "),NO1,NO2);   
      result = ads_getreal(prompt, &txszt);
      switch(result)
      {
          case RTNORM : txsz = txszt; break;
          case RTCAN  : return;
      }

      txz     =   txsz;

      //_MSGTable(890);
	  //if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Girder insert point [1,P]:"*/,p1)) !=RTNORM)
	  if((result = GetPoint(NULL,_T("\nGirder 삽입점: "),p1)) !=RTNORM)   
          return;

      dang  =  RTD(ra);
      ads_rtos(dang,2,0,NO1);
      //_MSGTable(870);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter or pick angle [2,P]<%s>"*/,NO1);
	  _stprintf(prompt,_T("\n각도 <%s>: "),NO1);   
      result = GetAngle(p1, prompt, &al); 
      switch(result)
      {
          case RTNORM : ra = al; break;
          case RTCAN  : return;
      }

      rra    = ra;
      ddrra   = RTD(rra);
      ra     = 0;
      drra   = RTD(ra);

      ty     = 2;
      _itot(ty,NO1,10);  
      //_MSGTable(895);
	  //sprintf(prompt,MsgBUF/*"\n>>Enter Number [2]Group [3]Group<%s>"*/,NO1);
	  _stprintf(prompt,_T("\n그룹 갯수 <2/3>: "));  
      result = ads_getint(prompt, &inp);
      switch(result)
      {
          case RTNORM : ty = inp; break;
          case RTCAN  : return;
      }
      
      _tcscpy(rtw,_T("1"));  

      while (TRUE)
       {
		setlayer(_T("C17"), TMP);	//	modified by iknow    
//      sprintf(TMP, "%s", setlayer("C17"));
       if ( ty == 2)
         {
            _tcscpy(TT, _T("\0"));   
            //_MSGTable(903);
			//sprintf(prompt,MsgBUF/*"\n>> Enter First  Text<1>:"*/);
			_stprintf(prompt,_T("\nGirder의 첫번째 문자 <1>: "));   
            result = ads_getstring(0,prompt,TT);
            if (result == RTCAN) return;
            _tcscpy(rts, _T("\0"));   
            //_MSGTable(904);
			//sprintf(prompt,MsgBUF/*"\n>> Enter Second  Text <%s>:"*/,rtw);
			_stprintf(prompt,_T("\nGirder의 두번째 문자 <%s>: "),rtw);   
            result = ads_getstring(0,prompt,rts);
            if (result == RTCAN) return;
            if (_tcslen(rts) != 0)   _tcscpy(rtw ,rts);   

            p2[0]  =  p1[0]  -  ( txz * 0.4);
            p2[1]  =  p1[1];
			p2[2]  =  0.0;					   

            com_rtstart(0, 0, 0, txz, drra, txz*0.6);
            ads_command(RTSTR,_T("text"), RTSTR,_T("m"),RTPOINT,p2, RTSTR_R,s4,   
                        RTSTR_R,s5,  RTSTR  ,TT,RTNONE);
            ads_entlast(Ename1);

			// Eun code -------- start 97.6.9
			t1 = (_tcslen(TT) % 2);   
			if(t1 == 0)	t1 = _tcslen(TT)/2 - 0.5;   
			else		t1 = _tcslen(TT)/2;   

            p2[0]  =  p1[0]  +  (txz * t1);		// ( txz * 0.2)
            p2[1]  =  p1[1]  -  ( txz * 0.5);
			p2[2]  =  0.0;
			// Eun code -------- end 97.6.9

            ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR,_T("bl"),RTPOINT,p2,RTSTR_R,s6,   
                        RTSTR_R,s5,  RTSTR, rtw, RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1);   
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);
            ads_entlast(Ename2);
         }
       else
         {
            //_MSGTable(905);
			//result = ads_getstring(1,MsgBUF/*"\n>> Enter  First  Text :"*/,gt1);
			 result = ads_getstring(1,_T("\nGirder의 첫번째 문자: "),gt1);   
            if (result == RTCAN) return;
            //_MSGTable(906);
			//result = ads_getstring(1,MsgBUF/*"\n>> Enter  Second Text<1> :"*/,TT);
			result = ads_getstring(1,_T("\nGirder의 두번째 문자: "),TT);   
            if (result == RTCAN) return;
            //_MSGTable(907);
			//result = ads_getstring(1,MsgBUF/*"\n>> Enter  Third  Text :"*/,gt2);
			result = ads_getstring(1,_T("\nGirder의 세번째 문자: "),gt2);  
            if (result == RTCAN) return;

			t1 = (_tcslen(TT) % 2);  
			if(t1 == 0)	t1 = _tcslen(TT)/2;  
			else		t1 = _tcslen(TT)/2 + 0.5;  

            p2[0]  =  p1[0]  -  ( txz * t1);
            p2[1]  =  p1[1]  -  ( txz * 0.5);
			p2[2]  =  0.0;

			com_rtstart(0, 0, 0, txz*0.6, drra, 0);
            ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR,_T("br"),RTPOINT,p2,RTSTR_R,s4,   
                        RTSTR_R, s5,  RTSTR  ,gt1,RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1);   
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);

            ads_entlast(Ename1);
			com_rtstart(0, 0, 0, txz, drra, txz*0.6);
            ads_command(RTSTR,_T("text"), RTSTR,_T("m"),RTPOINT,p1,RTSTR_R, s4,   
                        RTSTR_R,s5,  RTSTR  ,TT,RTNONE);
            ads_ssget(_T("L"),NULL,NULL,NULL,tts);   
            ads_entlast(Ename2);
            p2[0]  =  p1[0]  +  ( txz * t1);
            p2[1]  =  p1[1]  -  ( txz * 0.5);
			p2[2]  =  0.0;

            ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR,_T("bl"), RTPOINT,p2, RTSTR_R,s6,   
                        RTSTR_R,s5,     RTSTR,gt2, RTNONE);
			com_rtsend();

            ads_ssget(_T("L"),NULL,NULL,NULL,tts1);  
            ads_ssname(tts1,0,tts);
            ab = ads_entget(tts);
            ac = assoc(ab,41);
            ac->resval.rreal  =  0.8;
            ads_entmod(ab);
            ads_entlast(Ename3);
         }


    if ( ddrra   >  0.0 )
       {
        if ( ty == 2)  {
			com_rtstart(0, 0, 0, ddrra, 0, 0);
			ads_command(RTSTR, _T("rotate"), RTENAME,Ename1,RTENAME,Ename2,   
                      RTSTR,_T(""),RTPOINT,p1,RTSTR_R, s4, RTNONE);   
			com_rtsend();
		}

         else  {
			 com_rtstart(0, 0, 0, ddrra, 0, 0);
			 ads_command(RTSTR, _T("rotate"), RTENAME,Ename1,RTENAME,Ename2,RTENAME,Ename3,   
                      RTSTR,_T(""),RTPOINT,p1,RTSTR_R,s4,RTNONE);    
			 com_rtsend();
		 }
       }

      //_MSGTable(890);
	  //if((result = ads_getpoint(NULL,MsgBUF/*"\n>>Girder insert point [1,P]:"*/,p1)) !=RTNORM)
	if((result = GetPoint(NULL,_T("\nGirder 삽입점: "),p1)) !=RTNORM)   
          return;
   }
}

void clear_draw(ads_hdlg hdlg,TCHAR *act_name)   
{
    short img_x,img_y;

    ads_dimensions_tile(hdlg,act_name,&img_x,&img_y);
    ads_start_image(hdlg,act_name);
    ads_fill_image(0,0,img_x,img_y,0);
    ads_end_image();
}

void vspointdraw(ads_point pt1,ads_point pt2,ads_real vsx_y,ads_real y,short color)
{
    short x1,y1,x2,y2;

    x1=ROUND(pt1[0]*y/vsx_y);
    y1=ROUND(pt1[1]*y/vsx_y);

    x2=ROUND(pt2[0]*y/vsx_y);
    y2=ROUND(pt2[1]*y/vsx_y);

    ads_vector_image(x1,y1,x2,y2,color);
}

void vspointcircle(ads_point svspt,ads_real sclx,ads_real vsx_y,ads_real y,short color)
{
    ads_point chop1,chop2;
    ads_real stang,lpsang,lpeang,edang;
    short x1,y1,x2,y2;

    stang=0.0;
    lpsang=0.0;
    lpeang=0.0;
    edang=DTR(360);

    while(1){
       ads_polar(svspt,lpsang,sclx,chop1);
       ads_polar(svspt,lpeang,sclx,chop2);

       x1=ROUND(chop1[0]*y/vsx_y);
       y1=ROUND(chop1[1]*y/vsx_y);

       x2=ROUND(chop2[0]*y/vsx_y);
       y2=ROUND(chop2[1]*y/vsx_y);
       ads_vector_image(x1,y1,x2,y2,color);

       lpsang=lpeang;
       lpeang=lpeang+DTR(2);
       if(edang<lpeang) break;
    }
}
