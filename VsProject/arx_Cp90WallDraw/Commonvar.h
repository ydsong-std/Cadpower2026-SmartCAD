#ifndef _COMVAR_H
#define _COMVAR_H 
 
//#define Cpoint(d,s) d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; // defined in 'Common.h'
#define PI 3.14159265358979323846
//#define SLD_NUM  50


//ads_real wid_Gap_Size1 = 100;
   

//char* ComTable[32];
//int obj_color[10],LayerLength;			  

//char comif[5]; 
//char cmif[2];

//char MsgBUF[80]="\0";	// Message
//struct resbuf AcadVer;	// AutoCAD Version

//int ii_list_no=0, ii_libmode_no=0;

//char ad_Dlayer[11]="\0";
//char DRS_PATH[_MAX_PATH];

//char dma_tmp[20]="\0";
//int DMA_Flag = 0; //defalt -> dma

//ads_point lm_base_pt; // ?
//int ang_chk; // ?
//ads_real open_ang; // ?

// dimmension
//char _DIM_SCALE[5]="\0", _DIM_BLK[20]="\0", _DIM_ASZ[5]="\0";
//char _DIM_DLE[2]="\0", _DIM_SE1[2]="\0", _DIM_SE2[2]="\0";
//char _DIM_EXO[5]="\0", _DIM_EXE[5]="\0", _DIM_DLI[5]="\0";
//char _DIM_CLRD[5]="\0", _DIM_CLRE[5]="\0", _DIM_BFSN[5]="\0";
//char _DIM_CLRT[5]="\0", _DIM_COMMA[2]="\0", _DIM_TXT[5]="\0";
//char _DIM_TSTYLE[20]="\0", _USER_BLK[20]="\0";

//LM, WOT, WID
//double  wot_o_wid = 0.0;
/*
struct WallOpenTrim {
	short opensize;
	short method;
	short autowid;
	short sill;
	short trimtype;
} WallOpenTrim;
struct WallOpenTrim WOTCFG;
*/		// by dochi
/*struct WallOpenTrim {
	ads_real opensize;
	short method;
	ads_real autowid;
	short sill;
	short trimtype;
} WallOpenTrim;
struct WallOpenTrim WOTCFG;
*/ // blocked by lado

//ddstart & sma flag
//int SMA_Flag = 0; //defalt -> sma
//ddstart & lma flag
//int LMA_Flag = 0; //defalt -> lma
//char Font_Name[20][20], Font_File[20][20];		modified by merlin
//char Font_Name[20][50], Font_File[20][50];		

//char Cur_Font_Name[20]="\0", Cur_Font_File[20]="\0";
//int font_cnt = 0, font_index=0;

// Dimension
//ads_real locate_dist = 10;

//char OptionMessage[2]="0";
//char _DWG_NAME[MAX_PATH]="\0";//, _MENU_NAME[30]="\0";
TCHAR _DFT_SHEET[100]=_T("\0"), _DFT_LAYER[MAX_PATH]=_T("\0");  
//char _DFT_SCALE[10]="\0", _DFT_SAVE_TIME[10]="\0";
//char _DFT_DIM[4]="\0", _DFT_PURGE[4]="\0", _DFT_JIN[4]="\0";
//char sld_NAME[SLD_NUM][_MAX_PATH];
//char sld_TEXT[SLD_NUM][_MAX_PATH];
//short sld_START=0;
//short sld_NUM;
//ads_name sename;
//void sel_ename(ads_name bename); // 이게 여기 왜 있냐...? by lado
//char libmsgof[3]="0\0";


//wot, wid
//int WID_WOT_Flag=0;	// WID : 1, WOT : 0, LM : 2
//int  wid_Trim = 1;

//int wid_AutoPick = 1;
//ads_point wid_bpt, wid_hpt;
//ads_real wid_BasePoint_D = 500;
//int      wid_Flag = 1;
//int Ico_status;
//long  wid_Len=0;
//ads_point wid_dpt;

//ads_real wid_AutoPick_D = 500;


/*---------- Global Variable ----------*/
//int WALL_DCLID, WALL_STATUS, WUD_DCLID, WUD_STATUS;
//int WallStatus = 0, AutoBreakStatus;
//char WTSEL[10] = "sw1", WTBSEL[10] = "f1", CornerMethod[5] = "ctm1";
//ads_hdlg WALL_HDLG, WUD_HDLG;
//unsigned short WallDrawMethod = 1000;
//unsigned short UserWallMethod = 1;
//int PointComp;
//char FinishLineLayer[20] = "", WallLineLayer[20] = "", FreeWallLayer[20] = "",
//     MessageOX[2] = "0", HatchDrawOX[2] = "0",
//     AutoBreakOX[2] = "0", CapDistance[4] = "100";

