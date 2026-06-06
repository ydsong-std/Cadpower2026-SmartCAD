#ifndef _WNT_H
#define _WNT_H

extern TCHAR MsgBUF[80];	// Message   
//wnt.h
/** variable ***************************************/
extern TCHAR fin_layer[10],wall_layer[10],free_layer[10];  
extern int      WM_dclID,
         WM_Type,
         WM_Flag,
         WM_Unbrk,
         WM_diff,
         wtt_Chk,
         wnt_Type;
extern long WM_len,WM_len1,WM_len2 ;
extern  ads_point WM_pt1, WM_pt2, WM_pt3, WM_pt4, WM_cpt;
extern  ads_name WM_cen;
extern  ads_real WM_CapDist,WM_rad,wcp_FinWidth,wtt_ANG,wnt_ANG1,wnt_ANG2;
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


// KYS CAD Laboratory New Source
extern void Getch(void);
extern void Debug(ads_point pt);
extern short ComCheckSide(ads_point spt,ads_point ept,ads_point bpt);

#define NOSIDE	1
#define LSIDE	2
#define RSIDE	3

#define ERROR_LIMIT	0.0001

#define FIRST_WALL	1
#define SECOND_WALL	2

typedef struct tagPointData {
	ads_point pt;
} PointData;

typedef struct tagWallModify {
	ads_name ename;
	ads_real dist;
	ads_point ipt;
} WallModify;
WallModify WntCol1[2],WntFin1[2],WntWal1[2],WntCol2[2],WntFin2[2],WntWal2[2];

int WNT_UnBreakSide;

void WNT_GetColEntity1(ads_point bpt1,ads_point bpt2,long *len);
void WNT_GetFinEntity1(ads_point bpt1,ads_point bpt2,long *len);
void WNT_GetWalEntity1(ads_point ptb1,ads_point bpt2,long *len);
void WNT_GetColEntity2(ads_point bpt1,ads_point bpt2,long *len);
void WNT_GetFinEntity2(ads_point bpt1,ads_point bpt2,long *len);
void WNT_GetWalEntity2(ads_point ptb1,ads_point bpt2,long *len);

void WNT_NoDifferent(ads_point bpt,ads_point bpt1,ads_point bpt2,
					 long collen1,long finlen1,long wallen1,long collen2,long finlen2,long wallen2);
void WNT_ColEntModify1(ads_point bpt,ads_point bpt1,ads_point bpt2,ads_name ename1,ads_name ename2);

void WNT_FinEntModify(ads_point bpt,ads_point bpt1,ads_point bpt2,long finlen1,long finlen2);
void WNT_FinEntModifySub1(ads_point bpt,ads_point bpt1,ads_point bpt2,ads_name ename1,ads_name ename2);
void WNT_FinEntModifySub2(ads_point bpt,ads_point bpt1,ads_point bpt2,ads_name ename1,ads_name ename2);

void WNT_WalEntModify1(ads_point bpt,ads_point bpt1,ads_point bpt2,long wallen1,long wallen2);
void WNT_WalEntModifySub1(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2);
void WNT_WalEntModifySub2(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name ename);
void WNT_WalEntModifySub3(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2);
void WNT_WalEntModifySub4(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2);
void WNT_WalEntModifySub5(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name ename);
void WNT_WalEntModifySub6(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2);
void WNT_WalEntModifySub7(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2);
void WNT_WalEntModifySub8(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name ename);
void WNT_WalEntModifySub9(ads_point bpt,ads_point bpt1,ads_point bpt2,
						  ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2);
void WNT_WalEntModifySub10(ads_point bpt,ads_point bpt1,ads_point bpt2,
						   ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2);

void WNT_Different(ads_point bpt,ads_point bpt1,ads_point bpt2,
				   long collen1,long finlen1,long wallen1,long collen2,long finlen2,long wallen2);
short WNT_SideCheck(ads_name ename,long finlen1,long finlen2);
void WNT_ColEntModify2(ads_point bpt,ads_point bpt1,ads_point bpt2,
					   ads_name ename1,ads_name ename2,ads_name bname1,ads_name bname2);
void WNT_WalEntModify2(int side,ads_point bpt,ads_point bpt1,ads_point bpt2,long wallen1,long wallen2);

short ComInsidePoly(PointData p[4],ads_point pt);

/** function ***************************************/
extern BOOL InitWallModifyCFG(); // added by lado

//void wnt();
void WNT(); // modified by lado
void wnt_entity_sort();
void wnt_save_inters(ads_point pt1);
void wnt_set_corner_point();
void wnt_main();
void wnt_fin_col_mod();
void wnt_wal_mod1();
void wnt_wal_mod2();
void wnt_wal_mod31();
void wnt_wal_mod32();
void wnt_wal_mod33();
void wnt_wal_mod34();
int wnt_fillet(void);
void wnt_set_capdist1();
void wnt_set_capdist2();
void wnt_mod(int i, int j, int x, int y);
void wnt_mod1(int i);
void wnt_check_angle(void);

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
extern int MyCleaning(ads_point, ads_point, TCHAR* , TCHAR* , TCHAR* );  

#endif