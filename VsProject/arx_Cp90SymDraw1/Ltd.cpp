#include "stdafx.h"
/*----- Header file define -----*/
#include "header.h"
#include "ltd.h"


int cadp_help(TCHAR *cmd_name,short sld_exist); 



extern "C"
void WaterRibLineDraw()
{
   ads_printf(_T("\n>> Water, Rib, Line Draw")); 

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

	LTD();
}
/*----------------------------------------------------------------------------*/
int LTD()
{
   int dcl_id,dbstatus;
   ads_hdlg hdlg;
   int i,retcode;
   TCHAR TMP[10]=_T("\0"); 
   TCHAR *iconArray[] = { _T("0"), _T("1"), _T("2"), _T("3"), _T("4"), _T("5"), _T("6"), _T("7"), _T("8") }; 

   TCHAR *IconType[]={_T("CADP1(dtool0)"),_T("CADP1(dtool1)"),_T("CADP1(dtool2)"), 
                     _T("CADP1(dtool3)"),_T("CADP1(dtool4)"),_T("CADP1(dtool5)"), 
                     _T("CADP1(dtool6)"),_T("CADP1(dtool7)"),_T("CADP1(dtool8)")}; 
   cpads_init();

   setlayer(_T("C02"), TMP);	//	modified by iknow   
// sprintf(TMP, "%s", setlayer("C02"));

	TCHAR buf[_MAX_PATH];   
	SearchDCLPath(_T("DTOOL.DCL"), buf);  
   //if (ads_load_dialog(SearchDCLPath("DTOOL.DCL"),&dcl_id) == RTNORM)
   if (ads_load_dialog(buf, &dcl_id) == RTNORM) // modified by lado
   {
       if(ads_new_dialog(_T("dtool"),dcl_id,NULLCB,&hdlg) != RTNORM){  
           //_MSGTable(815);
		   //ads_printf(MsgBUF/*"Unable to initialize dialogue box called \"hello\"\n"*/);
		   ads_printf(_T("\n<*ERROR*> 대화상자를 초기화 할 수 없습니다."));  
           ads_unload_dialog(dcl_id);
           cpads_reco();
           ads_retvoid();
           return RTERROR;
       }

       for(i = 0;i < 9; i++){
          ads_action_tile(hdlg,iconArray[i],ltd_icon);
          c_sld_image(hdlg,iconArray[i],IconType[i]);
       }
       ads_action_tile(hdlg,_T("help"),(CLIENTFUNC)ltd_help);  
       ads_start_dialog(hdlg,&dbstatus);
       ads_unload_dialog(dcl_id);

       if(dbstatus){
          switch(linetype){
              case 0: retcode=spl();        break;
              case 1: retcode=dol();        break;
              case 2: retcode=offline();    break;
              case 3: retcode=cdline();     break;
              case 4: retcode=wrline(_T('W'));  break; 
              case 5: retcode=wrline(_T('R'));  break; 
              case 6: retcode=rib();        break;
              case 7: retcode=wrline(_T('X'));  break; 
              case 8: retcode=ltd_cl();
          }
       }
   }
   cpads_reco();
   ads_retvoid();
   return retcode;

}
void CALLB ltd_help()
{
    int i;
    TCHAR *ltd_sld_name[18]={_T("CADPH(ltdh01)"),_T("CADPH(ltdh02)"),_T("CADPH(ltdh03)"),
                            _T("CADPH(ltdh04)"),_T("CADPH(ltdh05)"),_T("CADPH(ltdh06)"),
                            _T("CADPH(ltdh07)"),_T("CADPH(ltdh08)"),_T("CADPH(ltdh09)"),
                            _T("CADPH(ltdh10)"),_T("CADPH(ltdh11)"),_T("CADPH(ltdh12)"),
                            _T("CADPH(ltdh13)"),_T("CADPH(ltdh14)"),_T("CADPH(ltdh15)"),
                            _T("CADPH(ltdh16)"),_T("CADPH(ltdh17)"),_T("CADPH(ltdh18)")};

    TCHAR *ltd_sld_text[18]={_T("    1.1 ICON-1"),  _T("    1.2 Result"),
                           _T("    2.1 ICON-2"),  _T("    2.2 Result"),
                           _T("    3.1 ICON-3"),  _T("    3.2 Result"),
                           _T("    4.1 ICON-4"),  _T("    4.2 Result"),
                           _T("    5.1 ICON-5"),  _T("    5.2 Result"),
                           _T("    6.1 ICON-6"),  _T("    6.2 Result"),
                           _T("    7.1 ICON-7"),  _T("    7.2 Result"),
                           _T("    8.1 ICON-8"),  _T("    8.2 Result"),
                           _T("    9.1 ICON-9"),  _T("    9.2 Result")};

    sld_NUM=18;

    for(i=0;i<SLD_NUM;i++)
    {
      _stprintf(sld_NAME[i],_T("\0"));
      _stprintf(sld_TEXT[i],_T("\0"));
    }
    for(i=0;i<sld_NUM;i++){
        _stprintf(sld_NAME[i],_T("%s"),ltd_sld_name[i]);
        _stprintf(sld_TEXT[i],_T("%s"),ltd_sld_text[i]);
    }

    cadp_help(_T("LTD"),1);
}
/*----------------------------------------------------------------------------*/
void CALLB ltd_icon(ads_callback_packet *cpkt)

