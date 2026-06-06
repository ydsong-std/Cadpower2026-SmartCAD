#ifndef	_WALL_SUB2_H_
#define _WALL_SUB2_H_


//blocked by iknow                                 
/*

//#define COLORNUM_GC  62

//#define Boolean int
//#define BOOL int
//#define kTrue 1
//#define kFalse 0


#define ELEM(a) (sizeof(a) / sizeof((a)[0]))
#define PI  3.14159265358979323846
#define Cpoint(d,s) d[0] = s[0]; d[1] = s[1]; d[2] = s[2];
#define Cname(d, s) d[0] = s[0]; d[1] = s[1];

#define ON  1
#define OFF 0

#define OPEN   1
#define CLOSE  2

#define SP 1
#define EP 2

#define NONE      0
#define OUTSIDE   1
#define INSIDE    2
#define BOTH      3

#define CASE0     0
#define CASE1   100
#define CASE2   200
#define CASE3   300
#define CASE4   400


#define WCL_MOD1    1
#define WCL_MOD2    2



#define INTERS_1  1
#define INTERS_2  2
#define INTERS_3  3
#define INTERS_4  4

#define DRAW_TYPE_1   1
#define DRAW_TYPE_2   2

#define WALL_ONE    1
#define WALL_MORE   2


#define METHOD_1   1
#define METHOD_2   2
#define METHOD_3   3
#define METHOD_4   4
#define METHOD_5   5
#define METHOD_6   6

#define WALLNAME     0
#define FINOUT       1
#define OUTSIDE_1    2
#define OUTSIDE_2    3
#define OUTSIDE_3    4
#define INSIDE_3     5
#define INSIDE_2     6
#define INSIDE_1     7
#define FININ        8

*/


//blocked by iknow
/*
//----- NONE Standard Wall Type -----
#define NONE_WallType_350           0
#define NONE_WallType_250_1         1
#define NONE_WallType_250_2         2
#define NONE_WallType_200           3
#define NONE_WallType_180           4
#define NONE_WallType_150           5
#define NONE_WallType_120           6
#define NONE_WallType_100           7
#define NONE_WallType_80            8

//----- OUTSIDE Standard Wall Type -----
#define OUTSIDE_WallType_350        9
#define OUTSIDE_WallType_250_1     10
#define OUTSIDE_WallType_250_2     11
#define OUTSIDE_WallType_200       12
#define OUTSIDE_WallType_180       13
#define OUTSIDE_WallType_150       14
#define OUTSIDE_WallType_120       15
#define OUTSIDE_WallType_100       16
#define OUTSIDE_WallType_80        17

//----- INSIDE Standard Wall Type -----

#define INSIDE_WallType_350        18
#define INSIDE_WallType_250_1      19
#define INSIDE_WallType_250_2      20
#define INSIDE_WallType_200        21
#define INSIDE_WallType_180        22
#define INSIDE_WallType_150        23
#define INSIDE_WallType_120        24
#define INSIDE_WallType_100        25
#define INSIDE_WallType_80         26
*/

/*----- BOTH Standard Wall Type -----*/

//blocked by iknow
/*
#define BOTH_WallType_350          27
#define BOTH_WallType_250_1        28
#define BOTH_WallType_250_2        29
#define BOTH_WallType_200          30
#define BOTH_WallType_180          31
#define BOTH_WallType_150          32
#define BOTH_WallType_120          33
#define BOTH_WallType_100          34
#define BOTH_WallType_80           35
*/



/*----- User Wall Type -----*/
//blocked by iknow
/*
#define USER_WallType              36

extern char MsgBUF[80];	// Message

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


extern short pcolor;

#define SLD_NUM 50
extern char sld_NAME[SLD_NUM][_MAX_PATH];
extern char sld_TEXT[SLD_NUM][_MAX_PATH];
extern short sld_NUM;
extern int GetLayerPos;
extern char mValue[50];

*/


