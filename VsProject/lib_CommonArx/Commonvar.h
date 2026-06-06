#ifndef _COMVAR_H
#define _COMVAR_H 
 
//	 Cp90Main-> common.

//	LayerProcess.
 
 
 
 
//#define Cpoint(d,s) d[0] = s[0]; d[1] = s[1]; d[2] = s[2];
//#define PI 3.14159265358979323846

#define SLD_NUM  50

//ads_real wid_Gap_Size1 = 100;		// move to CpWindow 
//char* ComTable[32];			// move to Cp90Open
//int obj_color[10],			// out of use
//int LayerLength;			// move to Cp90Open

//			// out of use
//char comif[5]; 			
//char cmif[2];			

TCHAR MsgBUF[80]=_T("\0");	// Message
struct resbuf AcadVer;	// AutoCAD Version

//int ii_list_no=0, ii_libmode_no=0;	// move to Cp90Lib

//char ad_Dlayer[11]="\0";		// out of use
//char DRS_PATH[_MAX_PATH];

//char dma_tmp[20]="\0";		// move to Cp90Main... Main-> common.
//int DMA_Flag = 0; //defalt -> dma	// out of use

//ads_point lm_base_pt;			// move...Main. Wallmod.
//int ang_chk;
//ads_real open_ang;


// dimmension		// out of use
//char _DIM_SCALE[5]="\0", _DIM_BLK[20]="\0", _DIM_ASZ[5]="\0";
//char _DIM_DLE[2]="\0", _DIM_SE1[2]="\0", _DIM_SE2[2]="\0";
//char _DIM_EXO[5]="\0", _DIM_EXE[5]="\0", _DIM_DLI[5]="\0";
//char _DIM_CLRD[5]="\0", _DIM_CLRE[5]="\0", _DIM_BFSN[5]="\0";
//char _DIM_CLRT[5]="\0", _DIM_COMMA[2]="\0", _DIM_TXT[5]="\0";
//char _DIM_TSTYLE[20]="\0", _USER_BLK[20]="\0";


//LM, WOT, WID
//double  wot_o_wid = 0.0;	//LM, WOT, WID	


//struct WallOpenTrim {
//	short opensize;
//	short method;
//	short autowid;
//	short sill;
//	short trimtype;
//} WallOpenTrim;
//struct WallOpenTrim WOTCFG;
//		// by dochi
//struct WallOpenTrim {
//	ads_real opensize;
//	short method;
//	ads_real autowid;
//	short sill;
//	short trimtype;
//} WallOpenTrim;
//struct WallOpenTrim WOTCFG;


// FLAG ...  out of use.
//ddstart & sma flag
//int SMA_Flag = 0; //defalt -> sma		// out of use.
//ddstart & lma flag
//int LMA_Flag = 0; //defalt -> lma
//char Font_Name[20][20], Font_File[20][20];		modified by merlin

// Font...  move to cp90util
//char Font_Name[20][50], Font_File[20][50];	
//char Cur_Font_Name[20]="\0", Cur_Font_File[20]="\0";
//int font_cnt = 0, font_index=0;

// Dimension
//ads_real locate_dist = 10;		// out of use

//char OptionMessage[2]="0";		// bkin -> main. lib.
//char _DWG_NAME[MAX_PATH]="\0";//, _MENU_NAME[30]="\0";	// out of use.

//char _DFT_SHEET[100]="\0", _DFT_LAYER[MAX_PATH]="\0";	// move to Cp90Draw1.

//char _DFT_SCALE[10]="\0", _DFT_SAVE_TIME[10]="\0";	// out of use.
//char _DFT_DIM[4]="\0", _DFT_PURGE[4]="\0", _DFT_JIN[4]="\0";	// out of use.
TCHAR sld_NAME[SLD_NUM][_MAX_PATH];
TCHAR sld_TEXT[SLD_NUM][_MAX_PATH];

//short sld_START=0;		// out of use.
short sld_NUM;
//ads_name sename;			// move to Cp90Draw1
//void sel_ename(ads_name bename);	// move to Cp90Draw1
//char libmsgof[3]="0\0";		// move to Cp90Lib