{
    TCHAR s_i[TILE_STR_LIMIT];
    ads_get_attr_string(cpkt->tile, _T("key"), s_i, TILE_STR_LIMIT);
    linetype = _ttoi(s_i);
}
/*----------------------------------------------------------------------------*/
int spl()
{

    ads_point pt1,pt2;
    ads_real  ang;
    int check;

    set_var_int(_T("ORTHOMODE"),0);

    //_MSGTable(431);
	//if(ads_getpoint(NULL,MsgBUF/*"\n>>First  point  [1.P]   <*INT*>  :  "*/,pt1)!= RTNORM)
	if(GetPoint(NULL,_T("\n시작점: "),pt1)!= RTNORM)
       return RTERROR;
    //_MSGTable(678);
	//if(ads_getpoint(pt1,MsgBUF/*"\n>>Second point [2.P] : "*/,pt2) != RTNORM)
	if(GetPoint(pt1,_T("\n다음점: "),pt2) != RTNORM)
       return RTERROR;
    ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt2,RTSTR,_T(""),RTNONE);


    ang=ads_angle(pt1,pt2 );
    ads_command(RTSTR,_T("snap"),RTSTR,_T("r"),RTSTR,_T(""),RTANG,RTD(ang),RTNONE);

    set_var_int(_T("ORTHOMODE"),1);

    while(1){
        Cpoint(pt1,pt2);
        //_MSGTable(530);
		//check=ads_getpoint(pt1,MsgBUF/*"\n>>Next point [3,P] : "*/,pt2);
		check=GetPoint(pt1,_T("\n다음점: "),pt2);
        if(check!=RTNORM) break;
        ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt2,RTSTR,_T(""),RTNONE);
     }
     ads_command(RTSTR,_T("snap"),RTSTR,_T("r"),RTSTR,_T(""),RTANG,-RTD(ang),RTNONE);
     return RTNORM;

}

int dol()
{
    TCHAR str[20],prompt[50],wer[10];
    ads_real inp,wid2,ang,angp,angm,ang1,ang2,thk;
    ads_point pt1,pt2,pt3,sp,sp2,pt1p,pt1m,spp,pt2p,pt2m,spm,
              cpt2p,p2p,cpt2m,pt3p,pt3m,p2m,p1,p2,npt,cpt3p,cpt3m;
    int retcode,check=2;


    if(!ltd_width) ltd_width=100.0;
    set_var_int(_T("osmode"), 0);
    set_var_int(_T("pickbox"), 0);

    if((retcode=ads_rtos(ltd_width,2,-1,str))!=RTNORM) return retcode;
    //_MSGTable(846);
	//sprintf(prompt,MsgBUF/*"\n>> Width of double line <%s> :"*/,str);
	_stprintf(prompt,_T("\n이중선의 폭 <%s>: "),str);
    retcode=ads_getreal(prompt,&inp);

    if(retcode!=RTNORM && retcode!=RTNONE)  return retcode;
    if(retcode==RTNORM) ltd_width=inp;
    wid2=ltd_width/2;

    //_MSGTable(780);
	//if((retcode=ads_getpoint(NULL,MsgBUF/*"\n>> Start  point [1.P]  : "*/,pt1)) != RTNORM)
	if((retcode=GetPoint(NULL,_T("\n시작점: "),pt1)) != RTNORM)
        return retcode;

    //_MSGTable(532);
	//if((retcode=ads_getpoint(pt1,MsgBUF/*"\n>>  Next point  [N.P]  :  "*/,pt2)) != RTNORM)
	if((retcode=GetPoint(pt1,_T("\n다음점: "),pt2)) != RTNORM)
        return retcode;

    ang=ads_angle(pt1,pt2);
    angp=ang+PI/2;
    angm=ang-PI/2;

    ads_polar(pt1,angp,wid2,pt1p);
    ads_polar(pt1,angm,wid2,pt1m);
    ads_polar(pt2,angp,wid2,pt2p);
    ads_polar(pt2,angm,wid2,pt2m);

    if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,pt1p,RTPOINT,pt2p,
                RTSTR,_T(""),RTNONE))==RTERROR)  return RTERROR;

    if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,pt1m,RTPOINT,pt2m,
                  RTSTR,_T(""),RTNONE))==RTERROR) return RTERROR;

    Cpoint(sp,pt1);  Cpoint(spp,pt1p); Cpoint(spm,pt1m);
    Cpoint(sp2,pt2); Cpoint(pt3,pt2);

    while(1){
        if(check==1){
           ads_initget(8,_T("Close"));
           //if((retcode=ads_getpoint(pt2,"\n>> Close/Next point [N.P] : ", pt3))<0){
		   if((retcode=GetPoint(pt2,_T("\n닫기(C)/<다음점>: "), pt3))<0){
              if(retcode == RTKWORD && ads_getinput(wer) == RTNORM)
                  check=2;
              else break;
           }
           else check=0;      /* point */
        }
        else{
           ads_initget(8,_T("Close Undo"));
           //if((retcode=ads_getpoint(pt2,"\n>> Close/Undo/Next point [N.P] : ", pt3)) <0){
		   if((retcode=GetPoint(pt2,_T("\n닫기(C)/취소(U)/<다음점>: "), pt3)) <0){
              if(retcode == RTKWORD && ads_getinput(wer) == RTNORM){
                  if(!_tcsicmp(wer,_T("Close"))) check=2;
                  else if(!_tcsicmp(wer,_T("Undo"))) check=1;
                  else{
                     retcode=RTERROR;
                     break;
                  }
              }
              else break;
           }
           else
            if(retcode == RTNORM)
                 check=0;  /* point */
            else return retcode;
        }
        if(check==1){
            ads_command(RTSTR,_T("erase"),RTPOINT,pt3p,RTPOINT,pt3m,RTSTR,_T(""),RTNONE);

            ads_command(RTSTR,_T("change"),RTPOINT,cpt2p,RTSTR,_T(""),RTPOINT,p2p,RTNONE);
            ads_command(RTSTR,_T("change"),RTPOINT,cpt2m,RTSTR,_T(""),RTPOINT,p2m,RTNONE);


            Cpoint(pt1,p1);   Cpoint(pt2,p2);
            Cpoint(pt2p,p2p); Cpoint(pt2m,p2m);
        }
        else{
            if(check==2){ Cpoint(npt,sp);}
            else        { Cpoint(npt,pt3);}

            ang1=ads_angle(pt1,pt2);
            ang2=ads_angle(pt2,npt);
            angp=(PI+ang1+ang2)/2;
            angm=PI+angp;
            ang=PI+ang1-angp;
            thk=wid2 / sin(ang);
            ads_polar(pt2,angp,thk,cpt2p);
            ads_polar(pt2,angm,thk,cpt2m);

            ads_command(RTSTR,_T("change"),RTPOINT,pt2p,RTSTR,_T(""),RTPOINT,cpt2p,RTNONE);
            ads_command(RTSTR,_T("change"),RTPOINT,pt2m,RTSTR,_T(""),RTPOINT,cpt2m,RTNONE);

            if(check==2){

               ang1=ads_angle(pt2,sp);
               ang2=ads_angle(sp,sp2);
               angp=(PI+ang1+ang2)/2;
               angm=PI+angp;
               ang=PI+ang1-angp;
               thk=wid2/sin(ang);
               ads_polar(sp,angp,thk,cpt3p);
               ads_polar(sp,angm,thk,cpt3m);

               ads_command(RTSTR,_T("change"),RTPOINT,spp,RTSTR,_T(""),RTPOINT,cpt3p,RTNONE);
               ads_command(RTSTR,_T("change"),RTPOINT,spm,RTSTR,_T(""),RTPOINT,cpt3m,RTNONE);
               ads_command(RTSTR,_T("line"),RTPOINT,cpt2p,RTPOINT,cpt3p,RTSTR,_T(""),RTNONE);
               ads_command(RTSTR,_T("line"),RTPOINT,cpt2m,RTPOINT,cpt3m,RTSTR,_T(""),RTNONE);

               retcode=RTNORM;
               break;
            }
            else{
                ang1=ads_angle(pt2,pt3);
                angp=ang1+PI/2;
                angm=ang1-PI/2;

                ads_polar(pt3,angp,wid2,pt3p);
                ads_polar(pt3,angm,wid2,pt3m);

                ads_command(RTSTR,_T("line"),RTPOINT,cpt2p,RTPOINT,pt3p,RTSTR,_T(""),RTNONE);
                ads_command(RTSTR,_T("line"),RTPOINT,cpt2m,RTPOINT,pt3m,RTSTR,_T(""),RTNONE);

                Cpoint(p1,pt1);    Cpoint(p2,pt2);   Cpoint(p2p,pt2p);
                Cpoint(p2m,pt2m);  Cpoint(pt1,pt2);  Cpoint(pt2,pt3);
                Cpoint(pt2p,pt3p); Cpoint(pt2m,pt3m);
            }

        }
    }
    return retcode;
}

