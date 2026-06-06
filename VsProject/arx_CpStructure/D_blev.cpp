/*=============================================================================

    PROJECT          : CAD Power
    VERSION          : ?
    FILENAME         : D_BLEV.C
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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <adslib.h>
#include <adsdlg.h>
//#include "common.h"
#include "C_common.h" // modified by lado
//#include "layer.h"
//#include "CpReg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // modified by lado - 2002/03/28


#include "Resource.h"

#define SEL_COL 8

//extern char *senv;
//extern char *Dcl_name;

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
static int sel=1;
static short width,height;
static TCHAR id[5],slide[7]; 
static int txt_height=500;
static TCHAR txt_height_str[7]; 

static void CALLB act_i1(ads_callback_packet *cpkt);
static void CALLB act_i2(ads_callback_packet *cpkt);
static void CALLB act_i3(ads_callback_packet *cpkt);
static void CALLB act_i4(ads_callback_packet *cpkt);
static void CALLB act_accept(ads_callback_packet *cpkt);
static void CALLB act_cancel(ads_callback_packet *cpkt);
static void draw_blevel(void);
static void type1(ads_point pt);
static void type2(ads_point pt);
static void type3(ads_point pt);
static void type4(ads_point pt);
/*
extern void get_clayer(char *name);
extern short setintvar(char *name,short val);
extern void set_clayer(char *name);
char *layer_code_name(char *);
*/ // C-common.h로 대체 - by lado

void b_level(void)
{
    ads_hdlg hdlg;
    int index_value,retcode;
    TCHAR clayer[22]; 
    short cmdvar,osvar;
    int i;

	TCHAR Dcl_name[_MAX_PATH]; 
	//strcpy(Dcl_name, "c:\\Program Files\\Cadpower21\\struct\\BLEVEL.DCL");
	CString temp = acpxLocation(6); // modified by lado - 2002/03/28
	_stprintf(Dcl_name, _T("%s\\BLEVEL.DCL"), temp); // modified by lado - 2002/03/28 

    if(ads_load_dialog(Dcl_name, &index_value)!=RTNORM){
		ads_printf(_T("\n 대화상자를 올리는 데 실패하였습니다 : BLEVEL.DCL")); 
         ads_retvoid();
         return ;
    }
	
	get_clayer(clayer);
    cmdvar=setintvar(_T("CMDECHO"),0); 
    osvar=setintvar(_T("OSMODE"),0);  
    if(ads_new_dialog(_T("BLEVEL"),index_value,NULLCB,&hdlg)==RTNORM){  
         _itot(txt_height,txt_height_str,10);  
         ads_set_tile(hdlg,_T("HEIGHT"),txt_height_str);  

         ads_dimensions_tile(hdlg,_T("I1"),&height,&width);  

         for(i=1;i<5;i++){
              _stprintf(id,_T("I%d"),i);  
              //_stprintf(slide, _T("BL(%d)"), i);  // ydsong : 슬라이드 라이브러리오류로 변경
              _stprintf(slide,_T("%d"),i);  
              ads_start_image(hdlg,id);
              if(i==sel) ads_fill_image(0,0,height,width,SEL_COL);
              ads_slide_image(0,0,height,width,slide);
              ads_end_image();
         }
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
         draw_blevel();
    }
    setintvar(_T("OSMODE"),osvar);  
    setintvar(_T("CMDECHO"),cmdvar);  
    set_clayer(clayer);
    ads_retvoid();
}


static void CALLB act_accept(ads_callback_packet *cpkt)
{
    ads_get_tile(cpkt->dialog,_T("HEIGHT"),txt_height_str,sizeof(txt_height_str));  
    txt_height=_ttoi(txt_height_str);  
         
    ads_done_dialog(cpkt->dialog,DLGOK);
}
static void CALLB act_cancel(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog,DLGCANCEL);
}

