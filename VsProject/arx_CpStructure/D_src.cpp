/*=============================================================================

    PROJECT          : CAD Power
    VERSION          : ?
    FILENAME         : D_SRC.C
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
#include <string.h>
#include <adslib.h>
#include <adsdlg.h>
//#include "cp8layer.h" // blocked by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "cvar.h"
//#include "Resource.h"
//#include "CpVersion.h" // added by lado - 2002/03/28
//#include "common.h" // added by lado

#include "C_common.h" // added by lado


#define TIMES 96


//extern char *Dcl_name;
//extern char *senv; 
/*
extern void get_clayer(char *name);                                             // c_common.c
extern void set_clayer(char *name);                                             // c_common.c
extern short setintvar(char *name,short val);                   // c_common.c
extern void null_strdel(char *str);                                             // c_common.c
*/ // C_common.h로 대체 - by lado
static void data_open(void);
static void src_str_change(void);
static void data_write(void);
static int sheet_set(void);
static void int_change(void);


static struct src_com{
    char t1[6];  
    char t2[6];  
    short c1;
    short c2;
    short c3;
    short c4;
    short c5;
    short ch1;
    short ch2;
    short h1;
    short h1_1;
    short h2;
    short h2_1;
    short h3;
    short h3_1;
    short h4;
    short h4_1;
    short h5;
    short h5_1;
    short h6;
    short h6_1;
    short h7;
    short p1;
    short p2;
    char p3[8];  
}src;

static TCHAR *conc_data[]={  
    _T("120"),  
    _T("150"),  
    _T("180"),  
    _T("210"),  
    _T("240"),  
    _T("270"),  
    _T("300")  
};

static TCHAR *steel_unit[]={ 
    _T("SS41"), 
    _T("SWS41A"), 
    _T("SWS41B"), 
    _T("SS50"), 
    _T("SWS50Y"), 
    _T("SWS53"), 
    _T("SWS58") 
};

static TCHAR *steel_strength[]={ 
    _T("2400"), 
    _T("3300"), 
    _T("3600"), 
    _T("4100") 
};

static TCHAR *stru_unit[]={  
    _T("SPS41"), 
    _T("SPSR41"), 
    _T("SP350"), 
    _T("SPSR50") 
};

static TCHAR *stru_strength[]={
    _T("2400"), 
    _T("3300") 
};

static TCHAR *bolt_data[]={ 
    _T("F8T"), 
    _T("F10T"), 
    _T("F11T") 
};

static TCHAR *st_unit[]={ 
    _T("SD24"), 
    _T("SD30"),  
    _T("SD35"), 
    _T("SD40"), 
    _T("SD50") 
};

static TCHAR *st_strength[]={  
    _T("2400"), 
    _T("3000"), 
    _T("3500"), 
    _T("4000"),  
    _T("5000") 
};

static TCHAR *pile_unit[]={ 
    _T("300"), 
    _T("350"), 
    _T("400") 
};

static TCHAR *pile_kind[]={ 
    _T("R.C PILE"), 
    _T("P.C PILE"), 
    _T("PHC PILE") 
};

static TCHAR t1_str[6],t2_str[6]; 
static TCHAR c1_str[2],c2_str[2],c3_str[2],c4_str[2],c5_str[2]; 
static TCHAR ch1_str[2],ch2_str[2]; 
static TCHAR h1_str[2],h1_1_str[2],h2_str[2],h2_1_str[2],h3_str[2],h3_1_str[2]; 
static TCHAR h4_str[2],h4_1_str[2],h5_str[2],h5_1_str[2],h6_str[2],h6_1_str[2]; 
static TCHAR h7_str[2],p1_str[2],p2_str[2],p3_str[8]; 