int offline()
{
    ads_real inp,rang,angp,angm,dist;
    ads_point spo,epo,spo1,epo1,sp,ep2a,int1,fil,spo3,epo3,mp,mp2;
    TCHAR wer[10],prompt[50],str[20];
    int retcode,check,success;

    set_var_int(_T("HIGHLIGHT"),0);

    if(!wtf) wtf=100.0;
    if((retcode=ads_rtos(wtf,2,-1,str))!=RTNORM)
        return retcode;

    //_MSGTable(362);
	//strcpy(prompt,MsgBUF/*"\n>> Enter offset distance <"*/);
    //strcat(prompt,str);
    //strcat(prompt,"> : ");
	_stprintf(prompt, _T("\n변위 <%s>: "), str);
    success = ads_getreal(prompt,&inp);
    switch(success)
    {
       case RTCAN  : return RTNORM;
       case RTNORM : wtf=inp; break;
       default     : wtf=_ttoi(str); break;
    }


    ads_initget(1+2+4,_T("Left Right"));
    //if((retcode=ads_getkword("\n>> <L>eft / <R>ight ? : ",wer)) != RTNORM)
	if((retcode=ads_getkword(_T("\n왼쪽(L)/오른쪽(R): "),wer)) != RTNORM)
        return retcode;

    set_var_int(_T("OSMODE"),33);

    //_MSGTable(780);
	//if((retcode=ads_getpoint(NULL,MsgBUF/*"\n>> Start  point [1.P]  : "*/,spo)) != RTNORM)
	if((retcode=GetPoint(NULL,_T("\n시작점: "),spo)) != RTNORM)
        return retcode;

    //_MSGTable(532);
	//if((retcode=ads_getpoint(spo,MsgBUF/*"\n>>  Next point  [N.P]  :  "*/,epo)) != RTNORM)
	if((retcode=GetPoint(spo,_T("\n다음점: "),epo)) != RTNORM)
        return retcode;

    rang=ads_angle(spo,epo);
    angp=rang+PI/2;
    angm=rang-PI/2;
    if(_tcsicmp(wer,_T("Left"))){
       ads_polar(spo,angm,wtf,spo1);
       ads_polar(epo,angm,wtf,epo1);
    }
    else{
       ads_polar(spo,angp,wtf,spo1);
       ads_polar(epo,angp,wtf,epo1);
    }

    set_var_int(_T("OSMODE"),0);

    if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,spo1,RTPOINT,epo1,
                  RTSTR,_T(""),RTNONE))!=RTNORM)
        return retcode;

    rang=ads_angle(spo1,epo1);
    dist=ads_distance(spo1,epo1);
    ads_polar(spo1,rang,dist/2,mp);

    Cpoint(sp,spo);

    while(1){
       set_var_int(_T("OSMODE"),33);

       //_MSGTable(532);
	   //if((retcode=ads_getpoint(epo,MsgBUF/*"\n>> Next point [N.P] : "*/,ep2a)) != RTNORM)
	   if((retcode=GetPoint(epo,_T("\n다음점: "),ep2a)) != RTNORM)
           break;

       set_var_int(_T("OSMODE"),0);

       rang=ads_angle(epo,ep2a);
       angp=rang+PI/2;
       angm=rang-PI/2;
       if(_tcsicmp(wer,_T("Left"))){
          ads_polar(epo,angm,wtf,spo3);
          ads_polar(ep2a,angm,wtf,epo3);
       }
       else{
          ads_polar(epo,angp,wtf,spo3);
          ads_polar(ep2a,angp,wtf,epo3);
       }
       if((retcode=IntersPoint(spo1,epo1,spo3,epo3,0,int1))!= RTNORM)
          break;
        check=retcode;

        if(check!=RTNORM)   Cpoint(fil,int1);

       if((retcode=ads_command(RTSTR,_T("erase"),RTPOINT,spo1,RTSTR,_T(""),RTNONE))!=RTNORM)
          break;
       if(check==RTNORM){

          if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,spo1,RTPOINT,int1,
                                  RTSTR,_T(""),RTNONE))!=RTNORM)  break;
          if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,int1,RTPOINT,epo3,
                                  RTSTR,_T(""),RTNONE))!=RTNORM)  break;
          Cpoint(spo,epo); Cpoint(epo,ep2a);
          Cpoint(spo1,int1); Cpoint(epo1,epo3);

       }
       else{

          if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,spo1,RTPOINT,epo3,
                  RTSTR,_T(""),RTNONE))!=RTNORM)  break;

          Cpoint(spo,epo); Cpoint(epo,ep2a); Cpoint(epo1,epo3);
       }

       if(ep2a[0]==sp[0] && ep2a[1]==sp[1]){

          rang=ads_angle(int1,epo3);
          dist=ads_distance(int1,epo3);
          ads_polar(int1,rang,dist/2,mp2);
          if((retcode=ads_command(RTSTR,_T("fillet"),RTPOINT,mp,RTPOINT,mp2,RTNONE))!=RTNORM)
          break;
       }
       retcode=RTNORM;
    }
    return retcode;
}

