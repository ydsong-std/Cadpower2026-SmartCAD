/*=============================================================================

    PROJECT          : CAD Power
    VERSION          : ?
    FILENAME         : SYMBOL.C
    DATE             : 1995.10
    AUTHER           : Jae-Yeoul Chung
    DISCREPTION      : Struct symbol function

    Gloval Functions :
    Gloval Var       :
    Lines            :

===============================================================================
    CopyRight (c)       1996,     F  O  C  U  S
==============================================================================*/
#include "stdafx.h"
#include <string.h>
#include <stdio.h>
#include <adslib.h>
#include <adsdlg.h>
//#include "common.h"
#include "C_common.h" // modified by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "cvar.h"
//#include "CpVersion.h" // added by lado


#define SEL_COL  1

#define MARGINE  40

//extern char *senv; // blocked by lado
//extern char *Dcl_name; // blocked by lado

extern short setintvar(TCHAR *name,short val);			// c_common.c 

static void text_draw(ads_point pnt,TCHAR *prompt); 
static void tae_draw(int type,ads_point pnt,TCHAR *prompt); 
static void circle_draw(ads_point pnt,TCHAR *prompt); 
static void arcblock_draw(ads_point pnt,TCHAR *prompt); 
static void box_draw(ads_point pnt,TCHAR *prompt); 
static void marem_draw(ads_point pnt,TCHAR *prompt); 
static void penta_draw(ads_point pnt,TCHAR *prompt);
static void hexa_draw(ads_point pnt,TCHAR *prompt); 
static int  tae_select(int type);

struct sym{
    int ctype;
    int ftype;
    int wtype;
    int btype;
    int gtype;
    int stype;
    ads_real txt_size;
}symbol;

static TCHAR ctype_str[2],ftype_str[2],wtype_str[2],btype_str[2],gtype_str[2],stype_str[2]; 
static TCHAR txt_size_str[6]; 

short height,width;
static TCHAR slide[15]; 
//extern char struct_dir[]; // blocked by lado

static void CALLB act_cimg(ads_callback_packet *cpkt);
static void CALLB act_bimg(ads_callback_packet *cpkt);
static void CALLB act_gimg(ads_callback_packet *cpkt);
static void CALLB act_fimg(ads_callback_packet *cpkt);
static void CALLB act_wimg(ads_callback_packet *cpkt);
static void CALLB act_simg(ads_callback_packet *cpkt);
static void CALLB act_accept(ads_callback_packet *cpkt);
static void CALLB act_cancel(ads_callback_packet *cpkt);

static void CALLB act_0(ads_callback_packet *cpkt);
static void CALLB act_1(ads_callback_packet *cpkt);
static void CALLB act_2(ads_callback_packet *cpkt);
static void CALLB act_3(ads_callback_packet *cpkt);
static void CALLB act_4(ads_callback_packet *cpkt);
static void CALLB act_5(ads_callback_packet *cpkt);
static void CALLB act_6(ads_callback_packet *cpkt);
static void CALLB act_tae_accept(ads_callback_packet *cpkt);
static void CALLB act_tae_cancel(ads_callback_packet *cpkt);

void symbol_cfg_load(void)
{
    FILE *fp;
    TCHAR fname[127]; 

    //sprintf(fname,"%s\\s_symbol.cfg",struct_dir);
	_stprintf(fname, _T("%s\\s_symbol.cfg"), acpxDataLocation(8)); // modified by lado 
    fp=_tfopen(fname,_T("rb"));  
    if(fp != NULL)
    {
    	fread(&symbol,sizeof(symbol),1,fp);
	    fclose(fp);
	}
	else
	{
		ads_alert(_T("Failed to load the s_symbol.cfg!")); 
	}
}

void symbol_cfg_save(void)
{
    FILE *fp;
    TCHAR fname[127]; 

    //sprintf(fname,"%s\\s_symbol.cfg",struct_dir);
	_stprintf(fname, _T("%s\\s_symbol.cfg"), acpxDataLocation(8)); // modified by lado 
    fp=_tfopen(fname,_T("wb")); 
    fwrite(&symbol,sizeof(symbol),1,fp);
    fclose(fp);
}

static void real_change(void)
{
    symbol.txt_size=_tstof(txt_size_str);
}

static void sm_str_change(void)
{
    ads_rtos(symbol.txt_size,2,0,txt_size_str);
}