static void CALLB act_accept(ads_callback_packet *cpkt);
static void CALLB act_cancel(ads_callback_packet *cpkt);
/*
extern void mk_layer(char *name,char *ltype,short col);
extern void set_layer(char *);
//extern char *setlayer();
*/ // C_common.h로 대체 - by lado
static void rc_write(ads_real,ads_real);
static void src_drawing(int);
static void wr_text(ads_point, const TCHAR *, ads_real, ads_real); 
static void wr_text2(ads_point, const TCHAR *, ads_real, ads_real); 
static void wr_text3(ads_point, const TCHAR *, ads_real, ads_real); 


void SRC_itoa(int a,TCHAR *b,int c) 
{
    _itot(a,b,c); 
}
void src_draw(int option)
{
    ads_hdlg hdlg;
    int index_value,retcode;
    TCHAR clayer[22]; 

	TCHAR Dcl_name[_MAX_PATH];  
	CString temp = acpxLocation(6); // modified by lado - 2002/03/28
	_stprintf(Dcl_name, _T("%s\\SRC.DCL"), temp); 

    if(ads_load_dialog(Dcl_name,&index_value)!=RTNORM){
		ads_printf(_T("\n 대화상자를 올리는 데 실패하였습니다 : SRC.DCL")); 
         ads_retvoid();
         return ;
    }

	data_open();
    src_str_change();

    if(ads_new_dialog(_T("SRC"),index_value,NULLCB,&hdlg)==RTNORM){ 
         get_clayer(clayer);

         ads_set_tile(hdlg,_T("T1"),t1_str); 
         ads_set_tile(hdlg,_T("T2"),t2_str); 
         ads_set_tile(hdlg,_T("C1"),c1_str); 
         ads_set_tile(hdlg,_T("C2"),c2_str); 
         ads_set_tile(hdlg,_T("C3"),c3_str); 
         ads_set_tile(hdlg,_T("C4"),c4_str); 
         ads_set_tile(hdlg,_T("C5"),c5_str); 
         ads_set_tile(hdlg,_T("CH1"),ch1_str); 
         ads_set_tile(hdlg,_T("CH2"),ch2_str); 
         ads_set_tile(hdlg,_T("H1"),h1_str); 
         ads_set_tile(hdlg,_T("H2"),h2_str); 
         ads_set_tile(hdlg,_T("H3"),h3_str); 
         ads_set_tile(hdlg,_T("H4"),h4_str); 
         ads_set_tile(hdlg,_T("H5"),h5_str); 
         ads_set_tile(hdlg,_T("H6"),h6_str);  
         ads_set_tile(hdlg,_T("H1_1"),h1_1_str); 
         ads_set_tile(hdlg,_T("H2_1"), h2_1_str); 
         ads_set_tile(hdlg,_T("H3_1"), h3_1_str); 
         ads_set_tile(hdlg,_T("H4_1"), h4_1_str); 
         ads_set_tile(hdlg,_T("H5_1"), h5_1_str); 
         ads_set_tile(hdlg,_T("H6_1"), h6_1_str); 
         ads_set_tile(hdlg,_T("H7"),h7_str); 
         ads_set_tile(hdlg,_T("P1"),p1_str); 
         ads_set_tile(hdlg,_T("P2"),p2_str); 
         ads_set_tile(hdlg,_T("P3"),p3_str); 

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
         data_write();
          if(sheet_set()) src_drawing(option);
    }
	VarSetShort(_T("OSMODE"), osmode); 
	VarSetShort(_T("ORTHO"), ortho); 
    set_clayer(clayer);
    ads_retvoid();
}