//wot, wid

//int WID_WOT_Flag=0;	// WID : 1, WOT : 0, LM : 2		// out of use.

//int  wid_Trim = 1;	// move to CpWindow.
//int wid_AutoPick = 1;

//ads_point wid_bpt, wid_hpt;	// wall, window
//ads_real wid_BasePoint_D = 500;	// wall, window

//int      wid_Flag = 1;	// out of use.
//int Ico_status;		// out of use.
//long  wid_Len=0;		// move to CpWindow.
//ads_point wid_dpt;		// window, wall.

//ads_real wid_AutoPick_D = 500;	// move to CpWindow.


//// draw1. hatch, wall...
//
////---------- Global Variable ----------//
//int WALL_DCLID, WALL_STATUS, WUD_DCLID, WUD_STATUS;	// draw1. hatch.???
//int WallStatus = 0, AutoBreakStatus;
//char WTSEL[10] = "sw1", WTBSEL[10] = "f1", CornerMethod[5] = "ctm1";
//ads_hdlg WALL_HDLG, WUD_HDLG;
//unsigned short WallDrawMethod = 1000;
//unsigned short UserWallMethod = 1;
//int PointComp;
//char FinishLineLayer[20] = "", WallLineLayer[20] = "", FreeWallLayer[20] = "",
//     MessageOX[2] = "0", HatchDrawOX[2] = "0",
//     AutoBreakOX[2] = "0", CapDistance[4] = "100";
//
//char temp_layer[6][5];
//
//unsigned short StandardWallType = 0, RadioType = 1;
//unsigned short WFD_RunStatus = FALSE;
//ads_real WallAngle;
//struct resbuf *WCL_EntHead = NULL, *WCL_EntLast = NULL;
//ads_point WALL_StartPoint, WALL_ClosePoint, WALL_NextPoint_1, WALL_NextPoint_2;
//ads_point WALL_CloseEnd_1, WALL_CloseEnd_2;
//ads_point WALL_CapPoint, WALL_CapEnd_1, WALL_CapEnd_2, WALL_CapEnd_3, WALL_CapEnd_4;
//int WUD_ListPos = 0;
//char WUD_WallTypeName[11] = "";
//char WUD_Outside_1[4] = "", WUD_Outside_2[4] = "", WUD_Outside_3[4] = "";
//char WUD_Inside_1[4] = "", WUD_Inside_2[4] = "", WUD_Inside_3[4] = "";
//char WUD_OutFin[4] = "", WUD_InFin[4] = "";
//short WUD_x1, WUD_y1, WUD_x2, WUD_y2, WUD_x3, WUD_y3, WUD_x4, WUD_y4;


//---------- AutoBreak Global Variable ----------//
//ads_name COL_AutoBreak, WAL_AutoBreak, FIN_AutoBreak;		// move to Cp90Hatch.