void symbol_init(void)
{
    ads_hdlg hdlg;
    int retcode,index_value;
    

    symbol_cfg_load();
    sm_str_change();

	//sprintf(Dcl_name, "%s\\S_SYM.DCL", senv);
	TCHAR Dcl_name[_MAX_PATH]; 
	_stprintf(Dcl_name, _T("%s\\S_SYM.DCL"), acpxLocation(6)); // modified by lado 

    if(ads_load_dialog(Dcl_name,&index_value)!=RTNORM){
		ads_printf(_T("\nDialog load Error : S_SYM.DCL")); 
         ads_retvoid();
         return;									  
    }
    if(ads_new_dialog(_T("SYMBOL"),index_value,NULLCB,&hdlg)==RTNORM){ 
         ads_dimensions_tile(hdlg,_T("C_IMG"),&height,&width); 

         // sprintf(slide,"SYMBOL(F%d)",symbol.ftype);
         // ads_start_image(hdlg,"F_IMG");
         // ads_slide_image(0,0,height,width,slide);
         // ads_end_image();

         //_stprintf(slide,_T("SYMBOL(C%d)"),symbol.ctype);   // ydsong : 슬라이드 라이브러리오류로 변경
         _stprintf(slide,_T("C%d"),symbol.ctype); 
         ads_start_image(hdlg,_T("C_IMG")); 
         ads_slide_image(0,0,height,width,slide);
         ads_end_image();

         _stprintf(slide,_T("W%d"),symbol.wtype); 
         ads_start_image(hdlg,_T("W_IMG")); 
         ads_slide_image(0,0,height,width,slide);
         ads_end_image();

         _stprintf(slide,_T("G%d"),symbol.gtype); 
         ads_start_image(hdlg,_T("G_IMG")); 
         ads_slide_image(0,0,height,width,slide);
         ads_end_image();

         _stprintf(slide,_T("B%d"),symbol.btype); 
         ads_start_image(hdlg,_T("B_IMG")); 
         ads_slide_image(0,0,height,width,slide);
         ads_end_image();

         // sprintf(slide,"SYMBOL(S%d)",symbol.stype);
         // ads_start_image(hdlg,"S_IMG");
         // ads_slide_image(0,0,height,width,slide);
         // ads_end_image();

         ads_set_tile(hdlg,_T("TXT_SIZE"),txt_size_str); 

         ads_action_tile(hdlg,_T("C_IMG"),act_cimg); 
         ads_action_tile(hdlg,_T("F_IMG"),act_fimg); 
         ads_action_tile(hdlg,_T("B_IMG"),act_bimg); 
         ads_action_tile(hdlg,_T("G_IMG"),act_gimg); 
         ads_action_tile(hdlg,_T("W_IMG"),act_wimg); 
         ads_action_tile(hdlg,_T("S_IMG"),act_simg); 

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
         symbol_cfg_save();
    }
	VarSetShort(_T("OSMODE"), osmode); 
	VarSetShort(_T("ORTHO"), ortho); 
    ads_retvoid();
}

static void CALLB act_accept(ads_callback_packet *cpkt)
{
    ads_get_tile(cpkt->dialog,_T("TXT_SIZE"),txt_size_str,sizeof(txt_size_str)); 

    real_change();
    ads_done_dialog(cpkt->dialog,DLGOK);
}

static void CALLB act_cancel(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog,DLGCANCEL);
}

static void CALLB act_cimg(ads_callback_packet *cpkt)
{
    int ret_val;
    ret_val=tae_select(symbol.ctype);
    if(ret_val!=-1){
         symbol.ctype=ret_val;
         //_stprintf(slide,_T("SYMBOL(C%d)"),symbol.ctype);   // ydsong : 슬라이드 라이브러리오류로 변경
         _stprintf(slide,_T("C%d"),symbol.ctype); 
         ads_start_image(cpkt->dialog,_T("C_IMG")); 
         ads_fill_image(0,0,height,width,0);
         ads_slide_image(0,0,height,width,slide);
         ads_end_image();
    }
}

static void CALLB act_bimg(ads_callback_packet *cpkt)
{
    int ret_val;
    ret_val=tae_select(symbol.btype);
    if(ret_val!=-1){
         symbol.btype=ret_val;
         //_stprintf(slide,_T("SYMBOL(B%d)"),symbol.ctype);   // ydsong : 슬라이드 라이브러리오류로 변경
         _stprintf(slide,_T("B%d"),symbol.btype); 
         ads_start_image(cpkt->dialog,_T("B_IMG")); 
         ads_fill_image(0,0,height,width,0);
         ads_slide_image(0,0,height,width,slide);
         ads_end_image();
    }
}

