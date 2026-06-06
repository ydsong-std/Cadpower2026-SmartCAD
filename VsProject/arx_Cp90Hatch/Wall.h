#ifndef	_WALL_H_
#define _WALL_H_

#define SLD_NUM 50

#define ButtonON   _T("1") 
#define ButtonOFF  _T("0") 

#define DEF_PointDraw            1000
#define DEF_CenterLineSelectDraw 1001
#define DEF_PolylineSelectDraw   1002
#define DEF_BoxDraw              1003
#define DEF_TwoPointDraw         1004
#define DEF_CenterLineOffsetDraw 1005
#define DEF_ColumnWallDraw       1006

#define GROUP_1   1
#define GROUP_2   2
#define GROUP_3   3

#define WALLNAME     0
#define FINOUT       1
#define OUTSIDE_1    2
#define OUTSIDE_2    3
#define OUTSIDE_3    4
#define INSIDE_3     5
#define INSIDE_2     6
#define INSIDE_1     7
#define FININ        8

extern TCHAR MsgBUF[80];	// Message   

extern short sld_NUM;
extern TCHAR sld_NAME[SLD_NUM][_MAX_PATH]; 
extern TCHAR sld_TEXT[SLD_NUM][_MAX_PATH]; 

extern int WALL;	//for seperate command
// WALL Modify
//extern int CADP_LOCK(void);

void wct(void);
void wtt(void);
void wnt(void);
void wcp(void);
void wmod();
int ddwmod(void);

void WCM (void);
//int  WOT();

// WALL Darw
//void WRUN (void);
void WSET (void);
void WFD (void);
void WPD (void);
void WCL (void);
void WPL (void);
void WBD (void);
//void WLD (void);
//void WOD (void);
void WCD (void);

//void WUD (void);
/*----- NONE Standard Wall Type -----*/
#define NONE_WallType_350           0
#define NONE_WallType_250_1         1
#define NONE_WallType_250_2         2
#define NONE_WallType_200           3
#define NONE_WallType_180           4
#define NONE_WallType_150           5
#define NONE_WallType_120           6
#define NONE_WallType_100           7
#define NONE_WallType_80            8

/*----- OUTSIDE Standard Wall Type -----*/
#define OUTSIDE_WallType_350        9
#define OUTSIDE_WallType_250_1     10
#define OUTSIDE_WallType_250_2     11
#define OUTSIDE_WallType_200       12
#define OUTSIDE_WallType_180       13
#define OUTSIDE_WallType_150       14
#define OUTSIDE_WallType_120       15
#define OUTSIDE_WallType_100       16
#define OUTSIDE_WallType_80        17

/*----- INSIDE Standard Wall Type -----*/
#define INSIDE_WallType_350        18
#define INSIDE_WallType_250_1      19
#define INSIDE_WallType_250_2      20
#define INSIDE_WallType_200        21
#define INSIDE_WallType_180        22
#define INSIDE_WallType_150        23
#define INSIDE_WallType_120        24
#define INSIDE_WallType_100        25
#define INSIDE_WallType_80         26

/*----- BOTH Standard Wall Type -----*/
#define BOTH_WallType_350          27
#define BOTH_WallType_250_1        28
#define BOTH_WallType_250_2        29
#define BOTH_WallType_200          30
#define BOTH_WallType_180          31
#define BOTH_WallType_150          32
#define BOTH_WallType_120          33
#define BOTH_WallType_100          34
#define BOTH_WallType_80           35


#define OFF 0
#define INTERS_1  1
#define INTERS_2  2
#define INTERS_3  3
#define INTERS_4  4
#define DRAW_TYPE_1   1
#define CASE1   100
#define CASE2   200
#define CASE3   300
#define CASE4   400
#define Cname(d, s) d[0] = s[0]; d[1] = s[1];
#define Cpoint(d,s) d[0] = s[0]; d[1] = s[1]; d[2] = s[2];
#define USER_WallType              36
#define WALL_ONE    1
#define WALL_MORE   2

#define METHOD_1   1
#define METHOD_2   2
#define METHOD_3   3
#define METHOD_4   4
#define METHOD_5   5
#define METHOD_6   6

#define SP 1
#define EP 2

#define DRAW_TYPE_1   1
#define DRAW_TYPE_2   2

#define COLORNUM_GC  62


extern struct resbuf cu_osm,    // Current OSNAP
          cu_oco,    // Current COLOR
          cu_oli,    // Current LINETYPE
          cu_ola,    // Current LAYER
          cu_oor,    // Current ORTHOMODE
          cu_osa,    // Current SNAP ANGLE
          cu_ohl,    // Current HIGHLIGHT
          cu_osb,    // Current SNAP BASE
          cu_obi,    // Current BLIPMODE
          cu_pic,    // Current PICKBOX
          cu_pwid,   // Current PLINE WIDTH
          cu_sunit,  // Current SNAP UNIT
          cu_smode,  // Current SNAP MODE
          cu_ltscl,  // Current LTSCALE
          cu_ost,  // Current TEXTSTYLE
          cu_lup,  // Current LUP
          cu_dsc,  // Current DIMSCALE
          cu_dli;  // Current DIMDLI
extern struct resbuf *rbp,*rbp1;

extern short pcolor;



