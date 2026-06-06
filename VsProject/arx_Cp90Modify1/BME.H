/* --------------------------------------------------------------------------*/
/*           BME Command's Prototype by PARK CHONG SUK   97. 1. 13           */
/* --------------------------------------------------------------------------*/

#ifndef __BME_H
#define __BME_H


#define Boolean int
#define kTrue 1 
#define kFalse 0
#define Cpoint(d,s) d[0] = s[0]; d[1] = s[1]; d[2] = s[2];


extern TCHAR MsgBUF[80];	// Message   
extern struct resbuf *H;



//extern int CADP_LOCK(void);  // blocked by iknow



//////////////// BME /////////////////
ads_name BME_poly;

ads_name BME_rec;
struct resbuf* BME_p_list1 = NULL;
struct resbuf* BME_p_list2 = NULL;

TCHAR BME_bc_m[2], BME_bc_e[2], BME_r_rect[2], BME_r_poly[2], BME_c_lay[2], BME_i_obj[2];   
ads_name BME_ssc, BME_ssw;
struct resbuf* BME_p_list = NULL;
ads_real BME_scale = 1.0;

void Bem_ini(ads_hdlg Nhdlg);
void Bem_func();
int Bem_rect(ads_point pt1, ads_point pt3);
//int Bem_rect(ads_point pt1);
int Bem_poly(ads_point pt1);
Boolean BME_i_obj_del(ads_name *ssw);
Boolean BME_check_cen(ads_name* ss);
void BME_bcm();
void BME_bce();
Boolean BME_find_pline_vertex(ads_name pline);
Boolean BME_inters_point_break();
Boolean BME_inters_point_break_FORBOX();	//added by iknow


void  Inside_rect_select();
void  Inside_rect_select1();
 

static void CALLB BME_CALLB_bc_m(ads_callback_packet* cpkt);
static void CALLB BME_CALLB_bc_e(ads_callback_packet* cpkt);
static void CALLB BME_CALLB_r_rect(ads_callback_packet* cpkt);
static void CALLB BME_CALLB_r_poly(ads_callback_packet* cpkt);
static void CALLB BME_CALLB_c_lay(ads_callback_packet* cpkt);
static void CALLB BME_CALLB_i_obj(ads_callback_packet* cpkt);
static void CALLB BME_CALLB_i_rect(ads_callback_packet* cpkt);
static void CALLB BME_CALLB_i_poly(ads_callback_packet* cpkt);
static void CALLB BME_CALLB_scale(ads_callback_packet* cpkt);
static void CALLB BME_CALLB_scale1(ads_callback_packet* cpkt);
static void CALLB BME_CALLB_accept(ads_callback_packet* cpkt);

// by merlin
//
extern struct resbuf *resbufList;   //--- use by Polylist

#endif