#include "stdafx.h"
/*----- Header file define -----*/
//#include "header.h" // blocked by lado
#include "adslib.h" // added by lado
#include "adsdlg.h" // added by lado


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpMacro.h"
//#include "cvar.h"
//#include "common.h"
//#include "swlock.h"


#include "fod.h"                  


void FOD_Main()
{
	ads_printf(_T("\n>>  Footing Draw"));  

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	FOD();
}
/*------------------------------------------------------------------------*/
int FOD()
{
   int dbstatus,i,dclid;
   ads_hdlg hdlg;
   TCHAR temp[15];  
   short tmpcolor;
   TCHAR *key[]={ _T("fot_image"),  _T("fot_h_foot"), _T("fot_v_foot"),  _T("fot_h_colu"),  
                 _T("fot_v_colu"), _T("fot_p_size"), _T("fot_l_name1"), _T("fot_lay_image"),  
                 _T("fot_repeat"), _T("fot_b_cut"),  _T("fot_p_draw"),  _T("fot_s_draw"),  
                 _T("fot_p_nx"),   _T("fot_p_ny"),   _T("fot_d1"),      _T("fot_d2")       };  


   CLIENTFUNC FunType[]={ fot_image,  fot_h_foot, fot_v_foot,  fot_h_colu,
                          fot_v_colu, fot_p_size, fot_l_name1, fot_lay_image,
                          fot_repeat, fot_b_cut,  fot_p_draw,  fot_s_draw,
                          fot_p_nx,   fot_p_ny,   fot_d1,      fot_d2   };
	cpads_init();

   if(_tcsicmp(FotLayer,_T("\0")) == 0)  
     //strcpy(FotLayer,setlayer("C04"));
	 setlayer(_T("C04"), FotLayer); // modified by lado       


	TCHAR str[_MAX_PATH];  
	SearchDCLPath(_T("fot.dcl"), str);  
	if (ads_load_dialog(str, &dclid) != RTNORM) {		// modify by iknow - 2003/01/07
//	if(ads_load_dialog(SearchDCLPath("fot.dcl"),&dclid)!=RTNORM) {
       //ads_printf("\nCan't find 'FOD.DCL' file\n");
	   ads_printf(_T("\n<*ERROR*> 'FOD.DCL' 파일을 찾을 수 없습니다."));  
       cpads_reco(); ads_retvoid();
       return RTERROR;
   }
   if(ads_new_dialog(_T("fot"),dclid,NULLCB,&hdlg) != RTNORM){  
       //_MSGTable(815);
	   //ads_printf(MsgBUF/*"Unable to initialize dialogue box called"*/);
	   ads_printf(_T("\n<*ERROR*> 대화상자를 초기화 할 수 없습니다."));  
       ads_unload_dialog(dclid);
       cpads_reco(); ads_retvoid();
       return RTERROR;
   }

   for(i=0;i<16;i++){
      ads_action_tile(hdlg,key[i],FunType[i]);
   }
   ads_action_tile(hdlg,_T("help"),(CLIENTFUNC)fod_help);  
   ads_rtos(Fot_X,2,-1,temp);
   ads_set_tile(hdlg,key[1],temp);

   ads_rtos(Fot_Y,2,-1,temp);
   ads_set_tile(hdlg,key[2],temp);

   ads_rtos(Fot_CX,2,-1,temp);
   ads_set_tile(hdlg,key[3],temp);

   ads_rtos(Fot_CY,2,-1,temp);
   ads_set_tile(hdlg,key[4],temp);

   ads_rtos(Fot_PS,2,-1,temp);
   ads_set_tile(hdlg,key[5],temp);

   ads_rtos(Fot_CW,2,-1,temp);
   ads_set_tile(hdlg,key[14],temp);

   ads_rtos(Fot_CH,2,-1,temp);
   ads_set_tile(hdlg,key[15],temp);

   _itot(Fot_PN,temp,10);  
   ads_set_tile(hdlg,key[12],temp);

   _itot(Fot_VN,temp,10);   
   ads_set_tile(hdlg,key[13],temp);

   _itot(Fot_R,temp,10);  
   ads_set_tile(hdlg,key[8],temp);

   _itot(Fot_B,temp,10);  
   ads_set_tile(hdlg,key[9],temp);

   _itot(Fot_P,temp,10);  
   ads_set_tile(hdlg,key[10],temp);
 
   _itot(Fot_S,temp,10);  
   ads_set_tile(hdlg,key[11],temp);

   ads_set_tile(hdlg, _T("fot_l_name2"), FotLayer);   

   tmpcolor = FotColor;
   if(FotColor == 256)
   {
      rbp=ads_tblsearch(_T("layer"),FotLayer,0);  
	  rbp1=assoc(rbp,COLORNUM_GC);
	  //-- by iknow... 2006.6.28 --//  빈번한 다운의 원인인가?
	  if (rbp1!=NULL)
		  pcolor=rbp1->resval.rint;
	  else
		  pcolor=256;
      tmpcolor = pcolor;
   }
   col_settile(hdlg, tmpcolor, _T("fot_lay_image"), _T("fot_lay_text"));  
   if(FotColor == 256)
      ads_set_tile(hdlg, _T("fot_lay_text"), _T("BYLAYER"));  

   fot_image_draw(hdlg,_T("fot_image"));  
   ads_start_dialog(hdlg,&dbstatus);
   if(dbstatus == 1) fot_draw();
   ads_unload_dialog(dclid);
   cpads_reco();
   ads_retvoid();
   return RTNORM;
}