/*---------- Global Variable ----------*/
extern short AutoBreakFlag;
extern int WALL_DCLID, WALL_STATUS, WUD_DCLID, WUD_STATUS;
extern int WallStatus , AutoBreakStatus;
extern TCHAR WTSEL[10] , WTBSEL[10] , CornerMethod[5];
extern ads_hdlg WALL_HDLG, WUD_HDLG;
extern unsigned short WallDrawMethod ;
extern unsigned short UserWallMethod ;
extern int PointComp;
extern TCHAR FinishLineLayer[20], WallLineLayer[20] , FreeWallLayer[20] ,   
     MessageOX[2] , HatchDrawOX[2] ,
     AutoBreakOX[2] , CapDistance[4] ;
extern unsigned short StandardWallType, RadioType ;
extern unsigned short WFD_RunStatus ;
extern ads_real WallAngle;
extern struct resbuf *WCL_EntHead , *WCL_EntLast ;
extern ads_point WALL_StartPoint, WALL_ClosePoint, WALL_NextPoint_1, WALL_NextPoint_2;
extern ads_point WALL_CloseEnd_1, WALL_CloseEnd_2;
extern ads_point WALL_CapPoint, WALL_CapEnd_1, WALL_CapEnd_2, WALL_CapEnd_3, WALL_CapEnd_4;
extern int WUD_ListPos;
extern TCHAR WUD_WallTypeName[11]; 
extern TCHAR WUD_Outside_1[4], WUD_Outside_2[4] , WUD_Outside_3[4] ; 
extern TCHAR WUD_Inside_1[4] , WUD_Inside_2[4] , WUD_Inside_3[4] ; 
extern TCHAR WUD_OutFin[4] , WUD_InFin[4] ; 
extern short WUD_x1, WUD_y1, WUD_x2, WUD_y2, WUD_x3, WUD_y3, WUD_x4, WUD_y4;

/*---------- AutoBreak Global Variable ----------*/
extern ads_name COL_AutoBreak, WAL_AutoBreak, FIN_AutoBreak;

extern void BlipModeOnOff (int blipModeValue);

/*--- Intersection Process Point ---*/
//blocked by iknow
/*
extern ads_point INT_FINOUT_pt, INT_OUTSIDE_1_pt, INT_OUTSIDE_2_pt, INT_OUTSIDE_3_pt,
          INT_FININ_pt, INT_INSIDE_1_pt, INT_INSIDE_2_pt, INT_INSIDE_3_pt;
extern ads_point INT1_FINOUT_pt, INT1_OUTSIDE_1_pt, INT1_OUTSIDE_2_pt, INT1_OUTSIDE_3_pt,
          INT1_FININ_pt, INT1_INSIDE_1_pt, INT1_INSIDE_2_pt, INT1_INSIDE_3_pt;
extern ads_point INT2_FINOUT_pt, INT2_OUTSIDE_1_pt, INT2_OUTSIDE_2_pt, INT2_OUTSIDE_3_pt,
          INT2_FININ_pt, INT2_INSIDE_1_pt, INT2_INSIDE_2_pt, INT2_INSIDE_3_pt;
extern ads_point INT3_FINOUT_pt, INT3_OUTSIDE_1_pt, INT3_OUTSIDE_2_pt, INT3_OUTSIDE_3_pt,
          INT3_FININ_pt, INT3_INSIDE_1_pt, INT3_INSIDE_2_pt, INT3_INSIDE_3_pt;
extern ads_point INT4_FINOUT_pt, INT4_OUTSIDE_1_pt, INT4_OUTSIDE_2_pt, INT4_OUTSIDE_3_pt,
          INT4_FININ_pt, INT4_INSIDE_1_pt, INT4_INSIDE_2_pt, INT4_INSIDE_3_pt;
extern ads_point SP_FINOUT_pt, SP_FININ_pt, EP_FINOUT_pt, EP_FININ_pt;
extern ads_point SP_OUTSIDE_1_pt, SP_INSIDE_1_pt, EP_OUTSIDE_1_pt, EP_INSIDE_1_pt;
*/

extern int StandardWallDB[37][8]; 


/*
extern struct SelectGroup {
       struct resbuf *Entity;
       ads_name EntName;
       int WallType;
       struct SelectGroup *next;
}SelectGroup;
extern struct SelectGroup *GRP_HEAD , *GRP_1 , *GRP_2 ;
*/



//blocked by iknow
/*

extern struct UndoPoint {
       ads_point UndoPt;
       struct UndoPoint *next;
}UndoPoint;
extern struct UndoPoint *UNDO_HEAD;

extern struct UndoSelectGroup {
       struct SelectGroup *GROUP;
       struct UndoSelectGroup *next;
}UndoSelectGroup;
extern struct UndoSelectGroup *UNDO_GRP_HEAD ;
extern struct UndoInters {
       ads_point Undo_FINOUT_A;
       ads_point Undo_OUTSIDE_1_A;
       ads_point Undo_OUTSIDE_2_A;
       ads_point Undo_OUTSIDE_3_A;
       ads_point Undo_INSIDE_3_A;
       ads_point Undo_INSIDE_2_A;
       ads_point Undo_INSIDE_1_A;
       ads_point Undo_FININ_A;
       ads_point Undo_FINOUT_B;
       ads_point Undo_OUTSIDE_1_B;
       ads_point Undo_OUTSIDE_2_B;
       ads_point Undo_OUTSIDE_3_B;
       ads_point Undo_INSIDE_3_B;
       ads_point Undo_INSIDE_2_B;
       ads_point Undo_INSIDE_1_B;
       ads_point Undo_FININ_B;
       struct UndoInters *next;
}UndoInters;
extern struct UndoInters *UNDO_INT_HEAD ;
*/