static void CALLB act_i1(ads_callback_packet *cpkt)
{
    if(sel==1) return;

    _stprintf(id,_T("I%d"),sel);  
    //_stprintf(slide,_T("BL(%d)"),sel);  // ydsong : 슬라이드 라이브러리오류로 변경
    _stprintf(slide,_T("%d"),sel);  
    ads_start_image(cpkt->dialog,id);
    ads_fill_image(0,0,height,width,0);
    ads_slide_image(0,0,height,width,slide);
    ads_end_image();

    ads_start_image(cpkt->dialog,_T("I1"));  
    ads_fill_image(0,0,height,width,SEL_COL);
    //ads_slide_image(0,0,height,width,_T("BL(1)"));  
    ads_slide_image(0, 0, height, width, _T("1"));
    ads_end_image();
    sel=1;
}
static void CALLB act_i2(ads_callback_packet *cpkt)
{
    if(sel==2) return;

    _stprintf(id,_T("I%d"),sel);  
    //_stprintf(slide,_T("BL(%d)"),sel);  // ydsong : 슬라이드 라이브러리오류로 변경
    _stprintf(slide, _T("%d"), sel);
    ads_start_image(cpkt->dialog,id);
    ads_fill_image(0,0,height,width,0);
    ads_slide_image(0,0,height,width,slide);
    ads_end_image();
 
    ads_start_image(cpkt->dialog,_T("I2"));  
    ads_fill_image(0,0,height,width,SEL_COL);
    ads_slide_image(0,0,height,width,_T("2"));  
    //ads_slide_image(0, 0, height, width, _T("BL(2)"));
    ads_end_image();
    sel=2;
}
static void CALLB act_i3(ads_callback_packet *cpkt)
{
    if(sel==3) return;

    _stprintf(id,_T("I%d"),sel);  
    //_stprintf(slide,_T("BL(%d)"),sel);  // ydsong : 슬라이드 라이브러리오류로 변경
    _stprintf(slide, _T("%d"), sel);
    ads_start_image(cpkt->dialog,id);
    ads_fill_image(0,0,height,width,0);
    ads_slide_image(0,0,height,width,slide);
    ads_end_image();

    ads_start_image(cpkt->dialog,_T("I3"));  
    ads_fill_image(0,0,height,width,SEL_COL);
    ads_slide_image(0,0,height,width,_T("3"));  
    //ads_slide_image(0, 0, height, width, _T("BL(3)"));
    ads_end_image();
    sel=3;
}
static void CALLB act_i4(ads_callback_packet *cpkt)
{
    if(sel==4) return;

    _stprintf(id,_T("I%d"),sel);  
    //_stprintf(slide,_T("BL(%d)"),sel);  // ydsong : 슬라이드 라이브러리오류로 변경
    _stprintf(slide, _T("%d"), sel);
    ads_start_image(cpkt->dialog,id);
    ads_fill_image(0,0,height,width,0);
    ads_slide_image(0,0,height,width,slide);
    ads_end_image();

    ads_start_image(cpkt->dialog,_T("I4"));  
    ads_fill_image(0,0,height,width,SEL_COL);
    ads_slide_image(0,0,height,width,_T("4"));  
    //ads_slide_image(0, 0, height, width, _T("BL(4)"));
    ads_end_image();
    sel=4;
}

static void draw_blevel(void)
{
    ads_point pt;

	if(GetPoint(NULL, _T("\n위치 : "), pt)!=RTNORM) return;  
    switch(sel){
         case 1:
              type1(pt);
              break;
         case 2:
              type2(pt);
              break;
         case 3:
              type3(pt);
              break;
         case 4:
              type4(pt);
              break;
    }
}

static void type1(ads_point pt)
{
    struct resbuf *xl;
    ads_point p1,p2;
    ads_real over;
    TCHAR str[BUFSIZ];  

    xl=ads_buildlist(RTDXF0,_T("CIRCLE"),  
                     10,pt,
                     40,(ads_real)txt_height,
                     RTNONE);
    ads_entmake(xl);
    ads_relrb(xl);

    over=txt_height/4;
    ads_polar(pt,PI/2,(ads_real)txt_height+over,p1);
    ads_polar(pt,PI+PI/2,(ads_real)txt_height+over,p2);
    ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTSTR,_T(""),RTNONE);  

    ads_polar(pt,0,(ads_real)txt_height+over,p1);
    ads_polar(pt,PI,(ads_real)txt_height+over,p2);
    ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTSTR,_T(""),RTNONE);  

	ads_getstring(1,_T("\n문자 : "),str);  
    ads_polar(p1,0,(ads_real)txt_height/2,p1);

    xl=ads_buildlist(RTDXF0,_T("TEXT"),  
                     8,layer_code_name(TXT_LAYER),
                     10,p1,
                     40,(ads_real)txt_height,
                     1,str,
                     7,TXT_STYLE,
                     72,0,
                     73,2,
                     11,p1,
                     RTNONE);
    ads_entmake(xl);
    ads_relrb(xl);
}
static void type2(ads_point pt)
{
    struct resbuf *xl;
    ads_point p1,p2,tp;
    ads_real over;
    TCHAR str[BUFSIZ]; 

    xl=ads_buildlist(RTDXF0,_T("CIRCLE"), 
                     10,pt,
                     40,(ads_real)txt_height,
                     RTNONE);
    ads_entmake(xl);
    ads_relrb(xl);

    over=txt_height/4;
    ads_polar(pt,PI/2,(ads_real)txt_height+over,p1);
    ads_polar(pt,PI+PI/2,(ads_real)txt_height+over,p2);
    ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTSTR,_T(""),RTNONE);  


    ads_polar(pt,0,(ads_real)txt_height+over,p1);
    ads_polar(pt,PI,(ads_real)txt_height+over,p2);

	ads_getstring(1,_T("\n문자 : "),str);  
    ads_polar(p1,0,(ads_real)txt_height/2,p1);
    ads_polar(p1,PI/2,(ads_real)txt_height,tp);

    ads_polar(pt,0,(ads_real)txt_height+over*2+_tcslen(str)*txt_height,p1);  
    ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTSTR,_T(""),RTNONE);  

    xl=ads_buildlist(RTDXF0,_T("TEXT"),  
                     8,layer_code_name(TXT_LAYER),
                     10,tp,
                     40,(ads_real)txt_height,
                     1,str,
                     7,TXT_STYLE,
                     72,0,
                     73,2,
                     11,tp,
                     RTNONE);
    ads_entmake(xl);
    ads_relrb(xl);
}