void CALLB fod_help()
{
    int i;
    /*---------------------------- FOD -------------------------------*/
    TCHAR *fod_sld_name[4]={_T("CADPH(codh01)"),_T("CADPH(fodh01)"),_T("CADPH(codh03)"),  
                           _T("CADPH(fodh01)")};  
    TCHAR *fod_sld_text[4]={_T("   1.1 Point Option"), _T("    1.2 Result "),  
                           _T("   2.1 Select Option"),_T("    2.2 Result")};  

    sld_NUM=4;
    for(i=0;i<SLD_NUM;i++)
    {
      _stprintf(sld_NAME[i],_T("\0"));  
      _stprintf(sld_TEXT[i],_T("\0"));  
    }
    for(i=0;i<sld_NUM;i++){ 
        _stprintf(sld_NAME[i],_T("%s"),fod_sld_name[i]);  
        _stprintf(sld_TEXT[i],_T("%s"),fod_sld_text[i]);  
    }

    //cadp_help("FOD",1); // 임시로... - by lado
}
/*------------------------------------------------------------------------*/
int fot_draw()
{
    int retcode;
	long i = 0, j = 0; Adesk::Int32 sellen = 0;
    ads_name selobj,enti,entj;
    ads_point cpt,spti,epti,sptj,eptj;
    struct resbuf *ebufi,*ebufj,*entbufi,*entbufj,*sptbufi,
           *sptbufj,*eptbufi,*eptbufj;


    while(1){
       if(Fot_P==1){
         set_var_int(_T("OSMODE"),32);  
          //_MSGTable(908);
		  //if((retcode=ads_getpoint(NULL,MsgBUF/*"\n>>Footing draw point[1.P]<*INT*>:"*/,cpt)) < 0)
		 if((retcode=GetPoint(NULL,_T("\n기준점: "),cpt)) < 0)  
		  {
             if(retcode==RTCAN) break;
             //_MSGTable(909);
			 //ads_printf(MsgBUF/*"\n Error on intersection point!!!\n"*/);
			 ads_printf(_T("\n<*ERROR*> 교차점을 찾을 수 없습니다."));  
             return RTERROR;
          }
          if(retcode==RTNONE) break;
          main_fot_draw(cpt);

          if(Fot_R==0) break;
       }
       else{
          //_MSGTable(963);
		  //ads_printf(MsgBUF/*"\n>> Select of center line : "*/);
		   ads_printf(_T("\n중심선 선택....."));  

          if((retcode=ads_ssget(NULL,NULL,NULL,NULL,selobj)) < 0)
             return RTERROR;
          if(ads_sslength(selobj,&sellen) != RTNORM) return RTERROR;
          i = 0;
          while(i<sellen-1){
             ads_ssname(selobj,i,enti);
             ebufi=ads_entget(enti);
             entbufi=assoc(ebufi,ENTTYPE_GC);
             if(!_tcsicmp(entbufi->resval.rstring,_T("LINE"))){  
                sptbufi=assoc(ebufi,STARTPTS_GC);
                eptbufi=assoc(ebufi,OTHERPTS_GC);
                Cpoint(spti,sptbufi->resval.rpoint);
                Cpoint(epti,eptbufi->resval.rpoint)

                j=i;
                while(j++<sellen-1){
                   ads_ssname(selobj,j,entj);
                   ebufj=ads_entget(entj);
                   entbufj=assoc(ebufi,ENTTYPE_GC);
                   if(!_tcsicmp(entbufj->resval.rstring,_T("LINE"))){  
                      sptbufj=assoc(ebufj,STARTPTS_GC);
                      eptbufj=assoc(ebufj,OTHERPTS_GC);
                      Cpoint(sptj,sptbufj->resval.rpoint);
                      Cpoint(eptj,eptbufj->resval.rpoint);

                      if(ads_inters(spti,epti,sptj,eptj,1,cpt) == RTNORM)
                           main_fot_draw(cpt);

                   } /* end if */
                }    /* end while */
             }       /* end if */
             i++;
             j=0;
          }          /* end while */
          if(Fot_R==0) break;
       }
    }
    return RTNORM;
}

