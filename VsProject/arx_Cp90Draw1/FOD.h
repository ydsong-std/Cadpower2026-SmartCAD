#ifndef _FOD_H
#define _FOD_H

//extern char MsgBUF[80];	// Message
// fod.h
/* Define gloval variables */
ads_real Fot_X=2000.0;         /* Horizontal Length of Footing size */
ads_real Fot_Y=2000.0;         /* Vertical Length of Footing size   */
ads_real Fot_CX=600.0;         /* Horizontal Length of Column size  */
ads_real Fot_CY=600.0;         /* Vertical Length of Column size    */
ads_real Fot_PS=200.0;         /* Pile diameter                     */

ads_real Fot_CW=1000.0;        /* Coordinate of X */
ads_real Fot_CH=1000.0;        /* Coordinate of Y */

short Fot_R=1;
short Fot_B=1;
short Fot_P=1;
short Fot_S=0;

short Fot_PN=2;              /* Column number of pile */
short Fot_VN=2;              /* Row number of pile    */

short FotColor=256;          /* Color */
TCHAR  FotLayer[20]=_T("\0");    /* Layer */   

/*
void clear_draw(ads_hdlg hdlg,char *act_name);
void main_fot_draw(ads_point cpt);
void fot_image_draw(ads_hdlg hdlg,char *key);
void vspointdraw(ads_point pt1,   ads_point pt2,
                 ads_real  vsx_y, ads_real  y,  short color);
void vspointcircle(ads_point svspt, ads_real sclx,
                 ads_real  vsx_y, ads_real  y,  short color);
int fot_draw();
void CALLB fot_image(ads_callback_packet *cpkt);
void CALLB fot_h_foot(ads_callback_packet *cpkt);
void CALLB fot_v_foot(ads_callback_packet *cpkt);
void CALLB fot_h_colu(ads_callback_packet *cpkt);
void CALLB fot_v_colu(ads_callback_packet *cpkt);
void CALLB fot_p_size(ads_callback_packet *cpkt);
void CALLB fot_l_name1(ads_callback_packet *cpkt);
void CALLB fot_lay_image(ads_callback_packet *cpkt);
void CALLB fot_repeat(ads_callback_packet *cpkt);
void CALLB fot_b_cut(ads_callback_packet *cpkt);
void CALLB fod_help(void);
void CALLB fot_p_draw(ads_callback_packet *cpkt);
void CALLB fot_s_draw(ads_callback_packet *cpkt);
void CALLB fot_p_nx(ads_callback_packet *cpkt);
void CALLB fot_p_ny(ads_callback_packet *cpkt);
void CALLB fot_d1(ads_callback_packet *cpkt);
void CALLB fot_d2(ads_callback_packet *cpkt);*/

int FOD();
void CALLB fod_help();
int fot_draw();
void main_fot_draw(ads_point cpt);
void fot_image_draw(ads_hdlg hdlg,TCHAR *key);  
void CALLB fot_image(ads_callback_packet *cpkt);
void CALLB fot_h_foot(ads_callback_packet *cpkt);
void CALLB fot_v_foot(ads_callback_packet *cpkt);
void CALLB fot_h_colu(ads_callback_packet *cpkt);
void CALLB fot_v_colu(ads_callback_packet *cpkt);
void CALLB fot_p_size(ads_callback_packet *cpkt);
void CALLB fot_l_name1(ads_callback_packet *cpkt);
void CALLB fot_lay_image(ads_callback_packet *cpkt);
void CALLB fot_repeat(ads_callback_packet *cpkt);
void CALLB fot_b_cut(ads_callback_packet *cpkt);
void CALLB fot_p_draw(ads_callback_packet *cpkt);
void CALLB fot_s_draw(ads_callback_packet *cpkt);
void CALLB fot_p_nx(ads_callback_packet *cpkt);
void CALLB fot_p_ny(ads_callback_packet *cpkt);
void CALLB fot_d1(ads_callback_packet *cpkt);
void CALLB fot_d2(ads_callback_packet *cpkt);

extern void clear_draw(ads_hdlg hdlg,TCHAR *act_name);  
extern void vspointdraw(ads_point pt1,ads_point pt2,ads_real vsx_y,ads_real y,short color);
extern void vspointcircle(ads_point svspt,ads_real sclx,ads_real vsx_y,ads_real y,short color);

// by merlin
//
//extern char MsgBUF[80];	// Message

extern TCHAR sld_NAME[SLD_NUM][_MAX_PATH];  
extern TCHAR sld_TEXT[SLD_NUM][_MAX_PATH];  
extern short sld_NUM;
//extern int dclID;
extern ads_hdlg hdlg;
extern struct resbuf *rbp,*rbp1;
extern short pcolor;

//extern int dimse1, dimse2;
extern int GetLayerPos;
//extern char mValue[50];

//extern struct GetLayerTable {		//blocked by iknow
//   char List[32];
//}CommonTable[50];

extern TCHAR tmpStr[121];  
extern TCHAR DRS_PATH[_MAX_PATH];  

#endif