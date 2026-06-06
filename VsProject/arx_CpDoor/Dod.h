#ifndef _DOD_H
#define _DOD_H

/*----- Door Draw Global Varible --------------------------------------------*/
ads_point dod_bpt,
          dod_hpt,
          dod_cpt,
          dod_dpt;
ads_real  dod_ang,
          dod_dang,
          dod_BasePoint_D = 0;
     int  dod_Fold_N = 2;
    long  dod_Len=0;

typedef struct {
       ads_point spt, ept, ipt;
       ads_real dt;
       ads_name sd;
} dod_pde_list;
dod_pde_list dod_PO[20], dod_TP[2];

int dod_Flag = 1,
    dod_mdclID,
    dod_sdclID,
    dod_Type = 1, //Door type...
    dod_Sld1 = 1,
    dod_Sld2 = 1,
    dod_TrimType = 1;  //Wall trim...
	
ads_real dod_Finish_W = 25;

int      dod_Finish_F = 1,
         dod_FrameType = 1, //Door frame...
         dod_WoodFrame = 1,
         dod_SteelFrame = 1,
         dod_Frame_F = 1,
         dod_Sill = 1,
         dod_Threshold = 0,
         dod_None = 0,
         dod_AutoPick = 1,
         dod_BasePoint = 0,
		 dod_DatumPoint = 0; //ryu code : 문 작성시 기준점 옵션

unsigned short dod_DoorColor = 256,
               dod_FrameColor = 256,
               dod_SillColor = 256;

ads_real dod_FrameMargin = 0,
         dod_Gap_Size = 0,
         dod_Margin = 0,
         dod_FrameSize = 120,
         dod_DoorSize = 900,
         dod_AutoPick_D = 100;

TCHAR dod_Layer[20] = _T("\0");	


void dod_main_draw (void);
void dod_plan_draw (void);
int dod_check_line (void);
int dod_check_direction (void);

void dod_d1_plan_draw (void);
void dod_d2_plan_draw (void);
void dod_d3_plan_draw (void);
void dod_d4_plan_draw (void);
void dod_d5_plan_draw (void);
void dod_d6_plan_draw (void);
void dod_d7_plan_draw (void);
void dod_d7_plan_draw1 (ads_real add);
void dod_d7_plan_draw2 (ads_real add);
void dod_d7_plan_draw3 (ads_real add);
void dod_d8_plan_draw (void);
void dod_d9_plan_draw (void);
void dod_d10_plan_draw (void);
void dod_d11_plan_draw (void);
void dod_d12_plan_draw (void);

void dod_set_doorsize (void);
void dod_reset_doorsize (void);
void dod_mirr_frame (ads_point pt1);
void dod_frame1_draw (void);
void dod_frame2_draw (void);
void dod_frame3_draw (void);
void dod_frame4_draw (void);
void dod_frame_draw (void);
void dod_wall_trim1 (void);
void dod_wall_trim2 (void);
void dod_wall_trim3 (void);
void dod_wall_trim4 (void);

void dod_set_gap_point (void);
void dod_wall_break (void);
void dod_fin_edit1 (int i);
void dod_fin_edit2 (int i);
void dod_fin_edit3 (int i);
void dod_wall_edit1 (ads_point pt1,ads_point pt2,int i,int j);
void dod_wall_edit2 (ads_point pt1,ads_point pt2,int i,int j);
void dod_set_margin_point (void);
void dod_simple_sill (void);
void dod_simple_sill_draw (int i,int j);

void dod_s1_plan_draw (void);
void dod_s2_plan_draw (void);
void dod_s3_plan_draw (void);
void dod_s4_plan_draw (void);
void dod_s5_plan_draw (void);
void dod_s6_plan_draw (void);
void dod_s7_plan_draw (void);
void dod_s8_plan_draw (void);
void dod_s9_plan_draw (void);
void dod_s10_plan_draw (void);
void dod_s11_plan_draw (void);
void dod_s12_plan_draw (void);


#endif
