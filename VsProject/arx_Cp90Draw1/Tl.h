#ifndef _TL_H
#define _TL_H



int TL();


int TL_Flag = 0;
/********************** GLOBAL VARIABLE DEFINITION   ********************/
int TLFileOpen, TLListNo = 0, TLStyleNo = 0;
int TLTextBoxHeight = 8, TLTextBoxWidth = 30;
TCHAR TLBoxDraw[2] = _T("0"), TLFixedBoxSize[2] = _T("0");  


//-- by iknow... 2006.6.16 --// unicode 지원 및 하위 호환을 위해 아스키로 유지..
extern char list_temp[100];

struct TLStruct {
       char DATA[80];
       struct TLStruct *next;
};
struct TLStruct *TLLineHead = NULL, *TLAdd = NULL;

//-- by iknow... 2006.6.19 --// commonarx.lib 함수 사용..
//TCHAR *str_ltrim(TCHAR *s);
//TCHAR *str_rtrim(TCHAR *s);
//TCHAR *str_trim(TCHAR *s);

extern ads_hdlg hdlg;

//extern struct DIM_STYLE {
//       char _STYLE_LIST[32];
//       struct DIM_STYLE *next;
//}*DIM_HEAD;


/************************** USER DEFINED FUNCTION ***************************/
int TLMakeList (void);
void TLInitSetting (void);
void TLRadioButton (int Type);
void TLTextStyle (TCHAR *Style);   
void TLActionTiles (void);
void TLListRestruct (ads_hdlg dlg, TCHAR *Contents, int Index);   
void CALLB TL_fp_list (ads_callback_packet *cpkt);
void CALLB TL_name_1 (ads_callback_packet *cpkt);
void CALLB TL_radio_button (ads_callback_packet *cpkt);
void CALLB TL_t_h (ads_callback_packet *cpkt);
void CALLB TL_t_s (ads_callback_packet *cpkt);
void CALLB TL_bt_h (ads_callback_packet *cpkt);
void CALLB TL_bt_w (ads_callback_packet *cpkt);
void CALLB TL_add_data (ads_callback_packet *cpkt);
void CALLB TL_rem_data (ads_callback_packet *cpkt);
void CALLB TL_ins_data (ads_callback_packet *cpkt);
void CALLB TL_run_data (ads_callback_packet *cpkt);
void CALLB TL_btd (ads_callback_packet *cpkt);
void CALLB TL_fixb (ads_callback_packet *cpkt);

void CALLB TL_CANCEL(ads_callback_packet *cpkt);

int TLProcess (void);
void TLTextBoxDraw (float TmpHeight);
void _TlTextBoxDraw(ads_name& ename);	//added by iknow..


// by merlin
//
extern TCHAR MsgBUF[80];	// Message    

extern TCHAR sld_NAME[SLD_NUM][_MAX_PATH];  
extern TCHAR sld_TEXT[SLD_NUM][_MAX_PATH];  
extern short sld_NUM;
int cadp_help(TCHAR *cmd_name,short sld_exist);  
extern struct resbuf cu_ltscl, cu_ola, cu_dsc;
extern int GetLayerPos;
extern TCHAR mValue[500];  
extern struct STYTable {     //----------- R14 BY HAN
    TCHAR StyleName[32];  
}STYArray[100];
extern struct resbuf *resbufList;
extern int DMA_TableLen;             


#endif