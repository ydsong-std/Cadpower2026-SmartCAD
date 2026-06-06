#ifndef _COD_H
#define _COD_H 

//extern char MsgBUF[80];	// Message
// cod.h
struct entity{
    ads_name entname;
    ads_point espt;
    ads_point eept;
};
typedef struct entity ENT_DATA;

//int ColDclId; // blocked by lado

short IconNum=0;                              /* icon number */
short ColType=0;                              /* column type */
short ColColor=256;                         /* color code  */
short ColFColor=256;                         /* color code  */
short ColHColor=256;                         /* color code  */
short ColSColor=256;						/* color code */
TCHAR  ColLayer[20]=_T("\0");            /* "COL" layer name  */        
TCHAR  ColFLayer[20]=_T("\0");            /* "FIN" layer name  */     
TCHAR  ColHLayer[20]=_T("\0");            /* "HAT" layer name  */      
TCHAR  ColSLayer[20]=_T("\0");			 /* "WAL" layer name */            

short ColR=1;                        /* "Repeat" option */
short ColB=1;                        /* "Box cut" option */
short ColH=1;                        /* "Hatch draw" option */
short ColF=1;                        /* "Finish line" option */

TCHAR PsDrawif=_T('S');                   /* Point? or Select? */        
int HSif=0;                                /* H-Stl option */

//extern ads_real TMP_Val;               // blocked by lado
ads_real clX=600.0;                  /* Column Width  */
ads_real clY=600.0;                  /* Column Length */
ads_real clXs=400.0;                 /* H-Stl Width   */
ads_real clYs=400.0;                 /* H-Stl Length  */
ads_real entAng = 0;				 /* Column Angle  */	
ads_real clAng=0;                    /* H-Stl Angle   */
ads_real FlLength=25.0;              /* Finish Line space */
ads_real HatSpace=15.0;              /* Hatch space   */
ads_real clW=300.0;                  /* X coordinate  */
ads_real clH=300.0;                  /* Y coordinate  */

ads_point Spt1,Spt2,Spt3,Spt4;
ads_point Fpt1,Fpt2,Fpt3,Fpt4;

ads_name Fent1,Fent2,Fent3,Fent4,
         Cent1,Cent2,Cent3,Cent4;
ads_name Ccent,Cfent;

//extern short pcolor;
//extern struct resbuf *rbp,*rbp1;
/*extern struct GetLayerTable {
   char List[32];
}CommonTable[50];*/ // blocked by lado


//int COD(void); // blocked by lado
//int col_draw(); // blocked by lado
int col_main_draw();
int draw_rec_col(ads_point cpt);
int draw_cir_col(ads_point cpt);
//void hat_draw(ads_name ent,ads_point pt1,ads_point pt2); // blocked by lado
void draw_rect(ads_point p1,ads_point p2,ads_point p3,ads_point p4,
               TCHAR *layer,short color,short mode); 
void draw_col(ads_point cpt);
//void draw_fin_line();		//Modified by Merlin
void draw_fin_line(ads_point);
void draw_Hstl(ads_point pt);
void draw_hatch();
int check_same_ent(ads_name ent);
//void break_line(ads_name ent, ads_point pt1,ads_point pt2,ads_point pt3,
//                ads_point pt4,ads_point pt5,ads_point pt6,short num); // blocked by lado
void draw_cir(ads_point cpt);
void draw_fin_circle(ads_point cpt);
void draw_cir_hatch(ads_point cpt);
void draw_circle(ads_point cpt,ads_real rad,
                 TCHAR *layer,short color,short mode); 
void break_circle(ads_name ent,ENT_DATA fd[], ENT_DATA cd[],
                  short f, ads_point pt);
//void col1_image(ads_hdlg hdlg, char *key); // blocked by lado
//void col2_image(ads_hdlg hdlg, char *key); // blocked by lado
/*
void CALLB cod_icon_0(ads_callback_packet *cpkt);
void CALLB cod_icon_1(ads_callback_packet *cpkt);
void CALLB cod_icon_2(ads_callback_packet *cpkt);
void CALLB cod_icon_3(ads_callback_packet *cpkt);
void CALLB cod_icon_4(ads_callback_packet *cpkt);
void CALLB col_image(ads_callback_packet *cpkt);
void CALLB col_width(ads_callback_packet *cpkt);
void CALLB col_length(ads_callback_packet *cpkt);

void CALLB col_angle(ads_callback_packet *cpkt);

void CALLB col_hs_width(ads_callback_packet *cpkt);
void CALLB col_hs_length(ads_callback_packet *cpkt);
void CALLB col_hs_angle(ads_callback_packet *cpkt);
void CALLB cod_help();
void CALLB cod_type(ads_callback_packet *cpkt);
void CALLB col_lay_name1(ads_callback_packet *cpkt);
void CALLB col_lay_image(ads_callback_packet *cpkt);
void CALLB col_repeat(ads_callback_packet *cpkt);
void CALLB col_box_cut(ads_callback_packet *cpkt);
void CALLB col_hat_draw(ads_callback_packet *cpkt);
void CALLB col_fin_line(ads_callback_packet *cpkt);
void CALLB col_point(ads_callback_packet *cpkt);
void CALLB col_s_line(ads_callback_packet *cpkt);
void CALLB hat_space(ads_callback_packet *cpkt);
void CALLB col_f_line(ads_callback_packet *cpkt);
void CALLB col_d1(ads_callback_packet *cpkt);
void CALLB col_d2(ads_callback_packet *cpkt);
void CALLB col_layer_current(ads_callback_packet *cpkt);
void CALLB col_layer_title(ads_callback_packet *cpkt);
void CALLB col_layer_list(ads_callback_packet *cpkt);
void CALLB col_layer_name(ads_callback_packet *cpkt);
*/ // blocked by lado
//void vspointdraw(ads_point pt1,   ads_point pt2,
//                 ads_real  vsx_y, ads_real  y,  short color);  // blocked by lado
//void vspointcircle(ads_point svspt, ads_real sclx,
//                 ads_real  vsx_y, ads_real  y,  short color); // blocked by lado
//void clear_draw(ads_hdlg hdlg,char *act_name);

//extern void InsertDIMDOT(); // blocked by lado
//extern void select_value(int flag); // blocked by lado
//extern void combo_slide(ads_hdlg hdlg, char *key); // blocked by lado

// by merlin
//
//extern char MsgBUF[80];	// Message

//extern char sld_NAME[SLD_NUM][_MAX_PATH]; // blocked by lado
//extern char sld_TEXT[SLD_NUM][_MAX_PATH]; // blocked by lado
//extern short sld_NUM; // blocked by lado
//extern int dclID; // blocked by lado
//extern ads_hdlg hdlg; // blocked by lado
//extern struct resbuf *rbp,*rbp1; // blocked by lado
//extern short pcolor; // blocked by lado
/*extern struct resbuf cu_osm,// Current OSNAP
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
					 cu_se2;    // Current DIMDLI
*/ // blocked by lado
//extern int dimse1, dimse2; // blocked by lado
//extern int GetLayerPos; // blocked by lado
//extern char mValue[50]; // blocked by lado
//extern char tmpStr[121]; // blocked by lado
//extern char DRS_PATH[_MAX_PATH]; // blocked by lado


#endif