static void CALLB act_accept(ads_callback_packet *cpkt)
{
    ads_get_tile(cpkt->dialog,_T("T1"),t1_str,sizeof(t1_str)); 
    ads_get_tile(cpkt->dialog,_T("T2"),t2_str,sizeof(t2_str)); 
    ads_get_tile(cpkt->dialog,_T("C1"),c1_str,sizeof(c1_str)); 
    ads_get_tile(cpkt->dialog,_T("C2"),c2_str,sizeof(c2_str)); 
    ads_get_tile(cpkt->dialog,_T("C3"),c3_str,sizeof(c3_str)); 
    ads_get_tile(cpkt->dialog,_T("C4"),c4_str,sizeof(c4_str)); 
    ads_get_tile(cpkt->dialog,_T("C5"),c5_str,sizeof(c5_str)); 
    ads_get_tile(cpkt->dialog,_T("CH1"),ch1_str,sizeof(ch1_str)); 
    ads_get_tile(cpkt->dialog,_T("CH2"),ch2_str,sizeof(ch2_str)); 
    ads_get_tile(cpkt->dialog,_T("H1"),h1_str,sizeof(h1_str)); 
    ads_get_tile(cpkt->dialog,_T("H2"),h2_str,sizeof(h2_str)); 
    ads_get_tile(cpkt->dialog,_T("H3"),h3_str,sizeof(h3_str)); 
    ads_get_tile(cpkt->dialog,_T("H4"),h4_str,sizeof(h4_str)); 
    ads_get_tile(cpkt->dialog,_T("H5"),h5_str,sizeof(h5_str)); 
    ads_get_tile(cpkt->dialog,_T("H6"),h6_str,sizeof(h6_str)); 
    ads_get_tile(cpkt->dialog,_T("H1_1"),h1_1_str,sizeof(h1_1_str)); 
    ads_get_tile(cpkt->dialog,_T("H2_1"), h2_1_str,sizeof(h2_1_str)); 
    ads_get_tile(cpkt->dialog,_T("H3_1"), h3_1_str,sizeof(h3_1_str)); 
    ads_get_tile(cpkt->dialog,_T("H4_1"), h4_1_str,sizeof(h4_1_str)); 
    ads_get_tile(cpkt->dialog,_T("H5_1"), h5_1_str,sizeof(h5_1_str)); 
    ads_get_tile(cpkt->dialog,_T("H6_1"), h6_1_str,sizeof(h6_1_str)); 
    ads_get_tile(cpkt->dialog,_T("H7"),h7_str,sizeof(h7_str)); 
    ads_get_tile(cpkt->dialog,_T("P1"),p1_str,sizeof(p1_str)); 
    ads_get_tile(cpkt->dialog,_T("P2"),p2_str,sizeof(p2_str)); 
    ads_get_tile(cpkt->dialog,_T("P3"),p3_str,sizeof(p3_str)); 

    int_change();

    ads_done_dialog(cpkt->dialog,DLGOK);
}
static void CALLB act_cancel(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog,DLGCANCEL);
}

static void src_str_change(void)
{
    SRC_itoa(src.c1,  c1_str,  10);
    SRC_itoa(src.c2,  c2_str,  10);
    SRC_itoa(src.c3,  c3_str,  10);
    SRC_itoa(src.c4,  c4_str,  10);
    SRC_itoa(src.c5,  c5_str,  10);
    SRC_itoa(src.ch1, ch1_str, 10);
    SRC_itoa(src.ch2, ch2_str, 10);
    SRC_itoa(src.h1,  h1_str,  10);
    SRC_itoa(src.h1_1,h1_1_str,10);
    SRC_itoa(src.h2,  h2_str,  10);
    SRC_itoa(src.h2_1,h2_1_str,10);
    SRC_itoa(src.h3,  h3_str,  10);
    SRC_itoa(src.h3_1,h3_1_str,10);
    SRC_itoa(src.h4,  h4_str,  10);
    SRC_itoa(src.h4_1,h4_1_str,10);
    SRC_itoa(src.h5,  h5_str,  10);
    SRC_itoa(src.h5_1,h5_1_str,10);
    SRC_itoa(src.h6,  h6_str,  10);
    SRC_itoa(src.h6_1,h6_1_str,10);
    SRC_itoa(src.h7,  h7_str,  10);
    SRC_itoa(src.p1,  p1_str,  10);
    SRC_itoa(src.p2,  p2_str,  10);

	//-- by iknow... 2007.5.4 --//
    _tcscpy(t1_str, CA2T(src.t1)); 
    _tcscpy(t2_str, CA2T(src.t2)); 
    _tcscpy(p3_str, CA2T(src.p3)); 
}