/*------------------------------------------------------------------------*/
void main_fot_draw(ads_point cpt)
{
    short i,j;
    TCHAR lname[10], cen_tmp[30]=_T("\0");  
    ads_real ang,len,pmlx,pmly, div_FotPS;
    ads_name ssname,enti,fotent;
	Adesk::Int32 entlen = 0;
	long count=0;
    ads_point tpt,sp1,sp2,sp3,sp4,spm,scp1,scp2,scp3,scp4,spx1,spl1,spl2;
    struct resbuf *ebuf,*ebuf1;

    set_var_int(_T("OSMODE"),0);  
    //strcpy(cen_tmp,setlayer("C01"));
	setlayer(_T("C01"), cen_tmp); // modified by lado    

//-- by iknow... 2003.03.31 --// Desc... 그려지는 위치와. DCL에서의 위치가 달라서 수정.
    ads_polar(cpt, DTR(0),   Fot_CW,tpt);
    ads_polar(tpt, DTR(90),	 Fot_CH,sp1);
    ads_polar(sp1 ,DTR(270), Fot_Y, sp2);
    ads_polar(sp2, DTR(180), Fot_X, sp3);
    ads_polar(sp3, DTR(90),  Fot_Y, sp4);

    ang=ads_angle(sp1,sp3);
    len=ads_distance(sp1,sp3);
    ads_polar(sp1,ang,len/2,spm);

    ads_polar(spm, DTR(0),   Fot_CX/2.0, tpt);
    ads_polar(tpt, DTR(90),	 Fot_CY/2.0, scp1);
    ads_polar(scp1,DTR(270), Fot_CY,     scp2);
    ads_polar(scp2,DTR(180), Fot_CX,     scp3);
    ads_polar(scp3,DTR(90),  Fot_CY,     scp4);
//    ads_polar(cpt, DTR(0),   Fot_CW,tpt);
//    ads_polar(tpt, DTR(270), Fot_CH,sp1);
//    ads_polar(sp1 ,DTR(90),  Fot_Y, sp2);
//    ads_polar(sp2, DTR(180), Fot_X, sp3);
//    ads_polar(sp3, DTR(270), Fot_Y, sp4);
//
//    ang=ads_angle(sp1,sp3);
//    len=ads_distance(sp1,sp3);
//    ads_polar(sp1,ang,len/2,spm);
//
//    ads_polar(spm, DTR(0),   Fot_CX/2.0, tpt);
//    ads_polar(tpt, DTR(270), Fot_CY/2.0, scp1);
//    ads_polar(scp1,DTR(90),  Fot_CY,     scp2);
//    ads_polar(scp2,DTR(180), Fot_CX,     scp3);
//    ads_polar(scp3,DTR(270), Fot_CY,     scp4);

    Make_Clayer(FotLayer);
    set_color(FotColor);
    ads_command(RTSTR,_T("PLINE"),RTPOINT,sp1,RTPOINT,sp2,RTPOINT,sp3,  
                RTPOINT,sp4,RTSTR,_T("c"),RTNONE);  

    ads_entlast(fotent);

    ads_command(RTSTR,_T("PLINE"),RTPOINT,scp1,RTPOINT,scp2,RTPOINT,scp3,  
                RTPOINT,scp4,RTSTR,_T("c"),RTNONE);  

	//////////////////////////////////////////////////////////////////////
	// 1999.02.24 추가
	struct resbuf* ptList;
	ptList = ads_buildlist(RTPOINT, scp1, RTPOINT, scp2, 
										  RTPOINT, scp3, RTPOINT, scp4, RTNONE);
	ads_name ssGet, ssName;
	if (ads_ssget(_T("wp"), ptList, NULL, NULL, ssGet) == RTNORM) {  
		Adesk::Int32 ssLen;
		ads_sslength(ssGet, &ssLen);
		for(long k = 0L;k < ssLen;k++) {
			ads_ssname(ssGet, k, ssName);

			struct resbuf *eBuf, *eItem;
			eBuf = ads_entget(ssName);
			eItem = assoc(eBuf, 8);

			/*if (strcmp(eItem->resval.rstring, Check_Layer("C01")) == 0 ||	 // CEN
				strcmp(eItem->resval.rstring, Check_Layer("C02")) == 0 ||	 // COL
				strcmp(eItem->resval.rstring, Check_Layer("C05")) == 0 ||	 // WAL
				strcmp(eItem->resval.rstring, Check_Layer("C12")) == 0) {	 // FIN
				ads_entdel(ssName);
			}*/
			// begin-lado
			TCHAR buf[40];
			Check_Layer(_T("C01"), buf);  
			if (_tcscmp(eItem->resval.rstring, buf) == 0) ads_entdel(ssName);  
			Check_Layer(_T("C02"), buf);  
			if (_tcscmp(eItem->resval.rstring, buf) == 0) ads_entdel(ssName);  
			Check_Layer(_T("C03"), buf);  
			if (_tcscmp(eItem->resval.rstring, buf) == 0) ads_entdel(ssName);  
			Check_Layer(_T("C12"), buf);  
			if (_tcscmp(eItem->resval.rstring, buf) == 0) ads_entdel(ssName);  
			// end-lado - modified by lado

			ads_relrb(eBuf);
		}
		ads_ssfree(ssGet);
	}
	ads_relrb(ptList);

	//////////////////////////////////////////////////////////////////////

	div_FotPS = Fot_PS / 2.0;  //

    if(Fot_PN==1 && Fot_VN==1)
		
	   com_rtstart(0, 0, 0, div_FotPS, 0, 0);
       ads_command(RTSTR,_T("CIRCLE"), RTPOINT,spm, RTSTR_R,s4, RTNONE);  
	   com_rtsend();


    if(Fot_PN==1 && Fot_VN!=1){
       ads_polar(sp1, DTR(180), Fot_X/2, spx1);
//-- by iknow... 2003.03.31 --//
       ads_polar(spx1, DTR(270), Fot_PS*1.5, spx1);
//     ads_polar(spx1, DTR(90), Fot_PS*1.5, spx1);
       pmly=(Fot_Y-Fot_PS*3)/(Fot_VN-1);
       Cpoint(spl1,spx1);
       Cpoint(spl2,spx1);

       for(i=0;i<Fot_VN;i++){
	      com_rtstart(0, 0, 0, div_FotPS, 0, 0);
          ads_command(RTSTR,_T("CIRCLE"), RTPOINT,spl1, RTSTR_R,s4, RTNONE); 
		  com_rtsend();

          ads_polar(spl1,DTR(90),pmly,spl1);
       }
    }
    if(Fot_PN !=1 && Fot_VN==1){
//-- by iknow... 2003.03.31 --//
       ads_polar(sp1,DTR(270),Fot_Y/2,spx1);
//     ads_polar(sp1,DTR(90),Fot_Y/2,spx1);
       ads_polar(spx1,DTR(180),Fot_PS*1.5,spx1);
       pmlx=(Fot_X-Fot_PS*3)/(Fot_PN-1);
       Cpoint(spl1,spx1);
       Cpoint(spl2,spx1);

       for(i=0;i<Fot_PN;i++){

		  com_rtstart(0, 0, 0, div_FotPS, 0, 0);
          ads_command(RTSTR,_T("CIRCLE"), RTPOINT,spl1, RTSTR_R,s4, RTNONE);  
		  com_rtsend();

          ads_polar(spl1,DTR(180),pmlx,spl1);
       }
    }
    if(Fot_PN > 1 && Fot_VN>1){
       ads_polar(sp1,DTR(180),Fot_PS*1.5,spx1);
//-- by iknow... 2003.03.31 --//
       ads_polar(spx1,DTR(270),Fot_PS*1.5,spx1);
//     ads_polar(spx1,DTR(90),Fot_PS*1.5,spx1);
       pmlx=(Fot_X-Fot_PS*3)/(Fot_PN-1);
       pmly=(Fot_Y-Fot_PS*3)/(Fot_VN-1);
       Cpoint(spl1,spx1);
       Cpoint(spl2,spx1);

       for(i=0;i<Fot_PN;i++){
          for(j=0;j<Fot_VN;j++){
			 com_rtstart(0, 0, 0, div_FotPS, 0, 0);
             ads_command(RTSTR,_T("CIRCLE"), RTPOINT,spl1, RTSTR_R,s4, RTNONE);  
		     com_rtsend();
//     ads_polar(sp1,DTR(90),Fot_Y/2,spx1);
             ads_polar(spl1,DTR(270),pmly,spl1);
//           ads_polar(spl1,DTR(90),pmly,spl1);
          }
          ads_polar(spl2,DTR(180),pmlx,spl2);
          Cpoint(spl1,spl2);
       }
    }
    if(Fot_B==1){
       entlen = 0;
		ads_ssget(_T("C"),sp1,sp3,NULL,ssname);  
       ads_sslength(ssname,&entlen);
       ads_command(RTSTR,_T("TRIM"),RTENAME,fotent,RTSTR,_T(""),0);  

	   for(count=0;count<entlen;count++){
          ads_ssname(ssname,count,enti);
          ebuf=ads_entget(enti);
          ebuf1=assoc(ebuf,LAYERNAME_GC);
          _stprintf(lname,_T("%s"),ebuf1->resval.rstring);  

          if(fotent[0]==enti[0] && fotent[1]==enti[1]) continue;
          if(!_tcsicmp(lname,cen_tmp)) continue;  
          ads_command(RTLB,RTENAME,enti,RTPOINT,cpt,RTLE,0);
       }
       ads_command(RTSTR,_T(""),RTNONE);  

    }

}

