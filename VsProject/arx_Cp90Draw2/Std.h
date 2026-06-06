#ifndef _STD_H
#define _STD_H

//extern char MsgBUF[80];	// Message
//std.h
/*----- Stair Draw Global Varible --------------------------------------------*/
int st_Flag = 0, st_Flag1 = 0;
int st_Type = 1,

    st_Sld1 = 1,
    st_Sld2 = 1,
    st_Sld3 = 1,
    st_Sld4 = 1,

    st_Land = 1,
    st_Land_Type1 = 1,
    st_Land_Type2 = 1,
    st_Land_Type3 = 1,

    st_Hand_Rail = 1,
    st_HandRail_Type = 1,

    st_Non_Slip = 1,
    st_NonSlip_Type = 1;

TCHAR st_Layer[20] = _T("\0"); 
TCHAR st_symLayer[20] = _T("\0"); 
TCHAR st_txtLayer[20] = _T("\0"); 

int  st_Color = 256, st_symColor = 256, st_txtColor = 256,
     st_Tread_N = 10;

ads_real st_Land_W = 1200.0,
         st_Tread_W = 290.0,
         st_Gap_W = 100.0,
         st_Tread_G = 30.0,
         st_Slab_T = 150.0,
         st_Fin_T = 30.0,
         st_Fin_T1 = 20.0,
         st_HandR_H = 800.0,
         st_CS = 50.0;

//ads_hdlg st_Mdlg, st_Sdlg; // blocked by lado
ads_point st_Ipt1, st_Ipt4;

int dn_up = 0;


/*
int STD();
void CALLB std_help(); // blocked by lado
void st_set_type();
void st_set_dplan ();
void st_set_splan();
void st_set_elev();
void st_set_sect ();
void st_current_stair();
void CALLB st_select_DPLAN(ads_callback_packet *cpkt);
void CALLB st_select_SPLAN(ads_callback_packet *cpkt);
void CALLB st_select_Elevation(ads_callback_packet *cpkt);
void CALLB st_select_Section(ads_callback_packet *cpkt);
void CALLB st_select_Label1(ads_callback_packet *cpkt);
void CALLB st_select_Label2(ads_callback_packet *cpkt);
void CALLB st_select_Label3(ads_callback_packet *cpkt);
void CALLB st_select_Label4(ads_callback_packet *cpkt);
void st_select_land(int type);
void st_set_label(); //Setting Landing OR Tread Type...
void st_current_label(int type); //CurrentImage Landing OR Tread Type...
void st_off_current_label(int type); //Off CurrentImage Landing OR Tread Type...
void CALLB st_toggle_HandRail(ads_callback_packet *cpkt);
void CALLB st_select_HandRail1(ads_callback_packet *cpkt);
void CALLB st_select_HandRail2(ads_callback_packet *cpkt);
void CALLB st_toggle_NonSlip(ads_callback_packet *cpkt);
void CALLB st_select_NonSlip1(ads_callback_packet *cpkt);
void CALLB st_select_NonSlip2(ads_callback_packet *cpkt);
void CALLB st_edit_LandWidth(ads_callback_packet *cpkt);
void CALLB st_edit_TreadWidth(ads_callback_packet *cpkt);
void CALLB st_edit_TreadNumber(ads_callback_packet *cpkt);
void CALLB st_edit_GapWidth(ads_callback_packet *cpkt);
void CALLB st_edit_SlabThickness(ads_callback_packet *cpkt);
void CALLB st_edit_FinThickness1(ads_callback_packet *cpkt);
void CALLB st_edit_FinThickness2(ads_callback_packet *cpkt);
int Check_IDigit_Data(char *str);
int Check_FDigit_Data(char *str);
void CALLB select_Layer(ads_callback_packet *cpkt);
void CALLB st_select_StairType(ads_callback_packet *cpkt);
void CALLB st_select_dpl(ads_callback_packet *cpkt);
void CALLB st_select_spl(ads_callback_packet *cpkt);
void CALLB st_select_elev(ads_callback_packet *cpkt);
void CALLB st_select_sect(ads_callback_packet *cpkt);
void CALLB st_select_sld1(ads_callback_packet *cpkt);
void CALLB st_select_sld2(ads_callback_packet *cpkt);
void CALLB st_select_sld3(ads_callback_packet *cpkt);
void CALLB st_select_sld4(ads_callback_packet *cpkt);
void CALLB st_select_sld5(ads_callback_packet *cpkt);
void CALLB st_select_sld6(ads_callback_packet *cpkt);
int st_set_old();
void st_set_new(int type);
void st_sld_type();
void st_off_current_sld(int type);
void st_current_sld(int type);
*/ // blocked by lado
void st_main_draw();
void st_plan_draw();
void st_plan_draw1(ads_point pt1, ads_point pt2, ads_real dang);
void st_plan_draw2(ads_point pt1,ads_point pt2,ads_real dang);
void st_handr_draw(ads_point tpt1, ads_real ang, ads_real dang, ads_real dist);
void st_Ndraw(ads_point mpt3, ads_real pang, ads_real dang, ads_real dist);
void st_arrow_draw(ads_point mpt2, ads_real dang);
void st_elev_draw();
void st_elev_draw1(int sld_type);
void st_elev_draw2(int sld_type);
void st_elev_draw3(int sld_type);
void st_elev_tread_draw1(ads_point lpt, ads_point cpt1, ads_real add, ads_real distv, ads_real disth, ads_real hang);
void st_elev_slab_draw1(ads_point cpt1, ads_point ept, ads_real hang, ads_real disth, ads_real distv);
void st_elev_slab_draw2(ads_point cpt1, ads_point cpt2, ads_point lpt, ads_real hang, ads_real disth, ads_real distv, int sld_type);
void st_elev_handr_draw1(ads_point lpt, ads_point cpt1, ads_point cpt2, ads_real hang, ads_real disth, ads_real distv);
//int check_angle(ads_point pt1, ads_point pt2, ads_point pt3); // blocked by lado

//void CALLB std_dnup(ads_callback_packet *cpkt); // blocked by lado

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

// extern struct resbuf cu_ltscl; // 쓰는 거만 따로 뺌 - by lado
//extern int dimse1, dimse2; // blocked by lado
//extern int GetLayerPos; // blocked by lado
//extern char mValue[50]; // blocked by lado
/*extern struct GetLayerTable {
   char List[32];
}CommonTable[50];*/ // blocked by lado
//extern char tmpStr[121]; // blocked by lado
//extern char DRS_PATH[_MAX_PATH]; // blocked by lado

//void CALLB std_help(ads_callback_packet *cpkt); // blocked by lado

#endif