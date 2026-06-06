#ifndef _WCT_H
#define _WCT_H

#define Cname(d, s) d[0] = s[0]; d[1] = s[1];

//wct.h
extern TCHAR MsgBUF[80];	// Message   

//variable
extern TCHAR fin_layer[10],wall_layer[10],free_layer[10]; //wcm.h      
extern int      WM_dclID,
         WM_Type,
         WM_Flag,
         WM_Unbrk,
         WM_diff,
         wtt_Chk,
         wnt_Type;
extern long WM_len,WM_len1,WM_len2;
extern  ads_point WM_pt1, WM_pt2, WM_pt3, WM_pt4, WM_cpt;
extern  struct wmod_list{
  ads_real DT;
  ads_name SD;
  ads_point WSP, WEP, IP;
}wmod_list;
extern struct wmod_list WM_list[20], WM_list1[20], WM_list2[20], WM_tmp[20];
extern  ads_real  WM_CapDist,WM_rad,wcp_FinWidth,wtt_ANG,wnt_ANG1,wnt_ANG2; // added by lado

extern  struct wmod_list2{
  ads_point pt;
}wmod_list2;
extern struct wmod_list2 WP[2][6];

//Prototype
extern BOOL InitWallModifyCFG(); // added by lado

void wct();
void wmod_del_entity();
void wct_entity_sort();
void wct_main();
void wct_fin_col_mod(int f1, int f2);
void wct_wal_mod1(int f1, int f2);
void wct_wal_mod2(int f1, int f2);

extern  int  wmod_main_set (ads_point pt1, ads_point pt2);
extern  int  wmod_check_wall (void);
extern  int  ddwmset(void);
extern  int  wmod_unbreak_wall_check(ads_name); //wcm.h
extern  void wtt_set_corner_point(void); //wtt.h
extern  void wtt_sort_data1();
extern  void wtt_sort_data2();
extern void wtt_sort_data(long WM_len,int type);

extern  void wtt_inters(int i, int j, int x,int  y);
extern  int  wtt_fin_check(ads_name,int);
extern  void wtt_save_inters(ads_point pt1);
extern  void wtt_break(int i, int j, int x1, int y1, int x2, int y2);
extern  void wtt_set_capdist1();
extern  void wtt_set_capdist2();

#endif