static void int_change(void)
{
    src.c1  =_ttoi(c1_str); 
    src.c2  =_ttoi(c2_str); 
    src.c3  =_ttoi(c3_str); 
    src.c4  =_ttoi(c4_str); 
    src.c5  =_ttoi(c5_str); 
    src.ch1 =_ttoi(ch1_str); 
    src.ch2 =_ttoi(ch2_str); 
    src.h1  =_ttoi(h1_str); 
    src.h1_1=_ttoi(h1_1_str); 
    src.h2  =_ttoi(h2_str); 
    src.h2_1=_ttoi(h2_1_str); 
    src.h3  =_ttoi(h3_str); 
    src.h3_1=_ttoi(h3_1_str); 
    src.h4  =_ttoi(h4_str); 
    src.h4_1=_ttoi(h4_1_str); 
    src.h5  =_ttoi(h5_str); 
    src.h5_1=_ttoi(h5_1_str); 
    src.h6  =_ttoi(h6_str); 
    src.h6_1=_ttoi(h6_1_str);
    src.h7  =_ttoi(h7_str); 
    src.p1  =_ttoi(p1_str); 
    src.p2  =_ttoi(p2_str); 

	//-- by iknow... 2007.5.4 --//
    strcpy(src.t1, CT2A(t1_str)); 
    strcpy(src.t2, CT2A(t2_str)); 
    strcpy(src.p3, CT2A(p3_str)); 
}

static void data_open(void)
{
    FILE *fp;
    TCHAR fname[127]; 

	//char Dcl_name[_MAX_PATH]; 
//	CPReg cpReg;
//	CString temp = cpReg.Location();
//	if (temp.Right(1) != "\\") temp += "\\";
//	temp += "struct";
	CString temp = acpxDataLocation(8); // modified by lado - 2002/03/28

    _stprintf(fname, _T("%s\\SRC.DAT"), temp); 
    fp=_tfopen(fname,_T("r")); 
    fread(&src,sizeof(src),1,fp);
    fclose(fp);
}

static void data_write(void)
{
    FILE *fp;
    TCHAR fname[127]; 

	//char Dcl_name[_MAX_PATH]; 
//	CPReg cpReg;
//	CString temp = cpReg.Location();
//	if (temp.Right(1) != "\\") temp += "\\";
//	temp += "struct";
	CString temp = acpxDataLocation(8); // modified by lado - 2002/03/28

    _stprintf(fname, _T("%s\\SRC.DAT"), temp); 
    fp=_tfopen(fname,_T("w")); 
    fwrite(&src,sizeof(src),1,fp);
    fclose(fp);
}

static void CALLB act_sheet_accept(ads_callback_packet *cpkt);
static void CALLB act_sheet_cancel(ads_callback_packet *cpkt);
static int sh_type;
static int scale_int;
static TCHAR scale_str[4]; 
static TCHAR sheet_str[2]; 

static int sheet_set(void)
{
    ads_hdlg hdlg;
    int index_value,retcode;
    struct resbuf cu_dsc; 

    sh_type=1;
    scale_int=30;
    ads_getvar(_T("DIMSCALE"),  &cu_dsc); 
    scale_int=(int)cu_dsc.resval.rreal;    //---- SCALE HAN

	TCHAR Dcl_name[_MAX_PATH];  
	CString temp = acpxLocation(6); // modified by lado - 2002/03/28
	_stprintf(Dcl_name, _T("%s\\SHEET.DCL"), temp); 

    if(ads_load_dialog(Dcl_name,&index_value)!=RTNORM){
		ads_printf(_T("\n 대화상자를 올리는 데 실패하였습니다 : SHEET.DCL")); 
         return 0;
    }

	_itot(sh_type,sheet_str,10); 
    _itot(scale_int,scale_str,10); 
    if(ads_new_dialog(_T("SHEET2"),index_value,NULLCB,&hdlg)==RTNORM){ 

         ads_set_tile(hdlg,_T("SHEET"),sheet_str); 
         ads_set_tile(hdlg,_T("SCALE"),scale_str); 
         ads_action_tile(hdlg,_T("accept"),act_sheet_accept); 
         ads_action_tile(hdlg,_T("cancel"),act_sheet_cancel); 

         ads_start_dialog(hdlg,&retcode);
         ads_unload_dialog(index_value);
    }
    if(retcode==DLGOK) return 1;
    return 0;
}

