#ifndef _RET_H
#define _RET_H



extern ads_hdlg hdlg;

extern TCHAR MsgBUF[80];	// Message   
//ret.h
/*----- User Defined Functione prototype definition -----*/
int ret_key = 0;
TCHAR rent_key[4]=_T("\0");  
TCHAR cen_lay[5]=_T("0\0");  
//int ss1_flag = 0; 
//int ss2_flag = 0;

int jl_colin(ads_point p1, ads_point p2, ads_point p3);
int colin(ads_point p1, ads_point p2, ads_point p3);

extern int Compare_Point_Empty(ads_point pt);
/*void rent_dft _((void));
void ads_ret_main _((void));
void ads_rci_function _((void));
void ads_lj_function _((void));
void ads_rli_function _((void));
void view_ads_point _((ads_point sp1));
void lj_layer _((void));
void lj_lje_ljs_point _((void));
void repeat_lje _((void));
void ljw_execution _((void));
void CALLB ret_help _((void));
void CALLB ret_icon _((ads_callback_packet *cpkt));
void CALLB ret_cen_lay _((ads_callback_packet *cpkt));*/


int RET();
void rent_dft(void);
void CALLB ret_help();
void ads_ret_main();
void ads_rci_function();
void ads_rli_function();
void CALLB ret_icon(ads_callback_packet *cpkt);
void CALLB ret_cen_lay(ads_callback_packet *cpkt);
void ads_lj_function();

//void lj_layer();

// by merlin
//
extern TCHAR MsgBUF[80];	// Message   

extern TCHAR sld_NAME[SLD_NUM][_MAX_PATH];  
extern TCHAR sld_TEXT[SLD_NUM][_MAX_PATH];  
extern short sld_NUM;
extern int dclID;
//extern ads_hdlg hdlg;
//extern struct resbuf *rbp,*rbp1;
//extern short pcolor;


extern int dimse1, dimse2;
extern int GetLayerPos;
extern TCHAR mValue[500];  
/*
extern struct GetLayerTable {
   char List[32];
}CommonTable[50];
*/
extern TCHAR tmpStr[121];  
extern TCHAR DRS_PATH[_MAX_PATH];  

#endif