//blocked by iknow
/*

#ifndef _TABLE_
#define _TABLE_
extern struct GetLayerTable {
   char List[32];
}GetLayerTable;
extern struct GetLayerTable CommonTable[50];
#endif //_TABLE_

//extern struct lisp_ret_list {
//     char name[32];
//       struct lisp_ret_list *next;
//};
extern struct lisp_ret_list *RET_HEAD;



//extern int CADP_LOCK(void);

extern char *SearchDCLPath (char *NAME);
extern void CmdEchoOnOff (int cmdValue);
extern void BlipModeOnOff (int blipModeValue);
extern void PickBoxSet (int pickBoxValue);
extern void OsModeSet (int osModeValue);
*/

/*--------------- WRUN (Wall Draw Menu) ---------------*/

//blocked by iknow
/*
void WRUN_MemoryAlloc (void);
void WRUN_MemoryFree (void);
//void WRUN (void);
//void WALL_InitWallSetting (void);
int STR_CHECK (char *CheckString);
*/

/*--------------- WSET (Wall Draw Setting Menu) ---------------*/
//void WSET (void);
//void WSET_ACTION_TILE (void);

/*--------------- WFD (Standard Wall Type Select) ---------------*/

//blocked by iknow
/*
//void WFD (void);
//void WFD_INIT_DCL (void);
void WFD_INIT (char *newtile);
void WUD_MakeLinkedList(FILE *tmp);
//void WFD_ACTION_TILE (void);
void WFD_RadioButtonCheck (int Type);
void WFD_CornerMethod (ads_callback_packet *cpkt);

extern char Wall_Slide[10][8];
extern char Wall_Desc[9][6];
extern int  Data_Pos, WallType_Cnt, End_Pos;
//extern void WUD();
void WEDIT(int i, int j);
//void CALLB WFD_accept_OK(ads_callback_packet *cpkt);
//void CALLB WFD_accept_CANCEL(ads_callback_packet *cpkt);

*/


/*--------------- WPD (Point Wall Draw) ---------------*/
/*
//blocked by iknow
//void WPD (void);
void WALL_IntersClear (void);
void WallAngleProcess (ads_point FirstPT, ads_point SecondPT);
void WallPointProcess (ads_point POINT, int TYPE);
void UndoPointStore (ads_point POINT);
void UndoSelectGroupStore (struct SelectGroup *HEAD);
void UndoIntersStore (void);
//void WallLineDrawing (int TYPE);
void WallLineDraw (int TYPE);
void FreeWallDraw1 (int TYPE);
void FreeWallDraw2 (int TYPE);
void FinishLineDraw (int DrawType, int TYPE);
void WallIntersProcess (void);
void AddSelectGroup (int TYPE, int DRAW_TYPE);
//extern struct SelectGroup *LastSelectGroup (struct SelectGroup *HEAD);
//struct SelectGroup *WallEntityModify(struct SelectGroup *MOD_HEAD, int TYPE);
//void WallEntityModify(struct SelectGroup *MOD_HEAD, int TYPE);

void WALL_CloseProcess (void);
void WALL_CapProcess (int TYPE);
void WallCapLineDraw (int TYPE);
void WallCapLineDraw1 (int TYPE);
void FIN_WAL_CapProcess (struct SelectGroup *MOD_HEAD, int TYPE, int Doing);
void CapSubProcess (struct resbuf *CAP_HEAD, int CAP_TYPE, int CAP_WallType,
                      int Doing, ads_point CAP_SP, ads_point CAP_EP);
void FIN_WAL_CapProcess1 (struct SelectGroup *MOD_HEAD, int TYPE);
void CAP_FreeWallDraw1 (ads_point PT1, ads_point PT2);
void CAP_FreeWallDraw2 (ads_point PT1, ads_point PT2);
void CAP_FinishWallDraw (ads_point PT1, ads_point PT2);
*/


/*--------------- WCL (Wall Center Line Draw) ---------------*/
/*
//void WCL (void);
void CenterIntersStore (ads_point PT);
//void StartEndPtStore (ads_point SP1, ads_point EP1, ads_point PICK1);
void WCL_PointDraw (void);
//void WallCapLineDraw2 (int TYPE);
void WCL_Modify (int TYPE);
void WCL_CapProc (int TYPE);
void WCL_CloseProc (void);
void WCL_LastFinish (int TYPE);
void WCL_CornerProcess1 (struct SelectGroup *HEAD, struct SelectGroup *LAST);
void WCL_CornerProcess2 (struct SelectGroup *HEAD, struct SelectGroup *LAST);
*/