////---------- Global Data Structure ----------//
//int StandardWallDB[37][8] = {					// move to Cp90Hatch.
//                              // NONE Wall Type Data
//                              {  0, 175,   0,   0,  25,  75, 175,  0 },
//                              {  0, 125,   0,  25,  25,   0, 125,  0 },
//                              {  0, 125,   0,   0,   0,   0, 125,  0 },
//                              {  0, 100,   0,   0,   0,   0, 100,  0 },
//                              {  0,  90,   0,   0,   0,   0,  90,  0 },
//                              {  0,  75,   0,   0,   0,   0,  75,  0 },
//                              {  0,  60,   0,   0,   0,   0,  60,  0 },
//                              {  0,  50,   0,   0,   0,   0,  50,  0 },
//                              {  0,  40,   0,   0,   0,   0,  40,  0 },
//                              // OUTSIDE Wall Type Data
//                              { 200, 175,   0,   0,  25,  75, 175,  0 },
//                              { 150, 125,   0,  25,  25,   0, 125,  0 },
//                              { 150, 125,   0,   0,   0,   0, 125,  0 },
//                              { 125, 100,   0,   0,   0,   0, 100,  0 },
//                              { 115,  90,   0,   0,   0,   0,  90,  0 },
//                              { 100,  75,   0,   0,   0,   0,  75,  0 },
//                              {  85,  60,   0,   0,   0,   0,  60,  0 },
//                              {  75,  50,   0,   0,   0,   0,  50,  0 },
//                              {  65,  40,   0,   0,   0,   0,  40,  0 },
//                              // INSIDE Wall Type Data
//                              {  0, 175,   0,   0,  25,  75, 175, 200 },
//                              {  0, 125,   0,  25,  25,   0, 125, 150 },
//                              {  0, 125,   0,   0,   0,   0, 125, 150 },
//                              {  0, 100,   0,   0,   0,   0, 100, 125 },
//                              {  0,  90,   0,   0,   0,   0,  90, 115 },
//                              {  0,  75,   0,   0,   0,   0,  75, 100 },
//                              {  0,  60,   0,   0,   0,   0,  60,  85 },
//                              {  0,  50,   0,   0,   0,   0,  50,  75 },
//                              {  0,  40,   0,   0,   0,   0,  40,  65 },
//                              // BOTH Wall Type Data
//                              { 200, 175,   0,   0,  25,  75, 175, 200 },
//                              { 150, 125,   0,  25,  25,   0, 125, 150 },
//                              { 150, 125,   0,   0,   0,   0, 125, 150 },
//                              { 125, 100,   0,   0,   0,   0, 100, 125 },
//                              { 115,  90,   0,   0,   0,   0,  90, 115 },
//                              { 100,  75,   0,   0,   0,   0,  75, 100 },
//                              {  85,  60,   0,   0,   0,   0,  60,  85 },
//                              {  75,  50,   0,   0,   0,   0,  50,  75 },
//                              {  65,  40,   0,   0,   0,   0,  40,  65 },
//                              // User Wall Type Data
//                              {  -1,  -1,  -1,  -1,  -1,  -1,  -1,  -1 }
//                            };


//----- Global Variable Definition -----//
struct resbuf cu_osm,    // Current OSNAP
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
			  cu_ost,    // Current TEXTSTYLE
			  cu_lup,    // Current LUP
			  cu_dsc,    // Current DIMSCALE
			  cu_dli,    // Current DIMDLI
			  cu_se1,    // Current DIMSCALE
			  cu_se2,    // Current DIMDLI
			  cu_dunit;		// dimunit
				

//int dimse1, dimse2;		// out of use.


// bkin °ü·Ã..
//ads_point LM_pt;	// move to Cp90Main...
//ads_point bkin_pt;
//ads_real bkin_ang;



//int GetLayerLength, GetLayerPos;  // modified by merlin
//int GetLayerLength;		// move to Cp90Open...
//char SingleMulti[2];		// out of use.

int GetLayerPos;		// added by iknow.
TCHAR mValue[500] = _T("0");
//char ListKey[15];		// common.cpp
//char NameKey[15];		// common.cpp

//struct GetLayerTable {
//   char List[32];
//};
struct GetLayerTable CommonTable[3000];
//char multiValue[100] = "\0";		// out of use.

//extern struct lay_list {	// out of use.
//       char lay_name[32];
//       struct lay_list *next;
//}*list_LAY_HEAD;		
	
//extern struct lay_list *list_LAY_HEAD;	// modified by merlin

//extern struct lisp_ret_list {		// out of use.
//       char name[32];
//       struct lisp_ret_list *next;
//}*RET_HEAD;

//extern struct lisp_ret_list *RET_HEAD;	// modified by merlin
//int insert_key = 0;				// out of use.

//int LIST_NO = 0;				// out of use.

//extern int libcolor;			// out of use.
//char RETMSG[80] = "\0";		// out of use.

//extern struct lineList {		// move to Cp90Draw1.
//       char _LINE_DATA[80];
//       struct lineList *next;
//}*LINE_HEAD, *LINE_ADD;		

//extern struct lineList *LINE_HEAD, *LINE_ADD;	// modified by merlin
//extern int dclID;
//extern ads_hdlg hdlg;		// modified by merlin

int dclID;
ads_hdlg hdlg;


//struct DIM_STYLE {			
//       char _STYLE_LIST[32];
//       struct DIM_STYLE *next;
//}*DIM_HEAD;

