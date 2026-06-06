/*=============================================================================

    PROJECT          : CAD Power
    VERSION          : ?
    FILENAME         : D_HEDIT.C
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
//extern char *setlayer();
//extern char *senv;
//extern char *Dcl_name;

static int width=1000,height=1000,depth=1000;
static TCHAR width_str[7],height_str[7],depth_str[7]; 
static void draw_hedit(void);

static void CALLB act_accept(ads_callback_packet *cpkt);
static void CALLB act_cancel(ads_callback_packet *cpkt);
/*
extern void get_clayer(char *name);
extern void set_clayer(char *name);
extern short setintvar(char *name,short val);
extern char *layer_code_name(char *);
*/ // C_common.h∑Œ ¥Î√º - by lado

void h_edit(void)
{
    ads_hdlg hdlg;
    int index_value,retcode;
    TCHAR clayer[22]; 
    short cmdvar;

	TCHAR Dcl_name[_MAX_PATH];  
	CString temp = acpxLocation(6); // modified by lado - 2002/03/28
	_stprintf(Dcl_name, _T("%s\\HEDIT.DCL"), temp); 

    if(ads_load_dialog(Dcl_name,&index_value)!=RTNORM){
		ads_printf(_T("\n ¥Î»≠ªÛ¿⁄∏¶ ø√∏Æ¥¬ µ• Ω«∆–«œø¥Ω¿¥œ¥Ÿ : HEDIT.DCL")); 
         ads_retvoid();
         return ;
    }
	
	get_clayer(clayer);
    cmdvar=setintvar(_T("CMDECHO"),0); 
    if(ads_new_dialog(_T("HEDIT"),index_value,NULLCB,&hdlg)==RTNORM){ 
         _itot(width,width_str,10); 
         _itot(height,height_str,10); 
         _itot(depth,depth_str,10); 

         ads_set_tile(hdlg,_T("HEIGHT"),height_str); 
         ads_set_tile(hdlg,_T("WIDTH"),width_str); 
         ads_set_tile(hdlg,_T("DEPTH"),depth_str); 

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
         draw_hedit();
    }
	VarSetShort(_T("OSMODE"), osmode); 
	VarSetShort(_T("ORTHO"), ortho); 
    setintvar(_T("CMDECHO"),cmdvar); 
    set_clayer(clayer);
    ads_retvoid();
}


static void CALLB act_accept(ads_callback_packet *cpkt)
{
    ads_get_tile(cpkt->dialog,_T("HEIGHT"),height_str,sizeof(height_str)); 
    ads_get_tile(cpkt->dialog,_T("WIDTH"),width_str,sizeof(width_str)); 
    ads_get_tile(cpkt->dialog,_T("DEPTH"),depth_str,sizeof(depth_str)); 
  
    height=_ttoi(height_str); 
    width=_ttoi(width_str); 
    depth=_ttoi(depth_str); 

    ads_done_dialog(cpkt->dialog,DLGOK);
}
static void CALLB act_cancel(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog,DLGCANCEL);
}

static void draw_hedit(void)
{
    ads_point p1,p2,p3,p4,t1;
    TCHAR str[BUFSIZ]; 
    struct resbuf *xl;

	if(GetPoint(NULL,_T("\n¿ßƒ°: "),p1)!=RTNORM) return; 
    ads_polar(p1,0.,width,p2);
    ads_polar(p1,PI/2,height,p4);
    ads_polar(p2,PI/2,height,p3);

    setlayer(MARK_LAYER);
    ads_command(RTSTR,_T("PLINE"),RTPOINT,p1,RTPOINT,p2,RTPOINT,p3,RTPOINT,p4, 
                RTPOINT,p1,RTSTR,_T(""),RTNONE); 
    ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p3,RTSTR,_T(""),RTNONE); 
    ads_command(RTSTR,_T("LINE"),RTPOINT,p2,RTPOINT,p4,RTSTR,_T(""),RTNONE); 

	if(GetPoint(p1,_T("\nπÆ¿⁄ ¿ßƒ°: "),t1)!=RTNORM) return; 

	_stprintf(str,_T("¡˝ºˆ¡§ : %d x %d x %d"),height,width,depth); 
/*
#ifdef  WIN 
    sprintf(str,"¡˝ºˆ¡§ : %d x %d x %d",height,width,depth);
#else
    sprintf(str,"ª≥ÆÅ∏˜ : %d x %d x %d",height,width,depth);
#endif
*/
    xl=ads_buildlist(RTDXF0,_T("TEXT"), 
                     8,layer_code_name(TXT_LAYER),
                     10,t1,
                     40,(ads_real)height/4,
                     1,str,
                     50,0.,
                     7,TXT_STYLE,
                     72,4,
                     11,t1,
                     RTNONE);
    ads_entmake(xl);
    ads_relrb(xl);
}