/*------------------------------------------------------------------------*/
void fot_image_draw(ads_hdlg hdlg,TCHAR *key)  
{
    short x,y,i,j,fod_image;
    ads_real vsx_x,vsx_y,vsx_yg,ang,len,pmlx,pmly; //,dx,dy
    ads_point vspt,tpt,vsp1,vsp2,vsp3,vsp4,vspm,vscp1,vscp2,vscp3,
              vscp4,vspx1,vspl1,vspl2,test1;


   if(FotColor == 256)
      fod_image=pcolor;
   else
      fod_image=FotColor;

    clear_draw(hdlg,key);
    ads_dimensions_tile(hdlg,key,&x,&y);

    vsx_y=Fot_X*3.0;
    vsx_x=vsx_y*1.8;
    vspt[0]=vsx_x/2.0;
    vspt[1]=vsx_y/2.0;
    vsx_yg=vsx_y/146;

    ads_start_image(hdlg,key);

    ads_vector_image(0,ROUND(y/2.0),x,ROUND(y/2.0),1);
    ads_vector_image(ROUND(x/2.0),0,ROUND(x/2.0),y,1);

	ads_polar(vspt,DTR(0),   Fot_CW,tpt);
    ads_polar(tpt, DTR(270), Fot_CH,vsp1);
    ads_polar(vsp1,DTR(90),  Fot_Y, vsp2);
    ads_polar(vsp2,DTR(180), Fot_X, vsp3);
    ads_polar(vsp3,DTR(270), Fot_Y, vsp4);

    vspointdraw(vsp1,vsp2,vsx_y,y,fod_image);
    vspointdraw(vsp2,vsp3,vsx_y,y,fod_image);
    vspointdraw(vsp3,vsp4,vsx_y,y,fod_image);
    vspointdraw(vsp4,vsp1,vsx_y,y,fod_image);

    ang=ads_angle(vsp1,vsp3);
    len=ads_distance(vsp1,vsp3);
    ads_polar(vsp1,ang,len/2.0,vspm);

	ads_polar(vspm, DTR(0),   Fot_CX/2.0, tpt);
	ads_polar(tpt,  DTR(270), Fot_CY/2.0, vscp1);
    ads_polar(vscp1,DTR(90),  Fot_CY,     vscp2);
    ads_polar(vscp2,DTR(180), Fot_CX,     vscp3);
    ads_polar(vscp3,DTR(270), Fot_CY,     vscp4);

    vspointdraw(vscp1,vscp2,vsx_y,y,fod_image);
    vspointdraw(vscp2,vscp3,vsx_y,y,fod_image);
    vspointdraw(vscp3,vscp4,vsx_y,y,fod_image);
    vspointdraw(vscp4,vscp1,vsx_y,y,fod_image);

	ang=ads_angle(vsp1,vsp3);
    len=ads_distance(vsp1,vsp3);
    ads_polar(vsp1,ang,len/2.0,vspt);

    if(Fot_PN==1 && Fot_VN==1)
       vspointcircle(vspt,(Fot_PS/2.0),vsx_y,y,fod_image);

    if(Fot_PN==1 && Fot_VN!=1){
       ads_polar(vsp1,DTR(180),Fot_X/2,vspx1);
       ads_polar(vspx1,DTR(90),Fot_PS*1.5,vspx1);
       pmly=(Fot_Y-Fot_PS*3)/(Fot_VN-1);
       Cpoint(vspl1,vspx1);
       Cpoint(vspl2,vspx1);
       Cpoint(test1,vspl1);

       for(i=0;i<Fot_VN;i++){
          vspointcircle(vspl1,Fot_PS/2.0,vsx_y,y,fod_image);
          ads_polar(vspl1,DTR(90),pmly,vspl1);
       }
    }
    if(Fot_PN !=1 && Fot_VN==1){
       ads_polar(vsp1,DTR(90),Fot_Y/2,vspx1);
       ads_polar(vspx1,DTR(180),Fot_PS*1.5,vspx1);
       pmlx=(Fot_X-Fot_PS*3)/(Fot_PN-1);
       Cpoint(vspl1,vspx1);
       Cpoint(vspl2,vspx1);
       Cpoint(test1,vspl1);

       for(i=0;i<Fot_PN;i++){
          vspointcircle(vspl1,Fot_PS/2.0,vsx_y,y,fod_image);
          ads_polar(vspl1,DTR(180),pmlx,vspl1);
       }
    }
    if(Fot_PN > 1 && Fot_VN>1){
       ads_polar(vsp1,DTR(180),Fot_PS*1.5,vspx1);
       ads_polar(vspx1,DTR(90),Fot_PS*1.5,vspx1);
       pmlx=(Fot_X-Fot_PS*3)/(Fot_PN-1);
       pmly=(Fot_Y-Fot_PS*3)/(Fot_VN-1);
       Cpoint(vspl1,vspx1);
       Cpoint(vspl2,vspx1);
       Cpoint(test1,vspl1);

       for(i=0;i<Fot_PN;i++){
          for(j=0;j<Fot_VN;j++){
             vspointcircle(vspl1,Fot_PS/2.0,vsx_y,y,fod_image);
             ads_polar(vspl1,DTR(90),pmly,vspl1);
          }
          ads_polar(vspl2,DTR(180),pmlx,vspl2);
          Cpoint(vspl1,vspl2);
       }
    }
    ads_end_image();
}