static void CALLB act_gimg(ads_callback_packet *cpkt)
{
    int ret_val;
    ret_val=tae_select(symbol.gtype);
    if(ret_val!=-1){
         symbol.gtype=ret_val;
         //_stprintf(slide,_T("SYMBOL(G%d)"),symbol.ctype);   // ydsong : 슬라이드 라이브러리오류로 변경
         _stprintf(slide,_T("G%d"),symbol.gtype); 
         ads_start_image(cpkt->dialog,_T("G_IMG")); 
         ads_fill_image(0,0,height,width,0);
         ads_slide_image(0,0,height,width,slide);
         ads_end_image();
    }
}

static void CALLB act_fimg(ads_callback_packet *cpkt)
{
    int ret_val;
    ret_val=tae_select(symbol.ftype);
    if(ret_val!=-1){
         symbol.ftype=ret_val;
         //_stprintf(slide,_T("SYMBOL(F%d)"),symbol.ctype);   // ydsong : 슬라이드 라이브러리오류로 변경
         _stprintf(slide,_T("F%d"),symbol.ftype); 
         ads_start_image(cpkt->dialog,_T("F_IMG")); 
         ads_fill_image(0,0,height,width,0);
         ads_slide_image(0,0,height,width,slide);
         ads_end_image();
    }
}

static void CALLB act_wimg(ads_callback_packet *cpkt)
{
    int ret_val;
    ret_val=tae_select(symbol.wtype);
    if(ret_val!=-1){
         symbol.wtype=ret_val;
         //_stprintf(slide,_T("SYMBOL(W%d)"),symbol.ctype);   // ydsong : 슬라이드 라이브러리오류로 변경
         _stprintf(slide,_T("W%d"),symbol.wtype); 
         ads_start_image(cpkt->dialog,_T("W_IMG")); 
         ads_fill_image(0,0,height,width,0);
         ads_slide_image(0,0,height,width,slide);
         ads_end_image();
    }
}

static void CALLB act_simg(ads_callback_packet *cpkt)
{
    int ret_val;
    ret_val=tae_select(symbol.stype);
    if(ret_val!=-1){
         symbol.stype=ret_val;
         //_stprintf(slide,_T("SYMBOL(S%d)"),symbol.ctype);   // ydsong : 슬라이드 라이브러리오류로 변경
         _stprintf(slide,_T("S%d"),symbol.stype); 
         ads_start_image(cpkt->dialog,_T("S_IMG")); 
         ads_fill_image(0,0,height,width,0);
         ads_slide_image(0,0,height,width,slide);
         ads_end_image();
    }
}

static int tae_sel_int;
static short wid,hei;

static int tae_select(int type)
{
    ads_hdlg hdlg;
    int index_value,retcode;

    int i;
    TCHAR slide_id[2],slide_file[10]; 

    tae_sel_int=type;

	//sprintf(Dcl_name, "%s\\S_SYM.DCL", senv);
	TCHAR Dcl_name[_MAX_PATH]; 
	_stprintf(Dcl_name, _T("%s\\S_SYM.DCL"), acpxLocation(6)); // modified by lado 

    if(ads_load_dialog(Dcl_name,&index_value)!=RTNORM){
		ads_printf(_T("\nDialog load Error : S_SYM.DCL")); 
         return -1;
    }
    if(ads_new_dialog(_T("TAE"),index_value,NULLCB,&hdlg)==RTNORM){ 
         ads_dimensions_tile(hdlg,_T("0"),&wid,&hei); 
         for(i=0;i<7;i++){
              _stprintf(slide_id,_T("%d"),i); 
              //_stprintf(slide_file,_T("s_sym(m%d)"),i);    // ydsong : 슬라이드 라이브러리오류로 변경
              _stprintf(slide_file,_T("m%d"),i); 
              ads_start_image(hdlg,slide_id);
              if(i==tae_sel_int) ads_fill_image(0,0,wid,hei,SEL_COL);
              ads_slide_image(0,0,wid,hei,slide_file);
              ads_end_image();
         }
         ads_action_tile(hdlg,_T("0"),act_0); 
         ads_action_tile(hdlg,_T("1"),act_1); 
         ads_action_tile(hdlg,_T("2"),act_2); 
         ads_action_tile(hdlg,_T("3"),act_3); 
         ads_action_tile(hdlg,_T("4"),act_4); 
         ads_action_tile(hdlg,_T("5"),act_5); 
         ads_action_tile(hdlg,_T("6"),act_6); 

         ads_action_tile(hdlg,_T("accept"),act_tae_accept); 
         ads_action_tile(hdlg,_T("cancel"),act_tae_cancel); 

         ads_start_dialog(hdlg,&retcode);
         ads_unload_dialog(index_value);
    }
    if(retcode==DLGOK) return tae_sel_int;
    return -1;
}