/*--------------- WPL (Polyline Select Draw) ---------------*/

//blocked by iknow
/*
//void WPL (void);
void WPL_OpenProcess (ads_name NAME);
void WPL_CloseProcess (ads_name NAME);
//void PlineCapProcess (int TYPE);
//void CapProcess (int TYPE);
void CapProcess1 (int TYPE);
void CloseProcess (void);
void CloseProcess1 (void);
*/

/*--------------- WBD (Wall Box Draw) ---------------*/
//void WBD (void);

/*--------------- WLD (Two Point Draw) ---------------*/
//void WLD (void);

/*--------------- WOD (Center Line Offset Draw) ---------------*/
//void WOD (void);

/*--------------- WCD (Column Wall Draw) ---------------*/

//blocked by iknow
/*
//void WCD (void);
void WCD_IntStore1 (ads_point Pt1, ads_point Pt2, ads_name Grp, long Length);
void WCD_IntSort1 (long Length);
void WCD_IntStore2 (ads_point Pt1, ads_point Pt2, ads_name Grp, long Length);
void WCD_IntSort2 (long Length);
void WCD_Draw1 (long Length);
void WCD_Draw2 (long Length, char *Option);
void FIN_IntProcess (int TYPE, int Index);
void WCD_FINBreak (long Length, int TYPE);
void WCD_COLBreak (long Length);
void LayerOFF (char *LayerName);
void LayerON (char *LayerName);

void WCD_CircleStore1 (ads_name Grp, long Length, ads_point Pt);
void WCD_CircleStore2 (ads_name Grp, long Length, ads_point Pt);
void WCD_CircleSort1 (long Length);
void WCD_CircleSort2 (long Length);
void WCD_CircleTrim (int Index, char *Opt);
void WCD_SubCircleTrim (ads_point OUT1, ads_point OUT2,
                          ads_point IN1, ads_point IN2, int Index);
void WCD_SubCircleTrim1 (char *Op, ads_point OUT1, ads_point OUT2,
                           ads_point IN1, ads_point IN2, int Index);
*/

/*--------------- WUD (User Wall Draw) ---------------*/
/*
//void WUD (void);
int WUD_FileOpen (void);
void WUD_MakeLinedList (FILE *tmp);
void WUD_Init (void);
void WUD_DrawImage (void);
int WUD_FreeWallType (int OUT2, int OUT3, int IN3, int IN2);
void VectorImageDraw1 (int TYPE, int Dist,
                         short x1, short y1, short y2, short x3, int Color);
void VectorImageDraw2 (int TYPE, int Dist,
                         short x1, short y1, short y2, short x3, int Color,
                         int Wid, int GROUP);
void WUD_ActionTiles (void);
struct WUD_DATA *WUD_CurrentListBox (struct WUD_DATA *HEAD, int No);
//void WUD_DataDisplay (struct WUD_DATA *TMP);
int UserWallMethodCheck (void);
int TickValueCheck (char *String);
void WallDFSWrite (void);
void UserWallReplace (void);
void WUD_ListValueNew (void);
void WUD_WallLineDraw (int TYPE);
void WUD_FreeWallDraw (int TYPE);
void WUD_FinishLineDraw (int TYPE);
void UserWallClear (void);
void WUD_WallEntityModify1 (struct SelectGroup *MOD_HEAD, int TYPE);
void WUD_WallEntityModify2 (struct SelectGroup *MOD_HEAD, int TYPE);
void WUD_WallEntityModify3 (struct SelectGroup *MOD_HEAD, int TYPE);
void WUD_CloseProcess (void);
void WUD_CapProcess (void);
void WUD_CapModify (struct SelectGroup *MOD_HEAD, int TYPE, int SW);
void LayerSetting (struct SelectGroup *HEAD);

// KYS CAD Laboratory New Source
*/