int cdline()
{
    ads_point p1p,p2p,p1m,p2m,pp1m,pp2m,pp1p,pp2p,sp,ep,p1,p2;
    ads_name l1,l2;
    ads_real hwid,rang,angp,angm;
    int retcode,bit=1,flag=0;
    struct resbuf *rbpt1,*rbpt2;
    TCHAR msg[50],str[20], TMP[10]=_T("\0");

    //_MSGTable(780);
	//if((retcode=ads_getpoint(NULL,MsgBUF/*"\n>>  Start point  [1.P] :  "*/,sp)) != RTNORM){
	if((retcode=GetPoint(NULL,_T("\n시작점: "),sp)) != RTNORM){
         return retcode;
    }
    while(1){
       //_MSGTable(532);
	   //if((retcode=ads_getpoint(sp,MsgBUF/*"\n>>  Next point  [N.P] :  "*/,ep)) != RTNORM)
		if((retcode=GetPoint(sp,_T("\n다음점: "),ep)) != RTNORM)
           break;
       if(width>0.0){
         if((retcode=ads_rtos(width,2,-1,str))!=RTNORM) break;
         //_MSGTable(321);
		 //sprintf(msg,MsgBUF/*"\n>> Double line width <%s>:"*/,str);
		 _stprintf(msg,_T("\n이중선의 폭 <%s>: "),str);
         bit=(int)(bit/2)*2;
       }
       else
	   {
          //_MSGTable(320);
		  //strcpy(msg,MsgBUF/*"\n>> Double line width : "*/);
		   _stprintf(msg,_T("\n이중선의 폭: "));
	   }

      //ads_initget(bit,"");
      if((retcode=GetDist(NULL,msg,&width))<0)
              break;
       hwid=width/2;

      rang=ads_angle(sp,ep);
      angp=rang+PI/2;
      angm=rang-PI/2;

      set_var_int(_T("OSMODE"),0);

	  setlayer(_T("C01"), TMP);	//	modified by iknow
//    sprintf(TMP, "%s", setlayer("C01"));
      if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,sp,RTPOINT,ep,
                  RTSTR,_T(""),RTNONE))!=RTNORM) break;

	  setlayer(_T("C02"), TMP);	//	modified by iknow
//    sprintf(TMP, "%s", setlayer("C02"));


      ads_polar(sp,angp,hwid,p1p);
      ads_polar(ep,angp,hwid,p2p);
      ads_polar(sp,angm,hwid,p1m);
      ads_polar(ep,angm,hwid,p2m);

      if(flag){
         IntersPoint(pp1m,pp2m,p1m,p2m,0,p1);
         IntersPoint(pp1p,pp2p,p1p,p2p,0,p2);

         rbpt1=ads_entget(l1);
         rbpt2=ads_entget(l2);

         mod_pts(rbpt1,p1,OTHERPTS_GC);
         mod_pts(rbpt2,p2,OTHERPTS_GC);

         Cpoint(p1m,p1);
         Cpoint(p1p,p2);
      }
      if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,p1m,RTPOINT,p2m,
                  RTSTR,_T(""),RTNONE))!=RTNORM)  break;
      if((retcode=ads_entlast(l1))!=RTNORM) break;

      if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,p1p,RTPOINT,p2p,
                  RTSTR,_T(""),RTNONE))!=RTNORM)  break;
      if((retcode=ads_entlast(l2))!=RTNORM) break;

      Cpoint(pp1m,p1m); Cpoint(pp2m,p2m);
      Cpoint(pp1p,p1p); Cpoint(pp2p,p2p);
      Cpoint(sp,ep);

      flag=1;
      retcode=RTNORM;

    }
    return retcode;
}

int wrline(TCHAR ch)
{
   ads_point p1,pe,ps,p2,p3,p4,p5,p6,p7;
   ads_real dis,sng,scale;
   int retcode,i,sf;

   //_MSGTable(780);
   //if((retcode=ads_getpoint(NULL,MsgBUF/*"\n>>  Start point  [1.P]  :  "*/,p1)) != RTNORM)
   if((retcode=GetPoint(NULL,_T("\n시작점: "),p1)) != RTNORM)
         return retcode;
   while(1){
      //_MSGTable(532);
	  //if((retcode=ads_getpoint(p1,MsgBUF/*"\n>>  Next point  [N.P]  :  "*/,pe)) != RTNORM)
	   if((retcode=GetPoint(p1,_T("\n다음점: "),pe)) != RTNORM)
        return retcode;

      dis=ads_distance(p1,pe);
      sng=ads_angle(p1,pe);
      Cpoint(ps,p1);
      scale=cu_ltscl.resval.rreal;
      sf=(int)(dis/(20*scale));

      ads_polar(p1, sng,           17*scale,  p2);
      ads_polar(p2, sng-DTR(90.0), 1.5*scale, p3);
      ads_polar(p2, sng+DTR(90.0), 1.5*scale, p5);
      ads_polar(p2, sng,           1.5*scale, p4);

      ads_polar(p5, ads_angle(p5,p4), ads_distance(p5,p4)*2, p6);
      ads_polar(p3, ads_angle(p3,p4), ads_distance(p3,p4)*2, p7);

      set_var_int(_T("OSMODE"),0);

      for(i=0;i<sf;i++){
         if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,p1,RTPOINT,p2,
                                 RTSTR,_T(""),RTNONE))==RTERROR)
            return RTERROR;
         switch(ch){
            case _T('W'): if((retcode=ads_command(RTSTR,_T("arc"),RTPOINT,p3,RTPOINT,p4,
                                          RTPOINT,p5,RTNONE))==RTERROR)
                         return RTERROR;
                      break;

            case _T('R'): if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,p3,RTPOINT,p4,
                                          RTPOINT,p5,RTSTR,_T(""),RTNONE))==RTERROR)
                         return RTERROR;
                      break;

            case _T('X'): if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,p3,RTPOINT,p7,RTSTR,_T(""),RTNONE))==RTERROR)
                         return RTERROR;
                      if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,p5,RTPOINT,p6,RTSTR,_T(""),RTNONE))==RTERROR)
                         return RTERROR;
         }

         ads_polar(p1, sng,           20*scale,  p1);
         ads_polar(p1, sng,           17*scale,  p2);
         ads_polar(p2, sng-DTR(90.0), 1.5*scale, p3);
         ads_polar(p2, sng+DTR(90.0), 1.5*scale, p5);
         ads_polar(p2, sng,           1.5*scale, p4);

         ads_polar(p5, ads_angle(p5,p4), ads_distance(p5,p4)*2, p6);
         ads_polar(p3, ads_angle(p3,p4), ads_distance(p3,p4)*2, p7);
      }

      ads_polar(ps, sng,sf*20*scale, p1);
      
	  if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,p1,RTPOINT,pe,RTSTR,_T(""),RTNONE))==RTERROR)
         return RTERROR;

      if(ch==_T('W'))   {
		  //_MSGTable(837);
		  ads_printf(_T("\nWaste pipe length(m): "));
	  }
      else {
		  //_MSGTable(646);
		  ads_printf(_T("\nRain water pipe length(m): "));
	  }
      Cpoint(p1,pe);
   }

}