static void CALLB act_0(ads_callback_packet *cpkt)
{
    TCHAR id[2],file[10]; 

    if(tae_sel_int==0) return;

    _stprintf(id,_T("%d"),tae_sel_int); 
    //_stprintf(file,_T("s_sym(m%d)"),tae_sel_int);     // ydsong : 슬라이드 라이브러리오류로 변경
    _stprintf(file,_T("m%d"),tae_sel_int); 
    ads_start_image(cpkt->dialog,id);
    ads_fill_image(0,0,wid,hei,0);
    ads_slide_image(0,0,wid,hei,file);
    ads_end_image();
 
    ads_start_image(cpkt->dialog,_T("0")); 
    ads_fill_image(0,0,wid,hei,SEL_COL);
    ads_slide_image(0,0,wid,hei,_T("s_sym(m0)")); 
    ads_end_image();
    tae_sel_int=0;
}

static void CALLB act_1(ads_callback_packet *cpkt)
{
    TCHAR id[2],file[10]; 

    if(tae_sel_int==1) return;

    _stprintf(id,_T("%d"),tae_sel_int); 
    //_stprintf(file,_T("s_sym(m%d)"),tae_sel_int);     // ydsong : 슬라이드 라이브러리오류로 변경
    _stprintf(file, _T("m%d"), tae_sel_int);
    ads_start_image(cpkt->dialog,id);
    ads_fill_image(0,0,wid,hei,0);
    ads_slide_image(0,0,wid,hei,file);
    ads_end_image();

    ads_start_image(cpkt->dialog,_T("1")); 
    ads_fill_image(0,0,wid,hei,SEL_COL);
    ads_slide_image(0,0,wid,hei,_T("m1")); 
    ads_end_image();
    tae_sel_int=1;
}

static void CALLB act_2(ads_callback_packet *cpkt)
{
    TCHAR id[2],file[10]; 

    if(tae_sel_int==2) return;

    _stprintf(id,_T("%d"),tae_sel_int); 
    //_stprintf(file,_T("s_sym(m%d)"),tae_sel_int);     // ydsong : 슬라이드 라이브러리오류로 변경
    _stprintf(file, _T("m%d"), tae_sel_int);
    ads_start_image(cpkt->dialog,id);
    ads_fill_image(0,0,wid,hei,0);
    ads_slide_image(0,0,wid,hei,file);
    ads_end_image();

    ads_start_image(cpkt->dialog,_T("2")); 
    ads_fill_image(0,0,wid,hei,SEL_COL);
    ads_slide_image(0,0,wid,hei,_T("m2")); 
    ads_end_image();
    tae_sel_int=2;
}

static void CALLB act_3(ads_callback_packet *cpkt)
{
    TCHAR id[2],file[10]; 

    if(tae_sel_int==3) return;

    _stprintf(id,_T("%d"),tae_sel_int); 
    //_stprintf(file,_T("s_sym(m%d)"),tae_sel_int);     // ydsong : 슬라이드 라이브러리오류로 변경
    _stprintf(file, _T("m%d"), tae_sel_int);
    ads_start_image(cpkt->dialog,id);
    ads_fill_image(0,0,wid,hei,0);
    ads_slide_image(0,0,wid,hei,file);
    ads_end_image();

    ads_start_image(cpkt->dialog,_T("3")); 
    ads_fill_image(0,0,wid,hei,SEL_COL);
    ads_slide_image(0,0,wid,hei,_T("m3")); 
    ads_end_image();
    tae_sel_int=3;
}

