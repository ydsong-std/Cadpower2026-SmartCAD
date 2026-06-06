/*=============================================================================

    PROJECT          : CAD Power
    VERSION          : ?
    FILENAME         : D_FLATS.C
    DATE             : 1996.2
    AUTHER           : Jae-Yeoul Chung
    DISCREPTION      :

    Gloval Functions :
    Gloval Var       :
    Lines            :

===============================================================================
    CopyRight (c)       1996,     F  O  C  U  S
==============================================================================*/

#include "stdafx.h"
#include "stdio.h"
#include "stdlib.h"
#include <adslib.h>
#include <adsdlg.h>
#include "string.h"
//#include "layer.h" // blocked by lado
//#include "cp8layer.h" // blocked by lado
#include "Resource.h"

#include "C_common.h" // added by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // added by lado - 2002/03/28
//#include "common.h" // added by lado

#define SEL_COL 8

/*
extern char CENTER_LAYER[];
extern char FOOT_LAYER[];
extern char COLUMN_LAYER[];
extern char WALL_LAYER[];
extern char GIRD_LAYER[];
extern char BEAM_LAYER[];
extern char MARK_LAYER[];
extern char DIM_LAYER[];
extern char TXT_LAYER[];
extern char STEEL_LAYER[];
extern char STAIR_LAYER[];

extern char TXT_STYLE[];
*/
//extern char *senv;
//extern char *Dcl_name;
/*
extern void get_clayer(char *name);
extern void set_clayer(char *name);
extern void set_clayer(char *name);
extern short setintvar(char *name,short val);
extern char *layer_code_name(char *);
*/ // C_common.h로 대체 - by lado

static short height,width;
static int type=1,pos=1;
static ads_real txt_height=300.;
static TCHAR txt_str[8]; 
static TCHAR e1[8],e2[8],e3[8];
static TCHAR slide[10],id[3]; 
static void fs_draw(void);

static void CALLB act_i1(ads_callback_packet *cpkt);
static void CALLB act_i2(ads_callback_packet *cpkt);
static void CALLB act_i3(ads_callback_packet *cpkt);
static void CALLB act_i4(ads_callback_packet *cpkt);
static void CALLB act_accept(ads_callback_packet *cpkt);
static void CALLB act_cancel(ads_callback_packet *cpkt);

void flat_slab(void)
{
    ads_hdlg hdlg;
    int index_value,retcode;
    TCHAR clayer[22]; 
    int i;
    short cmdvar,osvar,orthvar;

	TCHAR Dcl_name[_MAX_PATH];  
	CString temp = acpxLocation(6);
	_stprintf(Dcl_name, _T("%s\\FLATSLAB.DCL"), temp); 

    if(ads_load_dialog(Dcl_name,&index_value)!=RTNORM){
		ads_printf(_T("\n 대화상자를 올리는 데 실패하였습니다 : FLATSLAB.DCL")); 
         ads_retvoid();
         return ;
    }
	
	ads_rtos(txt_height,2,1,txt_str);
    get_clayer(clayer);
    osvar=setintvar(_T("OSMODE"),0); 
    cmdvar=setintvar(_T("CMDECHO"),0); 
    orthvar=setintvar(_T("ORTHOMODE"),1); 

    if(ads_new_dialog(_T("FLATSLAB"),index_value,NULLCB,&hdlg)==RTNORM){ 
         

         ads_dimensions_tile(hdlg,_T("I1"),&width,&height); 
         for(i=1;i<5;i++){
              _stprintf(id,_T("I%d"),i); 
              //_stprintf(slide,_T("FS(I%d)"),i)  // ydsong : 슬라이드 라이브러리오류로 변경
              _stprintf(slide,_T("I%d"),i); 
              ads_start_image(hdlg,id);
              if(i==type) ads_fill_image(0,0,width,height,SEL_COL);
              ads_slide_image(0,0,width,height,slide);
              ads_end_image();
         }
         if(pos==1) ads_set_tile(hdlg,_T("T"),_T("1")); 
         else if(pos==2) ads_set_tile(hdlg,_T("B"),_T("1")); 
         else ads_set_tile(hdlg,_T("A"),_T("1")); 

         ads_set_tile(hdlg,_T("E1"),e1); 
         ads_set_tile(hdlg,_T("E2"),e2); 
         ads_set_tile(hdlg,_T("E3"),e3); 
         ads_set_tile(hdlg,_T("TXT_HEI"),txt_str); 

         ads_action_tile(hdlg,_T("I1"),act_i1); 
         ads_action_tile(hdlg,_T("I2"),act_i2); 
         ads_action_tile(hdlg,_T("I3"),act_i3); 
         ads_action_tile(hdlg,_T("I4"),act_i4); 
         ads_action_tile(hdlg,_T("accept"),act_accept); 
         ads_action_tile(hdlg,_T("cancel"),act_cancel); 

         ads_start_dialog(hdlg,&retcode);
         ads_unload_dialog(index_value);
    }
    if(retcode==DLGOK){
         fs_draw();
    }

    setintvar(_T("OSMODE"),osvar); 
    setintvar(_T("CMDECHO"),cmdvar); 
    setintvar(_T("ORTHOMODE"),orthvar); 
    set_clayer(clayer);
    ads_retvoid();
}
static void CALLB act_accept(ads_callback_packet *cpkt)
{
    TCHAR pos_str[2]; 

    ads_get_tile(cpkt->dialog,_T("E1"),e1,sizeof(e1)); 
    ads_get_tile(cpkt->dialog,_T("E2"),e2,sizeof(e2)); 
    ads_get_tile(cpkt->dialog,_T("E3"),e3,sizeof(e3)); 
    ads_get_tile(cpkt->dialog,_T("TXT_HEI"),txt_str,sizeof(txt_str)); 
    txt_height=_tstof(txt_str);

    ads_get_tile(cpkt->dialog,_T("POS"),pos_str,sizeof(pos_str)); 
    if(_tcscmp(pos_str,_T("T"))==0) pos=1; 
    else if(_tcscmp(pos_str,_T("B"))==0) pos=2; 
    else pos=3;

    ads_done_dialog(cpkt->dialog,DLGOK);
}
static void CALLB act_cancel(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog,DLGCANCEL);
}