/*--------------- AutoBreak Process ---------------*/
/*
#define NOFIND		1
#define FIND		2

short AutoBreakFlag=1;

struct AutoBreakGrp {
	ads_name ename;
	ads_real dist;
};
struct AutoBreakGrp ColGrp[4],FinGrp[4];


void AutoBreakRoutine(struct SelectGroup *head,ads_point spt,ads_point ept);
long ColLenCalc(ads_point bpt1,ads_point bpt2);
void AutoBreakCase1(struct SelectGroup *head,ads_point spt,ads_point ept);
void AutoBreakCase2(struct SelectGroup *head,ads_point spt,ads_point ept);
void AutoBreakCase3(struct SelectGroup *head,ads_point spt,ads_point ept);
void AutoBreakCase4(struct SelectGroup *head,ads_point spt,ads_point ept);

void AutoBreakGetColEnt(ads_point bpt1,ads_point bpt2);
void AutoBreakGetFinEnt(ads_point bpt1,ads_point bpt2,long *len);
void AutoBreakOneSPColBreak(struct SelectGroup *head,ads_name ename);
void AutoBreakOneEPColBreak(struct SelectGroup *head,ads_name ename);
short AutoBreakColFind1(ads_point spt,ads_point ept);
short AutoBreakColFind2(ads_point spt,ads_point ept);

short AutoBreakGetFinOutPt(struct SelectGroup *head,ads_point bspt,ads_point bept);
short AutoBreakGetFinInPt(struct SelectGroup *head,ads_point bspt,ads_point bept);
void AutoBreakOneSPFinOutBreak(struct SelectGroup *head,ads_name ename,ads_point rpt);
void AutoBreakOneEPFinOutBreak(struct SelectGroup *head,ads_name ename,ads_point rpt);
void AutoBreakOneSPFinInBreak(struct SelectGroup *head,ads_name ename,ads_point rpt);
void AutoBreakOneEPFinInBreak(struct SelectGroup *head,ads_name ename,ads_point rpt);
void AutoBreakGetTwoInt(short type,struct SelectGroup *head,ads_name bname,ads_name ename,
						ads_point rpt1,ads_point rpt2);
void AutoBreakColCommonBreak(struct SelectGroup *head,ads_name ename1,ads_name ename2);
void AutoBreakFinCommonBreak1(struct SelectGroup *head,ads_name ename1,ads_name ename2,ads_name bname);
void AutoBreakFinCommonBreak2(struct SelectGroup *head,ads_name ename1,ads_name ename2,
							  ads_name bname1,ads_name bname2);
void AutoBreakFreeSPBreak(struct SelectGroup *head,ads_name ename,ads_point spt,ads_point ept);
void AutoBreakFreeEPBreak(struct SelectGroup *head,ads_name ename,ads_point spt,ads_point ept);

void Getch(void);
void Debug(ads_point pt);

*/

/*---------- Global Variable ----------*/
//blocked by iknow
/*
extern int WALL_DCLID, WALL_STATUS, WUD_DCLID, WUD_STATUS;
extern int WallStatus, AutoBreakStatus;
extern char WTSEL[10], WTBSEL[10], CornerMethod[5];
extern ads_hdlg WALL_HDLG, WUD_HDLG;
extern unsigned short WallDrawMethod;
extern unsigned short UserWallMethod;
extern int PointComp;
extern char FinishLineLayer[20], WallLineLayer[20], FreeWallLayer[20],
     MessageOX[2], HatchDrawOX[2], AutoBreakOX[2], CapDistance[4];
extern unsigned short StandardWallType, RadioType;
extern unsigned short WFD_RunStatus;
extern ads_real WallAngle;
extern struct resbuf *WCL_EntHead, *WCL_EntLast;
extern ads_point WALL_StartPoint, WALL_ClosePoint, WALL_NextPoint_1, WALL_NextPoint_2;
extern ads_point WALL_CloseEnd_1, WALL_CloseEnd_2;
extern ads_point WALL_CapPoint, WALL_CapEnd_1, WALL_CapEnd_2, WALL_CapEnd_3, WALL_CapEnd_4;
extern int WUD_ListPos;
extern char WUD_WallTypeName[11];
extern char WUD_Outside_1[4], WUD_Outside_2[4], WUD_Outside_3[4];
extern char WUD_Inside_1[4], WUD_Inside_2[4], WUD_Inside_3[4];
extern char WUD_OutFin[4], WUD_InFin[4];
extern short WUD_x1, WUD_y1, WUD_x2, WUD_y2, WUD_x3, WUD_y3, WUD_x4, WUD_y4;
*/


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