//blocked by iknow
/*

extern struct WALL_INT {
       ads_point POINT;
       struct WALL_INT *next;
}WALL_INT;
extern struct WALL_INT *WALL_INT_HEAD ;



extern struct SP_EP {
       ads_point SP_PT;
       ads_point EP_PT;
       ads_point PICK;
       struct SP_EP *next;
}SP_EP;
extern struct SP_EP *SP_EP_HEAD ;


extern struct WCD_INT {
       ads_name sName;
       ads_point INT;
       ads_real DIST;
}WCD_INT;
extern struct WCD_INT WCD_INT_Array1[50], WCD_INT_Array2[50];


extern struct BREAK_COL {
       ads_name sName;
       ads_point INT;
       ads_real DIST;
}BREAK_COL;
extern struct BREAK_COL BreakOUT[2], BreakIN[2], ThreeOUT[3], ThreeIN[3], FourOUT[4], FourIN[4];


extern struct BREAK_FIN {
       ads_name sName;
       ads_real DIST;
}BREAK_FIN;
extern struct BREAK_FIN BreakFIN[2], ThreeFIN[3], FourFIN[4];


extern struct ModifyWCM {
       ads_name sName;
       ads_point SPt;
       ads_point EPt;
       ads_real DIST;
}ModifyWCM;
extern struct ModifyWCM OneWCM[10];



extern struct PlineWCM {
       ads_point PlineSP;
       ads_point PlineEP;
       struct PlineWCM *next;
}PlineWCM;
extern struct PlineWCM *WCM_HEAD;



extern struct WUD_DATA {
       TCHAR UserWallList[80];  
       struct WUD_DATA *next;
}WUD_DATA;
extern struct WUD_DATA *WUD_HEAD ;

*/



//blocked by iknow
/*

extern FILE *Wall_fp;
extern char Wall_Type[9][50];


void  WALL_INIT_DCL(void);

extern void LayerON (char *LayerName);
extern void LayerOFF (char *LayerName);


extern void WPL_CloseProcess (ads_name NAME);
extern void WPL_OpenProcess (ads_name NAME);
extern void WCL_PointDraw (void);
extern void CenterIntersStore (ads_point PT);
extern void StartEndPtStore (ads_point SP1, ads_point EP1, ads_point PICK1);
extern int UserWallMethodCheck (void);



//extern void WUD_WallEntityModify1 (struct SelectGroup *MOD_HEAD, int TYPE);
//extern void WUD_WallEntityModify2 (struct SelectGroup *MOD_HEAD, int TYPE);
extern void WUD_WallEntityModify3 (struct SelectGroup *MOD_HEAD, int TYPE);
extern void WUD_CloseProcess (void);
extern void WUD_CapProcess (void);
extern void WUD_CapModify (struct SelectGroup *MOD_HEAD, int TYPE, int SW);
extern void WallEntityModify(struct SelectGroup *MOD_HEAD, int TYPE);
*/

//extern struct SelectGroup *WallEntityModify (struct SelectGroup *MOD_HEAD, int TYPE);
extern void WALL_CloseProcess (void);
extern void WALL_CapProcess (int TYPE);
//extern void WallCapLineDraw (int TYPE);
extern void WallCapLineDraw1 (int TYPE);
//extern void WallIntersProcess (void);
extern void WallCapLineDraw1 (int TYPE);
//extern void WallCapLineDraw2 (int TYPE);
//extern void WallCapLineDraw (int TYPE);
extern int AutoBreakProcess (struct SelectGroup *HEAD, ads_point SPT, ads_point EPT);

// KYS CAD Laboratory New Source
//extern void AutoBreakRoutine (struct SelectGroup *head,ads_point spt,ads_point ept);

//extern void WallAngleProcess (ads_point FirstPT, ads_point SecondPT);
//extern void WallPointProcess (ads_point POINT, int TYPE);
extern void UndoPointStore (ads_point POINT);
extern void UndoSelectGroupStore (struct SelectGroup *HEAD);
//extern void WallLineDrawing (int TYPE);
//extern void WALL_IntersClear (void);

//blocked by iknow
/*
extern void OsModeSet (int osModeValue);
extern void CmdEchoOnOff (int cmdValue);
//extern void WALL_InitWallSetting (void);
*/
void WSET_ACTION_TILE (void);
void WFD_INIT_DCL (void);
extern void WFD_INIT (TCHAR *newtile);  
void WFD_ACTION_TILE (void);
extern unsigned short WFD_RunStatus ;
extern void UndoIntersStore (void);