int rib()
{
	int nVer =0;

//	struct resbuf CurVer;  //blocked by iknow
    int retcode,ribloop,ribmidloop,ribif,retssget=RTERROR,retssname=RTERROR,success;
    TCHAR kw[20],msg[50],str[20], str_ribloop[30]=_T("\0");
    ads_point spt1,spt2,pick,pt1,pt2,ribspt,ribspt1,ribspt2,ribspt3,ribspt4,
              ribspt5,ribspt6,ribspt7,ribspt8,ribspt9;

//-- by iknow... 2003.04.03 --//
    ads_real inp,ang,riblen,ribang,ribangth,temp;
//  ads_real inp,ang,ang1,ang2,riblen,ribang,ribangth,temp;
    ads_name  sent,ssname;
    struct resbuf *entli,*ribla,*ribcol,*E_jSP,*E_jEP,*riblty,*chlay;

    while(1)
	{
        ads_initget(RSG_OTHER,_T("Point Entity eXit"));
         //ads_prompt("\n>> How Pick rib ? <P>oint/<E>ntity/e<X>it [P] : ");
		ads_prompt(_T("\n두점 지정(P)/엔티티 선택(E)/종료(X): "));
         success = ads_getkword(NULL,kw);
         switch(success)
         {
            case RTCAN  : return RTNORM;
            case RTNORM : break;
            default     : _tcscpy(kw,_T("Point")); break;
         }
         if(_tcsicmp(kw,_T("Point")) == 0){
            //_MSGTable(614);
			//if((retcode=ads_getpoint(NULL,MsgBUF/*"\n>>   Pick  rib   1   point  : "*/,spt1))!=RTNORM)
			 if((retcode=GetPoint(NULL,_T("\n시작점: "),spt1))!=RTNORM)
                break;
            //_MSGTable(615);
			//if((retcode=ads_getpoint(spt1,MsgBUF/*"\n>>   Pick  rib   2   point  : "*/,spt2))!=RTNORM)
			 if((retcode=GetPoint(spt1,_T("\n다음점: "),spt2))!=RTNORM)
                break;
         }
         if(_tcsicmp(kw,_T("Entity")) == 0){
            //_MSGTable(724);
			//retssget=ads_entsel(MsgBUF/*"\n>>   Select   line   to  make   rib   : "*/,sent,pick);
			 retssget=EntSel(_T("\n선 선택: "),sent,pick);

            entli=ads_entget(sent);
            ribla=assoc(entli,LAYERNAME_GC);

            Make_Clayer(ribla->resval.rstring);

            ribcol=assoc(entli,COLORNUM_GC);
            if(ribcol!=NULL)
               ads_setvar(_T("cecolor"),ribcol);

            riblty=assoc(entli,LTNAME_GC);
            if(riblty!=NULL)
               ads_setvar(_T("celtype"),riblty);

            E_jSP=assoc(entli,STARTPTS_GC);
            E_jEP=assoc(entli,OTHERPTS_GC);

            if(ads_distance(pick,E_jSP->resval.rpoint) <
               ads_distance(pick,E_jEP->resval.rpoint)){
                  Cpoint(spt1,E_jSP->resval.rpoint);
                  Cpoint(spt2,E_jEP->resval.rpoint);
            }
            else{
                  Cpoint(spt1,E_jEP->resval.rpoint);
                  Cpoint(spt2,E_jSP->resval.rpoint);
            }
         }
         if(_tcsicmp(kw,_T("eXit")) == 0)
            return retcode;

         set_var_int(_T("OSMODE"),0);


         if(ribl==0.0) ribl=1000.0;

         if((retcode=ads_rtos(ribl,2,-1,str))!=RTNORM) break;

         //_MSGTable(481);
		 //sprintf(msg,MsgBUF/*"\n>> Left rib distance <%s> : "*/,str);
		 _stprintf(msg,_T("\n왼쪽 Rib 거리 <%s>: "),str);
         retcode=GetDist(spt1,msg,&inp);
         if(retcode!=RTNORM && retcode!=RTNONE) break;
         if(retcode==RTNORM)     ribl=inp;

         ang=ads_angle(spt1,spt2);
         ads_polar(spt1,ang,ribl,pt1);

         if(ribr==0.0) ribr=1000.0;

         if((retcode=ads_rtos(ribr,2,-1,str))!=RTNORM) break;
         //_MSGTable(655);
		 //sprintf(msg,MsgBUF/*"\n>> Right rib distance <%s> : "*/,str);
		 _stprintf(msg,_T("\n오른쪽 Rib 거리 <%s>: "),str);
         retcode=GetDist(spt2,msg,&inp);
         if(retcode!=RTNORM && retcode!=RTNONE) break;
         if(retcode==RTNORM)     ribr=inp;

         ang=ads_angle(spt2,spt1);
         ads_polar(spt2,ang,ribr,pt2);

         if(ribth1==0.0) ribth1=10.0;

         if((retcode=ads_rtos(ribth1,2,-1,str))!=RTNORM) break;
         //_MSGTable(653);
		 //sprintf(msg,MsgBUF/*"\n>> Rib 1 thickness <%s> : "*/,str);
		 _stprintf(msg,_T("\n첫번째 Rib 두께 <%s>: "),str);
         retcode=GetDist(pt1,msg,&inp);

         if(retcode!=RTNORM && retcode!=RTNONE) break;
         if(retcode==RTNORM)     ribth1=inp;

         if(ribth2==0.0) ribth2=20.0;
         if((retcode=ads_rtos(ribth2,2,-1,str))!=RTNORM) break;
         //_MSGTable(654);
		 //sprintf(msg,MsgBUF/*"\n>> Rib 2 thickness <%s> : "*/,str);
		 _stprintf(msg,_T("\n두번째 Rib 두께 <%s>: "),str);
         retcode=GetDist(pt1,msg,&inp);
         if(retcode!=RTNORM && retcode!=RTNONE) break;
         if(retcode==RTNORM)     ribth2=inp;

         if(ribdistU==0.0) ribdistU=80.0;
         if((retcode=ads_rtos(ribdistU,2,-1,str))!=RTNORM) break;
         //_MSGTable(819);
		 //sprintf(msg,MsgBUF/*"\n>> Up side rib distance <%s> : "*/,str);
		 _stprintf(msg,_T("\n상부 Rib 거리 <%s>: "),str);
         retcode=GetDist(pt1,msg,&inp);

         if(retcode!=RTNORM && retcode!=RTNONE) break;
         if(retcode==RTNORM)     ribdistU=inp;

         if(ribdistD==0.0) ribdistD=60.0;
         if((retcode=ads_rtos(ribdistD,2,-1,str))!=RTNORM) break;
         //_MSGTable(324);
		 //sprintf(msg,MsgBUF/*"\n>> Down side rib distance <%s> : "*/,str);
		 _stprintf(msg,_T("\n하부 Rib 거리 <%s>: "),str);
         retcode=GetDist(pt1,msg,&inp);
         if(retcode!=RTNORM && retcode!=RTNONE) break;
         if(retcode==RTNORM)     ribr=inp;

         riblen=ads_distance(pt1,pt2);
         ribloop=(int)(riblen/(ribth1+ribth1+ribdistU+ribdistD));
         ribmidloop=(int)(ribloop/2);
         ribif=ribloop%2;

         ribang=ads_angle(pt1,pt2);
         ribangth=ribang+PI/2;
         ads_polar(pt1,ribang,riblen/2,ribspt);

         if(retssget!=RTERROR){
             retssget=ads_ssget(_T("C"),ribspt, ribspt,NULL,ssname);
             retssname=ads_ssname(ssname,0,sent);
             entli=ads_entget(sent);
          }

         if(ribif==1){
             ads_polar(ribspt,ribang+PI,ribmidloop*(ribth1+ribth1+
                       ribdistU+ribdistD)+(ribdistU/2+ribth1),ribspt1);
         }
         else{
             ads_polar(ribspt,ribang+PI,ribmidloop*(ribth1+ribth1+
                       ribdistU+ribdistD)-ribdistD/2,ribspt1);
         }
         ads_polar(ribspt1,ribang,ribth1,ribspt2);
         ads_polar(ribspt2,ribangth,ribth2,ribspt2);
         ads_polar(ribspt2,ribang,ribdistU,ribspt3);
         ads_polar(ribspt3,ribangth+PI,ribth2,ribspt4);
         ads_polar(ribspt4,ribang,ribth1,ribspt4);
         ads_polar(ribspt4,ribang,ribdistD,ribspt5);

         temp=(ribth1+ribth1+ribdistU+ribdistD)*(ribloop-1);

         ads_polar(ribspt1,ribang,temp,ribspt6);
         ads_polar(ribspt6,ribang,ribth1,ribspt7);
         ads_polar(ribspt7,ribangth,ribth2,ribspt7);
         ads_polar(ribspt7,ribang,ribdistU,ribspt8);
         ads_polar(ribspt8,ribangth+PI,ribth2,ribspt9);
         ads_polar(ribspt9,ribang,ribth1/2,ribspt9);

        if(retssname!=RTERROR)
		{
			chlay=assoc(entli,LAYERNAME_GC);
			Make_Clayer(chlay->resval.rstring);
			if((retcode=ads_command(RTSTR,_T("-layer"),RTSTR,_T("s"),RTSTR,chlay->resval.rstring,
                        RTSTR,_T(""),RTNONE))!=RTNORM) break;
        }


//-- by iknow... 2003.04.03 --// 기존 평가식에서에서. ang1 ang2가 미세하게 다른경우 발생. 제외함.
           if((ribloop-1)<=1) {		
//         ang1=ads_angle(spt1,spt2);
//         ang2=ads_angle(pt1,pt2);
//         if((ribloop-1)<=1 || ang1!=ang2){
			 ads_printf(_T("\n<*ERROR*> 입력값이 잘못되었습니다."));
             retcode=RTERROR;
             break;
         }
         if(retssget!=RTERROR){
            if((retcode=ads_command(RTSTR,_T("break"),RTENAME,sent,RTPOINT,
                        ribspt1,RTPOINT,ribspt9,RTNONE))!=RTNORM) break;
         }
         else{
            if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,spt1,RTPOINT,
                        ribspt1,RTSTR,_T(""),RTNONE))!=RTNORM) break;
         }
         if((retcode=ads_command(RTSTR,_T("pline"),RTPOINT,ribspt1,RTSTR,_T("w"),RTSTR,_T("0"),
                     RTSTR,_T(""),RTPOINT,ribspt2,RTPOINT,ribspt3,RTPOINT,ribspt4,
                     RTPOINT,ribspt5,RTSTR,_T(""),RTNONE))!=RTNORM) break;

         set_var_real(_T("SNAPANG"),ribang);