static void type3(ads_point pt)
{
    struct resbuf *xl;
    ads_point p1,p2,tp;
    ads_real over;
    TCHAR str[BUFSIZ];  
    ads_real per;
    ads_point t1,t2;

    over=txt_height/4;
    per=PI/3;

    ads_polar(pt,per,txt_height,t1);
    ads_polar(pt,per*2,txt_height,t2);
    ads_command(RTSTR,_T("LINE"),RTPOINT,t1,RTPOINT,t2,RTPOINT,pt,RTPOINT,t1,RTSTR,_T(""),RTNONE);  

    ads_polar(pt,0,(ads_real)txt_height+over,p1);
    ads_polar(pt,PI,(ads_real)txt_height+over,p2);

	ads_getstring(1,_T("\n문자 : "),str);  
    ads_polar(p1,0,(ads_real)txt_height/2,p1);
    ads_polar(p1,PI/2,(ads_real)txt_height,tp);

    ads_polar(pt,0,(ads_real)txt_height+over*2+_tcslen(str)*txt_height,p1);  
    ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTSTR,_T(""),RTNONE);  

    xl=ads_buildlist(RTDXF0,_T("TEXT"),  
                     8,layer_code_name(TXT_LAYER),
                     10,tp,
                     40,(ads_real)txt_height,
                     1,str,
                     7,TXT_STYLE,
                     72,0,
                     73,2,
                     11,tp,
                     RTNONE);
    ads_entmake(xl);
    ads_relrb(xl);
}

static void type4(ads_point pt)
{
    struct resbuf *xl;
    ads_point p1,p2,tp;
    ads_real over;
    TCHAR str[BUFSIZ];  
    ads_point t1,t2,t3;

    xl=ads_buildlist(RTDXF0,_T("CIRCLE"), 
                     10,pt,
                     40,(ads_real)txt_height,
                     RTNONE);
    ads_entmake(xl);
    ads_relrb(xl);

    over=txt_height/4;
    ads_polar(pt,PI/2,(ads_real)txt_height+over,p1);
    ads_polar(pt,PI+PI/2,(ads_real)txt_height*2,p2);
    ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTSTR,_T(""),RTNONE); 
    ads_polar(p2,PI,(ads_real)txt_height/3,t1);
    ads_polar(p2,0.,(ads_real)txt_height/3,t3);
    ads_polar(p2,PI+PI/2,(ads_real)txt_height/3,t2);
    ads_command(RTSTR,_T("LINE"),RTPOINT,t1,RTPOINT,t2,RTPOINT,t3,RTPOINT,t1,RTSTR,_T(""),RTNONE); 


    ads_polar(pt,0,(ads_real)txt_height+over,p1);
    ads_polar(pt,PI,(ads_real)txt_height+over,p2);

	ads_getstring(1,_T("\n문자 : "),str); 
    ads_polar(p1,0,(ads_real)txt_height/2,p1);
    ads_polar(p1,PI/2,(ads_real)txt_height,tp);

    ads_polar(pt,0,(ads_real)txt_height+over*2+_tcslen(str)*txt_height,p1); 
    ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTSTR,_T(""),RTNONE); 

    xl=ads_buildlist(RTDXF0,_T("TEXT"), 
                     8,layer_code_name(TXT_LAYER),
                     10,tp,
                     40,(ads_real)txt_height,
                     1,str,
                     7,TXT_STYLE,
                     72,0,
                     73,2,
                     11,tp,
                     RTNONE);
    ads_entmake(xl);
    ads_relrb(xl);
}
/*
char *layer_code_name(char *code)
{
    char layer_name[21];

    if(strcmp("C01",code)==0) strcpy(layer_name,"CEN");
    else if(strcmp("C03",code)==0) strcpy(layer_name,"WAL");
    else if(strcmp("C17",code)==0) strcpy(layer_name,"TEX");
    else if(strcmp("C02",code)==0) strcpy(layer_name,"COL");

    return strdup(layer_name);
}
*/