//blocked by iknow
/*
void CALLB WFD_Home(ads_callback_packet *cpkt);
void CALLB WFD_Prev(ads_callback_packet *cpkt);
void CALLB WFD_Next(ads_callback_packet *cpkt);
void CALLB WFD_End(ads_callback_packet *cpkt);
void CALLB WFD_Edit(ads_callback_packet *cpkt);
void CALLB WFD_WallTypeSelect (ads_callback_packet *cpkt);
void CALLB WFD_RadioButtonSelect (ads_callback_packet *cpkt);

void WFD_CornerMethod (ads_callback_packet *cpkt);
void WFD_RadioButtonCheck (int Type);
void PickBoxSet (int pickBoxValue);

void Slide_Open();
int  Slide_Read();



void WRUN_DCL_INIT(void);
//void WRUN_ACTION_TILE(void);
void WRUN_CheckBoxModeTile (void);
void WRUN_Help(void);
void CALLB FinishLineLayerSelect(ads_callback_packet *cpkt);
//void CALLB WallLineLayerSelect(ads_callback_packet *cpkt);
void CALLB FreeWallLayerSelect(ads_callback_packet *cpkt);
void CALLB MessageCheck(ads_callback_packet *cpkt);
void CALLB HatchDrawCheck(ads_callback_packet *cpkt);
void CALLB AutoBreakCheck(ads_callback_packet *cpkt);
void CALLB CapDistanceEdit(ads_callback_packet *cpkt);
void CALLB done_dialog_1000 (ads_callback_packet *cpkt);
void CALLB done_dialog_1001 (ads_callback_packet *cpkt);
void CALLB done_dialog_1002 (ads_callback_packet *cpkt);
void CALLB done_dialog_1003 (ads_callback_packet *cpkt);
void CALLB done_dialog_1004 (ads_callback_packet *cpkt);
void CALLB done_dialog_1005 (ads_callback_packet *cpkt);
void CALLB done_dialog_1006 (ads_callback_packet *cpkt);
//void CALLB WRUN_OK(ads_callback_packet *cpkt);

*/

// KYS CAD Laboratory New Source
/*--------------- WCD (Column Wall Draw) ---------------*/
//blocked by iknow
/*

#define PI  3.14159265358979323846
#define ROUND(a)	((a>0) ? floor(a+0.5) : ceil(a-0.5))
#define ROUNDN(a,n)	(ROUND(a*pow(10,n))/pow(10,n))

#define NOSIDE	1
#define LSIDE	2
#define RSIDE	3

#define VERTICAL	1
#define ALIGN		2
#define CIRCULAR	3

#define NO_INT		0
#define ONE_INT		1
#define TWO_INT		2

typedef struct tagWallColGroup {
	ads_name ename;
	ads_point cpt;
	ads_real rad;
	ads_point ipt;	
	ads_real dist;
} WallColGroup;
WallColGroup WallColGrp[20],WallFinGrp[20];

extern short ComCheckSide(ads_point spt,ads_point ept,ads_point bpt);
extern void Getch(void);
extern void Debug(ads_point pt);

void WallColumnDraw(ads_point spt,ads_point ept);
void WCD_GetColEnt(ads_point spt,ads_point ept,long *collen);
void WCD_GetFinEnt(ads_point spt,ads_point ept,long *finlen);
short ComOnLinePt(ads_point spt,ads_point ept,ads_point bpt);
short ComLineArcInt(ads_point spt,ads_point ept,ads_point cpt,ads_real radius,ads_point rpt1,ads_point rpt2);
short WCD_ColumnCheck(void);
void WCD_WallColumnBreak(ads_name ename1,ads_name ename2);
*/


// GUNCAD Old Source
//--------------- WCD (Column Wall Draw) ---------------
//blocked by iknow
/*
//void WCD (void);
extern void WCD_IntStore1 (ads_point Pt1, ads_point Pt2, ads_name Grp, long Length);
extern void WCD_IntSort1 (long Length);
extern void WCD_IntStore2 (ads_point Pt1, ads_point Pt2, ads_name Grp, long Length);
extern void WCD_IntSort2 (long Length);
extern void WCD_Draw1 (long Length);
extern void WCD_Draw2 (long Length, char *Option);
//extern void FIN_IntProcess (int TYPE, int Index);
//extern void WCD_FINBreak (long Length, int TYPE);
//extern void WCD_COLBreak (long Length);
extern void LayerOFF (char *LayerName);
extern void LayerON (char *LayerName);
*/

