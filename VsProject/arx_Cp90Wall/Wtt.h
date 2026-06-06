#ifndef _WTT_H
#define _WTT_H

extern TCHAR MsgBUF[80];	// Message   
// wtt.h
extern TCHAR fin_layer[10],wall_layer[10],free_layer[10]; //wcm.h    
extern int      WM_dclID,
         WM_Type,
         WM_Flag,
         WM_Unbrk,
         WM_diff,
         wtt_Chk,
         wnt_Type;
extern long WM_len,WM_len1,WM_len2 ;
extern  ads_point WM_pt1, WM_pt2, WM_pt3, WM_pt4, WM_cpt;
extern  ads_real  WM_CapDist,WM_rad,wcp_FinWidth,wtt_ANG,wnt_ANG1,wnt_ANG2;

extern  struct wmod_list{
  ads_real DT;
  ads_name SD;
  ads_point WSP, WEP, IP;
}wmod_list;
extern struct wmod_list WM_list[20], WM_list1[20], WM_list2[20], WM_tmp[20];

extern  struct wmod_list2{
  ads_point pt;
}wmod_list2;
extern struct wmod_list2 WP[2][6];

extern BOOL InitWallModifyCFG(); // added by lado

void wtt();
void wtt_inters(int i, int j, int x,int  y);
void wtt_break(int i, int j, int x1, int y1, int x2, int y2);
void wtt_mod(int i, int x, int y);
void wtt_entity_sort();
void wtt_check_data(int type);
void wtt_save_inters(ads_point pt1);
void wtt_set_corner_point();

void wtt_sort_data(long WM_len,int type);
void wtt_sort_data1();
void wtt_sort_data2();

void wtt_set_capdist1();
void wtt_set_capdist2();
void wtt_main();
void wtt_fin_col_mod();
void wtt_wal_mod1();
void wtt_wal_mod2();
void wtt_check_angle(void);
//void  change_data(int n, long i, long j);


extern  void wmod_del_entity(void);
extern  int  wmod_main_set (ads_point pt1, ads_point pt2);
extern  int  wmod_check_wall (void);
extern  int  ddwmset(void);
extern  int  wmod_unbreak_wall_check(ads_name); //wcm.h
extern  int  wtt_fin_check(ads_name,int);


// by merlin
//
//extern char MsgBUF[80];	// Message

//extern char sld_NAME[SLD_NUM][_MAX_PATH];
//extern char sld_TEXT[SLD_NUM][_MAX_PATH];
extern short sld_NUM;
int cadp_help(TCHAR *cmd_name,short sld_exist);   
extern int GetLayerPos;
extern TCHAR mValue[500];  

extern TCHAR FinishLineLayer[20], WallLineLayer[20], FreeWallLayer[20],   
     MessageOX[2], HatchDrawOX[2], AutoBreakOX[2], CapDistance[4];
extern int WallStatus , AutoBreakStatus;
     
extern void WALL_InitWallSetting (void);
extern void WSET (void);
extern void WFD (void);
extern void WPL_CloseProcess (ads_name NAME);
extern void WPL_OpenProcess (ads_name NAME);


#endif