struct DIM_STYLE *DIM_HEAD=NULL;
//struct DIM_STYLE *DIM_HEAD=NULL;			// modified by merlin	
//extern struct DIM_STYLE *dimAlloc (void);	// move to Cp90Draw1.

//int CADPL (void);		// out of use.


//struct Layer_info		// out of use.
//{					   
//	char Code[4];
//	char Note[35];
//	char Name[20];
//	char Color[15];
//	char Line[11];
//}Layer_info;
//struct Layer_info *pLInfo;		


//--------------------------------------------------------------------------------------------//
//							'WALL' Command													  //
//								- This command is about wall drawing  		By Kim E.J		  //
//																			96. 10. 7.		  //
//--------------------------------------------------------------------------------------------//

//					// move to Cp90Hatch.
//
//struct WallDataList				
//{
//	int  index;				
//	char wallname[25];		//	
//	char cen_Offset[5];
//	char ins_type[5];			//	if 0->first method, 1->second method.
//	//char cap_dist[5];			// insulation distance
//	char total_thick[5];
//
//	char wall_line1_chk[2];		//
//	char wall_line1_Layer[2];		//
//	char wall_Thick1[15];
//	char wall_Hatch1[15];
//	char wall_Hatch_ang1[15];
//	char wall_line2_chk[2];		//
//	char wall_line2_Layer[2];		//
//	char wall_Thick2[15];
//	char wall_Hatch2[15];
//	char wall_Hatch_ang2[15];
//	char wall_line3_chk[2];		//
//	char wall_line3_Layer[2];		//
//	char wall_Thick3[15];
//	char wall_Hatch3[15];
//	char wall_Hatch_ang3[15];
//	char wall_line4_chk[2];		//
//	char wall_line4_Layer[2];		//
//	char wall_Thick4[15];
//	char wall_Hatch4[15];
//	char wall_Hatch_ang4[15];
//	char wall_line5_chk[2];		//
//	char wall_line5_Layer[2];		//	
//	char wall_Thick5[15];
//	char wall_Hatch5[15];
//	char wall_Hatch_ang5[15];
//	char wall_line6_chk[2];		//
//	char wall_line6_Layer[2];		//	
//	
//	struct WallDataList *next;
//}WallDataList;
//
//struct WallDataList *p_HEAD, *pCUR;



//ads_point Wall_pt[8], Wall_pt1[8]; 	// move to Cp90Hatch.
//ads_name h_name[8], H_Grp;		// move to Draw1, Hatch        H_Grp -> Hatch ·Î.. 

//unsigned short WALL_RunStatus;	// move to Cp90Hatch.

//int libcolor, GetLayerPos;

//int cur_color;	// move to Cp90Hatch.
//int  Data_Pos, WallType_Cnt, End_Pos;		//modified by merlin

//int WallType_Cnt;	// move to Cp90Hatch.
//int WALL = 0;		// move to Cp90Hatch.

//struct resbuf *H = NULL;	//???



//	move to Cp90Wall
//struct wmod_list{
//  ads_real DT;
//  ads_name SD;
//  ads_point WSP, WEP, IP;
//}wmod_list;
//
//struct wmod_list WM_list[20], WM_list1[20], WM_list2[20], WM_tmp[20];
//
//struct wmod_list2{
//  ads_point pt;
//}wmod_list2;
//
//struct wmod_list2 WP[2][6];


//	move to Cp90Hatch...
//struct WUD_DATA {
//       char UserWallList[80];
//       struct WUD_DATA *next;
//}WUD_DATA;
//struct WUD_DATA *WUD_HEAD ;


//			out of use ???
//struct BREAK_COL {
//       ads_name sName;
//       ads_point INT;
//       ads_real DIST;
//};
//struct BREAK_COL BreakOUT[2], BreakIN[2], ThreeOUT[3], ThreeIN[3], FourOUT[4], FourIN[4];

//			out of use ???
//struct BREAK_FIN {
//       ads_name sName;
//       ads_real DIST;
//};
//struct BREAK_FIN BreakFIN[2], ThreeFIN[3], FourFIN[4];



