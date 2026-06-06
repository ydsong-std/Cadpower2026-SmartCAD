#ifndef _WALL_VARIABLE_H_
#define _WALL_VARIABLE_H_

//--------------------------------------------------------------------------------------------//
//							'WALL' Command													  //
//								- This command is about wall drawing  		By Kim E.J		  //
//																			96. 10. 7.		  //
//--------------------------------------------------------------------------------------------//

struct WallDataList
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

struct WallDataList *p_HEAD, *pCUR;

ads_point Wall_pt[8], Wall_pt1[8];
ads_name h_name[8], H_Grp;

unsigned short WALL_RunStatus;
//int libcolor, GetLayerPos;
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
//ads_hdlg WM_hdlg, WM_sdlg;

// end - wall ฐüทร - from Commonvar.h - by lado

#endif // _WALL_VARIABLE_H_