//blocked by iknow
/*
extern void WCD_CircleStore1 (ads_name Grp, long Length, ads_point Pt);
extern void WCD_CircleStore2 (ads_name Grp, long Length, ads_point Pt);
extern void WCD_CircleSort1 (long Length);
extern void WCD_CircleSort2 (long Length);
extern void WCD_CircleTrim (int Index, char *Opt);
extern void WCD_SubCircleTrim (ads_point OUT1, ads_point OUT2,
                          ads_point IN1, ads_point IN2, int Index);
extern void WCD_SubCircleTrim1 (char *Op, ads_point OUT1, ads_point OUT2,
                           ads_point IN1, ads_point IN2, int Index);
*/
/*--------------- WUD (User Wall Draw) ---------------*/
/*
//void WUD (void);
extern int WUD_FileOpen (void);
extern void WUD_MakeLinedList (FILE *tmp);
void WUD_Init (void);
void WUD_DrawImage (void);
int WUD_FreeWallType (int OUT2, int OUT3, int IN3, int IN2);
void VectorImageDraw1 (int TYPE, int Dist,
                         short x1, short y1, short y2, short x3, int Color);
void VectorImageDraw2 (int TYPE, int Dist,
                         short x1, short y1, short y2, short x3, int Color,
                         int Wid, int GROUP);
void WUD_ActionTiles (void);
extern struct WUD_DATA *WUD_CurrentListBox (struct WUD_DATA *HEAD, int No);
//extern void WUD_DataDisplay (struct WUD_DATA *TMP);
void CALLB WUD_WallName (ads_callback_packet *cpkt);
void CALLB WUD_Outside_1_Tick (ads_callback_packet *cpkt);
void CALLB WUD_Outside_2_Tick (ads_callback_packet *cpkt);
void CALLB WUD_Outside_3_Tick (ads_callback_packet *cpkt);
void CALLB WUD_Inside_3_Tick (ads_callback_packet *cpkt);
void CALLB WUD_Inside_2_Tick (ads_callback_packet *cpkt);
void CALLB WUD_Inside_1_Tick (ads_callback_packet *cpkt);
void CALLB WUD_OutFinish (ads_callback_packet *cpkt);
void CALLB WUD_InFinish (ads_callback_packet *cpkt);
void CALLB WUD_Method_1 (ads_callback_packet *cpkt);
void CALLB WUD_Method_2 (ads_callback_packet *cpkt);
void CALLB WUD_Method_3 (ads_callback_packet *cpkt);
void CALLB WUD_Method_4 (ads_callback_packet *cpkt);
void CALLB WUD_Add (ads_callback_packet *cpkt);
void CALLB WUD_ListBox (ads_callback_packet *cpkt);
void WUD_ListBoxNew (void);
void CALLB WUD_Ins (ads_callback_packet *cpkt);
void CALLB WUD_Del (ads_callback_packet *cpkt);


extern int UserWallMethodCheck (void);
extern int TickValueCheck (char *String);
extern void WallDFSWrite (void);
extern void UserWallReplace (void);
extern void WUD_ListValueNew (void);
extern void WUD_WallLineDraw (int TYPE);
extern void WUD_FreeWallDraw (int TYPE);
extern void WUD_FinishLineDraw (int TYPE);
extern void UserWallClear (void);


extern void WUD_WallEntityModify1 (struct SelectGroup *MOD_HEAD, int TYPE);
extern void WUD_WallEntityModify2 (struct SelectGroup *MOD_HEAD, int TYPE);
extern void WUD_WallEntityModify3 (struct SelectGroup *MOD_HEAD, int TYPE);
extern void WUD_CloseProcess (void);
extern void WUD_CapProcess (void);
extern void WUD_CapModify (struct SelectGroup *MOD_HEAD, int TYPE, int SW);
extern void LayerSetting (struct SelectGroup *HEAD);

*/

/*--------------- WCM (Wall Change Modify) ---------------*/
/*
//void WCM (void);
extern int WCMEntitySelect (ads_point Pt1, ads_point Pt2);
extern void WCMEntitySort (long Length);
extern int WCMEntityDecide (long Length);
extern void WCMEntityErase (long Length);
extern void WCMPointProcess (int TYPE, long Length);
extern void WCMPlinePointStore (ads_point Spt, ads_point Ept);
extern void WCMPlineDraw (void);
*/


// whd.h
short Whd_IN;                /* icon number   */
short Whd_P1 = 1;            /* PLAN-1        */
short Whd_P2;                /* PLAN-2        */
short Whd_ST;                /* SECT          */
short Whd_D;                 /* double type   */
short Whd_S;                 /* single type   */
short Whd_L;                 /* left margin   */
short Whd_C;                 /* center margin */
short Whd_R;                 /* right margin  */

TCHAR  Whd_LM[10];           /* left margin   */   
TCHAR  WhdLayer[30];         /* layer name    */ //[20120718]JGKang_해치 레이어명 배열 길이를 10에서 30으로 늘림
short WhdColor = 256;        /* layer color   */

double Whd_TW;               /* total width   */
double Whd_LW;               /* left width    */
double Whd_RW;               /* right width   */

double Whd_HS;               /* hatch scale   */
double Whd_HA;               /* hatch angle   */
double Whd_HP;               /* hatch space   */

extern int STR_CHECK (TCHAR *CheckString);   

extern int WHD(void);
extern int wall_hatch();
extern void init_data();
extern void hat_draw(ads_name ent,ads_point pt1,ads_point pt2);

extern int whd_dcl(int dclid);
void CALLB whd_ic(ads_callback_packet *cpkt);
void CALLB whd_plan_1(ads_callback_packet *cpkt);
void CALLB whd_plan_2(ads_callback_packet *cpkt);
void CALLB whd_sect(ads_callback_packet *cpkt);
void CALLB whd_help(ads_callback_packet *cpkt);

void CALLB whd_type(ads_callback_packet *cpkt);
void CALLB whd_double(ads_callback_packet *cpkt);
void CALLB whd_single(ads_callback_packet *cpkt);
void CALLB whd_total_width(ads_callback_packet *cpkt);
void CALLB whd_left_width(ads_callback_packet *cpkt);
void CALLB whd_right_width(ads_callback_packet *cpkt);
void CALLB whd_left_margin(ads_callback_packet *cpkt);
void CALLB whd_left_loc(ads_callback_packet *cpkt);
void CALLB whd_center_loc(ads_callback_packet *cpkt);
void CALLB whd_right_loc(ads_callback_packet *cpkt);
void CALLB whd_hat_scale(ads_callback_packet *cpkt);
void CALLB whd_hat_angle(ads_callback_packet *cpkt);
void CALLB whd_hat_space(ads_callback_packet *cpkt);
void CALLB whd_name1(ads_callback_packet *cpkt);
void CALLB whd_name2(ads_callback_packet *cpkt);
void CALLB whd_simage(ads_callback_packet *cpkt);