static void CALLB act_4(ads_callback_packet *cpkt)
{
    TCHAR id[2],file[10]; 

    if(tae_sel_int==4) return;

    _stprintf(id,_T("%d"),tae_sel_int); 
    //_stprintf(file,_T("s_sym(m%d)"),tae_sel_int);     // ydsong : 슬라이드 라이브러리오류로 변경
    _stprintf(file, _T("m%d"), tae_sel_int);
    ads_start_image(cpkt->dialog,id);
    ads_fill_image(0,0,wid,hei,0);
    ads_slide_image(0,0,wid,hei,file);
    ads_end_image();

    ads_start_image(cpkt->dialog,_T("4")); 
    ads_fill_image(0,0,wid,hei,SEL_COL);
    ads_slide_image(0,0,wid,hei,_T("m4")); 
    ads_end_image();
    tae_sel_int=4;
}

static void CALLB act_5(ads_callback_packet *cpkt)
{
    TCHAR id[2],file[10]; 

    if(tae_sel_int==5) return;

    _stprintf(id,_T("%d"),tae_sel_int); 
    //_stprintf(file,_T("s_sym(m%d)"),tae_sel_int);     // ydsong : 슬라이드 라이브러리오류로 변경
    _stprintf(file, _T("m%d"), tae_sel_int);
    ads_start_image(cpkt->dialog,id);
    ads_fill_image(0,0,wid,hei,0);
    ads_slide_image(0,0,wid,hei,file);
    ads_end_image();

    ads_start_image(cpkt->dialog,_T("5")); 
    ads_fill_image(0,0,wid,hei,SEL_COL);
    ads_slide_image(0,0,wid,hei,_T("m5")); 
    ads_end_image();
    tae_sel_int=5;
}

static void CALLB act_6(ads_callback_packet *cpkt)
{
    TCHAR id[2],file[10]; 

    if(tae_sel_int==6) return;

    _stprintf(id,_T("%d"),tae_sel_int); 
    //_stprintf(file,_T("s_sym(m%d)"),tae_sel_int);     // ydsong : 슬라이드 라이브러리오류로 변경
    _stprintf(file, _T("m%d"), tae_sel_int);
    ads_start_image(cpkt->dialog,id);
    ads_fill_image(0,0,wid,hei,0);
    ads_slide_image(0,0,wid,hei,file);
    ads_end_image();

    ads_start_image(cpkt->dialog,_T("6")); 
    ads_fill_image(0,0,wid,hei,SEL_COL);
    ads_slide_image(0,0,wid,hei,_T("m6")); 
    ads_end_image();
    tae_sel_int=6;
}

static void CALLB act_tae_accept(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog,DLGOK);
}

static void CALLB act_tae_cancel(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog,DLGCANCEL);
}

void column_mark_draw(ads_point pnt,TCHAR *prompt) 
{
    text_draw(pnt,prompt);
    tae_draw(symbol.ctype,pnt,prompt);
}

void foot_mark_draw(ads_point pnt,TCHAR *prompt) 
{
    text_draw(pnt,prompt);
    tae_draw(symbol.ftype,pnt,prompt);
}

void slab_mark_draw(ads_point pnt,TCHAR *prompt) 
{
    text_draw(pnt,prompt);
    tae_draw(symbol.stype,pnt,prompt);
}

void wall_mark_draw(ads_point pnt,TCHAR *prompt) 
{
    text_draw(pnt,prompt);
    tae_draw(symbol.wtype,pnt,prompt);
}

void gird_mark_draw(ads_point pnt,TCHAR *prompt) 
{
    text_draw(pnt,prompt);
    tae_draw(symbol.gtype,pnt,prompt);
} 
void stair_mark_draw(ads_point pnt,TCHAR *prompt) 
{
    text_draw(pnt,prompt);
    hexa_draw(pnt,prompt);
}

static void text_draw(ads_point pnt,TCHAR *prompt) 
{
    struct resbuf *xl;

    xl=ads_buildlist(RTDXF0,_T("TEXT"), 
                     10,pnt,
                     40,symbol.txt_size,
                     1,prompt,
                     50,0.,
                     72,1,
                     73,2,
                     11,pnt,
                     RTNONE);
    ads_entmake(xl);
    ads_relrb(xl);
}
static void tae_draw(int type,ads_point pnt,TCHAR *prompt) 
{
    short osvar;

    osvar=setintvar(_T("OSMODE"),0); 
    switch(type){
         case 0:
              break;
         case 1:
              circle_draw(pnt,prompt);
              break;
         case 2:
              arcblock_draw(pnt,prompt);
              break;
         case 3:
              box_draw(pnt,prompt);
              break;
         case 4:
              marem_draw(pnt,prompt);
              break;
         case 5:
              penta_draw(pnt,prompt);
              break;
         case 6:
              hexa_draw(pnt,prompt);
              break;
    }
    setintvar(_T("OSMODE"),osvar); 
} 