//--- Intersection Process Point ---//
//	// hatch...
//ads_point INT_FINOUT_pt, INT_OUTSIDE_1_pt, INT_OUTSIDE_2_pt, INT_OUTSIDE_3_pt,
//          INT_FININ_pt, INT_INSIDE_1_pt, INT_INSIDE_2_pt, INT_INSIDE_3_pt;
//ads_point INT1_FINOUT_pt, INT1_OUTSIDE_1_pt, INT1_OUTSIDE_2_pt, INT1_OUTSIDE_3_pt,
//          INT1_FININ_pt, INT1_INSIDE_1_pt, INT1_INSIDE_2_pt, INT1_INSIDE_3_pt;
//ads_point INT2_FINOUT_pt, INT2_OUTSIDE_1_pt, INT2_OUTSIDE_2_pt, INT2_OUTSIDE_3_pt,
//          INT2_FININ_pt, INT2_INSIDE_1_pt, INT2_INSIDE_2_pt, INT2_INSIDE_3_pt;
//ads_point INT3_FINOUT_pt, INT3_OUTSIDE_1_pt, INT3_OUTSIDE_2_pt, INT3_OUTSIDE_3_pt,
//          INT3_FININ_pt, INT3_INSIDE_1_pt, INT3_INSIDE_2_pt, INT3_INSIDE_3_pt;
//ads_point INT4_FINOUT_pt, INT4_OUTSIDE_1_pt, INT4_OUTSIDE_2_pt, INT4_OUTSIDE_3_pt,
//          INT4_FININ_pt, INT4_INSIDE_1_pt, INT4_INSIDE_2_pt, INT4_INSIDE_3_pt;
//ads_point SP_FINOUT_pt, SP_FININ_pt, EP_FINOUT_pt, EP_FININ_pt;
//ads_point SP_OUTSIDE_1_pt, SP_INSIDE_1_pt, EP_OUTSIDE_1_pt, EP_INSIDE_1_pt;
//struct SelectGroup {
//       struct resbuf *Entity;
//       ads_name EntName;
//       int WallType;
//       struct SelectGroup *next;
//}*GRP_HEAD = NULL, *GRP_1 = NULL, *GRP_2 = NULL;

//struct SelectGroup *GRP_HEAD = NULL, *GRP_1 = NULL, *GRP_2 = NULL;	modified by merlin



//				// out of use.
//struct ModifyWCM {
//       ads_name sName;
//       ads_point SPt;
//       ads_point EPt;
//       ads_real DIST;
//};
//struct ModifyWCM OneWCM[10];	
//struct PlineWCM {
//       ads_point PlineSP;
//       ads_point PlineEP;
//       struct PlineWCM *next;
//};
//struct PlineWCM *WCM_HEAD;



//				// move to Cp90Hatch
//struct UndoPoint {
//       ads_point UndoPt;
//       struct UndoPoint *next;
//};
//struct UndoPoint *UNDO_HEAD = NULL;
//
//struct UndoSelectGroup {
//       struct SelectGroup *GROUP;
//       struct UndoSelectGroup *next;
//};
//struct UndoSelectGroup *UNDO_GRP_HEAD = NULL;
//
//struct UndoInters {
//       ads_point Undo_FINOUT_A;
//       ads_point Undo_OUTSIDE_1_A;
//       ads_point Undo_OUTSIDE_2_A;
//       ads_point Undo_OUTSIDE_3_A;
//       ads_point Undo_INSIDE_3_A;
//       ads_point Undo_INSIDE_2_A;
//       ads_point Undo_INSIDE_1_A;
//       ads_point Undo_FININ_A;
//       ads_point Undo_FINOUT_B;
//       ads_point Undo_OUTSIDE_1_B;
//       ads_point Undo_OUTSIDE_2_B;
//       ads_point Undo_OUTSIDE_3_B;
//       ads_point Undo_INSIDE_3_B;
//       ads_point Undo_INSIDE_2_B;
//       ads_point Undo_INSIDE_1_B;
//       ads_point Undo_FININ_B;
//       struct UndoInters *next;
//};
//struct UndoInters *UNDO_INT_HEAD = NULL;
//
//struct WALL_INT {
//       ads_point POINT;
//       struct WALL_INT *next;
//};
//struct WALL_INT *WALL_INT_HEAD = NULL;

		
//			// Draw1, Hatch
//struct SP_EP {
//       ads_point SP_PT;
//       ads_point EP_PT;
//       ads_point PICK;
//       struct SP_EP *next;
//};
//struct SP_EP *SP_EP_HEAD = NULL;