//////////////////////////////////////
//extern char fin_layer[10],wall_layer[10],free_layer[10];
/*----- Wall Modify Global Varible ------------------------------------------*/
//blocked by iknow
/*
extern ads_hdlg WM_hdlg, WM_sdlg;

extern int  WM_dclID,WM_Type,WM_Flag,WM_Unbrk,WM_diff,wtt_Chk,wnt_Type;
extern long WM_len,WM_len1,WM_len2;
extern ads_real WM_CapDist,WM_rad,wcp_FinWidth,wtt_ANG,wnt_ANG1,wnt_ANG2;
extern ads_name WM_cen;

extern ads_point WM_pt1, WM_pt2, WM_pt3, WM_pt4, WM_cpt;
*/


//blocked by iknow
/*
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
*/

/*
extern struct lisp_ret_list {
       char name[32];
       struct lisp_ret_list *next;
};
extern struct lisp_ret_list *RET_HEAD;
extern int CADP_LOCK(void);
extern int Check_Real (char *str);
void wm_set_fillet_rad();
*/


/*----- User Defined Function prototype definition ---------------------------*/
//blocked by iknow
/*
void wm_set_cap_distance (void);
void CALLB wmod_help(ads_callback_packet *cpkt);
void CALLB WM_fin_layer (ads_callback_packet *cpkt);
void CALLB WM_wall_layer (ads_callback_packet *cpkt);
void CALLB WM_free_layer (ads_callback_packet *cpkt);
void CALLB WM_Edit_CapDist (ads_callback_packet *cpkt);
void CALLB WM_Pick_CrossTrim (ads_callback_packet *cpkt);
void CALLB WM_Pick_TeeTrim (ads_callback_packet *cpkt);
void CALLB WM_Pick_CornerTrim (ads_callback_packet *cpkt);
void CALLB WM_Pick_WallCap (ads_callback_packet *cpkt);
void CALLB WM_Pick_WallChange (ads_callback_packet *cpkt);
void CALLB WM_Pick_Different (ads_callback_packet *cpkt);
void CALLB WM_Pick_Sld1 (ads_callback_packet *cpkt);
void CALLB WM_Pick_Sld2 (ads_callback_packet *cpkt);
void CALLB WM_Pick_Sld3 (ads_callback_packet *cpkt);
void CALLB WM_Pick_Sld4 (ads_callback_packet *cpkt);
void CALLB WM_Pick_Sld5 (ads_callback_packet *cpkt);
void CALLB WM_Pick_Sld6 (ads_callback_packet *cpkt);
extern  int sub_wmod (void);
extern  void WM_set_wmod_type (void);
extern  int wmod_main_set (ads_point pt1, ads_point pt2);
extern  void wct_entity_sort (void);
extern  int wmod_check_wall (void);
extern  void wct_action (void);
void wm_set_different_wall (void);
void wmset_curr_on (void);
//void wct(void);
extern  void wmod_del_entity(void);
extern  int wtt_fin_check(ads_name,int);
extern  int wnt_fillet(void);

//void wct_main (void);
extern  void wct_fin_col_mod (int f1,int f2);
extern  void wct_wal_mod1(int f1,int f2);
extern  void wct_wal_mod2(int f1,int f2);
//void wtt(void);
extern  void wtt_inters(int i,int j,int x,int y);
extern  void wtt_break(int i,int j,int x1,int y1,int x2,int y2);
extern  void wtt_entity_sort(void);
extern  void wtt_check_data(int type);
extern  void wtt_save_inters(ads_point pt1);
extern  void wtt_set_corner_point(void);


extern void wtt_sort_data(long WM_len,int type);
//extern  void wtt_sort_data1(void);
//extern  void wtt_sort_data2(void);
extern  void wtt_set_capdist1(void);
extern  void wtt_set_capdist2(void);
//void wtt_main(void);
extern  void wtt_fin_col_mod(void);
extern  void wtt_wal_mod1(void);
extern  void wtt_wal_mod2(void);
//void wnt(void);
extern  void wnt_entity_sort(void);
extern  void wnt_save_inters(ads_point pt1);
extern  void wnt_set_corner_point(void);
//void wnt_main(void);
extern  void wnt_fin_col_mod(void);
extern  void wnt_wal_mod1(void);
extern  void wnt_wal_mod2(void);
extern  void wnt_wal_mod31(void);
extern  void wnt_wal_mod32(void);
extern  void wnt_wal_mod33(void);
extern  void wnt_wal_mod34(void);
extern  void wnt_set_capdist1(void);
extern  void wnt_set_capdist2(void);
extern  void wnt_mod(int i,int j,int x,int y);
extern  void wnt_mod1(int i);
//void wcp(void);
extern  void wcp_entity_sort(void);
extern  void wcp_save_inters(ads_point pt1);
//void wcp_main(void);
extern  void wcp_Fin_Width(int fin);
extern  void wcp_cal_finwidth(long i,long j);
extern  void wcp_ColPoint(int fin);
extern  void wcp_make_ipt(int i,int j);
extern  void wcp_fin_col_mod(void);
extern  void wcp_wal_main(void);
extern  void wcp_check_CenterPoint(void);
extern  void wcp_draw(int i,int x,int y);
extern  void wcp_fin_mod(int i);
extern  void wcp_wal_mod(int i, int first);

*/