static void CALLB act_sheet_accept(ads_callback_packet *cpkt)
{
    ads_get_tile(cpkt->dialog,_T("SHEET"),sheet_str,sizeof(sheet_str)); 
    ads_get_tile(cpkt->dialog,_T("SCALE"),scale_str,sizeof(scale_str)); 

    sh_type=_ttoi(sheet_str); 
    scale_int=_ttoi(scale_str); 

    ads_done_dialog(cpkt->dialog,DLGOK);
}

static void CALLB act_sheet_cancel(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog,DLGCANCEL);
}

static void src_drawing(int ty)
{
    ads_point bp, ep, sp;
    TCHAR *sh_dwg=_T(""); 
    short cmdvar,blipvar;
    ads_real ratio=1.0;
    ads_real scale=(ads_real)((ads_real)scale_int/100.);

    cmdvar=setintvar(_T("CMDECHO"),0); 
    blipvar=setintvar(_T("BLIPMODE"),0); 

	CString dwgpath = acpxDataLocation(8) + _T("\\struct\\"); // added by lado 
    setlayer(_T("C29")); 

    bp[X]=0.0; bp[Y]=0.0; bp[Z]=0.0;
    switch(sh_type){
       case 0: ep[X]=118900*scale; ep[Y]=84100*scale;  // A0 size
               sh_dwg=_T("A0.DWG");  ratio=0.9*1.0; 
               break;
       case 1: ep[X]=84100*scale; ep[Y]=59400*scale;  // A1 size
               sh_dwg=_T("A1.DWG");  ratio=0.9*0.71; 
               break;
       case 2: ep[X]=59400*scale; ep[Y]=42000*scale;  // A2 size
               sh_dwg=_T("A2.DWG");  ratio=0.9*0.5041; 
               break;
       case 3: ep[X]=42000*scale; ep[Y]=29700*scale;  // A3 size
               sh_dwg=_T("A3.DWG");  ratio=0.9*0.3579; 
               break;
       case 4: ep[X]=29700*scale; ep[Y]=21000*scale;  // A4 size
               sh_dwg=_T("A4.DWG");  ratio=0.9*0.2541; 
               break;
    }

    if(ty==1)  { ep[X]=ep[X]*2.0; ep[Y]=ep[Y]*2.0; }
    //ads_command(RTSTR,"limits", RTPOINT,bp, RTPOINT,ep, RTNONE);

    //ads_command(RTSTR,"ZOOM", RTSTR,"A",RTPOINT,bp,RTPOINT,ep, RTNONE);

    //ads_command(RTSTR,"INSERT",RTSTR,sh_dwg,RTPOINT,bp,RTREAL,1.0*scale,
                //RTSTR,"",RTSTR,"",RTNONE);

    ads_command(RTSTR,_T("INSERT"),RTSTR,dwgpath+_T("GNR_RC.DWG"),RTPOINT,bp, 
                RTREAL,1.0*TIMES*scale*ratio,RTSTR,_T(""),RTSTR,_T(""),RTNONE); 

    rc_write(scale, ratio);

    sp[X]=sp[Y]=sp[Z]=0.0;
    if(ty==1)  {
          sp[X]=ep[X]/2.;  sp[Y]=bp[Y];
          // ads_command(RTSTR,"INSERT",RTSTR,sh_dwg,RTPOINT,sp,RTREAL,1.0*scale,
          //            RTSTR,"",RTSTR,"",RTNONE);
          ads_command(RTSTR,_T("INSERT"),RTSTR,dwgpath+_T("GNR_SRC.DWG"),RTPOINT,sp, 
                      RTREAL,1.0*TIMES*scale*ratio,RTSTR,_T(""),RTSTR,_T(""),RTNONE); 
    }

    setintvar(_T("CMDECHO"),cmdvar); 
    setintvar(_T("BLIPMODE"),blipvar); 
    ads_command(RTSTR,_T("ZOOM"), RTSTR,_T("E"),RTNONE); 
}