//			// move to Cp90Hatch		
//struct WCD_INT {
//       ads_name sName;
//       ads_point INT;
//       ads_real DIST;
//};
//struct WCD_INT WCD_INT_Array1[50], WCD_INT_Array2[50];


//			// move to Cp90Hatch
//char Wall_Slide[10][8] = {"sw1", "sw2", "sw3", "sw4", "sw5", "sw6", "sw7", "sw8", "sw9", "w_image"};
//char Wall_Desc[9][6] = {"text1", "text2", "text3", "text4", "text5", "text6", "text7", "text8", "text9"};
//int  Data_Pos = 0, End_Pos = -1, Next_Cnt_tot = -1, Next_pos = -1, Tot_data = 0, List_pos = 0;
//int  file_acess_type = 0;


//extern int end_type;

//			// move to Cp90Hatch
//int  wall_thick[5];
//char vector_thick[8][6];
//int cap_wall[2];  //, cap_cnt = 0
//short Line_X_1=0, Line_Y_1=0, dist_1=0;
//int change_chk = -1;


//int WALL_retType = 0;		// out of use.

// wall hatch
//ads_name h_name[8];	//modified by merlin


//			// move to Cp90Hatch
//char hatchname[20];	
////about WALL_Hatch
//int acadhattype;
//char outstr[200][15];
//int start;			//????
//char hatname[50]="\0";



//			// move to Cp90Wall
// int      WM_dclID,
//         WM_Type = 1,
//         WM_Flag = 0,
//         WM_Unbrk = 1,
//         WM_diff = 0,
//         wtt_Chk = 0,
//         wnt_Type = 1;
// long     WM_len = 0L,
//         WM_len1 = 0L,
//         WM_len2 = 0L;
// ads_real WM_CapDist = 100,
//         WM_rad = 500,
//         wcp_FinWidth = 25.0,
//         wtt_ANG = 0.0,
//         wnt_ANG1 = 0.0,
//         wnt_ANG2 = 0.0;
// ads_name WM_cen;
// ads_point WM_pt1, WM_pt2, WM_pt3, WM_pt4, WM_cpt;
//ads_hdlg WM_hdlg, WM_sdlg;
         

//bub
//unsigned short b_TextColor = 0;		// out of use.

//						// move to common.cpp
//// by merin

//struct STYTable {     //----------- R14 BY HAN		// move to common.cpp
//    char StyleName[32];
//}STYArray[100];
//struct STYTable STYArray[100]; //--- R14 BY HAN		//modified by merlin

//int DMA_TableLen;             //	 move common.cpp


//----- Structure for Dimension Draw 
//				// out of use.
//struct pde_list{
//        ads_point pde_new_pt;
//        ads_real  pde_dist;
//} po[100], ldt[100], wddt[100];


//struct pde_list po[100], ldt[100], wddt[100];

//char *CommaInsTMP;	// drs		// move to common.cpp


//struct resbuf *resbufList;   //--- use by Polylist	hatch, modify

//// by merlin
//struct resbuf *rbp,*rbp1;	// fod... 
//short pcolor;

//char tmpStr[121];

//struct LINETYPE {
//    char Line[9];
//    struct LINETYPE *next;
//};
struct LINETYPE *LineTypeHead = NULL;

//				// move to common.cpp
//char *ComStrTrim(char *s);
//char *ComStrLTrim(char *s);
//char *ComStrRTrim(char *s);

//char CADP_DCL_PATH[_MAX_PATH] = "\0";		// out of use


//				// move to Cp90Main
//struct MultiList{
//   struct resbuf *rList;
//} MultiList;
//struct MultiList Resbuf[50];


//static char *Ret=NULL;	// ??? main, lib draw1

#endif