//char temp_layer[6][5];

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

/*---------- AutoBreak Global Variable ----------*/
//ads_name COL_AutoBreak, WAL_AutoBreak, FIN_AutoBreak;

/*---------- Global Data Structure ----------*//*
int StandardWallDB[37][8] = {
                              // NONE Wall Type Data
                              {  0, 175,   0,   0,  25,  75, 175,  0 },
                              {  0, 125,   0,  25,  25,   0, 125,  0 },
                              {  0, 125,   0,   0,   0,   0, 125,  0 },
                              {  0, 100,   0,   0,   0,   0, 100,  0 },
                              {  0,  90,   0,   0,   0,   0,  90,  0 },
                              {  0,  75,   0,   0,   0,   0,  75,  0 },
                              {  0,  60,   0,   0,   0,   0,  60,  0 },
                              {  0,  50,   0,   0,   0,   0,  50,  0 },
                              {  0,  40,   0,   0,   0,   0,  40,  0 },
                              // OUTSIDE Wall Type Data
                              { 200, 175,   0,   0,  25,  75, 175,  0 },
                              { 150, 125,   0,  25,  25,   0, 125,  0 },
                              { 150, 125,   0,   0,   0,   0, 125,  0 },
                              { 125, 100,   0,   0,   0,   0, 100,  0 },
                              { 115,  90,   0,   0,   0,   0,  90,  0 },
                              { 100,  75,   0,   0,   0,   0,  75,  0 },
                              {  85,  60,   0,   0,   0,   0,  60,  0 },
                              {  75,  50,   0,   0,   0,   0,  50,  0 },
                              {  65,  40,   0,   0,   0,   0,  40,  0 },
                              // INSIDE Wall Type Data
                              {  0, 175,   0,   0,  25,  75, 175, 200 },
                              {  0, 125,   0,  25,  25,   0, 125, 150 },
                              {  0, 125,   0,   0,   0,   0, 125, 150 },
                              {  0, 100,   0,   0,   0,   0, 100, 125 },
                              {  0,  90,   0,   0,   0,   0,  90, 115 },
                              {  0,  75,   0,   0,   0,   0,  75, 100 },
                              {  0,  60,   0,   0,   0,   0,  60,  85 },
                              {  0,  50,   0,   0,   0,   0,  50,  75 },
                              {  0,  40,   0,   0,   0,   0,  40,  65 },
                              // BOTH Wall Type Data
                              { 200, 175,   0,   0,  25,  75, 175, 200 },
                              { 150, 125,   0,  25,  25,   0, 125, 150 },
                              { 150, 125,   0,   0,   0,   0, 125, 150 },
                              { 125, 100,   0,   0,   0,   0, 100, 125 },
                              { 115,  90,   0,   0,   0,   0,  90, 115 },
                              { 100,  75,   0,   0,   0,   0,  75, 100 },
                              {  85,  60,   0,   0,   0,   0,  60,  85 },
                              {  75,  50,   0,   0,   0,   0,  50,  75 },
                              {  65,  40,   0,   0,   0,   0,  40,  65 },
                              // User Wall Type Data
                              {  -1,  -1,  -1,  -1,  -1,  -1,  -1,  -1 }
                            };
*/

/*----- Global Variable Definition -----*/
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
				

int dimse1, dimse2;

//ads_point LM_pt;
//ads_point bkin_pt;
//ads_real bkin_ang;



//int GetLayerLength, GetLayerPos;  // modified by merlin
//int GetLayerLength;
//char SingleMulti[2];
//char mValue[50] = "0";
//char ListKey[15];
//char NameKey[15];
/*struct GetLayerTable {
   char List[32];
};
struct GetLayerTable CommonTable[50];*/
//char multiValue[100] = "\0";
/*extern struct lay_list {
       char lay_name[32];
       struct lay_list *next;
}*list_LAY_HEAD;*/
//extern struct lay_list *list_LAY_HEAD;	// modified by merlin
/*extern struct lisp_ret_list {
       char name[32];
       struct lisp_ret_list *next;
}*RET_HEAD;*/
//extern struct lisp_ret_list *RET_HEAD;	// modified by merlin
//int insert_key = 0;

