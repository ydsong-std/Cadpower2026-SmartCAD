#ifndef _WOT_H
#define _WOT_H

// KYS CAD Laboratory New Source

extern TCHAR MsgBUF[80];	// Message   

ads_point bkin_pt;
ads_real bkin_ang;
//extern ads_real wot_o_wid;
ads_real open_ang;

//extern int wid_Flag;
//extern int wid_Trim;
//extern ads_real wid_AutoPick_D;
ads_real wid_BasePoint_D;
//extern int wid_AutoPick;
//extern int wid_BasePoint;         // BY HAN	

// Eun code ----------------------98.1.20
//extern int wid_SillColor;
ads_real wid_Gap_Size1 = 100.0;

ads_point wid_dpt,wid_bpt,wid_hpt;

int WID_WOT_Flag;


#define WOT_AUTOPICK	1
#define WOT_BASEPOINT	2

#define WOT_TRIMTYPE1	1
#define WOT_TRIMTYPE2	2
#define WOT_TRIMTYPE3	3
#define WOT_TRIMTYPE4	4


ads_point lm_base_pt;
int ang_chk;
//int wotflag;
int WOT_flag=1;
ads_real WOT_basedist=500.0;
/*
extern struct WallOpenTrim {
	short opensize;
	short method;
	short autowid;
	short sill;
	short trimtype;
} WallOpenTrim;
extern struct WallOpenTrim WOTCFG;
*/
struct WallOpenTrim {
	ads_real opensize;
	short method;
	ads_real autowid;
	short sill;
	short trimtype;
	ads_real trimwidth; // added by lado
} WallOpenTrim;
struct WallOpenTrim WOTCFG;

struct WallInfo {
	ads_name ename;
	ads_real dist;
	ads_point ipt;
};
struct WallInfo WotCol[2],WotFin[2],WotWal[2];

int MAIN_RTN_EXECUTE(void);

void WOT_WallOpenTrim(ads_point bpt,ads_real ang);
ads_real WOT_GetWallAngle(ads_point pt);
void WOT_GetColEnt(ads_point bpt1,ads_point bpt2,long *collen);
void WOT_GetFinEnt(ads_point bpt1,ads_point bpt2,long *finlen);
void WOT_GetWalEnt(ads_point bpt1,ads_point bpt2,long *wallen);

void Getch(void);
void Debug(ads_point pt);
ads_real tmpBasedist = 500.0;

int WOT(void);
BOOL InitWallOpenCFG(); // added by lado

extern int ddwid (void);
extern int wid_plan_draw();				
extern int wid_check_line(void);			
extern int wid_check_direction(void);

#endif