static void circle_draw(ads_point pnt,TCHAR *prompt) 
{
    int len;
    ads_real width;
    struct resbuf *xl;

    len=_tcslen(prompt); 

    width=(ads_real)len*symbol.txt_size;

    xl=ads_buildlist(RTDXF0,_T("CIRCLE"), 
                     10,pnt,
                     40,width/2+MARGINE,
                     RTNONE);
    ads_entmake(xl);
    ads_relrb(xl);

    ads_printf(_T("\nCircle draw %d"),len); 
}
static void arcblock_draw(ads_point pnt,TCHAR *prompt) 
{
    int len;
    ads_real width;
//    ads_point p1,p2,p3,p4;

    len=_tcslen(prompt); 
    width=(ads_real)len*symbol.txt_size+70;

    ads_command(RTSTR,_T("INSERT"), 
                RTSTR,_T("ARC_MK"), 
                RTPOINT,pnt,
                RTREAL,width/100,
                RTSTR,_T(""), 
                RTSTR,_T(""), 
                RTNONE);
}

static void box_draw(ads_point pnt,TCHAR *prompt) 
{
    int len;
    ads_real width;
    ads_point p1,p2,p3,p4;

    len=_tcslen(prompt); 
    width=(ads_real)len*symbol.txt_size;

    ads_polar(pnt,PI/2,width/2,p1);
    ads_polar(p1,PI,width/2,p1);
    ads_polar(p1,0.,width,p2);
    ads_polar(p2,PI+PI/2,width,p3);
    ads_polar(p3,PI,width,p4);

    ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTPOINT,p3,RTPOINT,p4, 
                RTPOINT,p1,RTSTR,_T(""),RTNONE); 
}

static void marem_draw(ads_point pnt,TCHAR *prompt) 
{
    int len;
    ads_real width;
    ads_point p1,p2,p3,p4;

    len=_tcslen(prompt); 
    width=(ads_real)len*symbol.txt_size;

    ads_polar(pnt,0.,width/2,p1);
    ads_polar(pnt,PI/2,width/2,p2);
    ads_polar(pnt,PI,width/2,p3);
    ads_polar(pnt,PI+PI/2,width/2,p4);

    ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTPOINT,p3,RTPOINT,p4, 
                RTPOINT,p1,RTSTR,_T(""),RTNONE); 
}

static void penta_draw(ads_point pnt,TCHAR *prompt) 
{
    int len;
    ads_real width;
    ads_point p1,p2,p3,p4,p5;
    ads_real ang_per;

    ang_per=(PI*2)/5;
    len=_tcslen(prompt); 
    width=(ads_real)len*symbol.txt_size;

    ads_polar(pnt,PI/2,width/2,p1);
    ads_polar(pnt,PI/2+ang_per,width/2,p2);
    ads_polar(pnt,PI/2+ang_per*2,width/2,p3);
    ads_polar(pnt,PI/2+ang_per*3,width/2,p4);
    ads_polar(pnt,PI/2+ang_per*4,width/2,p5);

    ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTPOINT,p3,RTPOINT,p4, 
                RTPOINT,p5,RTPOINT,p1,RTSTR,_T(""),RTNONE); 
}

static void hexa_draw(ads_point pnt,TCHAR *prompt)
{
    ads_point p1,p2,p6,p3,p4,p5;
    ads_real width;
    int len;

    len=_tcslen(prompt); 
    width=(ads_real)len*symbol.txt_size;

    ads_polar(pnt,0.,width/2,p1);
    ads_polar(pnt,1.0471973328,width/2,p2);
    ads_polar(pnt,2.0943946656,width/2,p3);
    ads_polar(pnt,PI,width/2,p4);

    ads_polar(pnt,PI+1.0471973328,width/2,p5);
    ads_polar(pnt,PI+2.0943946656,width/2,p6);

    ads_command(RTSTR,_T("LINE"),RTPOINT,p1,RTPOINT,p2,RTPOINT,p3,RTPOINT,p4, 
                RTPOINT,p5,RTPOINT,p6,RTPOINT,p1,RTSTR,_T(""),RTNONE); 
}
