/*=============================================================================

    PROJECT          : CAD Power
    VERSION          : ?
    FILENAME         : D_SLEV.C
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
#include <adslib.h>
#include <adsdlg.h>
//#include "common.h"
#include "C_common.h" // modified by lado
//#include "cp8layer.h" // blocked by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "cvar.h"
//#include "CpVersion.h" // added by lado - 2002/03/28
//#include "common.h" // added by lado

#include "Resource.h"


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
static TCHAR level_str[7]; 
static int level=50;
static void draw_slab_level(void);

static void CALLB act_accept(ads_callback_packet *cpkt);
static void CALLB act_cancel(ads_callback_packet *cpkt);
static void level_draw(ads_point sp,ads_point ep);
/*
extern short setintvar(char *name,short val);
extern void get_clayer(char *name);
extern void set_clayer(char *name);
extern void change_point(ads_point tgt,ads_point src);
*/ // C_common.h로 대체 - by lado

void slab_level(void)
{
    ads_hdlg hdlg;
    int index_value,retcode;
    TCHAR clayer[22]; 
    short cmdvar,osvar;
    short height,width;

	TCHAR Dcl_name[_MAX_PATH];  
	CString temp = acpxLocation(6); // modified by lado - 2002/03/28
	_stprintf(Dcl_name, _T("%s\\SLEVEL.DCL"), temp); 

    if(ads_load_dialog(Dcl_name,&index_value)!=RTNORM){
		ads_printf(_T("\n 대화상자를 올리는 데 실패하였습니다 : SLEVEL.DCL")); 
         ads_retvoid();
         return ;
    }

	cmdvar=setintvar(_T("CMDECHO"),0); 
    osvar=setintvar(_T("OSMODE"),0); 
    get_clayer(clayer);
    if(ads_new_dialog(_T("SLEVEL"),index_value,NULLCB,&hdlg)==RTNORM){ 
         _itot(level,level_str,10); 
         ads_set_tile(hdlg,_T("LEVEL"),level_str); 

         ads_dimensions_tile(hdlg,_T("IMG"),&height,&width); 
         ads_start_image(hdlg,_T("IMG")); 
         ads_slide_image(0,0,height,width,_T("SLEV")); 
         ads_end_image();

         ads_action_tile(hdlg,_T("accept"),act_accept); 
         ads_action_tile(hdlg,_T("cancel"),act_cancel); 

         ads_start_dialog(hdlg,&retcode);
         ads_unload_dialog(index_value);
    }
	int osmode, ortho;
	VarGetShort(_T("OSMODE"), osmode); 
	VarGetShort(_T("ORTHO"), ortho); 
    if(retcode==DLGOK){
		VarSetShort(_T("OSMODE"), 0); 
		VarSetShort(_T("ORTHO"), 0); 
         draw_slab_level(); 
    }
	VarSetShort(_T("OSMODE"), osmode); 
	VarSetShort(_T("ORTHO"), ortho); 
    setintvar(_T("OSMODE"),osvar); 
    setintvar(_T("CMDECHO"),cmdvar); 
    set_clayer(clayer);
    ads_retvoid();
}


static void CALLB act_accept(ads_callback_packet *cpkt)
{
    ads_get_tile(cpkt->dialog,_T("LEVEL"),level_str,sizeof(level_str)); 
    level=_ttoi(level_str); 

    ads_done_dialog(cpkt->dialog,DLGOK);
}
static void CALLB act_cancel(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog,DLGCANCEL);
}

static void draw_slab_level(void)
{
    ads_name ename,ssname;
    //struct resbuf *rb;
    ads_point pnt1,pnt2;
    short osvar,orthvar;

    osvar=setintvar(_T("OSMODE"),512);  
    orthvar=setintvar(_T("ORTHOMODE"),1); 
	if(GetPoint(NULL,_T("\n경계선 선택: "),pnt1)!=RTNORM){  
         setintvar(_T("OSMODE"),osvar);  
         setintvar(_T("ORTHOMODE"),orthvar);  
         return; 
    }
    if(ads_ssget(_T("C"),pnt1,pnt1,NULL,ssname)!=RTNORM){  
         setintvar(_T("OSMODE"),osvar);  
         setintvar(_T("ORTHOMODE"),orthvar);  
         return;
    }
    ads_ssfree(ename);

    setintvar(_T("OSMODE"),0);  
	if(GetPoint(pnt1,_T("\n낮은 고도의 슬라브 선택: "),pnt2)!=RTNORM){  
         setintvar(_T("OSMODE"),osvar);  
         setintvar(_T("ORTHOMODE"),orthvar);  
         return; 
    }

    level_draw(pnt1,pnt2);

    setintvar(_T("ORTHOMODE"),orthvar); 
    setintvar(_T("OSMODE"),osvar); 
}

