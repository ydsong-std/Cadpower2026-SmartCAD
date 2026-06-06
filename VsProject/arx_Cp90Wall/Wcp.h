#ifndef _WCP_H
#define _WCP_H

extern TCHAR MsgBUF[80];	// Message   
//wct.h
//variable
//extern char fin_layer[10],wall_layer[10],free_layer[10]; //wcm.h
//TCHAR fin_layer[10]=_T(""),wall_layer[10]=_T(""),free_layer[10]=_T("");  

TCHAR fin_layer[10]={0},wall_layer[10]={0},free_layer[10]={0};  

extern int  WM_dclID,WM_Type,WM_Flag,WM_Unbrk,WM_diff,wtt_Chk,wnt_Type;
extern long WM_len,WM_len1,WM_len2;
extern  ads_point WM_pt1, WM_pt2, WM_pt3, WM_pt4, WM_cpt;
extern  struct wmod_list{
  ads_real DT;
  ads_name SD;
  ads_point WSP, WEP, IP;
}wmod_list;
extern struct wmod_list WM_list[20], WM_list1[20], WM_list2[20], WM_tmp[20];
extern  ads_real  WM_CapDist,WM_rad,wcp_FinWidth,wtt_ANG,wnt_ANG1,wnt_ANG2;
extern  ads_name WM_cen;

extern BOOL InitWallModifyCFG(); // added by lado

void wcp();
void wcp_entity_sort();
int wcp_check_wall(void);
void wcp_save_inters(ads_point pt1);
void wcp_main();
void wcp_Fin_Width(int fin);
void wcp_cal_finwidth(long i, long j);
void wcp_ColPoint(int fin);
void wcp_make_ipt(int i, int j);
void wcp_fin_col_mod();
void wcp_wal_main();
void wcp_check_CenterPoint();
void wcp_draw(int i, int x, int y);
void wcp_fin_mod(int i);
void wcp_wal_mod(int i, int first);//first : 첫번째 선이냐 두번째 선이냐...
int wmod_unbreak_wall_check(ads_name entname);
int wmod_main_set(ads_point pt1, ads_point pt2);
int wtt_fin_check(ads_name sd,int i);
int wmod_fin_check1();
int wmod_fin_check2();
int wmod_check_wall();
void wmod_de_sort1();
void wmod_de_sort2();

extern  void wmod_del_entity(void);
extern  int  wmod_main_set (ads_point pt1, ads_point pt2);
extern  int  wmod_check_wall (void);
extern  int  ddwmset(void);
extern  int  wmod_unbreak_wall_check(ads_name); //wcm.h
extern  int  wtt_fin_check(ads_name,int);
extern void wtt_sort_data(long WM_len,int type);
extern  void wtt_sort_data1();
extern  void wtt_sort_data2();
extern  void wtt_inters(int i, int j, int x,int  y);
extern  void wtt_set_corner_point(void);

// by merlin
//
extern TCHAR MsgBUF[80];	// Message  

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