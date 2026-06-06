#ifndef _LED_H
#define _LED_H


// led.h
ads_hdlg ledhdlg, ledhdlg1, ledhdlg2;
ads_hdlg hdlg1;
TCHAR tmp_get_name[80]=_T("\0"); 
TCHAR ltl_tmp_get_name[80]=_T("\0"); 
TCHAR led_txt_size[5]=_T("300"), led_mark_size[5]=_T("50"); 
TCHAR led_line_angle[5]=_T("60"), led_line_length[6]=_T("225"); 
TCHAR led_layer[20]=_T("\0"), let_layer[20]=_T("\0"); 
TCHAR led_angle[3]=_T("0\0"); 
TCHAR _LED_TSTYLE[20]=_T("Standard"), LED_STNO[2] = _T("0"); 
extern TCHAR CADP_DCL_PATH[_MAX_PATH]; 
//extern char *SearchDCLPath (char *NAME);
int  LTL_ACT = 0;
int  angle_mode=1, length_mode=1;
int  leader_mode = 1, lead_mode = 1;		
short  led_color = 256, let_color = 256;
struct resbuf dim_txt;



//extern struct DIM_STYLE {
//       char _STYLE_LIST[32];
//       struct DIM_STYLE *next;
//}*DIM_HEAD;

//extern struct DIM_STYLE *DIM_HEAD;		// modified by merlin
//extern int  status; //bmt.h				// modified by merlin
//extern struct  ulinelist { //upd.h 
//                    char  LINE_DATA[80];
//                    struct ulinelist  *next;
//                  };

//-- by iknow... 2006.6.16 --// unicode 지원 및 하위 호환을 위해 아스키로 유지..
extern struct ulinelist {
	char LINE_DATA[80];
	struct ulinelist  *next;
}*LINE_HEAD1, *LINE_HEAD2;


int  status; //bmt.h

void LED(void);
void CALLB LED_AngleInput(ads_callback_packet *cpkt);
void CALLB txt_height(ads_callback_packet *cpkt);
void CALLB mark_size(ads_callback_packet *cpkt);
void CALLB txt_style(ads_callback_packet *cpkt);
void CALLB leader_type(ads_callback_packet *cpkt);
void CALLB free_ang();
void CALLB fix_ang();
void CALLB lea_line_angle(ads_callback_packet *cpkt);
void CALLB free_length();
void CALLB fix_length();
void CALLB lea_line_length(ads_callback_packet *cpkt);
void CALLB led_ic (ads_callback_packet  *cpkt);
void CALLB s_name1(ads_callback_packet *cpkt);
void CALLB t_name1(ads_callback_packet *cpkt);
void CALLB sl_image();
void CALLB tl_image();
void CALLB  led_ic1 (ads_callback_packet  *cpkt);
void sld_sprintf();
void draw_dir_point1();
void point_draw1();
void point_draw2();
void point_draw3();
void point_draw4();
void point_draw5();
void point_draw6();
void point_draw7();
void arrow_mode12(ads_point led_pt1,ads_point led_pt2, ads_point arrow_point,ads_real tmp_size,ads_real mark_size,ads_real angle_int);
void arrow_mode3(ads_point led_pt1,ads_point led_pt2, ads_point arrow_point,ads_real tmp_size,ads_real mark_size,ads_real angle_int);
void arrow_mode4(ads_point led_pt1,ads_point led_pt2, ads_point led_pt3, ads_point arrow_point,ads_real tmp_size,ads_real mark_size,ads_real angle_int);
void arrow_mode5(ads_point led_pt1,ads_point led_pt2, ads_point arrow_point,ads_real tmp_size,ads_real mark_size,ads_real angle_int);
void arrow_mode6(ads_point led_pt1,ads_real mark_size);
struct   ulinelist  *updlineAlloc(void);

//int Check_Integer(char *str);		//blocked by iknow
//int Check_Real(char *str);

//char *SearchDCLPath(char *NAME);		// modified by merlin
extern void LTLMain (void);

// by merlin
extern struct resbuf cu_ltscl, cu_ola, cu_dsc;
extern int dclID;
extern struct resbuf *rbp,*rbp1;
extern short pcolor;
extern TCHAR mValue[500]; 
extern int GetLayerPos;

//extern struct GetLayerTable {
//   char List[32];
//}CommonTable[50];

extern struct STYTable {     //----------- R14 BY HAN
    TCHAR StyleName[32]; 
}STYArray[100];





#endif