/*------------------------------------------------------------------------*/
void CALLB fot_image(ads_callback_packet *cpkt)
{
    fot_image_draw(cpkt->dialog,_T("fot_image"));  
}

/*------------------------------------------------------------------------*/
void CALLB fot_h_foot(ads_callback_packet *cpkt)
{
	TCHAR temp[255] = {0};
	Fot_X= _tstof(cpkt->value);
	Fot_CW = Fot_X/2.0;
	_stprintf(temp, _T("%f"), Fot_CW);		//-- by iknow... 2006.6.12 --//	gcvt -> _stprintf
	ads_set_tile(cpkt->dialog,_T("fot_d1"), temp);

	fot_image_draw(cpkt->dialog,_T("fot_image"));
}

/*------------------------------------------------------------------------*/
void CALLB fot_v_foot(ads_callback_packet *cpkt)
{
	TCHAR temp[255] = {0};
	Fot_Y=_tstof(cpkt->value);
	Fot_CH = Fot_Y/2.0;
	_stprintf(temp, _T("%f"), Fot_CH);		//-- by iknow... 2006.6.12 --//	gcvt -> _stprintf
	ads_set_tile(cpkt->dialog,_T("fot_d2"), temp);
	fot_image_draw(cpkt->dialog,_T("fot_image"));
}