static void rc_write(ads_real scale, ads_real ratio)
{
    ads_point tp;
    //struct resbuf *buf;
    TCHAR text[9]; 

    setlayer(_T("C29")); 
    _tcscpy(text,_T("")); 
	//-- by iknow... 2007.5.4 --//
	CString strTmp = CA2T(src.t1);	 //null_strdel(src.t1);	
	strTmp.TrimRight();   
    tp[X]=140.00*TIMES*scale*ratio;  tp[Y]=695.37*TIMES*scale*ratio;
    wr_text(tp,strTmp,scale,ratio);	

	//-- by iknow... 2007.5.4 --//
	strTmp = CA2T(src.t2);	 //null_strdel(src.t2);	
	strTmp.TrimRight(); 
    tp[X]=270.00*TIMES*scale*ratio;  tp[Y]=695.37*TIMES*scale*ratio;
    wr_text(tp,strTmp,scale,ratio);

    tp[X]=142.31*TIMES*scale*ratio;  tp[Y]=660.13*TIMES*scale*ratio;
    _tcscpy(text,conc_data[src.c1]); 
    wr_text(tp,text,scale,ratio);

    tp[X]=247.74*TIMES*scale*ratio;  tp[Y]=660.13*TIMES*scale*ratio;
    _tcscpy(text,conc_data[src.c2]); 
    wr_text(tp,text,scale,ratio);

    tp[X]=142.31*TIMES*scale*ratio;  tp[Y]=648.37*TIMES*scale*ratio;
    _tcscpy(text,conc_data[src.c3]); 
    wr_text(tp,text,scale,ratio);

    tp[X]=247.74*TIMES*scale*ratio;  tp[Y]=647.37*TIMES*scale*ratio;
    _tcscpy(text,conc_data[src.c4]); 
    wr_text(tp,text,scale,ratio);

    tp[X]=142.31*TIMES*scale*ratio;  tp[Y]=636.97*TIMES*scale*ratio;
    _tcscpy(text,conc_data[src.c5]); 
    wr_text(tp,text,scale,ratio);

    tp[X]=142.31*TIMES*scale*ratio;  tp[Y]=625.22*TIMES*scale*ratio;
    _tcscpy(text,st_unit[src.ch1]); 
    wr_text(tp,text,scale,ratio);

    tp[X]=174.54*TIMES*scale*ratio;  tp[Y]=625.22*TIMES*scale*ratio;
    _tcscpy(text,st_strength[src.ch2]); 
    wr_text(tp,text,scale,ratio);

    tp[X]=115.09*TIMES*scale*ratio;  tp[Y]=602.06*TIMES*scale*ratio;
    _tcscpy(text,steel_unit[src.h1]); 
    wr_text2(tp,text,scale,ratio);

    tp[X]=226.58*TIMES*scale*ratio;  tp[Y]=602.06*TIMES*scale*ratio;
    _tcscpy(text,steel_unit[src.h2]); 
    wr_text2(tp,text,scale,ratio);

    tp[X]=115.09*TIMES*scale*ratio;  tp[Y]=591.66*TIMES*scale*ratio;
    _tcscpy(text,steel_unit[src.h3]); 
    wr_text2(tp,text,scale,ratio);

    tp[X]=226.58*TIMES*scale*ratio;  tp[Y]=591.66*TIMES*scale*ratio;
    _tcscpy(text,steel_unit[src.h4]); 
    wr_text2(tp,text,scale,ratio);

    tp[X]=114.09*TIMES*scale*ratio;  tp[Y]=581.25*TIMES*scale*ratio;
    _tcscpy(text,steel_unit[src.h5]); 
    wr_text2(tp,text,scale,ratio);

    tp[X]=230.61*TIMES*scale*ratio;  tp[Y]=581.25*TIMES*scale*ratio;
    _tcscpy(text,stru_unit[src.h6]); 
    wr_text2(tp,text,scale,ratio); 

    tp[X]=106.03*TIMES*scale*ratio;  tp[Y]=570.51*TIMES*scale*ratio;
    _tcscpy(text,bolt_data[src.h7]); 
    wr_text3(tp,text,scale,ratio);

    tp[X]=148.00*TIMES*scale*ratio;  tp[Y]=602.06*TIMES*scale*ratio;
    _tcscpy(text,steel_strength[src.h1_1]); 
    wr_text(tp,text,scale,ratio);

    tp[X]=259.82*TIMES*scale*ratio;  tp[Y]=602.06*TIMES*scale*ratio;
    _tcscpy(text,steel_strength[src.h2_1]); 
    wr_text(tp,text,scale,ratio);

    tp[X]=148.00*TIMES*scale*ratio;  tp[Y]=591.66*TIMES*scale*ratio;
    _tcscpy(text,steel_strength[src.h3_1]); 
    wr_text(tp,text,scale,ratio);

    tp[X]=259.82*TIMES*scale*ratio;  tp[Y]=591.66*TIMES*scale*ratio;
    _tcscpy(text,steel_strength[src.h4_1]); 
    wr_text(tp,text,scale,ratio);

    tp[X]=148.00*TIMES*scale*ratio;  tp[Y]=581.25*TIMES*scale*ratio;
    _tcscpy(text,steel_strength[src.h5_1]); 
    wr_text(tp,text,scale,ratio);

    tp[X]=263.85*TIMES*scale*ratio;  tp[Y]=581.25*TIMES*scale*ratio;
    _tcscpy(text,stru_strength[src.h6_1]); 
    wr_text(tp,text,scale,ratio);

    tp[X]=111.74*TIMES*scale*ratio;  tp[Y]=558.43*TIMES*scale*ratio;
    _tcscpy(text,pile_unit[src.p1]);  
    wr_text3(tp,text,scale,ratio);

    tp[X]=139.61*TIMES*scale*ratio;  tp[Y]=558.43*TIMES*scale*ratio;
    _tcscpy(text,pile_kind[src.p2]); 
    wr_text3(tp,text,scale,ratio);


	//-- by iknow... 2007.5.4 --//
	strTmp = CA2T(src.p3);	 //null_strdel(src.p3);	
	strTmp.TrimRight(); 
    tp[X]=187.64*TIMES*scale*ratio;  tp[Y]=548.03*TIMES*scale*ratio;
    wr_text(tp,strTmp,scale,ratio);
}