static void CALLB act_i1(ads_callback_packet *cpkt)
{
    if(type==1) return;

    _stprintf(id,_T("I%d"),type); 
    //_stprintf(slide,_T("FS(I%d)"),type);   // ydsong : 슬라이드 라이브러리오류로 변경
    _stprintf(slide, _T("I%d"), type);

    ads_start_image(cpkt->dialog,id);
    ads_fill_image(0,0,width,height,0);
    ads_slide_image(0,0,width,height,slide);
    ads_end_image();
 
    ads_start_image(cpkt->dialog,_T("I1")); 
    ads_fill_image(0,0,width,height,SEL_COL);
    //ads_slide_image(0,0,width,height,_T("FS(I1)")); 
    ads_slide_image(0, 0, width, height, _T("I1"));
    ads_end_image();

    type=1;
}
static void CALLB act_i2(ads_callback_packet *cpkt)
{
    if(type==2) return;

    _stprintf(id,_T("I%d"),type); 
    //_stprintf(slide,_T("FS(I%d)"),type);   // ydsong : 슬라이드 라이브러리오류로 변경
    _stprintf(slide,_T("I%d"),type); 

    ads_start_image(cpkt->dialog,id);
    ads_fill_image(0,0,width,height,0);
    ads_slide_image(0,0,width,height,slide);
    ads_end_image();

    ads_start_image(cpkt->dialog,_T("I2")); 
    ads_fill_image(0,0,width,height,SEL_COL);
    //ads_slide_image(0,0,width,height,_T("FS(I2)")); 
    ads_slide_image(0, 0, width, height, _T("I2"));
    ads_end_image();

    type=2;
}
static void CALLB act_i3(ads_callback_packet *cpkt)
{
    if(type==3) return;

    _stprintf(id,_T("I%d"),type); 
    //_stprintf(slide,_T("FS(I%d)"),type);   // ydsong : 슬라이드 라이브러리오류로 변경
    _stprintf(slide,_T("I%d"),type); 

    ads_start_image(cpkt->dialog,id);
    ads_fill_image(0,0,width,height,0);
    ads_slide_image(0,0,width,height,slide);
    ads_end_image();

    ads_start_image(cpkt->dialog,_T("I3")); 
    ads_fill_image(0,0,width,height,SEL_COL);
    //ads_slide_image(0,0,width,height,_T("FS(I3)")); 
    ads_slide_image(0, 0, width, height, _T("I3"));
    ads_end_image();

    type=3;
}
static void CALLB act_i4(ads_callback_packet *cpkt)
{
    if(type==4) return;

    _stprintf(id,_T("I%d"),type); 
    //_stprintf(slide,_T("FS(I%d)"),type);   // ydsong : 슬라이드 라이브러리오류로 변경
    _stprintf(slide,_T("I%d"),type); 

    ads_start_image(cpkt->dialog,id);
    ads_fill_image(0,0,width,height,0);
    ads_slide_image(0,0,width,height,slide);
    ads_end_image();

    ads_start_image(cpkt->dialog,_T("I4")); 
    ads_fill_image(0,0,width,height,SEL_COL);
    //ads_slide_image(0,0,width,height,_T("FS(I4)")); 
    ads_slide_image(0, 0, width, height, _T("I4"));
    ads_end_image();

    type=4;
}