//-- by iknow... 2003.04.03 --// 십진수로 고침.
		 _itot((ribloop-1), str_ribloop, 10);
//		 itoa((ribloop-1), str_ribloop, 25);
         if((retcode=ads_command(RTSTR,_T("array"),RTSTR,_T("L"),RTSTR,_T(""),RTSTR,_T("R"),RTSTR,_T(""),
			             RTSTR, str_ribloop, RTPOINT, ribspt1,
                         RTPOINT,ribspt5,RTNONE))!=RTNORM) break;
         ads_setvar(_T("snapang"),&cu_osa);

         if((retcode=ads_command(RTSTR,_T("pline"),RTPOINT,ribspt6,RTSTR,_T("w"),RTSTR,_T("0"),
                     RTSTR,_T(""),RTPOINT,ribspt7,RTPOINT,ribspt8,RTPOINT,ribspt9,
                     RTSTR,_T(""),RTNONE))!=RTNORM) break;


         if(retssget!=RTERROR){
            if((retcode=ads_command(RTSTR,_T("break"),RTENAME,sent,RTPOINT,
                        ribspt1,RTPOINT,ribspt9,RTNONE))!=RTNORM) break;
         }
         else{
            if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,spt2,RTPOINT,
                        ribspt9,RTSTR,_T(""),RTNONE))!=RTNORM) break;
         }

         if((retcode=ads_command(RTSTR,_T("redraw"),RTNONE))!=RTNORM) break;

         ads_setvar(_T("clayer"),&cu_ola);
         ads_setvar(_T("cecolor"),&cu_oco);
         ads_setvar(_T("celtype"),&cu_oli);
    }
    return RTNORM;
}