//int LIST_NO = 0;
//extern int libcolor; // 아래 321줄에 있다.
//char RETMSG[80] = "\0";
/*extern struct lineList {
       char _LINE_DATA[80];
       struct lineList *next;
}*LINE_HEAD, *LINE_ADD;*/
//extern struct lineList *LINE_HEAD, *LINE_ADD;	// modified by merlin
//extern int dclID;
//extern ads_hdlg hdlg;		// modified by merlin
//int dclID;
//ads_hdlg hdlg; // 왠만한 DCL은 이 핸들로 받는다...
/*struct DIM_STYLE {
       char _STYLE_LIST[32];
       struct DIM_STYLE *next;
}*DIM_HEAD;*/
//struct DIM_STYLE *DIM_HEAD=NULL;			// modified by merlin	
//extern struct DIM_STYLE *dimAlloc (void);
//int CADPL (void);

/*
struct Layer_info
{					   
	char Code[4];
	char Note[35];
	char Name[20];
	char Color[15];
	char Line[11];
}Layer_info;
struct Layer_info *pLInfo;
*/
//--------------------------------------------------------------------------------------------//
//							'WALL' Command													  //
//								- This command is about wall drawing  		By Kim E.J		  //
//																			96. 10. 7.		  //
//--------------------------------------------------------------------------------------------//
/*
struct WallDataList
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

struct WallDataList *p_HEAD, *pCUR;

ads_point Wall_pt[8], Wall_pt1[8];
ads_name h_name[8], H_Grp;

unsigned short WALL_RunStatus;
int libcolor, GetLayerPos;
int cur_color;
//int  Data_Pos, WallType_Cnt, End_Pos;		//modified by merlin
int WallType_Cnt;

int WALL = 0;
struct resbuf *H = NULL;

struct wmod_list{
  ads_real DT;
  ads_name SD;
  ads_point WSP, WEP, IP;
}wmod_list;
struct wmod_list WM_list[20], WM_list1[20], WM_list2[20], WM_tmp[20];
struct wmod_list2{
  ads_point pt;
}wmod_list2;
struct wmod_list2 WP[2][6];

struct WUD_DATA {
       TCHAR UserWallList[80];   
       struct WUD_DATA *next;
}WUD_DATA;
struct WUD_DATA *WUD_HEAD ;

struct BREAK_COL {
       ads_name sName;
       ads_point INT;
       ads_real DIST;
};
struct BREAK_COL BreakOUT[2], BreakIN[2], ThreeOUT[3], ThreeIN[3], FourOUT[4], FourIN[4];
struct BREAK_FIN {
       ads_name sName;
       ads_real DIST;
};
struct BREAK_FIN BreakFIN[2], ThreeFIN[3], FourFIN[4];
//--- Intersection Process Point ---
ads_point INT_FINOUT_pt, INT_OUTSIDE_1_pt, INT_OUTSIDE_2_pt, INT_OUTSIDE_3_pt,
          INT_FININ_pt, INT_INSIDE_1_pt, INT_INSIDE_2_pt, INT_INSIDE_3_pt;
ads_point INT1_FINOUT_pt, INT1_OUTSIDE_1_pt, INT1_OUTSIDE_2_pt, INT1_OUTSIDE_3_pt,
          INT1_FININ_pt, INT1_INSIDE_1_pt, INT1_INSIDE_2_pt, INT1_INSIDE_3_pt;
ads_point INT2_FINOUT_pt, INT2_OUTSIDE_1_pt, INT2_OUTSIDE_2_pt, INT2_OUTSIDE_3_pt,
          INT2_FININ_pt, INT2_INSIDE_1_pt, INT2_INSIDE_2_pt, INT2_INSIDE_3_pt;
ads_point INT3_FINOUT_pt, INT3_OUTSIDE_1_pt, INT3_OUTSIDE_2_pt, INT3_OUTSIDE_3_pt,
          INT3_FININ_pt, INT3_INSIDE_1_pt, INT3_INSIDE_2_pt, INT3_INSIDE_3_pt;
ads_point INT4_FINOUT_pt, INT4_OUTSIDE_1_pt, INT4_OUTSIDE_2_pt, INT4_OUTSIDE_3_pt,
          INT4_FININ_pt, INT4_INSIDE_1_pt, INT4_INSIDE_2_pt, INT4_INSIDE_3_pt;
ads_point SP_FINOUT_pt, SP_FININ_pt, EP_FINOUT_pt, EP_FININ_pt;
ads_point SP_OUTSIDE_1_pt, SP_INSIDE_1_pt, EP_OUTSIDE_1_pt, EP_INSIDE_1_pt;
struct SelectGroup {
       struct resbuf *Entity;
       ads_name EntName;
       int WallType;
       struct SelectGroup *next;
}*GRP_HEAD = NULL, *GRP_1 = NULL, *GRP_2 = NULL;
//struct SelectGroup *GRP_HEAD = NULL, *GRP_1 = NULL, *GRP_2 = NULL;	modified by merlin
struct ModifyWCM {
       ads_name sName;
       ads_point SPt;
       ads_point EPt;
       ads_real DIST;
};
struct ModifyWCM OneWCM[10];

struct PlineWCM {
       ads_point PlineSP;
       ads_point PlineEP;
       struct PlineWCM *next;
};
struct PlineWCM *WCM_HEAD;

struct UndoPoint {
       ads_point UndoPt;
       struct UndoPoint *next;
};
struct UndoPoint *UNDO_HEAD = NULL;

struct UndoSelectGroup {
       struct SelectGroup *GROUP;
       struct UndoSelectGroup *next;
};
struct UndoSelectGroup *UNDO_GRP_HEAD = NULL;

struct UndoInters {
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
};
struct UndoInters *UNDO_INT_HEAD = NULL;

struct WALL_INT {
       ads_point POINT;
       struct WALL_INT *next;
};
struct WALL_INT *WALL_INT_HEAD = NULL;

struct SP_EP {
       ads_point SP_PT;
       ads_point EP_PT;
       ads_point PICK;
       struct SP_EP *next;
};
struct SP_EP *SP_EP_HEAD = NULL;

struct WCD_INT {
       ads_name sName;
       ads_point INT;
       ads_real DIST;
};
struct WCD_INT WCD_INT_Array1[50], WCD_INT_Array2[50];


TCHAR Wall_Slide[10][8] = {_T("sw1"), _T("sw2"), _T("sw3"), _T("sw4"), _T("sw5"), _T("sw6"), _T("sw7"), _T("sw8"), _T("sw9"), _T("w_image")};  
TCHAR Wall_Desc[9][6] = {_T("text1"), _T("text2"), _T("text3"), _T("text4"), _T("text5"), _T("text6"), _T("text7"), _T("text8"), _T("text9")};  
int  Data_Pos = 0, End_Pos = -1, Next_Cnt_tot = -1, Next_pos = -1, Tot_data = 0, List_pos = 0;  
int  file_acess_type = 0;
//extern int end_type;
int  wall_thick[5];

TCHAR vector_thick[8][6];  
int cap_wall[2];  //, cap_cnt = 0
short Line_X_1=0, Line_Y_1=0, dist_1=0;
int change_chk = -1;

int WALL_retType = 0;

// wall hatch
//ads_name h_name[8];	//modified by merlin

TCHAR hatchname[20];  


//about WALL_Hatch
int acadhattype;
TCHAR outstr[200][15];  
int start;
TCHAR hatname[50]=_T("\0");  


 int      WM_dclID,
         WM_Type = 1,
         WM_Flag = 0,
         WM_Unbrk = 1,
         WM_diff = 0,
         wtt_Chk = 0,
         wnt_Type = 1;
 long     WM_len = 0L,
         WM_len1 = 0L,
         WM_len2 = 0L;
 ads_real WM_CapDist = 100,
         WM_rad = 500,
         wcp_FinWidth = 25.0,
         wtt_ANG = 0.0,
         wnt_ANG1 = 0.0,
         wnt_ANG2 = 0.0;
 ads_name WM_cen;
 ads_point WM_pt1, WM_pt2, WM_pt3, WM_pt4, WM_cpt;
 ads_hdlg WM_hdlg, WM_sdlg;
*/
// end - wall 관련


//bub
//unsigned short b_TextColor = 0;

// by merin
/*struct STYTable {     //----------- R14 BY HAN
    char StyleName[32];
}STYArray[100];*/
//struct STYTable STYArray[100]; //--- R14 BY HAN		//modified by merlin
//int DMA_TableLen;             //

//----- Structure for Dimension Draw 
/*struct pde_list{
        ads_point pde_new_pt;
        ads_real  pde_dist;
} po[100], ldt[100], wddt[100];*/
//struct pde_list po[100], ldt[100], wddt[100];
//char *CommaInsTMP;	// drs

//struct resbuf *resbufList;   //--- use by Polylist

// by merlin
//struct resbuf *rbp,*rbp1;
//short pcolor;
//char tmpStr[121];
/*
struct LINETYPE {
    char Line[9];
    struct LINETYPE *next;
};
struct LINETYPE *LineTypeHead = NULL;
*/
//char CADP_DCL_PATH[_MAX_PATH] = "\0";
/*
struct MultiList{
   struct resbuf *rList;
} MultiList;
struct MultiList Resbuf[50];
*/
//static char *Ret=NULL;

#endif