static void level_draw(ads_point sp,ads_point ep)
{
    ads_point p1,p2,p3,p4;
    ads_point p5,p6,p7,p8;
    ads_real a1,a2;
    ads_point d1,d2;
    ads_point tp;
    ads_point l1,l2;
    ads_name ename;
    struct resbuf *xl;
    ads_real ang;

    setintvar(_T("OSMODE"),0); 
    a1=ads_angle(sp,ep);
    a2=ads_angle(ep,sp);

    if(a1<PI){
         ads_polar(sp,a2,1000.,p1);
         change_point(p2,sp);
         ads_polar(sp,a2+PI/2,500.,p3);
         ads_polar(p3,a1,1000,p4);

         ads_polar(p4,a2+PI/2,500,p5);
         ads_polar(p1,a2+PI/2,500,p8);
         ads_polar(p5,a2,1500,p6);
         ads_polar(p8,a1,500,p7);
    }
    else{
         ads_polar(sp,a2,1000.,p1);
         change_point(p2,sp);
         ads_polar(sp,a1+PI/2,500.,p3);
         ads_polar(p3,a1,1000,p4);

         ads_polar(p4,a1+PI/2,500,p5);
         ads_polar(p1,a1+PI/2,500,p8);
         ads_polar(p5,a2,1500,p6);
         ads_polar(p8,a1,500,p7);
    }
    setlayer(DIM_LAYER);
    ads_command(RTSTR,_T("PLINE"),RTPOINT,p1,RTPOINT,p2,RTPOINT,p3,RTPOINT,p4, 
                RTPOINT,p5,RTPOINT,p6,RTPOINT,p7,RTPOINT,p8,RTSTR,_T("C"),RTNONE); 
    ads_entlast(ename);
    ads_command(RTSTR,_T("HATCH"),RTSTR,_T("ANSI31"),RTSTR,_T("1000"),RTSTR,_T("0"),RTPOINT,p1,RTSTR,_T(""),RTNONE); 
    ads_entdel(ename);
    ads_ssfree(ename);

    setlayer(TXT_LAYER);
    ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTPOINT,p3,RTPOINT,p4,RTSTR,_T(""),RTNONE); 

    ads_polar(p4,a2,200.,d1);
    if(a1<PI) ads_polar(d1,a1+PI/2,500.,d2);
    else ads_polar(d1,a2+PI/2,500.,d2);
    ads_command(RTSTR,_T("LINE"),RTPOINT,d1,RTPOINT,d2,RTSTR,_T(""),RTNONE); 
    ads_command(RTSTR,_T("DONUT"),RTREAL,0.,RTREAL,100.,RTPOINT,d1,RTPOINT,d2, 
                RTSTR,_T(""),RTNONE); 

    if(a1<PI) ads_polar(p4,a1+PI/2,500.,l1);
    else ads_polar(p4,a2+PI/2,500.,l1);
    ads_polar(l1,a2,700.,l2);
    ads_command(RTSTR,_T("LINE"),RTPOINT,l1,RTPOINT,l2,RTSTR,_T(""),RTNONE); 


    ads_polar(d1,ads_angle(d1,d2),ads_distance(d1,d2)/2,tp);
    if(ads_angle(d1,d2)<ads_angle(d2,d1)) ang=ads_angle(d1,d2);
    else ang=ads_angle(d2,d1);
    ads_polar(tp,ang+PI/2,200,tp);
    xl=ads_buildlist(RTDXF0,_T("TEXT"), 
                     10,tp,
                     40,250.,
                     1,level_str,
                     50,ang,
                     72,1,
                     73,2,
                     11,tp,
                     RTNONE);
    ads_entmake(xl);
    ads_relrb(xl);
}