//---------- AutoBreak Global Variable ----------
//extern ads_name COL_AutoBreak, WAL_AutoBreak, FIN_AutoBreak;

//---------- Global Data Structure ----------
//extern int StandardWallDB[37][8];

*/


//blocked by iknow
/*
extern struct SelectGroup {
       struct resbuf *Entity;
       ads_name EntName;
       int WallType;
       struct SelectGroup *next;
}SelectGroup;
extern struct SelectGroup *GRP_HEAD, *GRP_1, *GRP_2;


extern struct resbuf *Hatch_Head1, *Hatch_Head2, *Hatch_Head3, *Hatch_Head4;
extern struct resbuf *Hatch_List1, *Hatch_List2, *Hatch_List3, *Hatch_List4;

extern ads_point Hatch_Point1[50],	Hatch_Point2[50], Hatch_Point3[50],	Hatch_Point4[50];
extern int Hatch_Cnt1, Hatch_Cnt2, Hatch_Cnt3, Hatch_Cnt4;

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
extern struct UndoSelectGroup *UNDO_GRP_HEAD;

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
extern struct UndoInters *UNDO_INT_HEAD;
*/


//blocked by iknow
/*
extern struct WALL_INT {
       ads_point POINT;
       struct WALL_INT *next;
}WALL_INT;
extern struct WALL_INT *WALL_INT_HEAD;


extern struct SP_EP {
       ads_point SP_PT;
       ads_point EP_PT;
       ads_point PICK;
       struct SP_EP *next;
}SP_EP;
extern struct SP_EP *SP_EP_HEAD;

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


extern struct WUD_DATA {
       char UserWallList[80];
       struct WUD_DATA *next;
}WUD_DATA;
extern struct WUD_DATA *WUD_HEAD;

*/

// whd.h

#ifndef _SUB2_
#define _SUB2_
extern short Whd_IN;               /* icon number   */
extern short Whd_P1;               /* PLAN-1        */
extern short Whd_P2;               /* PLAN-2        */
extern short Whd_ST;               /* SECT          */
extern short Whd_D;                /* double type   */
extern short Whd_S;                /* single type   */
extern short Whd_L;                /* left margin   */
extern short Whd_C;                /* center margin */
extern short Whd_R;                /* right margin  */

extern TCHAR  Whd_LM[10];          /* left margin   */  
extern TCHAR  WhdLayer[30];        /* layer name    */ //[20120718]JGKang_해치 레이어명 배열 길이를 10에서 30으로 늘림
extern short WhdColor;             /* layer color   */
#endif // _SUB2_

extern double Whd_TW;              /* total width   */
extern double Whd_LW;              /* left width    */
extern double Whd_RW;              /* right width   */

extern double Whd_HS;              /* hatch scale   */
extern double Whd_HA;              /* hatch angle   */
extern double Whd_HP;              /* hatch space   */

int whd_dcl(int dclid);
int wall_hatch();
void hat_draw(ads_name ent,ads_point pt1,ads_point pt2);


//--------------------------------------------------------------------------------------------//
//                                                                                            //
//                             Wall's new drawing method                                      //
//                                                          1996/9/18  By Kim Eun Joung       //
//--------------------------------------------------------------------------------------------//