// wot.h

//blocked by iknow
/*
extern ads_point bkin_pt;
extern ads_real bkin_ang;
extern  int     wotdclid, wotstatus, Ico_status, wotflag;
extern  char    NO[20], wot_key[10];
extern  int     wot_first_sw ,wot_sill_sw,wot_base_sw, opt_sill,opt_base,last_fin;
extern  double  wot_o_wid ;
extern  long    ww;
extern  ads_hdlg  dbhello;
extern  ads_point w_pt1,w_pt2,w_pt3,w_pt4;
extern  ads_name ss1,ss,Ename1,Ename2;
extern  struct  resbuf rb,*ac,*ad,*ab;

void  CALLB  IC1_RTN  (ads_callback_packet *cpkt);
void  CALLB  IC2_RTN  (ads_callback_packet *cpkt);
void  CALLB  IC3_RTN  (ads_callback_packet *cpkt);
void  CALLB  IC4_RTN  (ads_callback_packet *cpkt);
void  CALLB  SILL_RTN (ads_callback_packet *cpkt);
void  CALLB  BASE_RTN (ads_callback_packet *cpkt);
void  CALLB  O_WID_RTN (ads_callback_packet *cpkt);
extern  void    First_image_RTN(void);
//extern  void    MAIN_RTN_EXECUTE(void);
extern int MAIN_RTN_EXECUTE(void);	// by dochi
extern  void    INTER_TRIM_RTN(ads_point tpt1,ads_point tpt2,ads_point tpt3);
extern  void    FIN_LAYER_RTN(ads_point wpt1,ads_point wpt2,ads_name Ename);
extern  struct  pt_list   *ptAlloc(void);
extern  void CALLB APPLY(ads_callback_packet *cpkt);
extern  void CALLB EXIT(ads_callback_packet *cpkt);
extern  int chkvalue;

void Wall_Modify_Initail(int);
int ddwmset();
extern  void wtt_sort_data(long , int);


//extern int Compare_Point_Empty(ads_point pt);

//void Wall_Hatch( struct SelectGroup *GRP_HATCH);
*/


//extern struct SelectGroup *LastSelectGroup(struct SelectGroup *HEAD);

//--------------------------------------------------------------------------------------------//
//							'WALL' Command													  //
//								- This command is about wall drawing  		By Kim E.J		  //
//																			96. 10. 7.		  //
//--------------------------------------------------------------------------------------------//

//extern struct GetLayerTable {
//	char List[32];
//}CommonTable[50];
//extern struct GetLayerTable CommonTable[50];

extern struct WallDataList
{
	int  index;				
	TCHAR wallname[25];		//	  
	TCHAR cen_Offset[5];  
	TCHAR ins_type[5];			//	if 0->first method, 1->second method.         
	//char cap_dist[5];			// insulation distance
	TCHAR total_thick[5]; 

	TCHAR wall_line1_chk[2];		//  
	TCHAR wall_line1_Layer[2];		//  
	TCHAR wall_Thick1[15]; 
	TCHAR wall_Hatch1[15]; 
	TCHAR wall_Hatch_ang1[15]; 
	TCHAR wall_line2_chk[2];		//  
	TCHAR wall_line2_Layer[2];		//  
	TCHAR wall_Thick2[15]; 
	TCHAR wall_Hatch2[15]; 
	TCHAR wall_Hatch_ang2[15]; 
	TCHAR wall_line3_chk[2];		//  
	TCHAR wall_line3_Layer[2];		//  
	TCHAR wall_Thick3[15]; 
	TCHAR wall_Hatch3[15]; 
	TCHAR wall_Hatch_ang3[15]; 
	TCHAR wall_line4_chk[2];		//   
	TCHAR wall_line4_Layer[2];		//   
	TCHAR wall_Thick4[15]; 
	TCHAR wall_Hatch4[15]; 
	TCHAR wall_Hatch_ang4[15]; 
	TCHAR wall_line5_chk[2];		//   
	TCHAR wall_line5_Layer[2];		//	  
	TCHAR wall_Thick5[15]; 
	TCHAR wall_Hatch5[15]; 
	TCHAR wall_Hatch_ang5[15]; 
	TCHAR wall_line6_chk[2];		//    
	TCHAR wall_line6_Layer[2];		//	  
	
	struct WallDataList *next;
}WallDataList;
extern struct WallDataList *p_HEAD, *pCUR;



extern int dclID;
extern TCHAR mValue[500];  
TCHAR wallname[20]=_T("\0");  


extern unsigned short WALL_RunStatus;
extern int libcolor, GetLayerPos;
extern int cur_color;
extern int  Data_Pos, WallType_Cnt, End_Pos;


extern TCHAR Wall_Slide[10][8]; 
extern TCHAR Wall_Desc[9][6]; 
extern int  End_Pos, Next_Cnt_tot, Next_pos, Tot_data, List_pos;
extern int  file_acess_type;
//extern int end_type;
extern int  wall_thick[5];

extern TCHAR vector_thick[8][6];  
extern int cap_wall[2];  //, cap_cnt = 0
extern short Line_X_1, Line_Y_1, dist_1;
extern int change_chk;

