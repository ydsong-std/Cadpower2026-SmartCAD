#ifndef _LTL_H
#define _LTL_H

int LTL();

extern TCHAR MsgBUF[80];	// Message  

// ltl.h
int LTL_Flag = 0;
int LTLListNo=0, LTLStyleNo=0;


//-- by iknow... 2006.6.16 --// unicode 지원 및 하위 호환을 위해 아스키로 유지..
struct LTLStruct {
       char DATA[100];
       struct LTLStruct *next;
};
struct LTLStruct *LTLLineHead = NULL, *LTLAdd = NULL;



//extern struct DIM_STYLE {
//       char _STYLE_LIST[32];
//       struct DIM_STYLE *next;
//}StyleArray[10];

//struct DIM_STYLE StyleArray[10];		// modified by merlin
extern struct DIM_STYLE *DIM_HEAD;

extern ads_hdlg hdlg;
extern int LTL_ACT;
extern TCHAR ltl_tmp_get_name[80];

//-- by iknow... 2006.6.16 --// unicode 지원 및 하위 호환을 위해 아스키로 유지..
extern char list_temp[100];


//extern struct TLStruct *TLLineHead, *TLAdd;	// modified by merlin

extern void LTLMain (void);
int LTLMakeList (void);
void LTLInitSetting (void);
void LTLRadioButton (int Type);
void LTLActionTiles (void);
void LTLTextStyle (TCHAR *Style);  
void CALLB LTL_fp_list (ads_callback_packet *cpkt);
void CALLB LTL_name_1 (ads_callback_packet *cpkt);
void LTLListRestruct (ads_hdlg dlg, TCHAR *Contents, int Index);  
void CALLB LTL_radio_button (ads_callback_packet *cpkt);
void CALLB LTL_t_h (ads_callback_packet *cpkt);
void CALLB LTL_t_s (ads_callback_packet *cpkt);
void CALLB LTL_add_data (ads_callback_packet *cpkt);
void CALLB LTL_rem_data (ads_callback_packet *cpkt);
void CALLB LTL_ins_data (ads_callback_packet *cpkt);
void CALLB LTL_run_data (ads_callback_packet *cpkt);

void CALLB LTL_CANCEL(ads_callback_packet *cpkt);

void LTLProcess (void);

// by merlin
extern struct STYTable {     //----------- R14 BY HAN
    TCHAR StyleName[32];  
}STYArray[100];

extern struct resbuf cu_ltscl, cu_ola, cu_dsc;
extern int DMA_TableLen;

extern TCHAR MsgBUF[80];	// Message   

extern TCHAR sld_NAME[SLD_NUM][_MAX_PATH];  
extern TCHAR sld_TEXT[SLD_NUM][_MAX_PATH];  
extern short sld_NUM;
extern int dclID;
extern ads_hdlg hdlg;
extern struct resbuf *rbp,*rbp1;
extern short pcolor;

extern int dimse1, dimse2;
extern int GetLayerPos;
extern TCHAR mValue[500];  

//extern struct GetLayerTable {
//   char List[32];
//}CommonTable[50];

extern TCHAR tmpStr[121];  
extern TCHAR DRS_PATH[_MAX_PATH];  


//import variable
extern ads_real _TLANG;
extern void dimheadset(ads_hdlg HDLG,TCHAR *k_style);	// added by iknow.      



#endif