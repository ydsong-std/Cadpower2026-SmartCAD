#ifndef _HAD_H
#define _HAD_H

extern TCHAR MsgBUF[80];	// Message   
extern struct resbuf AcadVer;


//had.h

//extern int dclID;
//extern ads_hdlg hdlg;
extern struct resbuf *rbp,*rbp1, cu_ltscl;


extern short pcolor;
//extern short sld_NUM;
//extern char sld_NAME[SLD_NUM][_MAX_PATH];
//extern char sld_TEXT[SLD_NUM][_MAX_PATH];


//struct GetLayerTable {
//   char List[32];
//};

extern struct GetLayerTable CommonTable[3000];
extern int  GetLayerPos;



//----------------------------
int HAD_Flag = 0;

TCHAR HAD_PATH[_MAX_PATH];  
int hattype=0;
int check=1;
extern int acadhattype;
extern TCHAR outstr[200][15];  
unsigned short hatcolor=256;
extern int start;
int item=0;

int hatdrawif;

TCHAR hatexif[5]=_T("0"); 
TCHAR hatnoiif=_T('N'); 
TCHAR hatscal[10]=_T("1"); 
TCHAR hatang[10]=_T("0"); 
TCHAR hatspac[10]=_T("1"); 
TCHAR hatspac1[10]=_T("\0"); 
TCHAR hatspac2[10]=_T("\0"); 
TCHAR hatname[50]=_T("\0");	// modify by iknow - 2003/01/07          
TCHAR hatdsty[5]=_T("\0"); 
TCHAR hatlayer[20]=_T("\0"); 

#define USER_WallType		   36
//extern unsigned short StandardWallType;

int HAD (void);
int phatch();
int phatch1();
int phat_pat_name();
void layer_explode(ads_name ssname);
void CALLB phat_next(ads_callback_packet *cpkt);
void CALLB phat_previous(ads_callback_packet *cpkt);
void CALLB phat_l_name1(ads_callback_packet *cpkt);
void CALLB phat_col_color(ads_callback_packet *cpkt);
void CALLB phat_n_option(ads_callback_packet *cpkt);
void CALLB phat_o_option(ads_callback_packet *cpkt);
void CALLB phat_i_option(ads_callback_packet *cpkt);
void CALLB phat_exploded(ads_callback_packet *cpkt);
void CALLB hat_pat(ads_callback_packet *cpkt);
void CALLB phat_hatscale(ads_callback_packet *cpkt);
void CALLB phat_hatangle(ads_callback_packet *cpkt);
void CALLB had_help (void);
void CALLB phat_hatspacing1(ads_callback_packet *cpkt);
void CALLB phat_hatspacing2(ads_callback_packet *cpkt);
void CALLB h_icon (ads_callback_packet *cpkt);
void CALLB h_icon1 (ads_callback_packet *cpkt);
void CALLB h_icon2 (ads_callback_packet *cpkt);







































#endif



