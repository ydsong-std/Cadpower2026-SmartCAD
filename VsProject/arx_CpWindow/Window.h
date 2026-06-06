#ifndef _WINDOWS_H
#define _WINDOWS_H

#define WOT_AUTOPICK	1
#define WOT_BASEPOINT	2
#define WOT_TRIMTYPE1	1
#define WOT_TRIMTYPE2	2
#define WOT_TRIMTYPE3	3
#define WOT_TRIMTYPE4	4


// Global Variables definition
//
struct WindowInfo
{
	ads_point StartPt;		// window가 그려지는 첫점.
	ads_point TangentPt;	// StartPt에서 벽두께만큼 떨어진 수직점.
	ads_real WindowAng;		// window angle
	ads_real AngleOfTwoPt;	// TangentPt에서 StartPt의 angle
	ads_real WallAng;		// wall angle of window displasement 
	ads_real Width;			// window size
	ads_real APickDist;		// 벽 끝점에서 StartPt까지의 거리
};
struct WindowInfo CurWI;

//char wid_i[TILE_STR_LIMIT]="\0";
static ads_real wid_ang=0.0,
				wid_dang=0.0;
struct wid_list
{
	ads_point spt, ept, ipt;
	ads_real dt;
	ads_name sd;
};
struct wid_list wid_PO[20], wid_TP[2];

int wid_FrameFlag = 0;
//int      wid_Type = 1,
int      wid_Sld1 = 1,
         wid_Sld2 = 1,
         wid_Side = 0,
         wid_Finish_F = 1,
         wid_WoodFrame_F = 0,
         wid_SteelFrame_F = 0,
         wid_Sill = 1,
         wid_None = 0,
         wid_BasePoint = 0,
         wid_WinColor = 256,
         wid_SillColor = 256,
         wid_FrameColor = 256,
         wid_CaseNum = 3,
         wid_SdclID,
		 wid_DatumPoint = 0; //ryu code : 문 작성시 기준점 옵션

int wid_AutoPick;
int wid_Trim;
int WID_WOT_Flag;

ads_real WOT_basedist;

ads_real wid_Gap_Size1;

ads_real tmpBasedist;

ads_real wid_Finish_W = 25,
         wid_FrameMargin = 0,
         wid_Gap_Size = 0,
         wid_Margin = 0,
         wid_WinSize = 1200,
         wid_SlideSize = 600,
         wid_SlideSize1 = 300,
         wid_SlideSize2 = 300,
         wid_WoodFrameSize = 100,
         wid_SteelFrameSize = 80;

ads_real wid_AutoPick_D;

static TCHAR  wid_Layer[20] = _T("\0"); 
TCHAR  fin_Layer[50] = _T("\0"); 

//ads_hdlg wid_Mdlg, wid_Sdlg;
struct resbuf *rbp,*rbp1;
short pcolor;
//int GetLayerPos; // blocked by lado

//struct GetLayerTable {
//   char List[32];
//}CommonTable[50]; // blocked by lado


// function definition 
//
int WidMainDraw();
int WinSubDraw(ads_point);
int wid_plan_draw (void);

void wid_other_sill (void);
int wid_check_line (void);
int wid_check_direction (void);
void wid_check_angle (void);
void wid_woodwin_draw1(ads_point pt1);
void wid_steelframe_draw7 (void);
void wid_steelwin_draw2(ads_point pt1);
void wid_steelwin_draw3(ads_point pt1);
void wid_set_gap_point (void);
void wid_set_margin_point (void);
void wid_simple_sill (void);
void wid_simple_sill_draw (int i);
void wid_detail_sill (void);
void wid_detail_frame_sill (void);
void wid_wall_break (void);
void wid_wall_edit1 (ads_point pt1, ads_point pt2, int i, int j);
void wid_wall_edit2 (ads_point pt1, ads_point pt2, int i, int j);
void wid_fin_edit1 (int i);
void wid_fin_edit2 (int i);
void wid_fin_edit3 (int i);
void wid_vline_draw1 (void);

void wid_steelframe_draw1 (void);
void wid_steelframe_draw2 (void);
void wid_woodframe_draw1 (void);
void wid_woodframe_draw2 (void);
void wid_steelwin_draw1 (ads_point pt1);
void wid_swap_pt_dang (void);
void wid_mirr_frame1 (void);
void wid_mirr_vline (void);

void wid_s1_plan_draw (void);
void wid_s2_plan_draw (void);
void wid_s3_plan_draw (void);
void wid_s4_plan_draw (void);
void wid_s5_plan_draw (void);
void wid_s6_plan_draw (void);
void wid_s7_plan_draw (void);
void wid_s8_plan_draw (void);
void wid_s9_plan_draw (void);
void wid_s10_plan_draw (void);

void wid_d1_plan_draw (void);
void wid_d2_plan_draw (void);
void wid_d3_plan_draw (void);
void wid_d4_plan_draw (void);
void wid_d5_plan_draw (void);
void wid_d6_plan_draw (void);
void wid_d7_plan_draw (void);
void wid_d8_plan_draw (void);
void wid_d9_plan_draw (void);
void wid_d10_plan_draw (void);
//setcolor (unsigned short col);		//-- by iknow... 2006.5.25 --// not ues...
int ddwid (void);
void wid_main_drawtype (void);
void wid_sld_image (void);
void wid_set_curr_sld (void);
void autoscale_set_dcl(void);
void set_auto(void);
void wid_set_sld(int sld);
void wid_curr_sldimage (void);
void wid_set_trim_type (void);
void wid_curr_trim (int col);
void wid_set_finish_width (void);
void wid_set_finish_full (void);
void wid_set_frame (void);
void wid_set_win_sill_type (void);
void wid_set_win_size (void);
void wid_set_slide (void);
void wid_set_autopick (void);
void wid_set_basepoint (void);
void wid_set_win_color (void);
void wid_set_frame_color (void);
void wid_set_sill_color (void);



/*----- Window Draw Global Varible -------------------------------------------*/
double  wot_o_wid ;

ads_point wid_dpt;
ads_point wid_bpt, wid_hpt;
ads_real wid_BasePoint_D;
int wid_Flag;

long  wid_Len;

#endif