/*------------------------------------------------------------------------*/
void CALLB fot_h_colu(ads_callback_packet *cpkt)
{
   Fot_CX=_tstof(cpkt->value);
   fot_image_draw(cpkt->dialog,_T("fot_image"));  
}

/*------------------------------------------------------------------------*/
void CALLB fot_v_colu(ads_callback_packet *cpkt)
{
   Fot_CY=_tstof(cpkt->value);
   fot_image_draw(cpkt->dialog,_T("fot_image"));  
}

/*------------------------------------------------------------------------*/
void CALLB fot_p_size(ads_callback_packet *cpkt)
{
   Fot_PS=_tstof(cpkt->value);
   fot_image_draw(cpkt->dialog,_T("fot_image"));  
}

/*------------------------------------------------------------------------*/
void CALLB fot_l_name1(ads_callback_packet *cpkt)
{
    get_layer(_T("LAYER"),FotLayer,_T("S"));  
    //strcpy(FotLayer,RET_HEAD->name);
    _tcscpy(FotLayer, CommonTable[GetLayerPos].List);  
    ads_set_tile(cpkt->dialog, _T("fot_l_name2"), FotLayer);  
    FotColor = 256;
    rbp=ads_tblsearch(_T("layer"),FotLayer,0);  
        rbp1=assoc(rbp,COLORNUM_GC);
//-- by iknow... 2006.6.28 --//  빈번한 다운의 원인인가?
		if (rbp1!=NULL)
			pcolor=rbp1->resval.rint;
		else
			pcolor=256;
    //col_settile(hdlg, pcolor, "fot_lay_image", "fot_lay_text");
    //ads_set_tile(hdlg, "fot_lay_text", "BYLAYER");
    //fot_image_draw(hdlg,"fot_image");
    col_settile(cpkt->dialog, pcolor, _T("fot_lay_image"), _T("fot_lay_text"));  
    ads_set_tile(cpkt->dialog, _T("fot_lay_text"), _T("BYLAYER"));  
    fot_image_draw(cpkt->dialog,_T("fot_image"));  
}