static void fs_draw(void)
{
    ads_point p1,p2,p3,p4;
    struct resbuf *xl;
    TCHAR str[127];  
    TCHAR last[4]; 

    setintvar(_T("OSMODE"),0); 

    setlayer(STEEL_LAYER);
    switch(type){
         case 1:
			 if(GetPoint(NULL,_T("\n위치 : "),p1)!=RTNORM) return;  
			 if(GetPoint(p1,_T("\n위치 : "),p2)!=RTNORM) return;  
              ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTSTR,_T(""),RTNONE);  
              break;
         case 2:
			 if(GetPoint(NULL,_T("\n위치 : "),p1)!=RTNORM) return;  
			 if(GetPoint(p1,_T("\n위치 : "),p2)!=RTNORM) return;  
              ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTSTR,_T(""),RTNONE);  
			  if(GetPoint(p2,_T("\n위치 : "),p3)!=RTNORM) return;  
              ads_command(RTSTR,_T("LINE"),RTPOINT,p2,RTPOINT,p3,RTSTR,_T(""),RTNONE);  
              break;
         case 3:
         case 4:
			 if(GetPoint(NULL,_T("\n위치 : "),p1)!=RTNORM) return;  
			 if(GetPoint(p1,_T("\n위치 : "),p2)!=RTNORM) return;  
              ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTSTR,_T(""),RTNONE);  
			  if(GetPoint(p2,_T("\n위치 : "),p3)!=RTNORM) return;  
              ads_command(RTSTR,_T("LINE"),RTPOINT,p2,RTPOINT,p3,RTSTR,_T(""),RTNONE);  
			  if(GetPoint(p3,_T("\n위치 : "),p4)!=RTNORM) return;  
              ads_command(RTSTR,_T("LINE"),RTPOINT,p3,RTPOINT,p4,RTSTR,_T(""),RTNONE);  
              break;
    }
    setlayer(DIM_LAYER);
    setintvar(_T("OSMODE"),512);  
	if(GetPoint(NULL,_T("\n위치 : "),p1)!=RTNORM) return;  
    setintvar(_T("ORTHOMODE"),0);    
    setintvar(_T("OSMODE"),0);  

	if(GetPoint(p1,_T("\n지시 위치: "),p2)!=RTNORM) return;  
    ads_command(RTSTR,_T("DONUT"),RTREAL,0.,RTREAL,100.,RTPOINT,p1,RTSTR,_T(""),RTNONE);  
    ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTSTR,_T(""),RTNONE);  
    setintvar(_T("ORTHOMODE"),1);  

	if(GetPoint(p2,_T("\n문자 위치: "),p3)!=RTNORM) return;  
    ads_command(RTSTR,_T("LINE"),RTPOINT,p2,RTPOINT,p3,RTSTR,_T(""),RTNONE);  
    switch(pos){
         case 1:
              _tcscpy(last,_T("T"));  
              break;
         case 2:
              _tcscpy(last,_T("B"));  
              break;
         case 3:
              _tcscpy(last,_T("T&B"));  
              break;
    }
    _stprintf(str,_T("%s%s%s"),e1,e2,last);  

    ads_polar(p3,ads_angle(p2,p3),txt_height,p3);
    xl=ads_buildlist(RTDXF0,_T("TEXT"), 
                     10,p3,
                     8,layer_code_name(TXT_LAYER),
                     40,txt_height,
                     1,str,
                     50,ads_angle(p2,p3),
                     RTNONE);
    ads_entmake(xl);
    ads_relrb(xl);
}