int ltd_cl()
{
    int retcode;
    struct resbuf *textent,*rbname,*rbpoint,*rbfpoint,fromrb,torb;
    ads_name entname;
    ads_point spt,cen,p1,pt1,pt2;
    ads_real dis,fptvl;
    TCHAR *enttype,rad[12];


    //if((retcode=ads_command(RTSTR,"undo",RTSTR,"group",RTNONE))!= RTNORM)
    //   return retcode;

    set_var_int(_T("gridmode"),0);
    set_var_int(_T("ucsfollow"),0);

    while(1){
       //_MSGTable(686);
	   //if((retcode=ads_entsel(MsgBUF/*"\n>> Select arc or circle: "*/,entname,p1))!=RTNORM)
		if((retcode=EntSel(_T("\n호나 원 선택: "),entname,p1))!=RTNORM)
          break;

       textent=ads_entget(entname);
       if(textent!=NULL){
         rbname=assoc(textent,ENTTYPE_GC);
         enttype=rbname->resval.rstring;
         if(_tcsicmp(enttype,_T("ARC")) && _tcsicmp(enttype,_T("CIRCLE"))){
            //_MSGTable(390);
			//ads_printf(MsgBUF/*"\n>> Error : Entity is a %s\n"*/,enttype);
			 ads_printf(_T("\n<*ERROR*> 선택한 엔티티가 호나 원이 아닙니다."));
            retcode=RTERROR;
            ads_relrb(textent);
            break;
         }

         if((retcode=ads_command(RTSTR,_T("UCS"),RTSTR,_T("e"),RTENAME,entname,RTNONE))!= RTNORM)
         {
             ads_relrb(textent);
             break;
         }

         rbpoint=assoc(textent,STARTPTS_GC);
         Cpoint(spt,rbpoint->resval.rpoint);

         fromrb.restype=RTENAME;
         fromrb.resval.rlname[0]=entname[0];
         fromrb.resval.rlname[1]=entname[1];

         torb.restype=RTSHORT;
         torb.resval.rint=1;
         if((retcode=ads_trans(spt,&fromrb,&torb,0,cen))!=RTNORM) {
            free(textent); break; }

         rbfpoint=assoc(textent,FPTVALUE_GC);
         fptvl=rbfpoint->resval.rreal;
         ads_rtos(fptvl,2,0,rad);      /* Mode 2 = decimal */
         //_MSGTable(645);
		 //ads_printf(MsgBUF/*"\n>> Radius is %s"*/,rad);
		 ads_printf(_T("\n반지름이 %s입니다."), rad);

         //_MSGTable(806);
		 //if((retcode=ads_getdist(cen,MsgBUF/*"to extend length :"*/,&dis))!=RTNORM) {
		 
		 if((retcode=ads_getdist(cen,_T("\n연장 길이: "),&dis))!=RTNORM) {
            free(textent); break; }

         Cpoint(pt1,cen);    Cpoint(pt2,cen);
         pt1[1]=cen[1]-dis;  pt2[1]=cen[1]+dis;

		 setlayer(_T("C01"));         
         if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt2,
                                 RTSTR,_T(""),RTNONE))==RTERROR)  {
                                 free(textent); break; }

//       if((retcode=ads_command(RTSTR,"change",RTSTR,"l",RTSTR,"",RTSTR,"P",
//                               RTSTR,"LT",RTSTR,"CENTER",RTSTR,"",RTNONE))!=RTNORM) {
//                               free(textent); break; }

         Cpoint(pt1,cen);    Cpoint(pt2,cen);
         pt1[0]=cen[0]-dis;  pt2[0]=cen[0]+dis;

         if((retcode=ads_command(RTSTR,_T("line"),RTPOINT,pt1,RTPOINT,pt2,
                                 RTSTR,_T(""),RTNONE))==RTERROR) {
                                 free(textent); break; }

         if((retcode=ads_command(RTSTR,_T("UCS"),RTSTR,_T("P"),RTNONE))!=RTNORM) {
            free(textent); break; }

         retcode=RTNORM;
       }
    }

    //if((retcode=ads_command(RTSTR,"undo",RTSTR,"e",RTNONE))!= RTNORM)
    //   return retcode;

    return retcode;
}

void init_list(struct resbuf *appname,TCHAR *list_item[],int n)
{
    struct resbuf *rb,*temp;
    int i;

    appname->resval.rstring=list_item[0];
    appname->restype=RTSTR;
    rb=(struct resbuf *)malloc(sizeof(struct resbuf));
    appname->rbnext=rb;

    for(i=1;i<n;i++){
        rb->resval.rstring=list_item[i];
        rb->restype=RTSTR;
        temp=(struct resbuf *)malloc(sizeof(struct resbuf));
        rb->rbnext=temp;
        rb=temp;
     }
}