static void wr_text(ads_point tp, const TCHAR *text,ads_real scale,ads_real ratio) 
{
    struct resbuf *buf;

    buf=ads_buildlist(RTDXF0,_T("TEXT"), 
                      10,tp,
                      40,4.4625*TIMES*scale*ratio,
                       1,text,
                      72,2,
                      11,tp,
                      RTNONE);
    ads_entmake(buf);
    ads_relrb(buf);
}

static void wr_text2(ads_point tp, const TCHAR *text,ads_real scale,ads_real ratio) 
{
    struct resbuf *buf;

    buf=ads_buildlist(RTDXF0,_T("TEXT"), 
                      10,tp,
                      40,3.20*TIMES*scale*ratio,
                       1,text,
                      72,2,
                      11,tp,
                      RTNONE);
    ads_entmake(buf);
    ads_relrb(buf);
}

static void wr_text3(ads_point tp, const TCHAR *text,ads_real scale,ads_real ratio) 
{
    struct resbuf *buf;

    buf=ads_buildlist(RTDXF0,_T("TEXT"), 
                      10,tp,
                      40,4.4625*TIMES*scale*ratio,
                       1,text,
                      72,0,
                      11,tp,
                      RTNONE);
    ads_entmake(buf);
    ads_relrb(buf);
}