extern TCHAR temp_layer[6][5];  

extern  void layer_setting(struct WallDataList *);

//extern void unhighGRP(ads_name GRP);

// wall hatch
extern ads_name h_name[8];
extern TCHAR hatchname[20];  


//blocked by iknow
/*
//extern void Hatch_Process(int type);
extern void Hatch_Drawing(ads_real ang, int scale, ads_point pt);
extern void Hatch_Point();

extern void Check_Layer_Name(char *s_code);
void UserWall_Setting();

*/
//about WALL_Hatch
extern int acadhattype;
extern TCHAR outstr[200][15];  
extern int start;
extern TCHAR hatname[10];  

extern int phat_pat_name();


//blocked by iknow
/*
//void WALL_Main();											  
void WALL_INIT_DCL (void);
void WallTypeList();
void WUD_MakeLinkedList(FILE *tmp);
void WALL_ACTION_TILE (void);
void WALL_RadioButtonCheck (int Type);
//void Slide_Open();
//int  Slide_Read();
void WEDIT(int i, int j);
int FileOpenMakeList(char *p_FileName, char *p_Env);
//int UserwallInitialize(ads_hdlg dbuserwall, int index);
struct WallDataList *StructureIndex(struct WallDataList *p_HEAD, int index);
void VectorImageDraw(ads_hdlg dbuserwall, struct WallDataList *p_DATA, int index);
void VectorImageDrawLine
(int Plus_Minus, char *p_Distance, short cx1, short cy1, short cy2, short cx3, struct WallDataList *p_DATA, int index);
void VectorImageDrawFinish(struct WallDataList *p_DATA, short cx1, short cy1, short cy2, short cx3, short n_Color);
void WallPointProcess_Vector(struct WallDataList *pTMP);

void Wall_total_thick();
void CALLB wall_hat_pat(ads_callback_packet *cpkt);
*/


//blocked by iknow
/*

//void WALL_CornerMethod (ads_callback_packet *cpkt);
//void CALLB WALL_RadioButtonSelect (ads_callback_packet *cpkt);
void CALLB WALL_Listbox(ads_callback_packet *cpkt);
void CALLB WALL_Home(ads_callback_packet *cpkt);
void CALLB WALL_Prev(ads_callback_packet *cpkt);
void CALLB WALL_Next(ads_callback_packet *cpkt);
void CALLB WALL_End(ads_callback_packet *cpkt);
void CALLB WALL_Append(ads_callback_packet *cpkt);
void CALLB WALL_Modify(ads_callback_packet *cpkt);
void CALLB WALL_Delete(ads_callback_packet *cpkt);
void CALLB WALL_accept_OK(ads_callback_packet *cpkt);
void CALLB WALL_accept_CANCEL(ads_callback_packet *cpkt);


void CALLB WALL_Slide1_click(ads_callback_packet *cpkt);
void CALLB WALL_Slide2_click(ads_callback_packet *cpkt);
void CALLB WALL_Slide3_click(ads_callback_packet *cpkt);
void CALLB WALL_Slide4_click(ads_callback_packet *cpkt);
void CALLB WALL_Slide5_click(ads_callback_packet *cpkt);
void CALLB WALL_Slide6_click(ads_callback_packet *cpkt);
void CALLB WALL_Slide7_click(ads_callback_packet *cpkt);
void CALLB WALL_Slide8_click(ads_callback_packet *cpkt);
void CALLB WALL_Slide9_click(ads_callback_packet *cpkt);
*/

// ----  Edit DCL's Var. & Func. --------
TCHAR Ins_Slide[4][5] = {_T("ctm1"), _T("ctm2"), _T("ctm3"), _T("ctm4")};  
int offset_type = 0;


//void Edit_DCL_ACTION_TILE();
void Wall_Info_Write();
TCHAR *Buf_save(struct WallDataList *pPOS);  

void CALLB Edit_slide(ads_callback_packet *cpkt);
void CALLB Edit_wallname(ads_callback_packet *cpkt);
void CALLB Edit_thick1(ads_callback_packet *cpkt);
void CALLB Edit_hatch1(ads_callback_packet *cpkt);
void CALLB Edit_hatch_ang1(ads_callback_packet *cpkt);
void CALLB Edit_layer1(ads_callback_packet *cpkt);
void CALLB Edit_layer2(ads_callback_packet *cpkt);
void CALLB Edit_layer3(ads_callback_packet *cpkt);
void CALLB Edit_layer4(ads_callback_packet *cpkt);
void CALLB Edit_layer5(ads_callback_packet *cpkt);
void CALLB Edit_layer6(ads_callback_packet *cpkt);
void CALLB Edit_layer7(ads_callback_packet *cpkt);
void CALLB Edit_layer8(ads_callback_packet *cpkt);
void CALLB Edit_offset(ads_callback_packet *cpkt);
void CALLB Edit_capdist(ads_callback_packet *cpkt);
void CALLB Edit_accept_OK(ads_callback_packet *cpkt);
void CALLB Edit_accept_CANCEL(ads_callback_packet *cpkt);
void CALLB Edit_chk1(ads_callback_packet *cpkt);
void Edit_enable(int Index);

// by merlin
//
//extern struct resbuf *resbufList;

#endif // _WALL_H_