void mod_pts(struct resbuf *rborg,ads_point pt,int layercode)
{
    struct resbuf *rbold;

    rbold=assoc(rborg,(short)layercode);
    Cpoint(rbold->resval.rpoint,pt);
    ads_entmod(rborg);
    ads_relrb(rborg);
}

// from Common.cpp - by lado
short sld_START;

static void CALLB help_next(ads_callback_packet *cpkt)
{

    sld_START=(short)(sld_START+2);
    if(sld_START>0) ads_mode_tile(cpkt->dialog,_T("prev"),MODE_ENABLE);
    if(sld_START>=sld_NUM){
       ads_mode_tile(cpkt->dialog,_T("next"),MODE_DISABLE);
       sld_START=(short)(sld_START-2);
    }
    else{
       c_sld_image(cpkt->dialog,_T("help_image1"),_T(""));
       c_sld_image(cpkt->dialog,_T("help_image2"),_T(""));
       c_sld_image(cpkt->dialog,_T("help_image1"),sld_NAME[sld_START]);
       c_sld_image(cpkt->dialog,_T("help_image2"),sld_NAME[sld_START+1]);

       ads_set_tile(cpkt->dialog,_T("text1"),sld_TEXT[sld_START]);
       ads_set_tile(cpkt->dialog,_T("text2"),sld_TEXT[sld_START+1]);
    }
}

static void CALLB help_previous(ads_callback_packet *cpkt)
{

    sld_START=(short)(sld_START-2);
    if(sld_START<sld_NUM) ads_mode_tile(cpkt->dialog,_T("next"),MODE_ENABLE);
    if(sld_START<0){
       ads_mode_tile(cpkt->dialog,_T("prev"),MODE_DISABLE);
       sld_START=0;
    }
    else{
       c_sld_image(cpkt->dialog,_T("help_image1"),_T(""));
       c_sld_image(cpkt->dialog,_T("help_image2"),_T(""));
       c_sld_image(cpkt->dialog,_T("help_image1"),sld_NAME[sld_START]);
       c_sld_image(cpkt->dialog,_T("help_image2"),sld_NAME[sld_START+1]);

       ads_set_tile(cpkt->dialog,_T("text1"),sld_TEXT[sld_START]);
       ads_set_tile(cpkt->dialog,_T("text2"),sld_TEXT[sld_START+1]);
    }
}

void set_help_list(ads_hdlg hdlg,TCHAR *cmd_name)
{
    TCHAR help_fname[_MAX_PATH],*cmd_key,temp[_MAX_PATH],tmp_env[_MAX_PATH]=_T("\0"); //
    FILE *fp;

    _stprintf(tmp_env ,_T("%s"), acpxLocation());
    _stprintf(help_fname,_T("%s\\CADP.HLP"),tmp_env);
    if((fp=_tfopen(help_fname,_T("rt")))==NULL){
        //ads_printf("\nCan't open CADP.HLP file!\n");
		ads_printf(_T("\n<*ERROR*> 'CADP.HLP' 파일을 열 수 없습니다."));
        return;
    }
    ads_start_list(hdlg,_T("help_list"),LIST_NEW,0);
    while(1){
        _fgetts(temp,100,fp);
        if(feof(fp)) break;
        if(temp[0]!=_T('\\')) continue;
        cmd_key = _tcstok(temp+1, _T("\n\0"));	  //str_trim(&temp[1])
		if( cmd_key != NULL )
		{
			if(!_tcsicmp(cmd_key,cmd_name)){
				while(1){
					_fgetts(temp,100,fp);
					if(temp[0]==_T('\\')) break;
					temp[_tcslen(temp)-1]=_T('\0');
					ads_add_list(temp);
				}
				break;
			}
		}
    }
    fclose(fp);
    ads_end_list();
}

int cadp_help(TCHAR *cmd_name,short sld_exist)
{
   int dbstatus,dclid;
   ads_hdlg hdlg;

   sld_START=0;

	TCHAR buf[_MAX_PATH];
	SearchDCLPath(_T("CADPHLP.DCL"), buf);
   //if(ads_load_dialog("CADPHLP.DCL",&dclid)!=RTNORM){
   //if(ads_load_dialog(SearchDCLPath("CADPHLP.DCL"),&dclid)!=RTNORM){
	if (ads_load_dialog(buf, &dclid) != RTNORM) { // modified by lado
       //ads_printf("\nCan't find 'CADPHLP.DCL' file\n");
	   ads_printf(_T("\n<*ERROR*> 'CADPHLP.DCL' 파일을 찾을 수 없습니다."));  
       return RTERROR;
   }
   if(!sld_exist){
      if(ads_new_dialog(_T("no_slide_help"),dclid,NULLCB,&hdlg) != RTNORM){
          ads_fail(_T("Unable to initialize dialogue box called!\n"));  
          ads_unload_dialog(dclid);
          return RTERROR;
      }
   }
   else{
      if(ads_new_dialog(_T("slide_help"),dclid,NULLCB,&hdlg) != RTNORM){
          ads_fail(_T("Unable to initialize dialogue box called!\n"));  
          ads_unload_dialog(dclid);
          return RTERROR;
      }
   }

   if(sld_exist){
       ads_action_tile(hdlg,_T("next"),help_next);  
       ads_action_tile(hdlg,_T("prev"),help_previous);  
       ads_set_tile(hdlg,_T("text1"),sld_TEXT[sld_START]);  
       ads_set_tile(hdlg,_T("text2"),sld_TEXT[sld_START+1]);  
       ads_set_tile(hdlg,_T("help_list"),_T("1"));  

       c_sld_image(hdlg,_T("help_image1"),sld_NAME[sld_START]);  
       c_sld_image(hdlg,_T("help_image2"),sld_NAME[sld_START+1]);  

       if(sld_NUM > 2)
          ads_mode_tile(hdlg,_T("prev"),MODE_DISABLE);  
       else
       {
          ads_mode_tile(hdlg,_T("prev"),MODE_DISABLE);  
          ads_mode_tile(hdlg,_T("next"),MODE_DISABLE);  
       }
   }

   set_help_list(hdlg,cmd_name);

   ads_start_dialog(hdlg,&dbstatus);
   ads_unload_dialog(dclid);

   return RTNORM;
}