//blocked by iknow
/*

extern ads_point Wall_pt[8], Wall_pt1[8];   // Wall data Var.
extern struct WallDataList
{
	int  index;				
	char wallname[25];		//	
	char cen_Offset[5];
	char ins_type[5];			//	if 0->first method, 1->second method.
	//char cap_dist[5];			// insulation distance
	char total_thick[5];

	char wall_line1_chk[2];		//
	char wall_line1_Layer[2];		//
	char wall_Thick1[15];
	char wall_Hatch1[15];
	char wall_Hatch_ang1[15];
	char wall_line2_chk[2];		//
	char wall_line2_Layer[2];		//
	char wall_Thick2[15];
	char wall_Hatch2[15];
	char wall_Hatch_ang2[15];
	char wall_line3_chk[2];		//
	char wall_line3_Layer[2];		//
	char wall_Thick3[15];
	char wall_Hatch3[15];
	char wall_Hatch_ang3[15];
	char wall_line4_chk[2];		//
	char wall_line4_Layer[2];		//
	char wall_Thick4[15];
	char wall_Hatch4[15];
	char wall_Hatch_ang4[15];
	char wall_line5_chk[2];		//
	char wall_line5_Layer[2];		//	
	char wall_Thick5[15];
	char wall_Hatch5[15];
	char wall_Hatch_ang5[15];
	char wall_line6_chk[2];		//
	char wall_line6_Layer[2];		//	
	
	struct WallDataList *next;
}WallDataList;


extern struct WallDataList *pCUR;
extern int  wall_thick[5];
extern int WALL;	//for seperate command
extern char vector_thick[8][6];
extern int cap_wall[2];

extern char temp_layer[6][5];

//extern char wall_layer[8][5];
extern struct Layer_info
{					   
	TCHAR Code[4];
	TCHAR Note[35];
	TCHAR Name[20];
	TCHAR Color[15];
	TCHAR Line[11];
}Layer_info;
extern struct Layer_info *pLInfo;
void Wall_Real_Pt(ads_point POINT, int Type);
void Wall_Real_Draw();
extern int Compare_Point_Empty(ads_point pt);
  
extern void layer_setting(struct WallDataList *);


// wall hatch
extern struct resbuf *H;
extern ads_name h_name[8], H_Grp;
*/

//blocked by iknow
/*

ads_point hatch_pt;
int hatch[7][2];
extern char hatchname[20];

extern void Hatch_Process(int type);
extern int Hatch_Inters(int no);
extern int Order(int no);
extern int Reverse(int no);
extern void Hatch(int type, int no);
extern void Hatch_Drawing(ads_real ang, int scale, ads_point pt);
extern void Hatch_Point();
//extern void HatchDrawRedraw(ads_name NAME);
//ads_real Check_Angle(ads_real angle);
*/


//
/*int AmaToleranceCompare(ads_real f1, ads_real f2, ads_real tol);
int AmaIntersectionCheck(ads_point p1, ads_point p2, ads_point pp1, ads_point pp2, ads_point rpt);
int AmaGetCrossPtOf2LineForm
(ads_real a1, ads_real b1, ads_real c1, ads_real a2, ads_real b2,ads_real c2, ads_real *px,ads_real *py);
int AmaPointCheckInXYLine
(ads_real x1, ads_real y1, ads_real x2, ads_real y2, ads_real px,ads_real py);
void AmaLineForm(ads_point p1, ads_point p2, ads_real &a1, ads_real &b1, ads_real &c1);
void AgSetAdsPt(ads_real x, ads_real y, ads_real z, ads_point rpt);

//
//---------------------------------------------------------------------------------------------//
//						instead ads_inters													   //
//---------------------------------------------------------------------------------------------//
int AmaToleranceCompare(ads_real f1, ads_real f2, ads_real tol);
void AmaLineForm(ads_point p1, ads_point p2, ads_real &a1, ads_real &b1, ads_real &c1);
int AmaIntersectionCheck(ads_point p1, ads_point p2, ads_point pp1, ads_point pp2, ads_point rpt);
int AmaGetCrossPtOf2LineForm
(ads_real a1, ads_real b1, ads_real c1, ads_real a2, ads_real b2,ads_real c2, ads_real *px,ads_real *py);
int AmaPointCheckInXYLine
(ads_real x1, ads_real y1, ads_real x2, ads_real y2, ads_real px,ads_real py);
*/
#endif //_WALL_SUB2_H_
