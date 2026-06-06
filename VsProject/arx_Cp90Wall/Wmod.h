#ifndef _WMOD_H
#define _WMOD_H

//extern char MsgBUF[80];	// Message
//wmod.h
extern int WM_dclID,WM_Type,WM_Flag,WM_Unbrk,WM_diff,wtt_Chk,wnt_Type;

//extern char fin_layer[10],wall_layer[10],free_layer[10]; //wcm.h
/*extern  struct wmod_list{
  ads_real DT;
  ads_name SD;
  ads_point WSP, WEP, IP;
}wmod_list;*/
//extern struct wmod_list WM_list[20], WM_list1[20], WM_list2[20], WM_tmp[20];
//extern ads_hdlg WM_hdlg, WM_sdlg;
extern  ads_real WM_CapDist,WM_rad,wcp_FinWidth,wtt_ANG,wnt_ANG1,wnt_ANG2;
/*extern struct GetLayerTable {
   char List[32];
}CommonTable[50];
*/

BOOL InitWallModifyCFG(); // added by lado
void WallCrossTrimProc();
void WallTeeTrimProc();
void WallCornerTrimProc();
void WallCapModifyProc();
/*
void wmod_clear();
void wmod();
int  ddwmod(void);
void CALLB wmod_help();
void WM_fin_layer();
void WM_wall_layer();
void WM_free_layer();
void wm_set_cap_distance();
void wm_set_fillet_rad();
void wm_set_different_wall();
void CALLB WM_Edit_CapDist(ads_callback_packet *cpkt);
void CALLB WM_Edit_FilletRAD(ads_callback_packet *cpkt);
void CALLB WM_Pick_Different(ads_callback_packet *cpkt);
void CALLB WM_Pick_CrossTrim();
void CALLB WM_Pick_TeeTrim();
void CALLB WM_Pick_CornerTrim();
void CALLB WM_Pick_WallCap();
void CALLB WM_Pick_WallChange();
void CALLB WMOD_OK(ads_callback_packet *cpkt);


int ddwmset();
void wmset_curr_on();
void wmset_curr_off();
void CALLB WM_Pick_Sld1();
void CALLB WM_Pick_Sld2();
void CALLB WM_Pick_Sld3();
void CALLB WM_Pick_Sld4();
void CALLB WM_Pick_Sld5();

extern int Check_Real (char *str);
extern void wct (void);
extern void wtt (void);
extern void wnt (void);
extern void wcp (void);
extern void WCM (void);

// by merlin
//
extern char MsgBUF[80];	// Message

//extern char sld_NAME[SLD_NUM][_MAX_PATH];
//extern char sld_TEXT[SLD_NUM][_MAX_PATH];
extern short sld_NUM;
int cadp_help(char *cmd_name,short sld_exist);
extern int GetLayerPos;
extern char mValue[50];

extern char FinishLineLayer[20], WallLineLayer[20], FreeWallLayer[20],
     MessageOX[2], HatchDrawOX[2], AutoBreakOX[2], CapDistance[4];
extern int WallStatus , AutoBreakStatus;
     
extern void WALL_InitWallSetting (void);
extern void WSET (void);
extern void WFD (void);
extern void WPL_CloseProcess (ads_name NAME);
extern void WPL_OpenProcess (ads_name NAME);
*/
#endif