/*------------------------------------------------------------------------*/
void CALLB fot_lay_image(ads_callback_packet *cpkt)
{
//-- by iknow... 2007.3.22 --// acolordlg 에러 문제로 대체..
	int nColor = FotColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, FotColor))
	{
		FotColor = nColor;
		if (FotColor==256)
		{
			pcolor = getLayerColor(FotLayer);
			col_settile(cpkt->dialog, pcolor, _T("fot_lay_image"), _T("fot_lay_text"));  
			ads_set_tile(cpkt->dialog, _T("fot_lay_text"), _T("BYLAYER"));  
		}
		else
			col_settile (cpkt->dialog, FotColor, _T("fot_lay_image"), _T("fot_lay_text"));  
		fot_image_draw(cpkt->dialog,_T("fot_image"));
	}
	//FotColor = (short)acolordlg(FotColor);
	//if(FotColor == 256)
	//{
	//	rbp=ads_tblsearch(_T("layer"),FotLayer,0);   
	//	rbp1=assoc(rbp,COLORNUM_GC);
	//	pcolor=rbp1->resval.rint;
	//	col_settile(cpkt->dialog, pcolor, _T("fot_lay_image"), _T("fot_lay_text"));  
	//	ads_set_tile(cpkt->dialog, _T("fot_lay_text"), _T("BYLAYER"));  
	//}
	//else
	//	col_settile (cpkt->dialog, FotColor, _T("fot_lay_image"), _T("fot_lay_text"));  
	//fot_image_draw(cpkt->dialog,_T("fot_image"));  
} 

/*------------------------------------------------------------------------*/
void CALLB fot_repeat(ads_callback_packet *cpkt)
{

    Fot_R=(short)_ttoi(cpkt->value);  
}

/*------------------------------------------------------------------------*/
void CALLB fot_b_cut(ads_callback_packet *cpkt)
{
    Fot_B=(short)_ttoi(cpkt->value);  
}

/*------------------------------------------------------------------------*/
void CALLB fot_p_draw(ads_callback_packet *cpkt)
{
   _tcscpy(cpkt->value,_T(""));  
    Fot_P=1;
    Fot_S=0;
}

/*------------------------------------------------------------------------*/
void CALLB fot_s_draw(ads_callback_packet *cpkt)
{
   _tcscpy(cpkt->value,_T(""));  
   Fot_S=1;
   Fot_P=0;
}

/*------------------------------------------------------------------------*/
void CALLB fot_p_nx(ads_callback_packet *cpkt)
{
   Fot_PN=(short)_ttoi(cpkt->value);  
   fot_image_draw(cpkt->dialog,_T("fot_image"));
}  

/*------------------------------------------------------------------------*/
void CALLB fot_p_ny(ads_callback_packet *cpkt)
{
   Fot_VN=(short)_ttoi(cpkt->value); 
   fot_image_draw(cpkt->dialog,_T("fot_image"));  
}

/*------------------------------------------------------------------------*/
void CALLB fot_d1(ads_callback_packet *cpkt)
{
	Fot_CW=_tstof(cpkt->value);
	fot_image_draw(cpkt->dialog,_T("fot_image"));  
}

/*------------------------------------------------------------------------*/
void CALLB fot_d2(ads_callback_packet *cpkt)
{
	Fot_CH=_tstof(cpkt->value);
	fot_image_draw(cpkt->dialog,_T("fot_image"));  
}


void clear_draw(ads_hdlg hdlg,TCHAR *act_name)  
{
    short img_x,img_y;

    ads_dimensions_tile(hdlg,act_name,&img_x,&img_y);
    ads_start_image(hdlg,act_name);
    ads_fill_image(0,0,img_x,img_y,0);
    ads_end_image();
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

void vspointdraw(ads_point pt1,ads_point pt2,ads_real vsx_y,ads_real y,short color)
{
    short x1,y1,x2,y2;

    x1=ROUND(pt1[0]*y/vsx_y);
    y1=ROUND(pt1[1]*y/vsx_y);

    x2=ROUND(pt2[0]*y/vsx_y);
    y2=ROUND(pt2[1]*y/vsx_y);

    ads_vector_image(x1,y1,x2,y2,color);
}
